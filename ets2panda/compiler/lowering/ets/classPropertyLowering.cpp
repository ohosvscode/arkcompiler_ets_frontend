/**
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

#include "classPropertyLowering.h"

#include "checker/ETSchecker.h"
#include "compiler/lowering/scopesInit/scopesInitPhase.h"
#include "checker/ets/assignAnalyzer.h"
#include "compiler/lowering/util.h"
#include "checker/ets/aliveAnalyzer.h"

namespace ark::es2panda::compiler {

std::string_view ClassPropertyLowering::Name() const
{
    return "ClassPropertyLowering";
}

static ir::BlockStatement *GenGetterSetterBodyHelper(checker::ETSChecker *checker, ArenaVector<ir::Statement *> &stmts,
                                                     ir::ClassProperty *const property,
                                                     varbinder::FunctionScope *functionScope)
{
    if (property->IsDeclare()) {
        return nullptr;
    }
    auto *body = checker->AllocNode<ir::BlockStatement>(checker->Allocator(), std::move(stmts));
    body->SetScope(functionScope);
    return body;
}

static void ReInitScopesForTypeAnnotation(checker::ETSChecker *checker, ir::TypeNode *typeAnno, varbinder::Scope *paramScope)
{
    if (typeAnno != nullptr) {
        ClearTypesVariablesAndScopes(typeAnno);
        auto classCtx = varbinder::LexicalScope<varbinder::Scope>::Enter(checker->VarBinder(), paramScope);
        InitScopesPhaseETS::RunExternalNode(typeAnno, checker->VarBinder());
    }
}

ir::ClassProperty *ClassPropToImplementationProp(ir::ClassProperty *classProp, varbinder::ClassScope *scope,
                                                 checker::ETSChecker *checker)
{
    auto *allocator = checker->Allocator();
    classProp->Key()->AsIdentifier()->SetName(
        util::UString(std::string(compiler::Signatures::PROPERTY) + classProp->Key()->AsIdentifier()->Name().Mutf8(),
                      allocator).View());
    classProp->AddModifier(ir::ModifierFlags::PRIVATE);

    auto *fieldDecl = allocator->New<varbinder::LetDecl>(classProp->Key()->AsIdentifier()->Name());
    fieldDecl->BindNode(classProp);

    auto fieldVar = scope->InstanceFieldScope()->AddDecl(allocator, fieldDecl, ScriptExtension::ETS);
    fieldVar->AddFlag(varbinder::VariableFlags::PROPERTY);
    fieldVar->SetScope(scope->InstanceFieldScope());

    classProp->Key()->SetVariable(fieldVar);
    fieldVar->SetTsType(classProp->TsType());

    auto classCtx = varbinder::LexicalScope<varbinder::ClassScope>::Enter(checker->VarBinder(), scope);
    ReInitScopesForTypeAnnotation(checker, classProp->TypeAnnotation(), scope);
    InitScopesPhaseETS::RunExternalNode(classProp->Value(), checker->VarBinder());

    return classProp;
}

static void GenerateGetterSetterBody(ArenaVector<ir::Statement *> &stmts, ArenaVector<ir::Expression *> &params,
                              ir::ClassProperty *const field, varbinder::FunctionParamScope *paramScope, bool isSetter,
                              checker::ETSChecker *checker)
{
    auto *allocator = checker->Allocator();
    auto *classDef = field->Parent()->AsClassDefinition();

    ir::Expression *baseExpression;
    if ((field->Modifiers() & ir::ModifierFlags::SUPER_OWNER) != 0U) {
        // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
        baseExpression = allocator->New<ir::SuperExpression>();
    } else {
        // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
        baseExpression = allocator->New<ir::ThisExpression>();
    }
    baseExpression->SetParent(classDef);
    baseExpression->SetTsType(classDef->TsType());

    auto *memberExpression =
        // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
        checker->AllocNode<ir::MemberExpression>(baseExpression,
                                                 field->Key()->AsIdentifier()->Clone(allocator, nullptr),
                                                 ir::MemberExpressionKind::PROPERTY_ACCESS, false, false);
    memberExpression->SetTsType(field->TsType());
    memberExpression->SetPropVar(field->Key()->Variable()->AsLocalVariable());
    memberExpression->SetRange(classDef->Range());
    if (memberExpression->ObjType() == nullptr && classDef->TsType() != nullptr) {
        memberExpression->SetObjectType(classDef->TsType()->AsETSObjectType());
    }

    if (!isSetter) {
        // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
        stmts.push_back(checker->AllocNode<ir::ReturnStatement>(memberExpression));
        return;
    }

    // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
    auto *paramIdent = field->Key()->AsIdentifier()->Clone(allocator, nullptr);
    if (field->TypeAnnotation() != nullptr) {
        // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
        auto *const typeAnnotation = field->TypeAnnotation()->Clone(allocator, paramIdent);
        paramIdent->SetTsTypeAnnotation(typeAnnotation);
        ReInitScopesForTypeAnnotation(checker, typeAnnotation, paramScope);
    } else {
        paramIdent->SetTsType(field->TsType());
    }

    // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
    auto *paramExpression = checker->AllocNode<ir::ETSParameterExpression>(paramIdent, false, allocator);
    paramExpression->SetRange(paramIdent->Range());

    auto [paramVar, node] = paramScope->AddParamDecl(allocator, paramExpression);
    if (node != nullptr) {
        checker->VarBinder()->ThrowRedeclaration(node->Start(), paramVar->Name());
    }

    paramIdent->SetVariable(paramVar);
    paramExpression->SetVariable(paramVar);
    params.push_back(paramExpression);

    // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
    auto ident = checker->AllocNode<ir::Identifier>(paramExpression->Ident()->Name(), allocator);
    ident->SetVariable(paramExpression->Variable());
    auto *assignmentExpression =
        // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
        checker->AllocNode<ir::AssignmentExpression>(memberExpression, ident,
                                                     lexer::TokenType::PUNCTUATOR_SUBSTITUTION);
    ident->SetParent(assignmentExpression);
    assignmentExpression->SetTsType(paramVar->TsType());

    assignmentExpression->SetRange({field->Start(), field->End()});
    // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
    stmts.push_back(checker->AllocNode<ir::ExpressionStatement>(assignmentExpression));
    // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
    stmts.push_back(allocator->New<ir::ReturnStatement>(nullptr));
}

// Need to avoid codecheck
static std::tuple<ir::ScriptFunction *, varbinder::FunctionScope *, ir::ModifierFlags> GenGetterSetterScriptFunc(
    ir::ClassProperty *const property, ir::ClassProperty *const field, varbinder::ClassScope *classScope, bool isSetter,
    checker::ETSChecker *checker)
{
    auto *paramScope = checker->Allocator()->New<varbinder::FunctionParamScope>(checker->Allocator(), classScope);
    auto *functionScope = checker->Allocator()->New<varbinder::FunctionScope>(checker->Allocator(), paramScope);

    functionScope->BindParamScope(paramScope);
    paramScope->BindFunctionScope(functionScope);

    ArenaVector<ir::Expression *> params(checker->Allocator()->Adapter());
    ArenaVector<ir::Statement *> stmts(checker->Allocator()->Adapter());
    // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
    GenerateGetterSetterBody(stmts, params, field, paramScope, isSetter, checker);
    // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
    auto funcFlags = isSetter ? ir::ScriptFunctionFlags::SETTER
                              : ir::ScriptFunctionFlags::GETTER | ir::ScriptFunctionFlags::HAS_RETURN;
    auto *returnTypeAnn = isSetter || field->TypeAnnotation() == nullptr
                              ? nullptr
                              // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
                              : field->TypeAnnotation()->Clone(checker->Allocator(), nullptr);
    ReInitScopesForTypeAnnotation(checker, returnTypeAnn, paramScope);
    // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
    ir::ModifierFlags modifierFlag =
        (ir::ModifierFlags::PUBLIC |
         static_cast<ir::ModifierFlags>(property->Modifiers() & ir::ModifierFlags::DECLARE) |
         (isSetter ? ir::ModifierFlags::SETTER : ir::ModifierFlags::GETTER));
    // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
    auto *func = checker->AllocNode<ir::ScriptFunction>(
        checker->Allocator(),
        // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
        ir::ScriptFunction::ScriptFunctionData {GenGetterSetterBodyHelper(checker, stmts, property, functionScope),
                                                ir::FunctionSignature(nullptr, std::move(params), returnTypeAnn),
                                                funcFlags, modifierFlag});
    paramScope->BindNode(func);
    return {func, functionScope, modifierFlag};
}

ir::MethodDefinition *GenerateDefaultGetterSetter(ir::ClassProperty *const property, ir::ClassProperty *const field,
                                                  varbinder::ClassScope *classScope, bool isSetter,
                                                  checker::ETSChecker *checker)
{
    auto *allocator = checker->Allocator();
    auto [func, functionScope, modifierFlag] =
        // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
        GenGetterSetterScriptFunc(property, field, classScope, isSetter, checker);
    func->SetRange(field->Range());
    func->SetScope(functionScope);
    // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
    auto *methodIdent = property->Key()->AsIdentifier()->Clone(allocator, nullptr);
    // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
    auto *funcExpr = checker->AllocNode<ir::FunctionExpression>(func);
    funcExpr->SetRange(func->Range());
    func->AddFlag(ir::ScriptFunctionFlags::METHOD);
    // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
    auto *method = checker->AllocNode<ir::MethodDefinition>(isSetter ? ir::MethodDefinitionKind::SET
                                                                    : ir::MethodDefinitionKind::GET,
                                                                    methodIdent, funcExpr, modifierFlag, allocator, false);
    auto *decl = allocator->New<varbinder::FunctionDecl>(allocator, property->Key()->AsIdentifier()->Name(), method);
    auto *var = allocator->New<varbinder::LocalVariable>(decl, varbinder::VariableFlags::VAR);
    var->AddFlag(varbinder::VariableFlags::METHOD);

    methodIdent->SetVariable(var);

    method->Id()->SetMutator();
    method->SetRange(field->Range());
    // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
    method->Function()->SetIdent(method->Id()->Clone(allocator, nullptr));
    method->Function()->AddModifier(method->Modifiers());
    method->SetVariable(var);
    method->SetParent(field->Parent());

    functionScope->BindNode(func);

    auto classCtx = varbinder::LexicalScope<varbinder::ClassScope>::Enter(checker->VarBinder(), classScope);
    checker->VarBinder()->AsETSBinder()->ResolveMethodDefinition(method);

    functionScope->BindName(classScope->Node()->AsClassDefinition()->InternalName());
    method->Check(checker);

    return method;
}

ir::ClassProperty *GetImplementationClassProp(checker::ETSChecker *checker, ir::ClassProperty *interfaceProp,
                                              ir::ClassProperty *originalProp, checker::ETSObjectType *classType)
{
    bool isSuperOwner = ((originalProp->Modifiers() & ir::ModifierFlags::SUPER_OWNER) != 0U);
    if (!isSuperOwner) {
        auto *const classDef = classType->GetDeclNode()->AsClassDefinition();
        auto *const scope = classDef->Scope()->AsClassScope();
        // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
        auto *const classProp = ClassPropToImplementationProp(
            interfaceProp->Clone(checker->Allocator(), originalProp->Parent()), scope, checker);
        classType->AddProperty<checker::PropertyType::INSTANCE_FIELD>(classProp->Key()->Variable()->AsLocalVariable());
        classDef->Body().push_back(classProp);
        return classProp;
    }

    auto *const classProp =
        classType
            ->GetProperty(interfaceProp->Key()->AsIdentifier()->Name(),
                          checker::PropertySearchFlags::SEARCH_ALL | checker::PropertySearchFlags::SEARCH_IN_BASE)
            ->Declaration()
            ->Node()
            ->AsClassProperty();
    classProp->AddModifier(ir::ModifierFlags::SUPER_OWNER);
    return classProp;
}

void SetupGetterSetterFlags(ir::ClassProperty *originalProp, checker::ETSObjectType *classType,
                            ir::MethodDefinition *getter, ir::MethodDefinition *setter, const bool inExternal)
{
    auto *const classDef = classType->GetDeclNode()->AsClassDefinition();
    for (auto &method : {getter, setter}) {
        if (method == nullptr) {
            continue;
        }

        const auto mflag = method == getter ? ir::ModifierFlags::GETTER : ir::ModifierFlags::SETTER;
        const auto tflag = method == getter ? checker::TypeFlag::GETTER : checker::TypeFlag::SETTER;

        method->TsType()->AddTypeFlag(tflag);
        method->Variable()->SetTsType(method->TsType());
        if (((originalProp->Modifiers() & mflag) != 0U)) {
            method->Function()->AddModifier(ir::ModifierFlags::OVERRIDE);
        }

        if (inExternal) {
            method->Function()->AddFlag(ir::ScriptFunctionFlags::EXTERNAL);
        }

        if (originalProp->IsDeclare()) {
            method->AddModifier(ir::ModifierFlags::DECLARE);
            method->Function()->AddModifier(ir::ModifierFlags::DECLARE);
        }

        method->SetParent(classDef);
        classType->AddProperty<checker::PropertyType::INSTANCE_METHOD>(method->Variable()->AsLocalVariable());
    }
}

void GenerateGetterSetterPropertyAndMethod(ir::ClassProperty *originalProp, checker::ETSObjectType *classType,
                                           checker::ETSChecker *checker)
{
    auto *allocator = checker->Allocator();
    auto *varBinder = checker->VarBinder();
    auto *const classDef = classType->GetDeclNode()->AsClassDefinition();
    // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
    auto *interfaceProp = originalProp->Clone(allocator, originalProp->Parent());
    interfaceProp->ClearModifier(ir::ModifierFlags::GETTER_SETTER);

    auto *const scope = classDef->Scope()->AsClassScope();
    scope->InstanceFieldScope()->EraseBinding(interfaceProp->Key()->AsIdentifier()->Name());
    interfaceProp->SetRange(originalProp->Range());

    auto classCtx = varbinder::LexicalScope<varbinder::Scope>::Enter(varBinder, scope);
    ReInitScopesForTypeAnnotation(checker, interfaceProp->TypeAnnotation(), scope);
    InitScopesPhaseETS::RunExternalNode(interfaceProp->Value(), varBinder);

    // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
    auto *const classProp = GetImplementationClassProp(checker, interfaceProp, originalProp, classType);

    // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
    ir::MethodDefinition *getter = GenerateDefaultGetterSetter(interfaceProp, classProp, scope, false, checker);
    classDef->Body().push_back(getter);

    const auto &name = getter->Key()->AsIdentifier()->Name();

    ir::MethodDefinition *setter =
        !classProp->IsConst()
            // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
            ? GenerateDefaultGetterSetter(interfaceProp, classProp, classDef->Scope()->AsClassScope(), true, checker)
            : nullptr;

    auto *const methodScope = scope->InstanceMethodScope();
    auto *const decl = allocator->New<varbinder::FunctionDecl>(allocator, name, getter);

    auto *var = methodScope->AddDecl(allocator, decl, ScriptExtension::ETS);
    if (var == nullptr) {
        auto *const prevDecl = methodScope->FindDecl(name);
        for (const auto &method : {getter, setter}) {
            if (method != nullptr) {
                prevDecl->Node()->AsMethodDefinition()->AddOverload(method);
            }
        }
        var = methodScope->FindLocal(name, varbinder::ResolveBindingOptions::BINDINGS);
        var->AddFlag(varbinder::VariableFlags::METHOD);
    }

    getter->Function()->Id()->SetVariable(var);

    SetupGetterSetterFlags(originalProp, classType, getter, setter,
                           checker->HasStatus(checker::CheckerStatus::IN_EXTERNAL));

    if (setter != nullptr && !setter->TsType()->IsTypeError()) {
        getter->Variable()->TsType()->AsETSFunctionType()->AddCallSignature(
            setter->TsType()->AsETSFunctionType()->CallSignatures()[0]);
        getter->AddOverload(setter);
    }
}

void TransformProperties(checker::ETSChecker *checker, checker::ETSObjectType *classType)
{
    auto propertyList = classType->Fields();
    auto *const classDef = classType->GetDeclNode()->AsClassDefinition();
    checker::ScopeContext scopeCtx(checker, classDef->Scope());
    checker::SavedCheckerContext savedContext(checker, checker->Context().Status(),
                                              classDef->TsType()->AsETSObjectType());
    for (auto *const field : propertyList) {
        ES2PANDA_ASSERT(field->Declaration()->Node()->IsClassProperty());
        auto *const originalProp = field->Declaration()->Node()->AsClassProperty();

        if ((originalProp->Modifiers() & ir::ModifierFlags::GETTER_SETTER) == 0U) {
            continue;
        }

        if (!field->HasFlag(varbinder::VariableFlags::PUBLIC)) {
            checker->LogError(diagnostic::INTERFACE_PROP_NOT_PUBLIC, {}, field->Declaration()->Node()->Start());
        }
        checker->CheckReadonlyClassPropertyInImplementedInterface(classType, field);
        classType->RemoveProperty<checker::PropertyType::INSTANCE_FIELD>(field);
        // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
        GenerateGetterSetterPropertyAndMethod(originalProp, classType, checker);
    }

    auto it = classDef->Body().begin();
    while (it != classDef->Body().end()) {
        if ((*it)->IsClassProperty() && ((*it)->Modifiers() & ir::ModifierFlags::GETTER_SETTER) != 0U) {
            it = classDef->Body().erase(it);
        } else {
            ++it;
        }
    }
}

bool ClassPropertyLowering::PerformForModule(public_lib::Context *ctx, parser::Program *program)
{
    checker::ETSChecker *const checker = ctx->checker->AsETSChecker();

    ir::NodeTransformer handleClassDefinition = [checker](ir::AstNode *const node) {
        if (node != nullptr && node->IsClassDefinition()) {
            auto classType = node->AsClassDefinition()->TsType();
            if (classType != nullptr && classType->IsETSObjectType()) {
                TransformProperties(checker, classType->AsETSObjectType());
                node->AsClassDefinition()->Check(checker);
            }
        }
        return node;
    };

    program->Ast()->TransformChildrenRecursively(handleClassDefinition, Name());
    return true;
}

}