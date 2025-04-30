/**
 * Copyright (c) 2024-2025 Huawei Device Co., Ltd.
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

#include "lowering_test.h"
#include "compiler/lowering/ets/defaultParametersLowering.h"

namespace ark::es2panda {

TEST_F(LoweringTest, MaintainTheParamName)
{
    char const *text = R"(
        let testLambda = (n: number = 11) => {}
    )";

    CONTEXT(ES2PANDA_STATE_BOUND, text)
    {
        const auto *const ast = GetAst();
        const auto *classElement = ast->FindChild([](ir::AstNode *child) {
            return child->IsClassProperty() &&
                   (child->AsClassProperty()->Key()->AsIdentifier()->Name() == "testLambda");
        });
        ASSERT_NE(classElement, nullptr);
        const auto *scriptFunc = classElement->AsClassProperty()->Value()->AsArrowFunctionExpression()->Function();
        [[maybe_unused]] const auto *defaultParam = scriptFunc->Params()[0]->AsETSParameterExpression();
        ASSERT_EQ(defaultParam->Name(), "__n__");
    }
}

TEST_F(LoweringTest, MaintainTheParamName2)
{
    char const *text = R"(
        function testFunc(n: number = 11): void {}
    )";

    CONTEXT(ES2PANDA_STATE_BOUND, text)
    {
        const auto *const ast = GetAst();
        const auto *scriptFunc = ast->FindChild([](ir::AstNode *child) {
            return child->IsScriptFunction() && (child->AsScriptFunction()->Id()->Name() == "testFunc");
        });
        ASSERT_NE(scriptFunc, nullptr);
        [[maybe_unused]] const auto *defaultParam =
            scriptFunc->AsScriptFunction()->Params()[0]->AsETSParameterExpression();
        ASSERT_EQ(defaultParam->Name(), "__n__");
    }
}

}  // namespace ark::es2panda
