/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "checkLambdas.h"

namespace ark::es2panda::compiler::ast_verifier {
static bool IsInCalleePosition(const ark::es2panda::ir::Expression *expr)
{
    return expr->Parent()->IsCallExpression() && expr->Parent()->AsCallExpression()->Callee() == expr;
}

static bool IsEnumFunctionCall(const ir::Identifier *const id)
{
    if (id->Parent() != nullptr && id->Parent()->IsMemberExpression()) {
        const auto *const expr = id->Parent()->AsMemberExpression();
        if (expr->Object()->TsType()->IsETSEnumType()) {
            return true;
        }
    }

    return false;
}

CheckResult CheckLambdas::operator()(const ark::es2panda::ir::AstNode *ast)
{
    if (ast->IsArrowFunctionExpression()) {
        AddCheckMessage("Ast_Verifier checks lambdas", *ast);
        return {CheckDecision::INCORRECT, CheckAction::CONTINUE};
    }
    if (ast->IsIdentifier()) {
        auto *id = ast->AsIdentifier();
        auto *var = id->Variable();
        // We are running this lowering only for ETS files
        // so it is correct to pass ETS extension here to isReference()
        if (id->IsReference(ScriptExtension::STS) && id->TsType() != nullptr && id->TsType()->IsETSFunctionType() &&
            var != nullptr && var->Declaration() != nullptr && var->Declaration()->IsFunctionDecl() &&
            !IsInCalleePosition(id) && !IsEnumFunctionCall(id)) {
            AddCheckMessage("Ast_Verifier checks lambdas", *ast);
            return {CheckDecision::INCORRECT, CheckAction::CONTINUE};
        }
    }
    if (ast->IsMemberExpression()) {
        auto *mexpr = ast->AsMemberExpression();
        if (mexpr->Kind() == ir::MemberExpressionKind::PROPERTY_ACCESS && mexpr->TsType() != nullptr &&
            mexpr->TsType()->IsETSFunctionType() && mexpr->Object()->TsType()->IsETSObjectType()) {
            ES2PANDA_ASSERT(mexpr->Property()->IsIdentifier());
            auto *var = mexpr->Object()->TsType()->AsETSObjectType()->GetProperty(
                mexpr->Property()->AsIdentifier()->Name(),
                checker::PropertySearchFlags::SEARCH_INSTANCE_METHOD |
                    checker::PropertySearchFlags::SEARCH_STATIC_METHOD |
                    checker::PropertySearchFlags::DISALLOW_SYNTHETIC_METHOD_CREATION);
            if (var != nullptr && var->Declaration()->IsFunctionDecl() &&
                !var->TsType()->HasTypeFlag(checker::TypeFlag::GETTER_SETTER) && !IsInCalleePosition(mexpr)) {
                AddCheckMessage("Ast_Verifier checks lambdas", *ast);
                return {CheckDecision::INCORRECT, CheckAction::CONTINUE};
            }
        }
    }
    return {CheckDecision::CORRECT, CheckAction::CONTINUE};
}

}  // namespace ark::es2panda::compiler::ast_verifier
