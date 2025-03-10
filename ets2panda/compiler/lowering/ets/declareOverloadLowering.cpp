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

#include "declareOverloadLowering.h"

#include "compiler/lowering/scopesInit/scopesInitPhase.h"
#include "compiler/lowering/util.h"
#include "util/options.h"

namespace ark::es2panda::compiler {

static void FlagSignaturesForRecheck(public_lib::Context *ctx, checker::Type *returnType,
                                     ArenaVector<ir::MethodDefinition *> overloads)
{
    for (ir::MethodDefinition *method : overloads) {
        auto currentType = method->Value()->AsFunctionExpression()->Function()->ReturnTypeAnnotation()->TsType();
        if (returnType == nullptr || !ctx->checker->IsTypeIdenticalTo(currentType, returnType)) {
            method->Value()->AsFunctionExpression()->Function()->Signature()->AddSignatureFlag(
                checker::SignatureFlags::DUPLICATED_DECLARE);
        }
    }
}

static checker::Type *MergeReturnTypes(public_lib::Context *ctx, ArenaVector<ir::MethodDefinition *> overloads)
{
    checker::Type *mergedType = nullptr;
    auto checker = ctx->checker->AsETSChecker();
    for (ArenaVector<ir::MethodDefinition *>::iterator iter = overloads.begin(); iter != overloads.end(); ++iter) {
        auto type = (*iter)->Value()->AsFunctionExpression()->Function()->ReturnTypeAnnotation()->TsType();
        if (type->IsETSVoidType()) {
            return type;
        }
        if (mergedType == nullptr) {
            mergedType = type;
            continue;
        }

        if (!checker->IsTypeIdenticalTo(mergedType, type)) {
            mergedType = checker->CreateETSUnionType({mergedType, type});
            continue;
        }
    }

    return mergedType;
}

ArenaVector<ir::Expression *> MergOverloadParams(public_lib::Context *ctx,
                                                 ArenaVector<ir::MethodDefinition *> overloads)
{
    auto *checker = ctx->checker->AsETSChecker();
    auto *allocator = ctx->allocator;

    auto params = ArenaVector<ir::Expression *>(allocator->Adapter());

    for (size_t idx = 0; idx < overloads.at(0)->Function()->Params().size(); ++idx) {
        auto *schemeParam = overloads.at(0)->Function()->Params()[idx]->AsETSParameterExpression();
        checker::Type *type = schemeParam->IsRestParameter()
                                  ? schemeParam->Ident()->TsType()->AsETSArrayType()->ElementType()
                                  : schemeParam->Ident()->TsType();
        for (ArenaVector<ir::MethodDefinition *>::iterator iter = overloads.begin() + 1; iter != overloads.end();
             ++iter) {
            auto *paramType = (*iter)->Function()->Params()[idx]->AsETSParameterExpression()->Ident()->TsType();
            if (schemeParam->IsRestParameter()) {
                paramType = paramType->AsETSArrayType()->ElementType();
            }
            type = checker->CreateETSUnionType({type, paramType});
        }
        auto *id = Gensym(allocator);

        if (!schemeParam->IsRestParameter()) {
            auto *idTypeAnnotation = checker->AllocNode<ir::OpaqueTypeNode>(type, allocator);
            id->SetTsTypeAnnotation(idTypeAnnotation);
            idTypeAnnotation->SetParent(id);
            auto *mergedParam = checker->AllocNode<ir::ETSParameterExpression>(id, false, allocator);
            id->SetParent(mergedParam);
            params.push_back(mergedParam);
            continue;
        }

        auto *spreadTypeAnnotation =
            checker->AllocNode<ir::OpaqueTypeNode>(checker->CreateETSArrayType(type, false), allocator);
        auto *spread = checker->AllocNode<ir::SpreadElement>(ir::AstNodeType::REST_ELEMENT, allocator, id);
        spread->SetTsTypeAnnotation(spreadTypeAnnotation);
        spreadTypeAnnotation->SetParent(spread);
        spread->SetTsType(type);
        auto *mergedParam = checker->AllocNode<ir::ETSParameterExpression>(spread, nullptr, allocator);

        id->SetParent(spread);
        spread->SetParent(mergedParam);

        params.push_back(mergedParam);
    }

    return params;
}

static ir::FunctionExpression *MergeFunctionExpression(public_lib::Context *ctx,
                                                       ArenaVector<ir::MethodDefinition *> overloads)
{
    auto *checker = ctx->checker->AsETSChecker();
    auto *allocator = ctx->allocator;

    auto params = MergOverloadParams(ctx, overloads);
    auto *schemeMethod = overloads.back();
    auto *returnType = MergeReturnTypes(ctx, overloads);
    FlagSignaturesForRecheck(ctx, returnType, overloads);

    auto *returnAnno = checker->AllocNode<ir::OpaqueTypeNode>(returnType, allocator);
    auto *funcId = schemeMethod->Id()->Clone(allocator, nullptr);
    funcId->SetVariable(schemeMethod->Id()->Variable());

    auto *func = checker->AllocNode<ir::ScriptFunction>(
        allocator, ir::ScriptFunction::ScriptFunctionData {
                       nullptr, ir::FunctionSignature(nullptr, std::move(params), returnAnno),
                       schemeMethod->Function()->Flags(), schemeMethod->Function()->Modifiers()});
    func->SetIdent(funcId);
    return checker->AllocNode<ir::FunctionExpression>(func);
}

static ir::MethodDefinition *MergeMethods(public_lib::Context *ctx, ArenaVector<ir::MethodDefinition *> overloads)
{
    auto *checker = ctx->checker->AsETSChecker();
    auto *allocator = ctx->allocator;

    auto *funcExpr = MergeFunctionExpression(ctx, overloads);
    auto *schemeMethod = overloads.back();

    ir::MethodDefinition *mergedMethod =
        checker->AllocNode<ir::MethodDefinition>(schemeMethod->Kind(), schemeMethod->Id()->Clone(allocator, nullptr),
                                                 funcExpr, schemeMethod->Modifiers(), allocator, false);

    return mergedMethod;
}

static void RebindMethod(public_lib::Context *ctx, ir::MethodDefinition *method, ir::MethodDefinition *originalMethod)
{
    auto *checker = ctx->checker->AsETSChecker();
    auto *varBinder = ctx->checker->VarBinder()->AsETSBinder();

    checker::SavedCheckerContext scc(checker, checker->Context().Status(),
                                     originalMethod->Function()->Signature()->Owner());

    method->SetParent(originalMethod->Parent());

    Rebind(varBinder, method);
    method->Function()->AddFlag((ir::ScriptFunctionFlags::OVERLOAD));
    method->Id()->SetVariable(method->Function()->Id()->Variable());
    auto funcScope = method->Function()->Scope();
    funcScope->BindName(originalMethod->Function()->Scope()->Name());

    checker->BuildFunctionSignature(method->Function(), method->IsConstructor());
    method->Function()->Signature()->SetOwner(originalMethod->Function()->Signature()->Owner());
    checker->LogError(
        diagnostic::DUPLICATED_DECLARE_METHOD_MERGED,
        {method->Function()->Id()->Name(), method->Function()->Id()->Name(), method->Function()->Signature()},
        originalMethod->Start());
    varBinder->GetRecordTable()->Signatures().push_back(funcScope);
}

static void RemoveOverloads(public_lib::Context *ctx, ir::MethodDefinition *method,
                            ArenaVector<ir::MethodDefinition *> removeables)
{
    auto *varBinder = ctx->checker->VarBinder()->AsETSBinder();
    ArenaVector<ir::MethodDefinition *> overloads = method->Overloads();
    auto recordTable = varBinder->GetRecordTable();

    for (ir::MethodDefinition *signature : removeables) {
        for (ArenaVector<ir::MethodDefinition *>::iterator iter = overloads.begin(); iter != overloads.end(); ++iter) {
            if (*iter == signature) {
                overloads.erase(iter);
                break;
            }
        }
        for (ArenaVector<varbinder::FunctionScope *>::iterator iter = recordTable->Signatures().begin();
             iter != recordTable->Signatures().end(); ++iter) {
            if ((*iter) == signature->Function()->Scope()) {
                recordTable->Signatures().erase(iter);
                break;
            }
        }
        ctx->checker->LogError(diagnostic::DUPLICATED_DECLARE_METHOD_DELETED,
                               {signature->Function()->Id()->Name(), signature->Function()->Signature()},
                               signature->Start());
    }

    method->SetOverloads(std::move(overloads));
}

static ArenaVector<ir::MethodDefinition *> FindOverloadGroup(public_lib::Context *ctx, ir::MethodDefinition *method)
{
    ArenaVector<ir::MethodDefinition *> groupe {ctx->allocator->Adapter()};
    auto overloads = method->Overloads();

    for (ArenaVector<ir::MethodDefinition *>::iterator sig = overloads.begin(); sig != overloads.end() - 1; ++sig) {
        for (ArenaVector<ir::MethodDefinition *>::iterator innerSig = sig + 1; innerSig != overloads.end();
             ++innerSig) {
            if (ctx->checker->AsETSChecker()->HasSameAssemblySignature((*sig)->Function()->Signature(),
                                                                       (*innerSig)->Function()->Signature())) {
                groupe.push_back(*innerSig);
            }
        }
        if (!groupe.empty()) {
            groupe.push_back(*sig);
            break;
        }
    }

    return groupe;
}

static ir::MethodDefinition *GroupParentMethod(public_lib::Context *ctx, ir::MethodDefinition *method)
{
    auto *checker = ctx->checker->AsETSChecker();
    auto *varBinder = ctx->checker->VarBinder()->AsETSBinder();

    ArenaVector<ir::MethodDefinition *> groupe {ctx->allocator->Adapter()};
    for (ir::MethodDefinition *overload : method->Overloads()) {
        if (checker->HasSameAssemblySignature(method->Function()->Signature(), overload->Function()->Signature())) {
            groupe.push_back(overload);
        }
    }

    // If there is no similar overload exit the method
    if (groupe.empty()) {
        return method;
    }
    auto position = groupe.back()->Start();
    auto *owner = method->Function()->Signature()->Owner();
    auto scopename = method->Function()->Scope()->Name();

    groupe.emplace_back(method);
    RemoveOverloads(ctx, method, groupe);
    auto *mergedFunctionExpr = MergeFunctionExpression(ctx, groupe);
    FlagSignaturesForRecheck(ctx, nullptr, method->Overloads());

    method->SetValue(mergedFunctionExpr);
    auto expressionCtx = varbinder::LexicalScope<varbinder::Scope>::Enter(varBinder, NearestScope(mergedFunctionExpr));
    compiler::InitScopesPhaseETS::RunExternalNode(mergedFunctionExpr, varBinder);
    auto funcScope = method->Function()->Scope();
    funcScope->BindName(scopename);

    checker->BuildFunctionSignature(method->Function(), method->IsConstructor());
    checker->LogError(
        diagnostic::DUPLICATED_DECLARE_METHOD_MERGED,
        {method->Function()->Id()->Name(), method->Function()->Id()->Name(), method->Function()->Signature()},
        position);
    varBinder->GetRecordTable()->Signatures().push_back(funcScope);
    method->SetBaseOverloadMethod(nullptr);
    method->Function()->Signature()->SetOwner(owner);

    checker::SavedCheckerContext scc(ctx->checker, ctx->checker->Context().Status(), owner);
    method->SetTsType(nullptr);
    method->Check(ctx->checker->AsETSChecker());

    return method;
}

static ir::AstNode *PotentialOverloadGrouping(public_lib::Context *ctx, ir::MethodDefinition *method)
{
    if (method->Overloads().empty()) {
        return method;
    }

    // Group and merge the overloads with the dominant method if needed
    auto newMethod = GroupParentMethod(ctx, method);

    if (newMethod->Overloads().size() < 2) {
        return newMethod;
    }

    // Find potential group in overloads
    ArenaVector<ir::MethodDefinition *> groupableOVerloads = FindOverloadGroup(ctx, newMethod);
    if (groupableOVerloads.empty()) {
        return newMethod;
    }
    do {
        RemoveOverloads(ctx, newMethod, groupableOVerloads);
        auto *mergedMethod = MergeMethods(ctx, groupableOVerloads);
        RebindMethod(ctx, mergedMethod, groupableOVerloads.at(0));
        newMethod->AddOverload(mergedMethod);
        // For next iteration
        groupableOVerloads = FindOverloadGroup(ctx, newMethod);
    } while (!groupableOVerloads.empty());

    checker::SavedCheckerContext scc(ctx->checker, ctx->checker->Context().Status(),
                                     method->Function()->Signature()->Owner());
    newMethod->SetTsType(nullptr);
    newMethod->Check(ctx->checker->AsETSChecker());

    return newMethod;
}

static void RecheckCallExpression(public_lib::Context *ctx, ir::CallExpression *call)
{
    auto *checker = ctx->checker->AsETSChecker();

    ES2PANDA_ASSERT(call->Signature()->HasSignatureFlag(checker::SignatureFlags::DUPLICATED_DECLARE));

    checker::SavedCheckerContext scc(checker, checker->Context().Status(), ContainingClass(call));

    call->SetTsType(nullptr);
    call->Callee()->SetTsType(nullptr);
    call->Callee()->SetVariable(nullptr);
    checker->VarBinder()->AsETSBinder()->ResolveReferencesForScope(call, NearestScope(call));
    call->Check(checker);
}

bool DeclareOverloadLowering::PerformForModule(public_lib::Context *ctx, parser::Program *program)
{
    program->Ast()->TransformChildrenRecursively(
        [ctx](ir::AstNode *ast) {
            if (ast->IsMethodDefinition() && ast->AsMethodDefinition()->IsDeclare()) {
                return PotentialOverloadGrouping(ctx, ast->AsMethodDefinition());
            }

            return ast;
        },
        Name());

    program->Ast()->TransformChildrenRecursively(
        [ctx](ir::AstNode *ast) {
            if (ast->IsCallExpression() && ast->AsCallExpression()->Signature() != nullptr &&
                ast->AsCallExpression()->Signature()->HasSignatureFlag(checker::SignatureFlags::DUPLICATED_DECLARE)) {
                RecheckCallExpression(ctx, ast->AsCallExpression());
            }

            return ast;
        },
        Name());

    return true;
}

}  // namespace ark::es2panda::compiler
