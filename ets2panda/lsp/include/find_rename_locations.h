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

#ifndef ES2PANDA_LSP_FIND_RENAME_LOCATIONS_H
#define ES2PANDA_LSP_FIND_RENAME_LOCATIONS_H

#include <optional>
#include <string>
#include <vector>
#include "ir/astNode.h"
#include "ir/astNodeFlags.h"
#include "es2panda.h" 
#include "public/es2panda_lib.h"
#include <stddef.h>
#include <variant>

namespace ark::es2panda::lsp {

struct RenameLocation {
    std::string fileName;
    lexer::SourceRange textSpan;
    bool isWriteAccess;
    std::optional<std::string> prefixAndSuffixText;
};

std::optional<std::vector<RenameLocation>> findRenameLocations(
    const std::string& fileName,
    const std::string& position,
    bool findInStrings,
    bool findInComments,
    bool providePrefixAndSuffixTextForRename,
    bool isInteractive);

extern "C" es2panda_Context* getSourceFilea(const std::string& fileName);
extern "C" es2panda_Context* getValidSourceFilea(const std::string& fileName);
bool containsString(const std::vector<std::string>& vec, const std::string& target);
ir::AstNode* GetTouchingPropertyName(es2panda_Context* context, size_t pos);
std::optional<ir::AstNode*> getAdjustedLocation(ir::AstNode* node, bool forRename, ArenaAllocator* allocator);
std::optional<ir::AstNode*> getAdjustedLocationForClass(
    ir::AstNode* node, 
    ArenaAllocator* allocator);
std::optional<ir::AstNode*> getAdjustedLocationForFunction(
    ir::AstNode* node, 
    ArenaAllocator* allocator);
std::optional<ir::AstNode*> getAdjustedLocationForDeclaration(
    ir::AstNode* node, 
    bool forRename, 
    const ArenaVector<ir::AstNode*>& children,
    ArenaAllocator* allocator);
std::optional<ir::AstNode*> getAdjustedLocationForImportDeclaration(
    ir::AstNode* node, 
    bool forRename, 
    const ArenaVector<ir::AstNode*>& children,
    ArenaAllocator* allocator);
std::optional<ir::AstNode*> getAdjustedLocationForExportDeclaration(
    ir::AstNode* node, 
    bool forRename, 
    const ArenaVector<ir::AstNode*>& children,
    ArenaAllocator* allocator);
std::optional<ir::AstNode*> getAdjustedLocationForHeritageClause(ir::AstNode* node);
bool isNamedDeclaration(const ir::AstNode* node);
bool isModifier(const ir::AstNode* node);
bool canHaveModifiers(const ir::AstNode& node);

ir::AstNode* skipOuterExpressions(ir::AstNode* node);

ir::AstNode* findFirstIdentifier(ir::AstNode* node, bool skipModifiers, const ArenaVector<ir::AstNode*>& children);
ir::AstNode* findFirstExpression(ir::AstNode* node, const ArenaVector<ir::AstNode*>& children);
ir::AstNode* findFirstExpressionAfter(ir::AstNode* node, ir::AstNode* after, const ArenaVector<ir::AstNode*>& children);
ir::AstNode* findNodeOfType(ir::AstNode* node, ir::AstNodeType type, const ArenaVector<ir::AstNode*>& children);
ir::AstNode* findTypeReference(ir::AstNode* node, const ArenaVector<ir::AstNode*>& children);
ir::AstNode* findTypeParameter(ir::AstNode* node, const ArenaVector<ir::AstNode*>& children);
ir::AstNode* findArrayType(ir::AstNode* node, const ArenaVector<ir::AstNode*>& children);

ArenaVector<ir::AstNode*> GetChildren(ir::AstNode* node, ArenaAllocator* allocator);

} // namespace ark::es2panda::lsp

#endif // ES2PANDA_LSP_FIND_RENAME_LOCATIONS_H
