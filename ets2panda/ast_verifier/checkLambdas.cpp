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
#include "es2panda.h"
#include "ir/expressions/callExpression.h"
#include "ir/expressions/memberExpression.h"
#include "ir/expressions/identifier.h"
#include "checker/types/ets/etsObjectTypeConstants.h"
#include "util/options.h"
#include "generated/options.h"

using ScriptExtension = util::gen::extension::Enum;

namespace ark::es2panda::compiler::ast_verifier {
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
    if (!ast->IsArrowFunctionExpression()) {
        return true;
    }
    return false;
}

bool CheckLambdas::CheckIdentifier(const ir::AstNode *ast)
{
    if (!ast->IsIdentifier()) {
        return true;
    }
    auto *id = ast->AsIdentifier();
    auto *var = id->Variable();
    const bool isEtsFunctionRef = id->IsReference(ScriptExtension::STS) && id->TsType() != nullptr &&
                                  id->TsType()->IsETSFunctionType() && var != nullptr &&
                                  var->Declaration() != nullptr && var->Declaration()->IsFunctionDecl() &&
                                  !IsInCalleePosition(id) && !IsEnumFunctionCall(id);
    if (!isEtsFunctionRef) {
        return true;
    }
    return false;
}

bool CheckLambdas::CheckMemberExpression(const ir::AstNode *ast)
{
    if (!ast->IsMemberExpression()) {
        return true;
    }
    auto *mexpr = ast->AsMemberExpression();
    const bool isPropertyAccess = mexpr->Kind() == ir::MemberExpressionKind::PROPERTY_ACCESS &&
                                  mexpr->TsType() != nullptr && mexpr->TsType()->IsETSFunctionType() &&
                                  mexpr->Object()->TsType()->IsETSObjectType();
    if (!isPropertyAccess) {
        return true;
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
    if (!isValidMethodCall) {
        return true;
    }
    return false;
}

CheckResult CheckLambdas::operator()(const ark::es2panda::ir::AstNode *ast)
{
    if (!CheckArrowFunction(ast)) {
        AddCheckMessage("Ast_Verifier checks lambdas", *ast);
        return {CheckDecision::INCORRECT, CheckAction::CONTINUE};
    }
    if (!CheckIdentifier(ast)) {
        AddCheckMessage("Ast_Verifier checks lambdas", *ast);
        return {CheckDecision::INCORRECT, CheckAction::CONTINUE};
    }
    if (!CheckMemberExpression(ast)) {
        AddCheckMessage("Ast_Verifier checks lambdas", *ast);
        return {CheckDecision::INCORRECT, CheckAction::CONTINUE};
    }
    return {CheckDecision::CORRECT, CheckAction::CONTINUE};
}

}  // namespace ark::es2panda::compiler::ast_verifier
