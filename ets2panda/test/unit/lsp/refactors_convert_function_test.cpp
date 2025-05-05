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
#include <cstddef>
#include <string>
#include "lsp_api_test.h"

constexpr std::string_view TO_ANONYMOUS_FUNCTION_ACTION = "refactor.rewrite.function.anonymous";
constexpr std::string_view INVALID_KIND = "aaabbbccc";
constexpr std::string_view TO_ARROW_FUNCTION_ACTION = "refactor.rewrite.function.arrow";

using ark::es2panda::lsp::Initializer;

class LspGetRefTests : public LSPAPITests {};

TEST_F(LspGetRefTests, ConvertFunctionRefactor1)
{
    std::vector<std::string> files = {"convertFunctionRefactor1.ets"};
    std::vector<std::string> texts = {R"(const add = (x: number, y: number): number => {
    return x + y;
};)"};
    auto filePaths = CreateTempFile(files, texts);
    size_t const expectedFileCount = 1;
    ASSERT_EQ(filePaths.size(), expectedFileCount);

    LSPAPI const *lspApi = GetImpl();
    size_t const start = 0;
    size_t const end = 200;
    Initializer initializer = Initializer();
    auto ctx = initializer.CreateContext(filePaths[0].c_str(), ES2PANDA_STATE_CHECKED);
    time_t const second = 123;
    auto cancellationToken = ark::es2panda::lsp::CancellationToken(second, nullptr);
    auto result = lspApi->getApplicableRefactors(&cancellationToken, ctx,
                                                 std::string(TO_ANONYMOUS_FUNCTION_ACTION).c_str(), start, end);
    initializer.DestroyContext(ctx);
    size_t const expectedCount = 1;
    size_t const expectedStartLine = 0;
    size_t const expectedStartOffset = 6;
    size_t const expectedEndLine = 2;
    size_t const expectedEndOffset = 67;
    ASSERT_EQ(result.size(), expectedCount);
    ASSERT_EQ(expectedStartLine, result[0].start.line);
    ASSERT_EQ(expectedStartOffset, result[0].start.offset);
    ASSERT_EQ(expectedEndLine, result[0].end.line);
    ASSERT_EQ(expectedEndOffset, result[0].end.offset);
}

TEST_F(LspGetRefTests, ConvertFunctionRefactor2)
{
    std::vector<std::string> files = {"convertFunctionRefactor2.ets"};
    std::vector<std::string> texts = {R"(const add = (x: number, y: number): number => {
    return x + y;
};
const sub = (x: number, y: number): number => {
    return x - y;
};)"};
    auto filePaths = CreateTempFile(files, texts);
    size_t const expectedFileCount = 1;
    ASSERT_EQ(filePaths.size(), expectedFileCount);

    LSPAPI const *lspApi = GetImpl();
    size_t const start = 0;
    size_t const end = 200;
    Initializer initializer = Initializer();
    auto ctx = initializer.CreateContext(filePaths[0].c_str(), ES2PANDA_STATE_CHECKED);
    time_t const second = 123;
    auto cancellationToken = ark::es2panda::lsp::CancellationToken(second, nullptr);
    auto result = lspApi->getApplicableRefactors(&cancellationToken, ctx,
                                                 std::string(TO_ANONYMOUS_FUNCTION_ACTION).c_str(), start, end);
    initializer.DestroyContext(ctx);
    size_t const expectedCount = 2;
    size_t const expectedStartLine1 = 0;
    size_t const expectedStartOffset1 = 6;
    size_t const expectedEndLine1 = 2;
    size_t const expectedEndOffset1 = 67;
    size_t const expectedStartLine2 = 3;
    size_t const expectedStartOffset2 = 75;
    size_t const expectedEndLine2 = 5;
    size_t const expectedEndOffset2 = 136;
    ASSERT_EQ(result.size(), expectedCount);
    ASSERT_EQ(expectedStartLine1, result[0].start.line);
    ASSERT_EQ(expectedStartOffset1, result[0].start.offset);
    ASSERT_EQ(expectedEndLine1, result[0].end.line);
    ASSERT_EQ(expectedEndOffset1, result[0].end.offset);
    ASSERT_EQ(expectedStartLine2, result[1].start.line);
    ASSERT_EQ(expectedStartOffset2, result[1].start.offset);
    ASSERT_EQ(expectedEndLine2, result[1].end.line);
    ASSERT_EQ(expectedEndOffset2, result[1].end.offset);
}

TEST_F(LspGetRefTests, ConvertFunctionRefactor3)
{
    std::vector<std::string> files = {"convertFunctionRefactor3.ets"};
    std::vector<std::string> texts = {R"(function sub(a: number, b: number): number{
    return a - b;
};
const add = (x: number, y: number): number => {
    return x + y;
};)"};
    auto filePaths = CreateTempFile(files, texts);
    size_t const expectedFileCount = 1;
    ASSERT_EQ(filePaths.size(), expectedFileCount);

    LSPAPI const *lspApi = GetImpl();
    size_t const start = 0;
    size_t const end = 200;
    Initializer initializer = Initializer();
    auto ctx = initializer.CreateContext(filePaths[0].c_str(), ES2PANDA_STATE_CHECKED);
    time_t const second = 123;
    auto cancellationToken = ark::es2panda::lsp::CancellationToken(second, nullptr);
    auto result = lspApi->getApplicableRefactors(&cancellationToken, ctx,
                                                 std::string(TO_ANONYMOUS_FUNCTION_ACTION).c_str(), start, end);
    initializer.DestroyContext(ctx);
    size_t const expectedCount = 1;
    size_t const expectedStartLine = 3;
    size_t const expectedStartOffset = 71;
    size_t const expectedEndLine = 5;
    size_t const expectedEndOffset = 132;
    ASSERT_EQ(result.size(), expectedCount);
    ASSERT_EQ(expectedStartLine, result[0].start.line);
    ASSERT_EQ(expectedStartOffset, result[0].start.offset);
    ASSERT_EQ(expectedEndLine, result[0].end.line);
    ASSERT_EQ(expectedEndOffset, result[0].end.offset);
}

TEST_F(LspGetRefTests, ConvertFunctionRefactor4)
{
    std::vector<std::string> files = {"convertFunctionRefactor4.ets"};
    std::vector<std::string> texts = {R"(const add = (x: number, y: number): number => {
    return x + y;
};
const sub = (x: number, y: number): number => {
    return x - y;
};)"};
    auto filePaths = CreateTempFile(files, texts);
    size_t const expectedFileCount = 1;
    ASSERT_EQ(filePaths.size(), expectedFileCount);

    LSPAPI const *lspApi = GetImpl();
    size_t const start = 0;
    size_t const end = 100;
    Initializer initializer = Initializer();
    auto ctx = initializer.CreateContext(filePaths[0].c_str(), ES2PANDA_STATE_CHECKED);
    time_t const second = 123;
    auto cancellationToken = ark::es2panda::lsp::CancellationToken(second, nullptr);
    auto result = lspApi->getApplicableRefactors(&cancellationToken, ctx,
                                                 std::string(TO_ANONYMOUS_FUNCTION_ACTION).c_str(), start, end);
    initializer.DestroyContext(ctx);
    size_t const expectedCount = 1;
    size_t const expectedStartLine = 0;
    size_t const expectedStartOffset = 6;
    size_t const expectedEndLine = 2;
    size_t const expectedEndOffset = 67;
    ASSERT_EQ(result.size(), expectedCount);
    ASSERT_EQ(expectedStartLine, result[0].start.line);
    ASSERT_EQ(expectedStartOffset, result[0].start.offset);
    ASSERT_EQ(expectedEndLine, result[0].end.line);
    ASSERT_EQ(expectedEndOffset, result[0].end.offset);
}

TEST_F(LspGetRefTests, ConvertFunctionRefactor5)
{
    std::vector<std::string> files = {"convertFunctionRefactor5.ets"};
    std::vector<std::string> texts = {R"(const add = (x: number, y: number): number => {
    return x + y;
};)"};
    auto filePaths = CreateTempFile(files, texts);
    size_t const expectedFileCount = 1;
    ASSERT_EQ(filePaths.size(), expectedFileCount);

    LSPAPI const *lspApi = GetImpl();
    size_t const start = 0;
    size_t const end = 200;
    Initializer initializer = Initializer();
    auto ctx = initializer.CreateContext(filePaths[0].c_str(), ES2PANDA_STATE_CHECKED);
    time_t const second = 123;
    auto cancellationToken = ark::es2panda::lsp::CancellationToken(second, nullptr);
    auto result = lspApi->getApplicableRefactors(&cancellationToken, ctx, std::string(TO_ARROW_FUNCTION_ACTION).c_str(),
                                                 start, end);
    initializer.DestroyContext(ctx);
    size_t const expectedCount = 0;
    ASSERT_EQ(result.size(), expectedCount);
}

TEST_F(LspGetRefTests, ConvertFunctionRefactor6)
{
    std::vector<std::string> files = {"convertFunctionRefactor6.ets"};
    std::vector<std::string> texts = {R"(const add = (x: number, y: number): number => {
    return x + y;
};)"};
    auto filePaths = CreateTempFile(files, texts);
    size_t const expectedFileCount = 1;
    ASSERT_EQ(filePaths.size(), expectedFileCount);

    LSPAPI const *lspApi = GetImpl();
    size_t const start = 0;
    size_t const end = 200;
    Initializer initializer = Initializer();
    auto ctx = initializer.CreateContext(filePaths[0].c_str(), ES2PANDA_STATE_CHECKED);
    time_t const second = 123;
    auto cancellationToken = ark::es2panda::lsp::CancellationToken(second, nullptr);
    auto result =
        lspApi->getApplicableRefactors(&cancellationToken, ctx, std::string(INVALID_KIND).c_str(), start, end);
    initializer.DestroyContext(ctx);
    size_t const expectedCount = 0;
    ASSERT_EQ(result.size(), expectedCount);
}
