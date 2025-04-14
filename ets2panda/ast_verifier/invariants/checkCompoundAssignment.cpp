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

#include "checkCompoundAssignment.h"
#include "generated/tokenType.h"
#include "ir/expressions/assignmentExpression.h"

namespace ark::es2panda::compiler::ast_verifier {

CheckResult CheckCompoundAssignment::operator()(const ark::es2panda::ir::AstNode *ast)
{
    if (ast->IsUpdateExpression()) {
        AddCheckMessage("There is no op= operators after Lowerings", *ast);
        return {CheckDecision::INCORRECT, CheckAction::CONTINUE};
    }
    if (!ast->IsAssignmentExpression()) {
        return {CheckDecision::CORRECT, CheckAction::CONTINUE};
    }
    auto operatorType = ast->AsAssignmentExpression()->OperatorType();
    if (operatorType != lexer::TokenType::PUNCTUATOR_SUBSTITUTION) {
        AddCheckMessage("There is no op= operators after Lowerings", *ast);
        return {CheckDecision::INCORRECT, CheckAction::CONTINUE};
    }
    return {CheckDecision::CORRECT, CheckAction::CONTINUE};
}

}  // namespace ark::es2panda::compiler::ast_verifier
