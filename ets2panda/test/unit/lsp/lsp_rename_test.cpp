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

#include "lsp/include/rename.h"
#include <gtest/gtest.h>
#include <cstddef>
#include <optional>
#include "lsp_api_test.h"
#include "lexer/token/letters.h"

TEST_F(LSPAPITests, RenameInfoCreateTriggerSpanForNodeNumberLiteral)
{
    using ark::es2panda::ir::AstNode;

    es2panda_Context *ctx = CreateContextAndProceedToState(impl_, cfg_, "let number_literal: number = 1234\n",
                                                           "trigger-span-literal.sts", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    auto ast = GetAstFromContext<AstNode>(impl_, ctx);
    auto targetNode = ast->FindChild(
        [](AstNode *node) { return node->IsNumberLiteral() && node->AsNumberLiteral()->Str() == "1234"; });

    ASSERT_NE(targetNode, nullptr);

    auto result = ark::es2panda::lsp::CreateTriggerSpanForNode(targetNode);

    size_t expectedStart = 29;
    size_t expectedLength = 4;

    ASSERT_EQ(result.start, expectedStart);
    ASSERT_EQ(result.length, expectedLength);

    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, RenameInfoCreateTriggerSpanForNodeStringLiteral)
{
    using ark::es2panda::ir::AstNode;

    es2panda_Context *ctx = CreateContextAndProceedToState(impl_, cfg_, "let string_literal: string = \"hello\";\n",
                                                           "trigger-span-string-literal.sts", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    auto ast = GetAstFromContext<AstNode>(impl_, ctx);
    auto targetNode = ast->FindChild(
        [](AstNode *node) { return node->IsStringLiteral() && node->AsStringLiteral()->Str() == "hello"; });

    ASSERT_NE(targetNode, nullptr);

    auto result = ark::es2panda::lsp::CreateTriggerSpanForNode(targetNode);

    size_t expectedStart = 30;
    size_t expectedLength = 5;

    ASSERT_EQ(result.start, expectedStart);
    ASSERT_EQ(result.length, expectedLength);

    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, RenameInfoCreateTriggerSpanForNodeEmptyStringLiteral)
{
    using ark::es2panda::ir::AstNode;
    es2panda_Context *ctx = CreateContextAndProceedToState(impl_, cfg_, "let emptyStr = \"\";",
                                                           "trigger-span-empty-string.sts", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    auto ast = GetAstFromContext<AstNode>(impl_, ctx);

    auto targetNode =
        ast->FindChild([](AstNode *node) { return node->IsStringLiteral() && node->AsStringLiteral()->Str() == ""; });

    ASSERT_NE(targetNode, nullptr);

    auto result = ark::es2panda::lsp::CreateTriggerSpanForNode(targetNode);

    size_t expectedStart = 16;
    size_t expectedLength = 0;

    ASSERT_EQ(result.start, expectedStart);
    ASSERT_EQ(result.length, expectedLength);
    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, RenameInfoNodeReturnTrueIfNodeIsNull)
{
    using ark::es2panda::ir::AstNode;

    AstNode *nullNode = nullptr;
    bool result = ark::es2panda::lsp::NodeIsMissing(nullNode);
    EXPECT_TRUE(result);
}

TEST_F(LSPAPITests, RenameInfoNodeReturnTrueIfStartEqualEnd)
{
    using ark::es2panda::ir::AstNode;
    using namespace ark::es2panda::lexer;

    es2panda_Context *ctx =
        CreateContextAndProceedToState(impl_, cfg_, "", "StartEqualEnd.sts", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    auto ast = GetAstFromContext<AstNode>(impl_, ctx);

    auto srcPositionStart = SourcePosition(10, 20);
    auto srcPositionEnd = SourcePosition(10, 20);
    auto srcRange = SourceRange(srcPositionStart, srcPositionEnd);

    ast->SetRange(srcRange);
    bool result = ark::es2panda::lsp::NodeIsMissing(ast);
    EXPECT_TRUE(result);
    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, RenameInfoNodeReturnFalseIfStartNotEqualEnd)
{
    using ark::es2panda::ir::AstNode;
    using namespace ark::es2panda::lexer;

    es2panda_Context *ctx =
        CreateContextAndProceedToState(impl_, cfg_, "", "StartNotEqualEnd.sts", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    auto ast = GetAstFromContext<AstNode>(impl_, ctx);

    auto srcPositionStart = SourcePosition(10, 20);
    auto srcPositionEnd = SourcePosition(15, 20);
    auto srcRange = SourceRange(srcPositionStart, srcPositionEnd);

    ast->SetRange(srcRange);
    bool result = ark::es2panda::lsp::NodeIsMissing(ast);
    EXPECT_FALSE(result);
    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, RenameInfoNodeGetSourceTextOfNodeFromSourceFile)
{
    using ark::es2panda::ir::AstNode;
    using namespace ark::es2panda::util;
    using namespace ark::es2panda::lexer;

    auto sourceView = StringView("function A(a:number, b:number) {\n  return a + b;\n}\nA(1, 2);");

    es2panda_Context *ctx =
        CreateContextAndProceedToState(impl_, cfg_, "function A(a:number, b:number) {\n  return a + b;\n}\nA(1, 2);",
                                       "GetTextOfNodeFromSourceFile.sts", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    auto ast = GetAstFromContext<AstNode>(impl_, ctx);

    size_t startIndex = 9;
    size_t startLength = 5;
    size_t endIndex = 10;
    size_t endLength = 5;

    auto srcPositionStart = SourcePosition(startIndex, startLength);
    auto srcPositionEnd = SourcePosition(endIndex, endLength);
    auto srcRange = SourceRange(srcPositionStart, srcPositionEnd);

    ast->SetRange(srcRange);

    std::string result = ark::es2panda::lsp::GetSourceTextOfNodeFromSourceFile(sourceView, ast);
    ASSERT_EQ(result, "A");
    ASSERT_NE(result, "B");
    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, RenameInfoNodeGetSourceTextOfNodeFromSourceFileNullPtr)
{
    using ark::es2panda::ir::AstNode;
    using namespace ark::es2panda::util;
    using namespace ark::es2panda::lexer;

    auto sourceView = StringView("function A(a:number, b:number) {\n  return a + b;\n}\nA(1, 2);");

    AstNode *ast = nullptr;

    std::string result = ark::es2panda::lsp::GetSourceTextOfNodeFromSourceFile(sourceView, ast);
    ASSERT_NE(result, "A");
}

TEST_F(LSPAPITests, RenameInfoNodeIsAncestorType)
{
    using namespace ark::es2panda::ir;
    using namespace ark::es2panda::lsp;

    ASSERT_EQ(IsValidAncestorType(AstNodeType::TS_ANY_KEYWORD), true);
    ASSERT_EQ(IsValidAncestorType(AstNodeType::TS_UNKNOWN_KEYWORD), true);
    ASSERT_EQ(IsValidAncestorType(AstNodeType::TS_NUMBER_KEYWORD), true);
    ASSERT_EQ(IsValidAncestorType(AstNodeType::TS_BIGINT_KEYWORD), true);
    ASSERT_EQ(IsValidAncestorType(AstNodeType::TS_OBJECT_KEYWORD), true);
    ASSERT_EQ(IsValidAncestorType(AstNodeType::TS_BOOLEAN_KEYWORD), true);
    ASSERT_EQ(IsValidAncestorType(AstNodeType::TS_STRING_KEYWORD), true);
    ASSERT_EQ(IsValidAncestorType(AstNodeType::TS_VOID_KEYWORD), true);
    ASSERT_EQ(IsValidAncestorType(AstNodeType::TS_UNDEFINED_KEYWORD), true);
    ASSERT_EQ(IsValidAncestorType(AstNodeType::TS_NEVER_KEYWORD), true);
}

TEST_F(LSPAPITests, RenameInfoNodeIsNotAncestorType)
{
    using namespace ark::es2panda::ir;
    using namespace ark::es2panda::lsp;

    ASSERT_NE(IsValidAncestorType(AstNodeType::TS_ARRAY_TYPE), true);
    ASSERT_NE(IsValidAncestorType(AstNodeType::TS_FUNCTION_TYPE), true);

    auto invalidType = static_cast<AstNodeType>(999);
    ASSERT_NE(IsValidAncestorType(invalidType), true);
}

TEST_F(LSPAPITests, RenameInfoNodeIsQuoteOrBacktick)
{
    using namespace ark::es2panda::lexer;

    int charCode = LEX_CHAR_DOUBLE_QUOTE;
    ASSERT_TRUE(ark::es2panda::lsp::IsQuoteOrBacktick(charCode));

    charCode = LEX_CHAR_0;
    ASSERT_FALSE(ark::es2panda::lsp::IsQuoteOrBacktick(charCode));
}

TEST_F(LSPAPITests, RenameInfoIsStringOrNumericLiteralLike)
{
    using ark::es2panda::ir::AstNode;

    es2panda_Context *ctx = CreateContextAndProceedToState(impl_, cfg_, "let string_literal: string = \"hello\";\n",
                                                           "trigger-span-string-literal.sts", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    auto ast = GetAstFromContext<AstNode>(impl_, ctx);
    auto targetNode = ast->FindChild(
        [](AstNode *node) { return node->IsStringLiteral() && node->AsStringLiteral()->Str() == "hello"; });

    ASSERT_TRUE(ark::es2panda::lsp::IsStringOrNumericLiteralLike(targetNode));

    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, RenameInfoIsImportOrExportSpecifierName)
{
    using ark::es2panda::ir::AstNode;

    es2panda_Context *ctx =
        CreateContextAndProceedToState(impl_, cfg_, "function A(a:number, b:number) {\n  return a + b;\n}\nA(1, 2);",
                                       "token-pos-identifier.sts", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    auto ast = GetAstFromContext<AstNode>(impl_, ctx);
    auto targetNode =
        ast->FindChild([](AstNode *node) { return node->IsIdentifier() && node->AsIdentifier()->Name() == "A"; });

    ASSERT_TRUE(ark::es2panda::lsp::IsImportOrExportSpecifierName(targetNode));

    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, RenameInfoStripQuotes)
{
    std::string hello = "'hello'";

    ASSERT_EQ(ark::es2panda::lsp::StripQuotes(hello), "hello");
}

TEST_F(LSPAPITests, RenameInfoGetNodeKindForRenameInfo)
{
    using ark::es2panda::ir::AstNode;

    es2panda_Context *ctx =
        CreateContextAndProceedToState(impl_, cfg_, "function A(a:number, b:number) {\n  return a + b;\n}\nA(1, 2);",
                                       "token-pos-identifier.sts", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    auto ast = GetAstFromContext<AstNode>(impl_, ctx);

    ASSERT_EQ(ark::es2panda::lsp::GetNodeKindForRenameInfo(ast), "");

    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, RenameInfoGetTextOfNode)
{
    using ark::es2panda::ir::AstNode;
    using ark::es2panda::public_lib::Context;
    using namespace ark::es2panda::lexer;

    std::vector<std::string> files = {"export1.sts"};
    std::vector<std::string> texts = {
        R"(export function A(a:number, b:number): number {
        return a + b;
        }
        export function B(a:number, b:number): number {
        return a + b;
        })"};
    auto filePaths = CreateTempFile(files, texts);
    int const expectedFileCount = 1;
    ASSERT_EQ(filePaths.size(), expectedFileCount);

    char const *fileName = filePaths[0].c_str();
    auto ctx = impl_->CreateContextFromFile(cfg_, fileName);

    impl_->ProceedToState(ctx, ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    auto ast = GetAstFromContext<AstNode>(impl_, ctx);

    size_t startIndex = 16;
    size_t startLength = 5;
    size_t endIndex = 17;
    size_t endLength = 5;

    auto srcPositionStart = SourcePosition(startIndex, startLength);
    auto srcPositionEnd = SourcePosition(endIndex, endLength);
    auto srcRange = SourceRange(srcPositionStart, srcPositionEnd);

    ast->SetRange(srcRange);

    ASSERT_EQ(ark::es2panda::lsp::GetTextOfNode(ast, reinterpret_cast<Context *>(ctx)->parserProgram), "A");
    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, RenameInfoGetRenameInfoError)
{
    ark::es2panda::lsp::RenameInfoFailure renameFailure = ark::es2panda::lsp::RenameInfoFailure(false, "errorMessage");

    ASSERT_EQ(ark::es2panda::lsp::GetRenameInfoError("errorMessage").canRenameFailure, renameFailure.canRenameFailure);
    ASSERT_EQ(ark::es2panda::lsp::GetRenameInfoError("errorMessage").localizedErrorMessage,
              renameFailure.localizedErrorMessage);
}

TEST_F(LSPAPITests, RenameInfoGetRenameInfoSuccess)
{
    using ark::es2panda::ir::AstNode;

    es2panda_Context *ctx =
        CreateContextAndProceedToState(impl_, cfg_, "function A(a:number, b:number) {\n  return a + b;\n}\nA(1, 2);",
                                       "token-pos-identifier.sts", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    auto ast = GetAstFromContext<AstNode>(impl_, ctx);

    ark::es2panda::lsp::RenameInfoSuccess renameSuccessFromFunction =
        ark::es2panda::lsp::GetRenameInfoSuccess("displayName", "fullDisplayName", "", "", ast);

    ark::es2panda::lsp::RenameInfoSuccess renameSuccess =
        ark::es2panda::lsp::RenameInfoSuccess(true, "", "", "displayName", "fullDisplayName", "", TextSpan(1, 2));

    ASSERT_EQ(renameSuccess.displayName, renameSuccessFromFunction.displayName);
    ASSERT_EQ(renameSuccess.fullDisplayName, renameSuccessFromFunction.fullDisplayName);
    ASSERT_EQ(renameSuccess.canRenameSuccess, renameSuccessFromFunction.canRenameSuccess);
    ASSERT_EQ(renameSuccess.fileToRename, renameSuccessFromFunction.fileToRename);
    ASSERT_EQ(renameSuccess.kindModifiers, renameSuccessFromFunction.kindModifiers);

    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, RenameInfoTryGetImportFromModuleSpecifier)
{
    using ark::es2panda::ir::AstNode;
    using ark::es2panda::public_lib::Context;

    std::vector<std::string> files = {"package-module.sts"};
    std::vector<std::string> texts = {R"(import { PI } from "std/math";
    console.log(PI);)"};

    auto filePaths = CreateTempFile(files, texts);
    int const expectedFileCount = 1;
    ASSERT_EQ(filePaths.size(), expectedFileCount);

    char const *referenceFileName = filePaths[0].c_str();
    auto ctx = impl_->CreateContextFromFile(cfg_, referenceFileName);
    impl_->ProceedToState(ctx, ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    AstNode *ast = nullptr;
    ASSERT_EQ(ark::es2panda::lsp::TryGetImportFromModuleSpecifier(ast), nullptr);

    ast = GetAstFromContext<AstNode>(impl_, ctx);
    auto targetNode =
        ast->FindChild([](AstNode *node) { return node->Type() == ark::es2panda::ir::AstNodeType::IMPORT_SPECIFIER; });
    ASSERT_EQ(ark::es2panda::lsp::TryGetImportFromModuleSpecifier(targetNode), targetNode->Parent());

    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, RenameInfoGetRenameInfoForModuleCaseModule1)
{
    using ark::es2panda::ir::AstNode;
    using ark::es2panda::public_lib::Context;

    std::vector<std::string> files = {"rename-module.sts"};
    std::vector<std::string> texts = {R"(const s = "std/math/index";)"};
    auto filePaths = CreateTempFile(files, texts);
    ASSERT_EQ(filePaths.size(), 1);
    char const *filePath = filePaths[0].c_str();

    es2panda_Context *ctx = impl_->CreateContextFromFile(cfg_, filePath);
    impl_->ProceedToState(ctx, ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    auto ast = GetAstFromContext<AstNode>(impl_, ctx);
    auto targetNode = ast->FindChild([](AstNode *node) {
        return node->IsStringLiteral() && node->AsStringLiteral()->ToString() == "std/math/index";
    });
    ASSERT_NE(targetNode, nullptr);

    auto renameInfo =
        ark::es2panda::lsp::GetRenameInfoForModule(targetNode, reinterpret_cast<Context *>(ctx)->parserProgram);
    ASSERT_EQ(renameInfo.value().displayName, targetNode->AsStringLiteral()->ToString());
    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, RenameInfoGetRenameInfoForModuleCaseModule2)
{
    using ark::es2panda::ir::AstNode;
    using ark::es2panda::public_lib::Context;

    std::vector<std::string> files = {"rename-module.sts"};
    std::vector<std::string> texts = {R"(const s = "std/math.sts";)"};
    auto filePaths = CreateTempFile(files, texts);
    ASSERT_EQ(filePaths.size(), 1);
    char const *filePath = filePaths[0].c_str();

    es2panda_Context *ctx = impl_->CreateContextFromFile(cfg_, filePath);
    impl_->ProceedToState(ctx, ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    auto ast = GetAstFromContext<AstNode>(impl_, ctx);
    auto targetNode = ast->FindChild(
        [](AstNode *node) { return node->IsStringLiteral() && node->AsStringLiteral()->ToString() == "std/math.sts"; });
    ASSERT_NE(targetNode, nullptr);

    auto renameInfo =
        ark::es2panda::lsp::GetRenameInfoForModule(targetNode, reinterpret_cast<Context *>(ctx)->parserProgram);
    ASSERT_EQ(renameInfo.value().displayName, targetNode->AsStringLiteral()->ToString());
    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, RenameInfoGetRenameInfoForModuleCaseDirectory)
{
    using ark::es2panda::ir::AstNode;
    using ark::es2panda::public_lib::Context;

    std::vector<std::string> files = {"rename-module.sts"};
    std::vector<std::string> texts = {R"(const s = "std/math/index.sts";)"};
    auto filePaths = CreateTempFile(files, texts);
    ASSERT_EQ(filePaths.size(), 1);
    char const *filePath = filePaths[0].c_str();

    es2panda_Context *ctx = impl_->CreateContextFromFile(cfg_, filePath);
    impl_->ProceedToState(ctx, ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    auto ast = GetAstFromContext<AstNode>(impl_, ctx);
    auto targetNode = ast->FindChild([](AstNode *node) {
        return node->IsStringLiteral() && node->AsStringLiteral()->ToString() == "std/math/index.sts";
    });
    ASSERT_NE(targetNode, nullptr);

    auto renameInfo =
        ark::es2panda::lsp::GetRenameInfoForModule(targetNode, reinterpret_cast<Context *>(ctx)->parserProgram);
    ASSERT_EQ(renameInfo.value().displayName, "std/math");
    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, RenameInfoGetRenameInfoForNode1)
{
    using ark::es2panda::ir::AstNode;
    using ark::es2panda::public_lib::Context;

    std::vector<std::string> files = {"package-module.sts"};
    std::vector<std::string> texts = {R"(import { PI } from "std/math";
    console.log(PI);)"};

    auto filePaths = CreateTempFile(files, texts);
    int const expectedFileCount = 1;
    ASSERT_EQ(filePaths.size(), expectedFileCount);

    char const *referenceFileName = filePaths[0].c_str();
    auto ctx = impl_->CreateContextFromFile(cfg_, referenceFileName);
    impl_->ProceedToState(ctx, ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);

    auto ast = GetAstFromContext<AstNode>(impl_, ctx);
    auto checker = reinterpret_cast<Context *>(ctx)->checker->AsETSChecker();
    auto program = reinterpret_cast<Context *>(ctx)->parserProgram;

    auto targetNode =
        ast->FindChild([](AstNode *node) { return node->IsIdentifier() && node->AsIdentifier()->ToString() == "PI"; });
    ASSERT_EQ(ark::es2panda::lsp::GetRenameInfoForNode(targetNode, checker, program), std::nullopt);

    impl_->DestroyContext(ctx);
}