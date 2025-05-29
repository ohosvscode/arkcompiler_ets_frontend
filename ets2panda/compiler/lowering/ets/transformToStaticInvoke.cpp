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

#include "checker/ETSchecker.h"
#include "varbinder/ETSBinder.h"
#include "transformToStaticInvoke.h"
#include <utility>
#include "compiler/lowering/util.h"

namespace ark::es2panda::compiler {

std::string_view TransformToStaticInvoke::Name() const
{
    return "TransformToStaticInvoke";
}
bool TransformToStaticInvoke::IsNodeApplicable(ir::AstNode *const ast)
{
    return ast->IsCallExpression() && ast->AsCallExpression()->Callee()->IsIdentifier() &&
           (ast->AsCallExpression()->Signature()->HasSignatureFlag(checker::SignatureFlags::INSTANTIATE) ||
            ast->AsCallExpression()->Signature()->HasSignatureFlag(checker::SignatureFlags::INVOKE));
}
void TransformToStaticInvoke::TransformCallable(ir::AstNode *const ast, public_lib::Context *ctx)
{
    checker::ETSChecker *const checker = ctx->GetChecker()->AsETSChecker();
    if (!IsNodeApplicable(ast)) {
        return;
    }
    auto callExpr = ast->AsCallExpression();
    auto ident = callExpr->Callee()->AsIdentifier();
    std::string_view propertyName;

    if (callExpr->Signature()->HasSignatureFlag(checker::SignatureFlags::INSTANTIATE)) {
        propertyName = compiler::Signatures::STATIC_INSTANTIATE_METHOD;
    } else if (callExpr->Signature()->HasSignatureFlag(checker::SignatureFlags::INVOKE)) {
        propertyName = compiler::Signatures::STATIC_INVOKE_METHOD;
    }

    auto *classId = checker->AllocNode<ir::Identifier>(ident->Name(), checker->Allocator());
    auto *methodId = checker->AllocNode<ir::Identifier>(propertyName, checker->Allocator());

    if (propertyName == compiler::Signatures::STATIC_INSTANTIATE_METHOD) {
        methodId->SetVariable(ident->Variable());
    } else if (propertyName == compiler::Signatures::STATIC_INVOKE_METHOD) {
        methodId->SetVariable(ident->Variable());
    }

    auto *transformedCallee = checker->AllocNode<ir::MemberExpression>(
        classId, methodId, ir::MemberExpressionKind::PROPERTY_ACCESS, false, false);

    classId->SetRange(ident->Range());
    methodId->SetRange(ident->Range());
    transformedCallee->SetRange(ident->Range());

    transformedCallee->SetParent(callExpr);
    callExpr->SetCallee(transformedCallee);

    if (callExpr->Signature()->HasSignatureFlag(checker::SignatureFlags::INSTANTIATE)) {
        callExpr->Signature()->RemoveSignatureFlag(checker::SignatureFlags::INSTANTIATE);
        auto *argExpr = checker->GenerateImplicitInstantiateArg(std::string(ident->Name()));

        argExpr->SetParent(callExpr);
        argExpr->SetRange(ident->Range());

        checker->VarBinder()->AsETSBinder()->HandleCustomNodes(argExpr);

        auto &arguments = callExpr->Arguments();
        arguments.insert(arguments.begin(), argExpr);
    }

    Recheck(ctx->phaseManager, checker->VarBinder()->AsETSBinder(), checker, transformedCallee);
}
bool TransformToStaticInvoke::PerformForModule(public_lib::Context *ctx, parser::Program *program)
{
    ir::NodeTransformer handleTransformToStaticInvoke = [this, ctx](ir::AstNode *const ast) {
        TransformCallable(ast, ctx);
        return ast;
    };

    program->Ast()->TransformChildrenRecursively(handleTransformToStaticInvoke, Name());

    return true;
}

}  // namespace ark::es2panda::compiler