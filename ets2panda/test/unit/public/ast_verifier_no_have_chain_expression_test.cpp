/**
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

#include <gtest/gtest.h>
#include "ast_verifier_test.h"
#include "ir/astNode.h"
#include "checker/ETSchecker.h"

using ark::es2panda::checker::ETSChecker;
using ark::es2panda::compiler::ast_verifier::NoHaveChainExpression;
using ark::es2panda::ir::AstNode;
using ark::es2panda::ir::Expression;
using ark::es2panda::ir::Identifier;
using ark::es2panda::util::DiagnosticEngine;

namespace {

// TEST_F(ASTVerifierTest, FunctionHaveChainExpression)
// {
//     DiagnosticEngine de {};
//     ETSChecker checker {de};
//     char const *text = R"(
//         const objWithoutMethod = {};
//     )";

//     auto ident = checker.AllocNode<Identifier>("objWithoutMethod.method?.();", Allocator());
//     auto cb = ([ident](ark::es2panda::ir::AstNode *child) {
//             Expression *expression = reinterpret_cast<Expression *>(ident);
//             AstNode* astNode = expression;
//             astNode->SetParent(child->Parent());

//     });
//     CONTEXT(ES2PANDA_STATE_BOUND, text)
//     {
//         GetAst()->IterateRecursively(cb);
//         EXPECT_TRUE(Verify<NoHaveChainExpression>(ExpectVerifierMessage {"Ast_Verifier checks have chain Expression"}));
//     }
// }

TEST_F(ASTVerifierTest, FunctionNotHaveChainExpression)
{
    char const *text = R"(
        const obj = {
          method: () => console.log("Method called"),
        };
        obj?.method();
     )";
    CONTEXT(ES2PANDA_STATE_BOUND, text)
    {
        EXPECT_TRUE(Verify<NoHaveChainExpression>());
    }
}

}  // namespace