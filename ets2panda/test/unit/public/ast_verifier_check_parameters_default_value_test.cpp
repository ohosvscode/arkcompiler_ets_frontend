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
    auto cb = ([param, ident](ark::es2panda::ir::AstNode *child) {
        if (child->IsScriptFunction()) {
            auto params = child->AsScriptFunction()->Params();
            if (params.empty()) {
                params.push_back(param);
            }
            auto initExpr = reinterpret_cast<Expression *>(ident);
            params.at(0)->AsETSParameterExpression()->SetOptional(true);
            params.at(0)->AsETSParameterExpression()->SetInitializer(initExpr);
        }
    });
    CONTEXT(ES2PANDA_STATE_BOUND, text)
    {
        GetAst()->IterateRecursively(cb);
        EXPECT_TRUE(Verify<CheckParametersDefaultValue>(
            ExpectVerifierMessage {"Ast_Verifier checks function parameters for default values"}));
    }
}

TEST_F(ASTVerifierTest, FunctionHaveDefaultValue2)
{
    char const *text = R"(
        function greet(message: string = "Hello"): string {
            return message;
        }
    )";
    CONTEXT(ES2PANDA_STATE_BOUND, text)
    {
        EXPECT_TRUE(Verify<CheckParametersDefaultValue>());
    }
}

TEST_F(ASTVerifierTest, FunctionHaveNotDefaultValue)
{
    char const *text = R"(
        function greet(message: string): string {
            return message;
        }
    )";
    CONTEXT(ES2PANDA_STATE_BOUND, text)
    {
        EXPECT_TRUE(Verify<CheckParametersDefaultValue>());
    }
}

TEST_F(ASTVerifierTest, FunctionAddDefaultValue)
{
    DiagnosticEngine de {};
    ETSChecker checker {de};
    char const *text = R"(
        function greet(message: string): string {
            return message;
        }
    )";
    auto ident = checker.AllocNode<Identifier>("message: string = `Hello`", Allocator());
    auto param = checker.AllocNode<ETSParameterExpression>(ident, nullptr, Allocator());
    auto cb = ([param, ident](ark::es2panda::ir::AstNode *child) {
        if (child->IsScriptFunction()) {
            auto params = child->AsScriptFunction()->Params();
            if (params.empty()) {
                params.push_back(param);
            }
            auto initExpr = reinterpret_cast<Expression *>(ident);
            params.at(0)->AsETSParameterExpression()->SetOptional(true);
            params.at(0)->AsETSParameterExpression()->SetInitializer(initExpr);
        }
    });
    CONTEXT(ES2PANDA_STATE_BOUND, text)
    {
        GetAst()->IterateRecursively(cb);
        EXPECT_TRUE(Verify<CheckParametersDefaultValue>(
            ExpectVerifierMessage {"Ast_Verifier checks function parameters for default values"}));
    }
}

TEST_F(ASTVerifierTest, FunctionHaveDefaultValue3)
{
    char const *text = R"(
        function greet(message: string, num: number = 2) {
            console.log("message" + num);
        }
    )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(Verify<CheckParametersDefaultValue>(
            ExpectVerifierMessage {"Ast_Verifier checks function parameters for default values"}));
    }
}

TEST_F(ASTVerifierTest, FunctionHaveDefaultValue4)
{
    char const *text = R"(
        function greet(num: number = 1): number {
            return num;
        }
    )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(Verify<CheckParametersDefaultValue>(
            ExpectVerifierMessage {"Ast_Verifier checks function parameters for default values"}));
    }
}

TEST_F(ASTVerifierTest, FunctionHaveDefaultValue5)
{
    char const *text = R"(
        function greet(num: number = 1.1): number {
            return num;
        }
    )";
    CONTEXT(ES2PANDA_STATE_PARSED, text)
    {
        EXPECT_TRUE(Verify<CheckParametersDefaultValue>(
            ExpectVerifierMessage {"Ast_Verifier checks function parameters for default values"}));
    }
}

}  // namespace
