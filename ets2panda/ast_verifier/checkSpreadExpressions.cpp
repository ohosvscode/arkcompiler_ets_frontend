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

#include "checkSpreadExpressions.h"
#include "ir/expressions/arrayExpression.h"
#include "ir/astNode.h"
#include "checker/ETSchecker.h"
#include "checker/types/ets/etsTupleType.h"
#include "compiler/lowering/util.h"

namespace ark::es2panda::compiler::ast_verifier {

CheckResult CheckSpreadExpressions::operator()(const ir::AstNode *ast)
{
    if (ast->IsArrayExpression() &&
        std::any_of(ast->AsArrayExpression()->Elements().begin(), ast->AsArrayExpression()->Elements().end(),
                    [](const auto *param) { return param->Type() == ir::AstNodeType::SPREAD_ELEMENT; })) {
        AddCheckMessage("Ast_Verifier checks Spread Expressions", *ast);
        return {CheckDecision::INCORRECT, CheckAction::CONTINUE};
    }
    return {CheckDecision::CORRECT, CheckAction::CONTINUE};
}

}  // namespace ark::es2panda::compiler::ast_verifier
