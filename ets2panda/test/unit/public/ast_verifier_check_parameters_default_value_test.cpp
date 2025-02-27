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
using ark::es2panda::compiler::ast_verifier::CheckParametersDefaultValue;
using ark::es2panda::ir::AstNode;
using ark::es2panda::ir::ETSParameterExpression;
using ark::es2panda::ir::Expression;
using ark::es2panda::ir::Identifier;
using ark::es2panda::util::DiagnosticEngine;

namespace {
TEST_F(ASTVerifierTest, FunctionHaveDefaultValue)
{
    DiagnosticEngine de {};
    ETSChecker checker {de};
    char const *text = R"(
        function greet(message: string = "Hello"): string {
            return message;
        }
    )";
    auto ident = checker.AllocNode<Identifier>("message: string = `Hello`", Allocator());
    auto param = checker.AllocNode<ETSParameterExpression>(ident, nullptr, Allocator());
    es2panda_Context *ctx = impl_->CreateContextFromString(cfg_, text, "dummy.sts");
    impl_->ProceedToState(ctx, ES2PANDA_STATE_BOUND);
    EXPECT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_BOUND);
    auto *ast = reinterpret_cast<AstNode *>(impl_->ProgramAst(impl_->ContextProgram(ctx)));
    ast->IterateRecursively([param, ident](ark::es2panda::ir::AstNode *child) {
        if (child->IsMethodDefinition()) {
            auto method = child->AsMethodDefinition();
            auto functionExpression = method->Value();
            if (functionExpression->IsFunctionExpression()) {
                auto expression = functionExpression->AsFunctionExpression();
                auto function = expression->Function();
                auto params = function->Params();
                params.size() == 0 ? params.push_back(param) : void();
                Expression *initExpr = reinterpret_cast<Expression *>(ident);
                params.at(0)->AsETSParameterExpression()->SetInitializer(initExpr);
            }
        }
    });
    const auto &messages = Verify<CheckParametersDefaultValue>(ast);
    EXPECT_EQ(messages.size(), 1);
    impl_->DestroyContext(ctx);
}

TEST_F(ASTVerifierTest, FunctionHaveDefaultValue2)
{
    char const *text = R"(
        function greet(message: string = "Hello"): string {
            return message;
        }
    )";
    es2panda_Context *ctx = impl_->CreateContextFromString(cfg_, text, "dummy.sts");
    impl_->ProceedToState(ctx, ES2PANDA_STATE_BOUND);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_BOUND);
    auto ast = GetAstFromContext<AstNode>(impl_, ctx);
    const auto &messages = Verify<CheckParametersDefaultValue>(ast);
    ASSERT_EQ(messages.size(), 0);
    impl_->DestroyContext(ctx);
}

TEST_F(ASTVerifierTest, FunctionHaveNotDefaultValue)
{
    char const *text = R"(
        function greet(message: string): string {
            return message;
        }
    )";
    es2panda_Context *ctx = impl_->CreateContextFromString(cfg_, text, "dummy.sts");
    impl_->ProceedToState(ctx, ES2PANDA_STATE_BOUND);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_BOUND);
    auto ast = GetAstFromContext<AstNode>(impl_, ctx);
    const auto &messages = Verify<CheckParametersDefaultValue>(ast);
    ASSERT_EQ(messages.size(), 0);
    impl_->DestroyContext(ctx);
}

TEST_F(ASTVerifierTest, FunctionAddDefaultValue)
{
    DiagnosticEngine de {};
    ETSChecker checker {de};
    std::cout << "test start" << std::endl;
    char const *text = R"(
        function greet(message: string): string {
            return message;
        }
    )";
    auto ident = checker.AllocNode<Identifier>("message: string = `Hello`", Allocator());
    auto param = checker.AllocNode<ETSParameterExpression>(ident, nullptr, Allocator());
    es2panda_Context *ctx = impl_->CreateContextFromString(cfg_, text, "dummy.sts");
    impl_->ProceedToState(ctx, ES2PANDA_STATE_BOUND);
    EXPECT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_BOUND);
    auto *ast = reinterpret_cast<AstNode *>(impl_->ProgramAst(impl_->ContextProgram(ctx)));
    ast->IterateRecursively([param, ident](ark::es2panda::ir::AstNode *child) {
        if (child->IsMethodDefinition()) {
            auto method = child->AsMethodDefinition();
            auto functionExpression = method->Value();
            if (functionExpression->IsFunctionExpression()) {
                auto expression = functionExpression->AsFunctionExpression();
                auto function = expression->Function();
                auto params = function->Params();
                params.size() == 0 ? params.push_back(param) : void();
                Expression *initExpr = reinterpret_cast<Expression *>(ident);
                params.at(0)->AsETSParameterExpression()->SetInitializer(initExpr);
            }
        }
    });
    const auto &messages = Verify<CheckParametersDefaultValue>(ast);
    EXPECT_EQ(messages.size(), 1);
    impl_->DestroyContext(ctx);
}
}  // namespace
