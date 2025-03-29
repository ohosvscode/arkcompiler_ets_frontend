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
#include "ir/expressions/assignmentExpression.h"
#include "generated/tokenType.h"

namespace ark::es2panda::compiler::ast_verifier {

CheckResult CheckCompoundAssignment::operator()(const ark::es2panda::ir::AstNode *ast)
{
    if (ast->IsUpdateExpression()) {
        AddCheckMessage("Ast_Verifier checks op= expressions", *ast);
        return {CheckDecision::INCORRECT, CheckAction::CONTINUE};
    }
    std::cout<<ast->DumpEtsSrc()<<std::endl;
    std::cout<<ast->DumpJSON()<<std::endl;
    if (!ast->IsAssignmentExpression()){
        return {CheckDecision::CORRECT, CheckAction::CONTINUE};
    }
    const std::array<lexer::TokenType, 17> tokenTypeArr = {lexer::TokenType::PUNCTUATOR_UNSIGNED_RIGHT_SHIFT_EQUAL,
                                                           lexer::TokenType::PUNCTUATOR_RIGHT_SHIFT_EQUAL,
                                                           lexer::TokenType::PUNCTUATOR_LEFT_SHIFT_EQUAL,
                                                           lexer::TokenType::PUNCTUATOR_PLUS_EQUAL,
                                                           lexer::TokenType::PUNCTUATOR_MINUS_EQUAL,
                                                           lexer::TokenType::PUNCTUATOR_MULTIPLY_EQUAL,
                                                           lexer::TokenType::PUNCTUATOR_DIVIDE_EQUAL,
                                                           lexer::TokenType::PUNCTUATOR_MOD_EQUAL,
                                                           lexer::TokenType::PUNCTUATOR_BITWISE_AND_EQUAL,
                                                           lexer::TokenType::PUNCTUATOR_BITWISE_OR_EQUAL,
                                                           lexer::TokenType::PUNCTUATOR_BITWISE_XOR_EQUAL,
                                                           lexer::TokenType::PUNCTUATOR_LOGICAL_AND_EQUAL,
                                                           lexer::TokenType::PUNCTUATOR_LOGICAL_OR_EQUAL,
                                                           lexer::TokenType::PUNCTUATOR_LOGICAL_NULLISH_EQUAL,
                                                           lexer::TokenType::PUNCTUATOR_EXPONENTIATION_EQUAL,
                                                           lexer::TokenType::PUNCTUATOR_PLUS_PLUS,
                                                           lexer::TokenType::PUNCTUATOR_MINUS_MINUS};
    auto operatorType = ast->AsAssignmentExpression()->OperatorType();
    for (const auto &tokenType : tokenTypeArr) {
        if ( tokenType == operatorType) {
            AddCheckMessage("Ast_Verifier checks op= expressions", *ast);
            return {CheckDecision::INCORRECT, CheckAction::CONTINUE};
        }
    }
    return {CheckDecision::CORRECT, CheckAction::CONTINUE};
}

}  // namespace ark::es2panda::compiler::ast_verifier
