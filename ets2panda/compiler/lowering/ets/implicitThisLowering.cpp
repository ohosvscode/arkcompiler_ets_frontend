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

#include "implicitThisLowering.h"
#include "checker/ETSchecker.h"
#include "compiler/lowering/util.h"

namespace ark::es2panda::compiler {

static void HandleArgumentForSignature(public_lib::Context *ctx, ir::CallExpression *ast)
{
    auto *checker = ctx->checker->AsETSChecker();
    auto *callExpr = ast->AsCallExpression();
    auto *signature = callExpr->Signature();

    if (signature->Params().empty() ||
        !signature->Function()->Params().front()->AsETSParameterExpression()->Ident()->IsReceiver()) {
        return;
    }

    if (callExpr->Arguments().empty() || !callExpr->Arguments().front()->IsIdentifier() ||
        !callExpr->Arguments().front()->AsIdentifier()->IsReceiver()) {
        auto *thisIdentifier = checker->Allocator()->New<ir::Identifier>(varbinder::TypedBinder::MANDATORY_PARAM_THIS,
                                                                         checker->Allocator());
        thisIdentifier->SetParent(callExpr);
        callExpr->Arguments().insert(callExpr->Arguments().begin(), thisIdentifier);
    }
}

static ir::AstNode *HandleImplicitThisLowering(public_lib::Context *ctx, ir::ArrowFunctionExpression *lambda)
{
    auto *checker = ctx->checker->AsETSChecker();

    lambda->IterateRecursivelyPostorder([ctx](ir::AstNode *ast) -> void {
        // Handling implicit this calls in lambda with receiver body
        // Need add "implicit this" to arguments of the Function with reciever call
        if (ast->IsCallExpression()) {
            HandleArgumentForSignature(ctx, ast->AsCallExpression());
        }
    });

    Recheck(checker->VarBinder()->AsETSBinder(), checker, lambda);
    return lambda;
}

bool ImplicitThisLowering::PerformForModule(public_lib::Context *ctx, parser::Program *program)
{
    program->Ast()->IterateRecursivelyPostorder([ctx](ir::AstNode *ast) -> void {
        if (ast->IsArrowFunctionExpression() && ast->AsArrowFunctionExpression()->Function()->IsExtensionMethod()) {
            HandleImplicitThisLowering(ctx, ast->AsArrowFunctionExpression());
        }
    });

    return true;
}

}  // namespace ark::es2panda::compiler