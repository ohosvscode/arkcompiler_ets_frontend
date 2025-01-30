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

using RenameInfoType = std::variant<RenameInfoSuccess, RenameInfoFailure>;

std::optional<RenameInfoType> GetRenameInfo(es2panda_Context *context, size_t pos);
std::optional<RenameInfoType> GetRenameInfoForNode(AstNode *node, ETSChecker *checker, Program *program);
std::optional<checker::VerifiedType> GetContextualTypeFromParentOrAncestorTypeNode(AstNode *node, ETSChecker *checker);
std::string GetTextOfNode(AstNode *node, Program *program);

RenameInfoSuccess GetRenameInfoSuccess(const std::string &displayName, const std::string &fullDisplayName,
                                       const std::string &kind, const std::string &kindModifiers, ir::AstNode *node);
RenameInfoFailure GetRenameInfoError(const std::string &diagnosticMessage);

ir::AstNode *TryGetImportFromModuleSpecifier(AstNode *node);

bool IsValidAncestorType(AstNodeType type);
bool NodeIsMissing(AstNode *node);
bool IsRequireCall(AstNode *node, bool requireStringLiteralLikeArgument);

TextSpan createTriggerSpanForNode(ir::AstNode *node);
std::string GetSourceTextOfNodeFromSourceFile(util::StringView sourceCode, AstNode *node);

// std::optional<std::string> WouldRenameInOtherNodeModules(util::Path &originalFile, AstNode &node, ETSChecker
// &checker,
//                                                          UserPreferences &preferences);

std::string StripQuotes(std::string name);
bool IsQuoteOrBacktick(int charCode);
std::optional<RenameInfoType> GetRenameInfoForModule(AstNode *node, Program *program);

// TODO - Will come from Berk's PR
bool NodeIsEligibleForRename(AstNode *ast);
ir::AstNode *getTouchingPropertyName(es2panda_Context *context, size_t pos, ir::AstNode *ast);
ir::AstNode *getAdjustedRenameLocation(ir::AstNode *ast);

std::string GetNodeKinForRenameInfo(AstNode *node);
bool IsImportOrExportSpecifierName(AstNode *node);
bool IsStringOrNumericLiteralLike(AstNode *node);
}  // namespace ark::es2panda::lsp
#endif