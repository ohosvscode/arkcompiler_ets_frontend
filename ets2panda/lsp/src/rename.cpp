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

#include "rename.h"
#include <cstddef>
#include "macros.h"
#include <optional>
#include <regex>
#include <string>
#include "lexer/token/letters.h"
#include "util/helpers.h"

namespace ark::es2panda::lsp {
// todo remove optional
std::optional<RenameInfoType> GetRenameInfo(es2panda_Context *context, size_t pos)
{
    auto ctx = reinterpret_cast<Context *>(context);
    auto checker = reinterpret_cast<Context *>(context)->checker->AsETSChecker();
    auto program = reinterpret_cast<Context *>(context)->parserProgram;
    auto ast = reinterpret_cast<AstNode *>(ctx->parserProgram->Ast());
    auto node = getAdjustedRenameLocation(getTouchingPropertyName(context, pos, ast));

    if (NodeIsEligibleForRename(node)) {
        auto renameInfo = GetRenameInfoForNode(node, checker, program);
        if (!renameInfo.has_value()) {
            return std::nullopt;
        }
        return std::visit([](auto &&info) -> RenameInfoType { return info; }, renameInfo.value());
    }
    return GetRenameInfoError("You cannot rename this element");
}

RenameInfoFailure GetRenameInfoError(const std::string &diagnosticMessage)
{
    return RenameInfoFailure(false, diagnosticMessage);
}

RenameInfoSuccess GetRenameInfoSuccess(const std::string &displayName, const std::string &fullDisplayName,
                                       const std::string &kind, const std::string &kindModifiers, ir::AstNode *node)
{
    TextSpan triggerSpan = createTriggerSpanForNode(node);
    return RenameInfoSuccess(true, "", kind, displayName, fullDisplayName, kindModifiers, triggerSpan);
}

TextSpan createTriggerSpanForNode(ir::AstNode *node)
{
    // TODO let start = node.getStart(sourceFile); ||  let width = node.getWidth(sourceFile) ?
    TextSpan span(node->Range().start.index, node->Range().end.index - node->Range().start.index);

    if (node->IsStringLiteral()) {
        span.start = span.start + 1;
        span.length = span.length - 2;
    }

    return span;
}

// TODO
std::optional<RenameInfoType> GetRenameInfoForNode(AstNode *node, ETSChecker *checker, Program *program)
{
    if (node->IsStringLiteral()) {
        auto type = GetContextualTypeFromParentOrAncestorTypeNode(node, checker);
        if (type) {
            return GetRenameInfoSuccess(node->AsStringLiteral()->ToString(), node->AsStringLiteral()->ToString(),
                                        "string", "", node);
        }
    } else if (node->IsLabelledStatement() || (node->IsIdentifier() && (node->Parent()->IsContinueStatement() ||
                                                                        node->Parent()->IsBreakStatement()))) {
        auto name = GetTextOfNode(node, program);
        return GetRenameInfoSuccess(name, name, "label", "", node);
    }

    if (node->IsIdentifier()) {
        return std::nullopt;
    }

    if (node->IsStringLiteral() && TryGetImportFromModuleSpecifier(node)) {
        // TODO preferences.allowRenameOfImportPath check once UserPreferences is implemented
        return GetRenameInfoForModule(node, program);
    }

    auto kind = GetNodeKinForRenameInfo(node);

    std::optional<std::string> specifierName;
    if ((IsImportOrExportSpecifierName(node) || IsStringOrNumericLiteralLike(node)) &&
        node->Parent()->Type() == ir::AstNodeType::PROPERTY) {
        specifierName = StripQuotes(static_cast<std::string>(node->AsIdentifier()->Name()));
    } else {
        specifierName = std::nullopt;
    }

    std::string displayName = specifierName.has_value() ? specifierName.value() : "";
    std::string fullDisplayName = specifierName.has_value() ? specifierName.value() : "";
    return GetRenameInfoSuccess(displayName, fullDisplayName, kind, "", node);
}

std::optional<checker::VerifiedType> GetContextualTypeFromParentOrAncestorTypeNode(AstNode *node, ETSChecker *checker)
{
    auto contextualType = node->Check(checker);
    if (contextualType) {
        return contextualType;
    }

    auto ancestorTypeNode = node;

    while (ancestorTypeNode) {
        if (IsValidAncestorType(ancestorTypeNode->Type())) {
            break;
        }
        ancestorTypeNode = ancestorTypeNode->Parent();
    }

    if (!ancestorTypeNode) {
        return std::nullopt;
    }

    return ancestorTypeNode->Check(checker);
}

std::string GetTextOfNode(AstNode *node, Program *program)
{
    auto sourceCode = program->SourceCode();
    return GetSourceTextOfNodeFromSourceFile(sourceCode, node);
}

std::string GetSourceTextOfNodeFromSourceFile(util::StringView sourceCode, AstNode *node)
{
    size_t pos = node->Range().start.index;
    size_t end = node->Range().end.index;

    if (NodeIsMissing(node)) {
        return "";
    }

    auto text = std::string(sourceCode.Substr(pos, end));
    return text;
}

AstNode *TryGetImportFromModuleSpecifier(AstNode *node)
{
    if (!node)
        return nullptr;

    AstNode *parent = node->Parent();
    if (!parent)
        return nullptr;

    switch (parent->Type()) {
        case AstNodeType::IMPORT_DECLARATION:
        case AstNodeType::EXPORT_DEFAULT_DECLARATION:
            return parent;

        case AstNodeType::TS_EXTERNAL_MODULE_REFERENCE:
            return parent->Parent();

        case AstNodeType::CALL_EXPRESSION:
            if (parent->IsCallExpression() || IsRequireCall(parent, false)) {
                return parent;
            } else {
                return nullptr;
            }

        case AstNodeType::TS_LITERAL_TYPE:
            ASSERT(node->IsStringLiteral())
            if (parent->Parent()->IsTSImportType()) {
                return parent->Parent();
            }
            return nullptr;

        default:
            return nullptr;
    }
}

bool IsRequireCall(AstNode *node, bool requireStringLiteralLikeArgument)
{
    if (!node->IsCallExpression()) {
        return false;
    }

    auto *callExpr = node->AsCallExpression();
    AstNode *callee = callExpr->Callee();

    if (!callee || callee->Type() != AstNodeType::IDENTIFIER) {
        return false;
    }

    auto *id = callee->AsIdentifier();
    if (id->Name() != "require") {
        return false;
    }

    const auto &args = callExpr->Arguments();
    if (args.size() != 1) {
        return false;
    }

    if (requireStringLiteralLikeArgument) {
        AstNode *arg = args[0];
        if (!arg->IsETSStringLiteralType()) {
            return false;
        }
    }
    return true;
}

bool NodeIsMissing(AstNode *node)
{
    if (node == nullptr) {
        return true;
    }

    size_t pos = node->Range().start.index;
    size_t end = node->Range().end.index;

    return pos == end && pos >= 0;
}

// Helper function to check if the type is one of the valid types. It's might be moved to another file
bool IsValidAncestorType(AstNodeType type)
{
    const int countAncestorType = 10;
    const std::array<ir::AstNodeType, countAncestorType> validTypes = {
        // TODO number ten might be dynamic
        AstNodeType::TS_ANY_KEYWORD,    AstNodeType::TS_UNKNOWN_KEYWORD, AstNodeType::TS_NUMBER_KEYWORD,
        AstNodeType::TS_BIGINT_KEYWORD, AstNodeType::TS_OBJECT_KEYWORD,  AstNodeType::TS_BOOLEAN_KEYWORD,
        AstNodeType::TS_STRING_KEYWORD, AstNodeType::TS_VOID_KEYWORD,    AstNodeType::TS_UNDEFINED_KEYWORD,
        AstNodeType::TS_NEVER_KEYWORD};

    return std::find(validTypes.begin(), validTypes.end(), type) != validTypes.end();
}

// std::optional<std::string> WouldRenameInOtherNodeModules(util::Path &originalFile, AstNode *node, ETSChecker
// &checker,
//                                                          UserPreferences &preferences)
// {
//     if (preferences.providePrefixAndSuffixTextForRename && (node->Modifiers() & ir::ModifierFlags::GETTER)) {
//     }
//     return std::nullopt;
// }

std::string StripQuotes(std::string name)
{
    auto length = name.length();

    if (length >= 2 && name[0] == name[length - 1] && IsQuoteOrBacktick(static_cast<int>(name[0]))) {
        return name.substr(1, length - 1);
    }

    return name;
}

bool IsQuoteOrBacktick(int charCode)
{
    return charCode == lexer::LEX_CHAR_SINGLE_QUOTE || charCode == lexer::LEX_CHAR_DOUBLE_QUOTE ||
           charCode == lexer::LEX_CHAR_BACK_TICK;
}

bool pathIsRelative(const std::string &path)
{
    std::regex pattern(R"(^\.\.?($|[\\/]))");  // Regular expression pattern
    return std::regex_match(path, pattern);
}

std::optional<RenameInfoType> GetRenameInfoForModule(AstNode *node, Program *program)
{
    // TODO check for isExternalModuleNameRelative -- TS side compiler
    if (true /*!isExternalModuleNameRelative(node.text) */) {
        return RenameInfoFailure(false, "You cannot rename a module via a global import.");
    }

    auto moduleSourceFile = program->SourceFile();
    if (moduleSourceFile.GetPath().Empty()) {
        return std::nullopt;
    }

    std::string suffix = "/index";
    std::optional<std::string> withoutIndex;
    if (util::Helpers::EndsWith(node->AsStringLiteral()->ToString(), suffix)) {
        withoutIndex = std::nullopt;
    } else {
        auto name = node->AsStringLiteral()->ToString();
        size_t dotPos = name.find_last_of('.');
        name = dotPos == std::string::npos ? name : name.substr(0, dotPos);
        withoutIndex = name.substr(0, name.length() - suffix.length());
    }

    auto name = withoutIndex.has_value() ? withoutIndex.value() : node->AsStringLiteral()->ToString();
    auto kind = withoutIndex.has_value() ? "directory" : "module";
    auto indexAfterLastSlash = node->AsStringLiteral()->ToString().find_last_of("/") + 1;

    auto triggerSpan = TextSpan(node->Range().start.index + 1 + indexAfterLastSlash,
                                node->AsStringLiteral()->ToString().length() - indexAfterLastSlash);

    return RenameInfoSuccess(true, name, kind, name, name, "", triggerSpan);
}

std::string GetNodeKinForRenameInfo(AstNode *node)
{
    switch (node->Type()) {
        case AstNodeType::TS_ENUM_DECLARATION:
            return "enum";
        case AstNodeType::TS_TYPE_ALIAS_DECLARATION:
            return "type";
        case AstNodeType::TS_INTERFACE_DECLARATION:
            return "interface";
        case AstNodeType::TS_TYPE_PARAMETER:
            return "type parameter";
        case AstNodeType::TS_ENUM_MEMBER:
            return "enum member";
        case AstNodeType::TS_MODULE_DECLARATION:
            return "module";
        default:
            return "";
    }
}

bool IsImportOrExportSpecifierName(AstNode *node)
{
    return (node->IsImportSpecifier() || node->IsExportSpecifier()) && node->IsIdentifier();
}

bool IsStringOrNumericLiteralLike(AstNode *node)
{
    return node->IsStringLiteral() || node->IsNumberLiteral();
}

// TODO - Will come from Berk's PR
AstNode *GetTouchingPropertyName(es2panda_Context *context, size_t pos, AstNode *ast)
{
    bool flagFindFirstMatch = ast->IsProperty() || ast->IsIdentifier(); /*|| ast->isKeyword()*/  // TODO
    return GetTouchingToken(context, pos, flagFindFirstMatch);
}

// TODO - Will come from Berk's PR
AstNode *GetAdjustedRenameLocation(AstNode *ast)
{
    auto node = ast;
    return node;
}

// TODO - Will come from Berk's PR
bool NodeIsEligibleForRename(AstNode *ast)
{
    if (ast) {
        return true;
    }
    return false;
}

}  // namespace ark::es2panda::lsp