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

#include "checkLambdas.h"
#include "checker/types/ets/etsObjectTypeConstants.h"
#include "es2panda.h"
#include "ir/expressions/callExpression.h"
#include "ir/expressions/identifier.h"
#include "ir/expressions/memberExpression.h"

namespace ark::es2panda::compiler::ast_verifier {
using ark::es2panda::ScriptExtension;

static bool IsInCalleePosition(const ark::es2panda::ir::Expression *expr)
{
    return expr->Parent()->IsCallExpression() && expr->Parent()->AsCallExpression()->Callee() == expr;
}

static bool IsEnumFunctionCall(const ir::Identifier *const id)
{
    if (id->Parent() == nullptr || !id->Parent()->IsMemberExpression()) {
        return false;
    }
    const auto *expr = id->Parent()->AsMemberExpression();
    return expr->Object()->TsType()->IsETSEnumType();
}

bool CheckLambdas::CheckArrowFunction(const ir::AstNode *ast)
{
    return ast->IsArrowFunctionExpression();
}

bool CheckLambdas::CheckIdentifier(const ir::AstNode *ast)
{
    if (!ast->IsIdentifier()) {
        return false;
    }
    auto *id = ast->AsIdentifier();
    auto *var = id->Variable();
    const bool isEtsFunctionRef = id->IsReference(ScriptExtension::ETS) && id->TsType() != nullptr &&
                                  id->TsType()->IsETSFunctionType() && var != nullptr &&
                                  var->Declaration() != nullptr && var->Declaration()->IsFunctionDecl() &&
                                  !IsInCalleePosition(id) && !IsEnumFunctionCall(id);
    return isEtsFunctionRef;
}

bool CheckLambdas::CheckMemberExpression(const ir::AstNode *ast)
{
    if (!ast->IsMemberExpression()) {
        return false;
    }
    auto *mexpr = ast->AsMemberExpression();
    const bool isPropertyAccess = mexpr->Kind() == ir::MemberExpressionKind::PROPERTY_ACCESS &&
                                  mexpr->TsType() != nullptr && mexpr->TsType()->IsETSFunctionType() &&
                                  mexpr->Object()->TsType()->IsETSObjectType();
    if (!isPropertyAccess) {
        return false;
    }
    ES2PANDA_ASSERT(mexpr->Property()->IsIdentifier());
    auto *objectType = mexpr->Object()->TsType()->AsETSObjectType();
    auto *var = objectType->GetProperty(mexpr->Property()->AsIdentifier()->Name(),
                                        checker::PropertySearchFlags::SEARCH_INSTANCE_METHOD |
                                            checker::PropertySearchFlags::SEARCH_STATIC_METHOD |
                                            checker::PropertySearchFlags::DISALLOW_SYNTHETIC_METHOD_CREATION);
    const bool isValidMethodCall = var != nullptr && var->Declaration()->IsFunctionDecl() &&
                                   !var->TsType()->HasTypeFlag(checker::TypeFlag::GETTER_SETTER) &&
                                   !IsInCalleePosition(mexpr);
    return isValidMethodCall;
}

CheckResult CheckLambdas::operator()(const ark::es2panda::ir::AstNode *ast)
{
    if (CheckArrowFunction(ast)) {
        AddCheckMessage("There is no lambdas after Lowerings", *ast);
        return {CheckDecision::INCORRECT, CheckAction::CONTINUE};
    }
    if (CheckIdentifier(ast)) {
        AddCheckMessage("There is no lambdas after Lowerings", *ast);
        return {CheckDecision::INCORRECT, CheckAction::CONTINUE};
    }
    if (CheckMemberExpression(ast)) {
        AddCheckMessage("There is no lambdas after Lowerings", *ast);
        return {CheckDecision::INCORRECT, CheckAction::CONTINUE};
    }
    return {CheckDecision::CORRECT, CheckAction::CONTINUE};
}

}  // namespace ark::es2panda::compiler::ast_verifier
