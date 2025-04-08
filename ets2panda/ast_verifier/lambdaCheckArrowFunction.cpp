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

#include "lambdaCheckArrowFunction.h"
#include "ir/base/scriptFunction.h"
#include "ir/expressions/arrowFunctionExpression.h"

namespace ark::es2panda::compiler::ast_verifier {

CheckResult LambdaCheckArrowFunction::operator()(const ir::AstNode *ast)
{
    if (!ast->IsArrowFunctionExpression()) {
        return {CheckDecision::CORRECT, CheckAction::CONTINUE};
    }
    auto function = ast->AsArrowFunctionExpression()->Function();
    if (function->Body()->IsExpression()) {
        AddCheckMessage("There is no lambdas with expressions instead of lambda body after Bound", *ast);
        return {CheckDecision::INCORRECT, CheckAction::CONTINUE};
    }
    return {CheckDecision::CORRECT, CheckAction::CONTINUE};
}

}  // namespace ark::es2panda::compiler::ast_verifier
