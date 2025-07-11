/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "fieldOverridingLowering.h"
#include "ir/expressions/memberExpression.h"
#include "utils/arena_containers.h"
#include "checker/ETSchecker.h"
#include "compiler/lowering/util.h"
#include "util/helpers.h"
#include "utils/logger.h"

/*
BEFORE LOWERING:
class Base {
    field: number = 1;
}

AFTER LOWERING:
class Base {
    field: number;
    constructor() {
        this.field = 1;
    }
}

BEFORE LOWERING:
class Derived extends Base {
    field: number = 2;
}

AFTER LOWERING:
class Derived extends Base {
    // field: number = 2; // Field removed from derived class
    constructor() {
        super();
        this.field = 2;
    }
}
*/

namespace ark::es2panda::compiler {

bool operator<(const FieldOverriding::OverriddenFieldInfo &a, const FieldOverriding::OverriddenFieldInfo &b)
{
    return std::tuple {a.derivedClassDef, a.derivedField, a.baseClassDef, a.baseField} <
           std::tuple {b.derivedClassDef, b.derivedField, b.baseClassDef, b.baseField};
}

static ir::AstNode *GetClassForProp(ir::AstNode *node)
{
    if (node == nullptr) {
        return nullptr;
    }
    for (ir::AstNode *p = node->Parent(); p != nullptr; p = p->Parent()) {
        if (p->IsClassDefinition()) {
            return p;
        }
    }
    return nullptr;
}

static std::string ToString(ir::AstNode *node)
{
    ir::AstNode *classDef = GetClassForProp(node);
    if (classDef == nullptr) {
        return "";
    }
    auto classId = classDef->FindChild([](ir::AstNode *n) { return n->IsIdentifier(); });
    auto id =
        node->IsIdentifier() ? node->AsIdentifier() : node->FindChild([](ir::AstNode *n) { return n->IsIdentifier(); });
    return id != nullptr && classId != nullptr
               ? classId->AsIdentifier()->ToString() + "::" + id->AsIdentifier()->ToString()
               : "";
}

void TraverseParentClassProperties(ir::AstNode *node, std::function<void(ir::ClassProperty *)> cb)
{
    if (!node->IsClassProperty()) {
        return;
    }

    ir::AstNode *classDef = nullptr;
    for (auto parent = node->Parent(); parent != nullptr; parent = parent->Parent()) {
        if (parent->IsClassDefinition()) {
            classDef = parent;
        }
    }

    if (classDef == nullptr) {
        return;
    }

    ir::AstNode *parentClass =
        classDef->IsClassDefinition() && classDef->AsClassDefinition()->Super() != nullptr
            ? classDef->AsClassDefinition()->Super()->TsType()->AsETSObjectType()->GetDeclNode()->AsClassDefinition()
            : nullptr;  // NOTE(muhammet): These checks are pobably unnecessary
    while (parentClass != nullptr) {
        if (parentClass->IsClassDefinition()) {
            const ArenaVector<ir::AstNode *> body = parentClass->AsClassDefinition()->Body();
            std::for_each(body.begin(), body.end(), [&cb](ir::AstNode *fieldNode) {
                if (fieldNode->IsClassProperty()) {
                    cb(fieldNode->AsClassProperty());
                }
            });
        }
        parentClass = parentClass->IsClassDefinition() && parentClass->AsClassDefinition()->Super() != nullptr
                          ? parentClass->AsClassDefinition()
                                ->Super()
                                ->TsType()
                                ->AsETSObjectType()
                                ->GetDeclNode()
                                ->AsClassDefinition()
                          : nullptr;
    }
}

static ir::AstNode *GetBaseProp(public_lib::Context *ctx, ir::AstNode *node)
{
    if (!node->IsClassProperty()) {
        return nullptr;
    }

    ir::AstNode *res = nullptr;

    // Get parent class fields
    ir::ClassProperty *derivedProp = node->AsClassProperty();

    // Go through all the parents and check if any of them have a field with the same name and type
    TraverseParentClassProperties(derivedProp, [&derivedProp, &ctx, &res](ir::ClassProperty *baseProp) {
        bool typesEqual = ctx->GetChecker()->IsTypeIdenticalTo(baseProp->TsType(), derivedProp->TsType());
        bool namesEqual = baseProp->Id()->Name() == derivedProp->Id()->Name();
        bool bothNonStatic = baseProp->IsStatic() == derivedProp->IsStatic() && !baseProp->IsStatic();
        bool isOverriding = typesEqual && namesEqual && bothNonStatic;
        bool typeMismatch = bothNonStatic && namesEqual && !typesEqual;
        bool accessModifiersCompatible =
            (baseProp->IsPublic() && derivedProp->IsPublic()) ||
            (baseProp->IsProtected() && (derivedProp->IsProtected() || derivedProp->IsPublic()));
        // NOTE(muhammet): Couldn't handle case with non readonly derived field
        bool readonlyCompatible = baseProp->IsReadonly() == derivedProp->IsReadonly() ||
                                  (!baseProp->IsReadonly() && derivedProp->IsReadonly());

        if (typeMismatch && accessModifiersCompatible) {
            // NOTE(muhammet): Open a bug for this, gotta be a CTE according to spec
            LOG_INFO(ES2PANDA, false) << "Overriding field has a different type, overriding field: "
                                      << ToString(derivedProp) << " overriden field " << ToString(baseProp);
        } else if (isOverriding && accessModifiersCompatible && readonlyCompatible) {
            res = baseProp;
        }
    });

    return res;
}

static ir::Statement *CreateAssignmentStatementForField(public_lib::Context *ctx, ir::AstNode *baseField,
                                                        ir::AstNode *derivedField)
{
    if (derivedField->AsClassProperty()->Value() == nullptr || baseField->IsStatic()) {
        return nullptr;
    }
    auto val = derivedField->AsClassProperty()->Value()->Clone(ctx->allocator, nullptr)->AsExpression();
    auto *thisExpr = util::NodeAllocator::Alloc<ir::ThisExpression>(ctx->allocator);
    thisExpr->AsThisExpression()->SetVariable(baseField->Variable());
    auto *fieldIdentifier = util::NodeAllocator::Alloc<ir::Identifier>(
        ctx->allocator, baseField->AsClassProperty()->Id()->Name(), ctx->allocator);
    fieldIdentifier->SetVariable(baseField->Variable());
    auto *leftHandSide = util::NodeAllocator::Alloc<ir::MemberExpression>(
        ctx->allocator, thisExpr, fieldIdentifier, ir::MemberExpressionKind::PROPERTY_ACCESS, false, false);
    auto *rightHandSide = val;
    rightHandSide->SetVariable(val->Variable());
    auto *initializer = util::NodeAllocator::Alloc<ir::AssignmentExpression>(
        ctx->allocator, leftHandSide, rightHandSide, lexer::TokenType::PUNCTUATOR_SUBSTITUTION);
    if (derivedField->IsReadonly()) {
        initializer->SetIgnoreConstAssign();
    }
    auto initStatement = util::NodeAllocator::Alloc<ir::ExpressionStatement>(ctx->allocator, initializer);
    return initStatement;
}

// Map overriding/derived fields to overridden/base fields
static std::map<ir::AstNode *, ir::AstNode *> GetFieldMap(public_lib::Context *ctx,
                                                          ir::ClassDefinition *derivedClassDef)
{
    std::map<ir::AstNode *, ir::AstNode *> fields;

    // Iterate over class properties
    for (auto derivedProp : derivedClassDef->Body()) {
        auto baseProp = GetBaseProp(ctx, derivedProp);
        if (baseProp != nullptr) {
            // counterparts will be removed from the class
            fields[derivedProp] = baseProp;
        }
    }

    return fields;
}

// If there are any explicit calls to super add assignments after that
static ArenaVector<ir::Statement *>::iterator AssigmentInsertionPosition(ir::BlockStatement *blockStatement)
{
    if (blockStatement->StatementsForUpdates().empty()) {
        return blockStatement->StatementsForUpdates().begin();
    }

    auto it = std::find_if(blockStatement->StatementsForUpdates().begin(), blockStatement->StatementsForUpdates().end(),
                           [](ir::Statement *statement) {
                               return statement->FindChild([](ir::AstNode *node) {
                                   return node->IsCallExpression() && node->AsCallExpression()->IsETSConstructorCall();
                               }) != nullptr;
                           });
    return it != blockStatement->StatementsForUpdates().end() ? it + 1 : blockStatement->StatementsForUpdates().begin();
}

ir::AstNode *FieldOverriding::HandleDerivedField(public_lib::Context *ctx, OverriddenFieldInfo ovField)
{
    // Edit ctor
    auto ctor = ovField.derivedClassDef
                    ->FindChild([](ir::AstNode *node) {
                        return node->IsMethodDefinition() && node->AsMethodDefinition()->IsConstructor();
                    })
                    ->AsMethodDefinition();
    ir::Statement *initStatement = CreateAssignmentStatementForField(ctx, ovField.baseField, ovField.derivedField);
    if (initStatement != nullptr) {
        auto blockStatement = ctor->Function()->Body()->AsBlockStatement();
        auto pos = AssigmentInsertionPosition(blockStatement);
        blockStatement->StatementsForUpdates().emplace(pos, initStatement);
        initStatement->SetParent(blockStatement);
        initStatements_.emplace_back(initStatement);
    }

    // Edit class body and remove fields
    auto found = std::find_if(ovField.derivedClassDef->Body().begin(), ovField.derivedClassDef->Body().end(),
                              [ovField](ir::AstNode *node) { return node == ovField.derivedField; });
    if (found != ovField.derivedClassDef->Body().end()) {
        LOG_INFO(ES2PANDA, false) << "Removing field '" + ToString(*found) + "'";
        ovField.derivedClassDef->BodyForUpdate().erase(found);
        // NOTE(muhammet): Cant recheck the class due to checker errors but it works when the module is rechecked,
        // couldnt find a fix for this
        ir::AstNode *module = nullptr;
        for (module = ovField.derivedClassDef->Parent(); module != nullptr; module = module->Parent()) {
            if (module->IsETSModule()) {
                break;
            }
        }
        ES2PANDA_ASSERT(module != nullptr);
        Recheck(GetPhaseManager(), ctx->GetChecker()->AsETSChecker()->VarBinder()->AsETSBinder(),
                ctx->GetChecker()->AsETSChecker(), module);
    }

    return ovField.derivedClassDef;
}

ir::AstNode *FieldOverriding::HandleBaseField(public_lib::Context *ctx, OverriddenFieldInfo ovField)
{
    if (ovField.baseField->IsReadonly()) {
        return ovField.baseClassDef;
    }
    // Edit ctor
    auto ctor = ovField.baseClassDef
                    ->FindChild([](ir::AstNode *node) {
                        return node->IsMethodDefinition() && node->AsMethodDefinition()->IsConstructor();
                    })
                    ->AsMethodDefinition();
    ir::Statement *initStatement = CreateAssignmentStatementForField(ctx, ovField.baseField, ovField.baseField);
    if (initStatement != nullptr) {
        auto blockStatement = ctor->Function()->Body()->AsBlockStatement();
        auto pos = AssigmentInsertionPosition(blockStatement);
        blockStatement->StatementsForUpdates().emplace(pos, initStatement);
        initStatement->SetParent(blockStatement);
        initStatements_.emplace_back(initStatement);
    }
    return ovField.baseClassDef;
}

// NOTE(muhammet): Might be redundant
void FieldOverriding::RebindIdentifiers([[maybe_unused]] public_lib::Context *ctx, parser::Program *program)
{
    // Replace all references to derived field with base field
    auto cb = [this](ir::AstNode *node) {
        if (node->IsIdentifier() && node->AsIdentifier()->Variable() != nullptr &&
            node->AsIdentifier()->Variable()->Declaration() != nullptr) {
            auto varNode = node->AsIdentifier()->Variable()->Declaration()->Node();
            OverriddenFieldInfo found {nullptr, nullptr, nullptr, nullptr};
            if (std::any_of(fieldsList_.begin(), fieldsList_.end(),
                            [varNode, &found](const OverriddenFieldInfo &ovField) {
                                found = ovField;
                                return varNode == ovField.derivedField;
                            })) {
                LOG_INFO(ES2PANDA, false) << "Replacing " << ToString(found.derivedField) << " with "
                                          << ToString(found.baseField) << " at " << ToString(node);
                node->AsIdentifier()->Variable()->Declaration()->BindNode(found.baseField);
            }
        }
        return node;
    };
    program->Ast()->TransformChildrenRecursively(cb, this->Name());
}

bool FieldOverriding::PerformForModule(public_lib::Context *ctx, parser::Program *program)
{
    program->Ast()->IterateRecursively([&ctx, this](ir::AstNode *node) {
        if (!node->IsClassDefinition()) {
            return;
        }
        auto fields = GetFieldMap(ctx, node->AsClassDefinition());
        if (fields.empty()) {
            return;
        }

        for (auto entry : fields) {
            auto derivedField = entry.first;
            auto baseField = entry.second;
            auto baseClassDef = GetClassForProp(baseField)->AsClassDefinition();
            auto derivedClassDef = GetClassForProp(derivedField)->AsClassDefinition();
            fieldsList_.insert(OverriddenFieldInfo {derivedClassDef, derivedField, baseClassDef, baseField});
        }
    });

    for (auto ovField : fieldsList_) {
        LOG_INFO(ES2PANDA, false) << "Field '" + std::string {ovField.derivedClassDef->Ident()->Name()} +
                                         "::" + std::string {ovField.derivedField->AsClassProperty()->Id()->Name()} +
                                         "' overrides '" + std::string {ovField.baseClassDef->Ident()->Name()} +
                                         "::" + std::string {ovField.baseField->AsClassProperty()->Id()->Name()} + "'";

        [[maybe_unused]] auto baseClassDef = HandleBaseField(ctx, ovField)->AsClassDefinition();

        [[maybe_unused]] auto derivedClassDef = HandleDerivedField(ctx, ovField)->AsClassDefinition();

        ovField.baseClassDef->SetTransformedNode(Name(), ovField.baseClassDef);
        ovField.derivedClassDef->SetTransformedNode(Name(), ovField.derivedClassDef);
    }

    for (auto node : initStatements_) {
        CheckLoweredNode(ctx->GetChecker()->AsETSChecker()->VarBinder()->AsETSBinder(),
                         ctx->GetChecker()->AsETSChecker(), node);
    }

    // RebindIdentifiers(ctx, program);

    return true;
}

}  // namespace ark::es2panda::compiler