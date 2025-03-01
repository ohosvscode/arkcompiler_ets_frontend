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

 #include "ast_verifier_test.h"
 #include "checker/ETSchecker.h"
 #include "ir/astNode.h"
 #include "util/diagnosticEngine.h"
 #include <gtest/gtest.h>
 
 using ark::es2panda::checker::ETSChecker;
 using ark::es2panda::compiler::ast_verifier::CheckParametersDefaultValue;
 using ark::es2panda::ir::AstNode;
 using ark::es2panda::ir::ETSParameterExpression;
 using ark::es2panda::ir::Identifier;
 using ark::es2panda::ir::MethodDefinitionKind;
 using ark::es2panda::util::DiagnosticEngine;


namespace {

TEST_F(ASTVerifierTest, FunctionHaveDefaultValue)
{
    // DiagnosticEngine de {};
    // ETSChecker checker {de};
    char const *text = R"(
        function main() {
            console.log(multiply());
        }
        function multiply(a: number = 1, b: number = 2): number {
            return a * b;
        }
    )";
    es2panda_Context *ctx = impl_->CreateContextFromString(cfg_, text, "dummy.sts");
    impl_->ProceedToState(ctx, ES2PANDA_STATE_PARSED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_PARSED);
    //auto *ast = reinterpret_cast<AstNode *>(impl_->ProgramAst(impl_->ContextProgram(ctx)));

    auto ast = GetAstFromContext<AstNode>(impl_, ctx);

    // // Create argument
    // auto *ident = checker.AllocNode<Identifier>("ident", Allocator());
    // auto *param = checker.AllocNode<ETSParameterExpression>(ident, nullptr, Allocator());


    // ast->IterateRecursively([param](ark::es2panda::ir::AstNode *child) {
    //     if (child->IsMethodDefinition()) {
    //         auto *const method = child->AsMethodDefinition();
    //         if (method->Value()->IsFunctionExpression()) {
    //             auto *const function = method->Value()->AsFunctionExpression()->Function();
    //             auto &params = function->Params();
    //             ASSERT_NE(params.size(), 0);
    //             params.push_back(param);
    //         }
    //     }
    // });

    const auto &messages = Verify<CheckParametersDefaultValue>(ast);
    ASSERT_EQ(messages.size(), 1);
    impl_->DestroyContext(ctx);
}
}  // namespace