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
#include "lsp/include/internal_api.h"

namespace ark::es2panda::lsp {

using ark::es2panda::checker::ETSChecker;
using ark::es2panda::checker::Type;
using ark::es2panda::ir::AstNode;
using ark::es2panda::ir::AstNodeType;
using ark::es2panda::parser::Program;
using ark::es2panda::public_lib::Context;
using ark::es2panda::parser::Program using TypeOrNode =
    std::variant<AstNode, Type>;  // TODO needs to be checked if it's valid or not

struct RenameInfoSuccess {
    bool canRename;
    std::string fileToRename;
    std::string kind;
    std::string displayName;
    std::string fullDisplayName;
    std::string kindModiifiers;
    TextSpan triggerSpan;
};

struct RenameInfoFailure {
    bool canRename;
    std::string localizedErrorMessage;
};

union RenameInfo {
    RenameInfoSuccess success;
    RenameInfoFailure failure;
};

RenameInfo getRenameInfo(es2panda_Context *context, size_t pos);
RenameInfo getRenameInfoForNode(AstNode *node, ETSChecker *checker, es2panda_Context context, Program *program);

RenameInfoSuccess getRenameInfoSuccess();
RenameInfoFailure getRenameInfoError(const std::string &message);

ir::AstNode *getTouchingPropertyName(es2panda_Context *context, size_t pos, ir::AstNode *ast);
ir::AstNode *getAdjustedRenameLocation(ir::AstNode *ast);
bool isValidAncestorType(AstNodeType type);
}  // namespace ark::es2panda::lsp

#endif