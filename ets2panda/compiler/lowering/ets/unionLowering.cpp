/*
 * Copyright (c) 2021-2025 Huawei Device Co., Ltd.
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

#include "unionLowering.h"
#include "compiler/lowering/util.h"
#include "varbinder/ETSBinder.h"
#include "checker/ETSchecker.h"
#include "util/nameMangler.h"

namespace ark::es2panda::compiler {

using UnionLubMap = std::unordered_map<util::StringView, checker::Type *>;

static void TypeToString(std::stringstream &ss, const checker::Type *t);

static void TypeParamsToString(std::stringstream &ss, const checker::Type *t)
{
    auto &typeParams = t->AsETSObjectType()->TypeArguments();

    if (typeParams.empty()) {
        return;
    }

    ss << "$";
    for (auto it = typeParams.begin(); it != typeParams.end(); it++) {
        TypeToString(ss, *it);
        if (std::next(it) != typeParams.end()) {
            ss << "_";
        }
    }
    ss << "$";
}

static void TypeToString(std::stringstream &ss, const checker::Type *t)
{
    if (t->IsETSObjectType() && t->AsETSObjectType()->HasObjectFlag(checker::ETSObjectFlags::BUILTIN_TYPE)) {
        ss << t->AsETSObjectType()->Name();
    } else {
        t->ToAssemblerType(ss);
    }
    TypeParamsToString(ss, t);
}

std::string GetAccessClassName(const checker::ETSUnionType *unionType)
{
    std::stringstream ss;
    auto &constituentTypes = unionType->ConstituentTypes();
    for (auto ct = constituentTypes.begin(); ct != constituentTypes.end(); ct++) {
        TypeToString(ss, *ct);
        if (std::next(ct) != constituentTypes.end()) {
            ss << "_";
        }
    }
    return util::NameMangler::GetInstance()->CreateMangledNameForUnionProperty(ss.str());
}

static checker::ETSObjectType *GetClosestCommonAncestor(checker::ETSChecker *checker, checker::ETSObjectType *source,
                                                        checker::ETSObjectType *target)
{
    if (source->AsETSObjectType()->GetDeclNode() == target->AsETSObjectType()->GetDeclNode()) {
        return source;
    }
    if (target->SuperType() == nullptr) {
        return checker->GlobalETSObjectType();
    }

    auto *targetBase = checker->GetOriginalBaseType(target->SuperType());
    auto *targetType = targetBase == nullptr ? target->SuperType() : targetBase;

    auto *sourceBase = checker->GetOriginalBaseType(source);
    auto *sourceType = sourceBase == nullptr ? source : sourceBase;

    if (checker->Relation()->IsSupertypeOf(targetType, sourceType)) {
        return targetType;
    }

    return GetClosestCommonAncestor(checker, sourceType, targetType);
}

static const checker::Type *GetUnionLUBType(UnionLubMap &unionLUBs, const checker::ETSUnionType *ut,
                                            checker::ETSChecker *checker)
{
    if (auto found = unionLUBs.find(ut->GetAssemblerType()); found != unionLUBs.end()) {
        return found->second;
    }

    auto *apparent = checker->GetApparentType(ut);
    ES2PANDA_ASSERT(apparent != nullptr);
    if (!apparent->IsETSUnionType()) {
        return apparent;
    }
    if (apparent != ut) {
        return GetUnionLUBType(unionLUBs, apparent->AsETSUnionType(), checker);
    }
    ut = apparent->AsETSUnionType();

    checker::Type *lub = nullptr;
    for (auto *t : ut->ConstituentTypes()) {
        if (t->IsTypeError()) {
            return checker->GlobalTypeError();
        }
        ES2PANDA_ASSERT(t->IsETSReferenceType() || t->IsETSVoidType());
        t = t->IsETSVoidType() ? checker->GlobalETSUndefinedType() : t;

        if (lub == nullptr || lub->IsETSUndefinedType()) {
            lub = t;
            continue;
        }
        if (lub == t || t->IsETSUndefinedType()) {
            continue;
        }
        if (t->IsETSNullType()) {
            return checker->GetGlobalTypesHolder()->GlobalETSObjectType();
        }
        if (t->IsETSObjectType() && lub->IsETSObjectType()) {
            lub = GetClosestCommonAncestor(checker, lub->AsETSObjectType(), t->AsETSObjectType());
        } else {
            return checker->GetGlobalTypesHolder()->GlobalETSObjectType();
        }
    }
    auto res = checker->GetNonConstantType(lub);
    unionLUBs.emplace(ut->GetAssemblerType(), res);
    return res;
}

static ir::ClassDefinition *GetOrCreateNamedAccessClass(public_lib::Context *ctx, varbinder::VarBinder *vbind,
                                                        const checker::ETSUnionType *unionType)
{
    auto *checker = ctx->GetChecker()->AsETSChecker();
    auto *allocator = ctx->Allocator();

    auto className = util::UString(GetAccessClassName(unionType), allocator);
    auto globScope = vbind->Program()->GlobalClassScope();
    // Create the name for the synthetic class node
    if (auto foundVar = globScope->FindLocal(className.View(), varbinder::ResolveBindingOptions::DECLARATION);
        foundVar != nullptr) {
        return foundVar->Declaration()->Node()->AsClassDefinition();
    }

    auto *ident = ctx->AllocNode<ir::Identifier>(className.View(), allocator);

    auto *classDef =
        ctx->AllocNode<ir::ClassDefinition>(ctx->Allocator(), ident, ir::ClassDefinitionModifiers::CLASS_DECL,
                                            ir::ModifierFlags::ABSTRACT, Language(Language::Id::ETS));
    auto *classDecl = ctx->AllocNode<ir::ClassDeclaration>(classDef, allocator);

    vbind->Program()->Ast()->AddStatement(classDecl);

    {
        auto clsCtx = varbinder::LexicalScope<varbinder::ClassScope>::Enter(vbind, globScope);
        CheckLoweredNode(vbind->AsETSBinder(), checker, classDecl);
    }

    return classDef;
}

static varbinder::LocalVariable *CheckIfPropertyExists(const checker::Type *t, util::StringView name)
{
    if (t == nullptr || !t->IsETSObjectType()) {
        return nullptr;
    }

    return t->AsETSObjectType()->GetProperty(
        name, checker::PropertySearchFlags::SEARCH_INSTANCE_METHOD |
                  checker::PropertySearchFlags::SEARCH_INSTANCE_FIELD | checker::PropertySearchFlags::SEARCH_IN_BASE |
                  checker::PropertySearchFlags::DISALLOW_SYNTHETIC_METHOD_CREATION);
}

static varbinder::LocalVariable *CreateNamedAccessMethod(public_lib::Context *ctx, varbinder::VarBinder *vbind,
                                                         ir::MemberExpression *expr, checker::Signature *signature)
{
    auto *allocator = ctx->Allocator();
    auto *checker = ctx->GetChecker()->AsETSChecker();

    auto methodName = expr->Property()->AsIdentifier()->Name();
    auto unionType = checker->GetApparentType(checker->GetNonNullishType(expr->Object()->TsType()))->AsETSUnionType();

    auto accessClass = GetOrCreateNamedAccessClass(ctx, vbind, unionType);
    auto accessClassScope = accessClass->Scope()->AsClassScope();
    if (auto var = CheckIfPropertyExists(accessClass->TsType(), methodName); var != nullptr) {
        return var;
    }

    // Create method name for synthetic class
    auto *methodIdent = ctx->AllocNode<ir::Identifier>(methodName, allocator);

    ArenaVector<ir::Expression *> params {allocator->Adapter()};
    for (auto param : signature->Function()->Params()) {
        params.emplace_back(param->Clone(allocator, nullptr)->AsETSParameterExpression());
    }
    auto returnTypeAnno = ctx->AllocNode<ir::OpaqueTypeNode>(signature->ReturnType(), allocator);

    auto *func = ctx->AllocNode<ir::ScriptFunction>(
        allocator, ir::ScriptFunction::ScriptFunctionData {
                       // CC-OFFNXT(G.FMT.02-CPP) project code style
                       nullptr, ir::FunctionSignature(nullptr, std::move(params), returnTypeAnno),
                       // CC-OFFNXT(G.FMT.02-CPP) project code style
                       ir::ScriptFunctionFlags::METHOD, ir::ModifierFlags::PUBLIC});
    ES2PANDA_ASSERT(func != nullptr && methodIdent != nullptr);
    func->SetIdent(methodIdent->Clone(allocator, nullptr));

    // Create the synthetic function node
    auto *funcExpr = ctx->AllocNode<ir::FunctionExpression>(func);

    // Create the synthetic method definition node
    auto *method =
        ctx->AllocNode<ir::MethodDefinition>(ir::MethodDefinitionKind::METHOD, methodIdent, funcExpr,
                                             ir::ModifierFlags::PUBLIC | ir::ModifierFlags::ABSTRACT, allocator, false);
    ArenaVector<ir::AstNode *> methodDecl {allocator->Adapter()};
    methodDecl.push_back(method);
    accessClassScope->Node()->AsClassDefinition()->AddProperties(std::move(methodDecl));

    {
        auto clsCtx = varbinder::LexicalScope<varbinder::LocalScope>::Enter(vbind, accessClassScope);
        varbinder::BoundContext boundCtx {vbind->AsETSBinder()->GetRecordTable(), accessClass, true};
        CheckLoweredNode(vbind->AsETSBinder(), checker, method);
    }

    auto res = method->Id()->Variable()->AsLocalVariable();
    accessClass->TsType()->AsETSObjectType()->AddProperty<checker::PropertyType::INSTANCE_METHOD>(res);
    return res;
}

static varbinder::LocalVariable *CreateNamedAccessField(public_lib::Context *ctx, varbinder::VarBinder *vbind,
                                                        ir::MemberExpression *expr)
{
    auto *const allocator = ctx->Allocator();
    auto *checker = ctx->GetChecker()->AsETSChecker();

    auto fieldName = expr->Property()->AsIdentifier()->Name();
    auto unionType = checker->GetApparentType(checker->GetNonNullishType(expr->Object()->TsType()))->AsETSUnionType();

    auto accessClass = GetOrCreateNamedAccessClass(ctx, vbind, unionType);
    auto accessClassScope = accessClass->Scope()->AsClassScope();
    if (auto var = CheckIfPropertyExists(accessClass->TsType(), fieldName); var != nullptr) {
        return var;
    }

    auto fieldType = expr->TsType();
    auto uncheckedType = expr->UncheckedType();
    auto *typeToSet = uncheckedType == nullptr ? fieldType : uncheckedType;
    auto typeAnno = ctx->AllocNode<ir::OpaqueTypeNode>(typeToSet, allocator);

    // Create field name for synthetic class
    auto *fieldIdent = ctx->AllocNode<ir::Identifier>(fieldName, allocator);

    // Create the synthetic class property node
    auto *field =
        ctx->AllocNode<ir::ClassProperty>(fieldIdent, nullptr, typeAnno, ir::ModifierFlags::NONE, allocator, false);

    ArenaVector<ir::AstNode *> fieldDecl {allocator->Adapter()};
    fieldDecl.push_back(field);
    accessClass->AddProperties(std::move(fieldDecl));

    {
        auto clsCtx = varbinder::LexicalScope<varbinder::LocalScope>::Enter(vbind, accessClassScope);
        CheckLoweredNode(vbind->AsETSBinder(), checker, field);
    }

    auto res = field->Key()->Variable()->AsLocalVariable();
    accessClass->TsType()->AsETSObjectType()->AddProperty<checker::PropertyType::INSTANCE_FIELD>(res);
    return res;
}

static varbinder::LocalVariable *CreateNamedAccess(UnionLubMap &unionLUBs, public_lib::Context *ctx,
                                                   ir::MemberExpression *expr)
{
    auto type = expr->TsType();
    auto propName = expr->Property()->AsIdentifier()->Name();
    auto *checker = ctx->GetChecker()->AsETSChecker();
    auto *varbinder = checker->VarBinder();

    auto unionType = checker->GetApparentType(checker->GetNonNullishType(expr->Object()->TsType()))->AsETSUnionType();
    if (auto found = CheckIfPropertyExists(GetUnionLUBType(unionLUBs, unionType, checker), propName);
        found != nullptr) {
        auto foundType = found->TsType();
        // Update signatures of call expression since current signature belongs to one of the constituent types
        // of the union type
        if (foundType->IsETSMethodType() && !foundType->IsETSArrowType()) {
            auto parent = expr->Parent()->AsCallExpression();
            if (parent->Callee() == expr) {
                parent->SetSignature(foundType->AsETSFunctionType()->CallSignatures().front());
            }
        }
        return found;
    }

    // arrow type fields should be processed as property access not method invocation
    if (type->IsETSMethodType() && !type->IsETSArrowType()) {
        auto parent = expr->Parent()->AsCallExpression();
        ES2PANDA_ASSERT(parent->Callee() == expr && parent->Signature()->HasFunction());

        auto var = CreateNamedAccessMethod(ctx, varbinder, expr, parent->Signature());
        // Update signatures of call expression since current signature belongs to one of the constituent types
        // of the union type
        auto sig = var->TsType()->AsETSFunctionType()->CallSignatures().front();
        parent->AsCallExpression()->SetSignature(sig);
        return var;
    }

    return CreateNamedAccessField(ctx, varbinder, expr);
}

static void UpdateObjectEffectiveRuntimeRepresentation(ir::MemberExpression *expr)
{
    auto propVar = expr->PropVar();
    auto containingClass = propVar->Declaration()->Node()->AsClassElement()->Parent();
    // In case of 'abstract class %%union_prop-...'
    if (containingClass->IsAbstract()) {
        // Nothing to update
        // Object type is etsUnionType
        // 'ets.call.name'/'ets.ldobj.name' will be generated
        return;
    }

    auto getType = [](ir::AstNode *node) {
        if (node->IsTSInterfaceBody()) {
            return node->Parent()->AsTSInterfaceDeclaration()->TsType()->AsETSObjectType();
        }
        if (node->IsClassDefinition()) {
            return node->AsClassDefinition()->TsType()->AsETSObjectType();
        }
        ES2PANDA_UNREACHABLE();
    };

    // Object type is etsObjectType
    // 'call.virt'/'ldobj' will be generated
    expr->Object()->SetTsType(getType(containingClass));
}

static void HandleUnionPropertyAccess(UnionLubMap &unionLUBs, public_lib::Context *ctx, ir::MemberExpression *expr)
{
    if (expr->PropVar() != nullptr) {
        return;
    }

    auto var = CreateNamedAccess(unionLUBs, ctx, expr);
    ES2PANDA_ASSERT(var != nullptr);
    expr->SetPropVar(var);
    // Update object type in order to generate optimal bytecode
    UpdateObjectEffectiveRuntimeRepresentation(expr);
}

bool UnionLowering::PerformForModule(public_lib::Context *ctx, parser::Program *program)
{
    // Map union types to their LUB types
    UnionLubMap unionLUBs;

    checker::ETSChecker *checker = ctx->GetChecker()->AsETSChecker();

    program->Ast()->TransformChildrenRecursively(
        [ctx, checker, &unionLUBs](checker::AstNodePtr ast) -> checker::AstNodePtr {
            if (ast->IsMemberExpression() && ast->AsMemberExpression()->Object()->TsType() != nullptr) {
                auto *objType =
                    checker->GetApparentType(checker->GetNonNullishType(ast->AsMemberExpression()->Object()->TsType()));
                if (objType->IsETSUnionType()) {
                    HandleUnionPropertyAccess(unionLUBs, ctx, ast->AsMemberExpression());
                    return ast;
                }
            }

            return ast;
        },
        Name());

    return true;
}

bool UnionLowering::PostconditionForModule(public_lib::Context *ctx, const parser::Program *program)
{
    auto *checker = ctx->GetChecker()->AsETSChecker();
    bool current = !program->Ast()->IsAnyChild([checker](ir::AstNode *ast) {
        if (!ast->IsMemberExpression() || ast->AsMemberExpression()->Object()->TsType() == nullptr) {
            return false;
        }
        auto *objType =
            checker->GetApparentType(checker->GetNonNullishType(ast->AsMemberExpression()->Object()->TsType()));
        auto *parent = ast->Parent();
        if (!parent->IsCallExpression() || parent->AsCallExpression()->Signature() == nullptr ||
            parent->AsCallExpression()->Signature()->HasFunction()) {
            return false;
        }
        return objType->IsETSUnionType() && ast->AsMemberExpression()->PropVar() == nullptr;
    });
    if (!current || ctx->config->options->GetCompilationMode() != CompilationMode::GEN_STD_LIB) {
        return current;
    }

    return true;
}

}  // namespace ark::es2panda::compiler
