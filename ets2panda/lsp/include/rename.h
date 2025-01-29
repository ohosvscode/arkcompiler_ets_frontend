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
using TypeOrNode = std::variant<AstNode *, checker::VerifiedType>;

struct RenameInfo {
    virtual ~RenameInfo() = default;
    virtual bool canRename() const = 0;
};

struct RenameInfoSuccess : public RenameInfo {
    bool canRenameSuccess;  // true if renaming is allowed
    std::string fileToRename;
    AstNodeType type;  // Ensure this matches your actual type
    std::string displayName;
    std::string fullDisplayName;
    std::string kindModifiers;
    TextSpan triggerSpan;

    // Constructor for RenameInfoSuccess
    RenameInfoSuccess(bool canRename, const std::string &fileToRename, const AstNodeType &type,
                      const std::string &displayName, const std::string &fullDisplayName,
                      const std::string &kindModifiers, const TextSpan &triggerSpan)
        : canRenameSuccess(canRename),
          fileToRename(fileToRename),
          type(type),  // Ensure type matches
          displayName(displayName),
          fullDisplayName(fullDisplayName),
          kindModifiers(kindModifiers),
          triggerSpan(triggerSpan)
    {
    }

    bool canRename() const override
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
    bool canRename() const override
    {
        return canRenameFailure;
    }
};

using RenameInfoType = std::variant<RenameInfoSuccess, RenameInfoFailure>;

RenameInfoType getRenameInfo(es2panda_Context *context, size_t pos);
RenameInfoType getRenameInfoForNode(AstNode *node, ETSChecker *checker, es2panda_Context *context, Program *program);

RenameInfoSuccess getRenameInfoSuccess(const std::string &displayName, const std::string &fullDisplayName,
                                       ir::AstNodeType *type, const std::string &kindModifiers, ir::AstNode *node,
                                       SourceFile sourceFile);
RenameInfoFailure getRenameInfoError(const std::string &diagnosticMessage);

ir::AstNode *getTouchingPropertyName(es2panda_Context *context, size_t pos, ir::AstNode *ast);
ir::AstNode *getAdjustedRenameLocation(ir::AstNode *ast);
ir::AstNode *tryGetImportFromModuleSpecifier(AstNode *node);

bool isValidAncestorType(AstNodeType type);
bool nodeIsEligibleForRename(AstNode *ast);
bool nodeIsMissing(AstNode *node);
bool IsRequireCall(AstNode *node, bool requireStringLiteralLikeArgument);

TextSpan createTriggerSpanForNode(ir::AstNode *node, SourceFile sourceFile);
std::string getSourceTextOfNodeFromSourceFile(util::StringView sourceCode, AstNode *node, bool includeTrivia);
}  // namespace ark::es2panda::lsp
#endif