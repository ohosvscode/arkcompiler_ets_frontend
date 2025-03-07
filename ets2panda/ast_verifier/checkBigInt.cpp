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

#include "checkBigInt.h"

namespace ark::es2panda::compiler::ast_verifier {

CheckResult CheckBigInt::operator()(const ir::AstNode *ast)
{
    std::cout << "CheckBigInt" << std::endl;
    if (ast->IsBigIntLiteral() && ast->Parent() != nullptr && ast->Parent()->IsClassProperty()) {
        AddCheckMessage("Ast_Verifier checks function bigint", *ast);
        std::cout << "CheckBigInt1" << std::endl;
        return {CheckDecision::INCORRECT, CheckAction::CONTINUE};
    }
    if (ast->IsBinaryExpression()) {
        auto expr = ast->AsBinaryExpression();
        auto left = expr->Left()->TsType();
        auto isBigintLeft = (left != nullptr && left->IsETSBigIntType()) || expr->Left()->IsBigIntLiteral();
        auto right = expr->Right()->TsType();
        std::cout << "CheckBigInt2" << std::endl;
        auto isBigintRight = (right != nullptr && right->IsETSBigIntType()) || expr->Right()->IsBigIntLiteral();
        if (!isBigintLeft && !isBigintRight) {
            AddCheckMessage("Ast_Verifier checks function bigint", *ast);
            std::cout << "CheckBigInt3" << std::endl;
            return {CheckDecision::INCORRECT, CheckAction::CONTINUE};
        }
    }
    return {CheckDecision::CORRECT, CheckAction::CONTINUE};
}

}  // namespace ark::es2panda::compiler::ast_verifier
