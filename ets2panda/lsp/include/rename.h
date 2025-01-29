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

#ifndef ES2PANDA_LSP_INCLUDE_RENAME_H
#define ES2PANDA_LSP_INCLUDE_RENAME_H

#include "ir/astNode.h"
#include "public/es2panda_lib.h"
#include "parser/program/program.h"
#include "checker/types/type.h"
#include "ir/astNode.h"
#include "public/es2panda_lib.h"
#include "parser/program/program.h"
#include "public/public.h"
#include "util/helpers.h"
#include <optional>
#include <string>
#include <variant>
#include <vector>
#include "lsp/include/api.h"
#include "generated/diagnostic.h"
#include "lsp/include/internal_api.h"

namespace ark::es2panda::lsp {

using ark::es2panda::checker::ETSChecker;
using ark::es2panda::checker::Type;
using ark::es2panda::diagnostic::Diagnostic;
using ark::es2panda::ir::AstNode;
using ark::es2panda::ir::AstNodeType;
using ark::es2panda::parser::Program;
using ark::es2panda::public_lib::Context;
using TypeOrNode = std::variant<AstNode *, checker::VerifiedType>;

struct RenameInfo {
    virtual ~RenameInfo() = default;
    virtual bool CanRename() const = 0;
};

struct RenameInfoSuccess : public RenameInfo {
    bool canRenameSuccess;  // true if renaming is allowed
    std::string fileToRename;
    std::string kind;  // Ensure this matches your actual type
    std::string displayName;
    std::string fullDisplayName;
    std::string kindModifiers;
    TextSpan triggerSpan;

    // Constructor for RenameInfoSuccess
    RenameInfoSuccess(bool canRename, const std::string &fileToRename, const std::string &kind,
                      const std::string &displayName, const std::string &fullDisplayName,
                      const std::string &kindModifiers, const TextSpan &triggerSpan)
        : canRenameSuccess(canRename),
          fileToRename(fileToRename),
          kind(kind),  // Ensure type matches
          displayName(displayName),
          fullDisplayName(fullDisplayName),
          kindModifiers(kindModifiers),
          triggerSpan(triggerSpan)
    {
    }

    bool CanRename() const override
    {
        return canRenameSuccess;
    }
};

struct RenameInfoFailure : public RenameInfo {
    bool canRenameFailure;  // false if renaming is not allowed
    std::string localizedErrorMessage;

    // Constructor for RenameInfoFailure
    RenameInfoFailure(bool canRename, const std::string &localizedErrorMessage)
        : canRenameFailure(canRename), localizedErrorMessage(localizedErrorMessage)
    {
    }
    bool CanRename() const override
    {
        return canRenameFailure;
    }
};

struct UserPreferences {
    std::optional<bool> disableSuggestions;
    std::optional<std::string> quotePreference;  // "auto" | "double" | "single"
    std::optional<bool> includeCompletionsForModuleExports;
    std::optional<bool> includeCompletionsForImportStatements;
    std::optional<bool> includeCompletionsWithSnippetText;
    std::optional<bool> includeAutomaticOptionalChainCompletions;
    std::optional<bool> includeCompletionsWithInsertText;
    std::optional<bool> includeCompletionsWithClassMemberSnippets;
    std::optional<bool> includeCompletionsWithObjectLiteralMethodSnippets;
    std::optional<bool> useLabelDetailsInCompletionEntries;
    std::optional<bool> allowIncompleteCompletions;
    std::optional<std::string>
        importModuleSpecifierPreference;  // "shortest" | "project-relative" | "relative" | "non-relative"
    std::optional<bool> allowTextChangesInNewFiles;
    std::optional<bool> providePrefixAndSuffixTextForRename;
    std::optional<bool> provideRefactorNotApplicableReason;
    std::optional<std::string> includeInlayParameterNameHints;  // "none" | "literals" | "all"
    std::optional<bool> includeInlayParameterNameHintsWhenArgumentMatchesName;
    std::optional<bool> includeInlayFunctionParameterTypeHints;
    std::optional<bool> includeInlayVariableTypeHints;
    std::optional<bool> includeInlayVariableTypeHintsWhenTypeMatchesName;
    std::optional<bool> includeInlayPropertyDeclarationTypeHints;
    std::optional<bool> includeInlayFunctionLikeReturnTypeHints;
    std::optional<bool> includeInlayEnumMemberValueHints;
    std::optional<bool> allowRenameOfImportPath;
    std::optional<std::vector<std::string>> autoImportFileExcludePatterns;
};

using RenameInfoType = std::variant<RenameInfoSuccess, RenameInfoFailure>;

RenameInfoType GetRenameInfo(es2panda_Context *context, size_t pos);
RenameInfoType GetRenameInfoForNode(AstNode *node, ETSChecker *checker, es2panda_Context *context, Program *program);
TypeOrNode GetContextualTypeFromParentOrAncestorTypeNode(AstNode *node, ETSChecker *checker);
std::string GetTextOfNode(AstNode *node, Program *program, bool includeTrivia);

RenameInfoSuccess GetRenameInfoSuccess(const std::string &displayName, const std::string &fullDisplayName,
                                       ir::AstNodeType *type, const std::string &kindModifiers, ir::AstNode *node,
                                       SourceFile sourceFile);
RenameInfoFailure GetRenameInfoError(const std::string &diagnosticMessage);

ir::AstNode *TryGetImportFromModuleSpecifier(AstNode *node);

bool IsValidAncestorType(AstNodeType type);
bool NodeIsMissing(AstNode *node);
bool IsRequireCall(AstNode *node, bool requireStringLiteralLikeArgument);

TextSpan createTriggerSpanForNode(ir::AstNode *node, SourceFile sourceFile);
std::string GetSourceTextOfNodeFromSourceFile(util::StringView sourceCode, AstNode *node, bool includeTrivia);

// std::optional<std::string> WouldRenameInOtherNodeModules(util::Path &originalFile, AstNode &node, ETSChecker
// &checker,
//                                                          UserPreferences &preferences);

std::string StripQuotes(std::string &name);
bool IsQuoteOrBacktick(int charCode);
std::optional<RenameInfoType> GetRenameInfoForModule(AstNode *node, parser::Program *program);

// TODO - Will come from Berk's PR
bool NodeIsEligibleForRename(AstNode *ast);
ir::AstNode *getTouchingPropertyName(es2panda_Context *context, size_t pos, ir::AstNode *ast);
ir::AstNode *getAdjustedRenameLocation(ir::AstNode *ast);
}  // namespace ark::es2panda::lsp
#endif