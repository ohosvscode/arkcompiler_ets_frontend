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

namespace ark::es2panda::lsp {
RenameInfoType getRenameInfo(es2panda_Context *context, size_t pos)
{
    auto ctx = reinterpret_cast<Context *>(context);
    auto checker = reinterpret_cast<Context *>(context)->checker->AsETSChecker();
    auto program = reinterpret_cast<Context *>(context)->parserProgram;
    auto ast = reinterpret_cast<AstNode *>(ctx->parserProgram->Ast());
    auto node = getAdjustedRenameLocation(getTouchingPropertyName(context, pos, ast));

    if (nodeIsEligibleForRename(node)) {
        auto renameInfo = getRenameInfoForNode(node, checker, context, program);
        return std::visit([](auto &&info) -> RenameInfoType { return info; }, renameInfo);
    }
    return getRenameInfoError("You cannot rename this element");
}

RenameInfoFailure getRenameInfoError(const std::string &diagnosticMessage)
{
    return RenameInfoFailure(false, diagnosticMessage);
}

RenameInfoSuccess getRenameInfoSuccess(const std::string &displayName, const std::string &fullDisplayName,
                                       const AstNodeType &type, const std::string &kindModifiers, ir::AstNode *node,
                                       SourceFile sourceFile)
{
    TextSpan triggerSpan = createTriggerSpanForNode(node, sourceFile);

    return RenameInfoSuccess(true, "", type, displayName, fullDisplayName, kindModifiers, triggerSpan);
}

TextSpan createTriggerSpanForNode(ir::AstNode *node, SourceFile *sourceFile)
{
    if (node && sourceFile) {  // TODO
        return TextSpan(1, 2);
    }
    return TextSpan(1, 2);
}

AstNode *getTouchingPropertyName(es2panda_Context *context, size_t pos, AstNode *ast)
{
    bool flagFindFirstMatch = ast->IsProperty() || ast->IsIdentifier(); /*|| ast->isKeyword()*/  // TODO
    return GetTouchingToken(context, pos, flagFindFirstMatch);
}

AstNode *getAdjustedRenameLocation(AstNode *ast)  // TODO
{
    auto node = ast;
    return node;
}
bool nodeIsEligibleForRename(AstNode *ast)
{
    if (ast) {
        return true;
    }
    return false;
}

// TODO
RenameInfoType getRenameInfoForNode(AstNode *node, ETSChecker *checker, es2panda_Context *context, Program *program)
{
    if (node && checker && context && program) {
        return getRenameInfoError("Failed to process the node");
    }
    return getRenameInfoError("Unknown error in renaming");
}

TypeOrNode getContextualTypeFromParentOrAncestorTypeNode(AstNode *node, ETSChecker *checker)
{
    auto contextualType = node->Check(checker);
    if (contextualType)
        return contextualType;

    auto ancestorTypeNode = node;
    while (ancestorTypeNode) {
        if (isValidAncestorType(ancestorTypeNode->Type())) {
            return ancestorTypeNode;
        }
        ancestorTypeNode = ancestorTypeNode->Parent();
    }
    return nullptr;
}

std::string getTextOfNode(AstNode *node, Program *program, bool includeTrivia = false)
{
    auto sourceCode = program->SourceCode();
    return getSourceTextOfNodeFromSourceFile(sourceCode, node, includeTrivia);
}

std::string getSourceTextOfNodeFromSourceFile(util::StringView sourceCode, AstNode *node, bool includeTrivia)
{
    size_t pos = node->Range().start.index;
    size_t end = node->Range().end.index;

    if (nodeIsMissing(node)) {
        return "";
    }

    // The includeTrivia parameter is currently not needed, but kept for consistency in case of operation
    (void)includeTrivia;

    auto text = std::string(sourceCode.Substr(pos, end));
    return text;
}

AstNode *tryGetImportFromModuleSpecifier(AstNode *node)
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

bool nodeIsMissing(AstNode *node)
{
    if (node == nullptr) {
        return true;
    }

    size_t pos = node->Range().start.index;
    size_t end = node->Range().end.index;

    return pos == end && pos >= 0;
}

// Helper function to check if the type is one of the valid types. It's might be moved to another file
bool isValidAncestorType(AstNodeType type)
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

}  // namespace ark::es2panda::lsp