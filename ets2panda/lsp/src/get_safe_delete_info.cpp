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
#include <string>
#include <utility>
#include <vector>
#include "compiler/lowering/util.h"
#include "get_safe_delete_info.h"
#include "ir/astNode.h"
#include "internal_api.h"
#include "public/public.h"
#include "references.h"
#include "rename.h"

namespace ark::es2panda::lsp {
bool NodeIsEligibleForSafeDelete(ir::AstNode *astNode)
{
    if (astNode == nullptr) {
        return false;
    }
    switch (astNode->Type()) {
        case ir::AstNodeType::THIS_EXPRESSION:
        case ir::AstNodeType::TS_CONSTRUCTOR_TYPE:
        case ir::AstNodeType::IDENTIFIER:
            return true;
        default:
            return false;
    }
}

// This function judge whether type is standard library file defined type.
bool IsLibrayFile(ir::AstNode *node, const std::string &path)
{
    auto declInfo = GetDeclInfoImpl(node);
    auto fileName = std::get<0>(declInfo);
    if (fileName.empty()) {
        return false;
    }
    if ((fileName.find("ets1.2") != std::string::npos && !path.empty()) ||
        (fileName.find("ets") != std::string::npos && !path.empty())) {
        return fileName.find(path) != std::string::npos;
    }
    return false;
}

bool GetTargetClassDeclaration(const ir::AstNode *node)
{
    auto tmp = node;
    while (tmp != nullptr) {
        if (tmp->IsClassDeclaration()) {
            auto classDefinition = tmp->AsClassDeclaration()->Definition();
            if (classDefinition != nullptr) {
                return true;
            }
        } else if (tmp->IsETSStructDeclaration()) {
            return true;
        } else if (tmp->Type() == ir::AstNodeType::TS_TYPE_ALIAS_DECLARATION) {
            return true;
        }

        tmp = tmp->Parent();
    }
    return false;
}

bool IsImportExportDeletable(ir::AstNode *node)
{
    auto tmp = node;
    while (tmp != nullptr) {
        if (tmp->Type() == ir::AstNodeType::IMPORT_NAMESPACE_SPECIFIER) {
            return true;
        }
        if (tmp->Type() == ir::AstNodeType::REEXPORT_STATEMENT) {
            return true;
        }
        tmp = tmp->Parent();
    }
    return false;
}

bool IsVariableDeclaration(ir::AstNode *node)
{
    auto tmp = node;
    while (tmp != nullptr) {
        if (tmp->Type() == ir::AstNodeType::VARIABLE_DECLARATION) {
            return true;
        }
        tmp = tmp->Parent();
    }
    return false;
}

bool IsScriptFunction(ir::AstNode *node)
{
    auto tmp = node;
    while (tmp != nullptr) {
        if (tmp->Type() == ir::AstNodeType::SCRIPT_FUNCTION) {
            return true;
        }
        tmp = tmp->Parent();
    }
    return false;
}

bool IsAllowToDeleteDeclaration(ir::AstNode *node)
{
    return (node->IsETSModule() && node->AsETSModule()->IsNamespace()) ||
           (node->Type() == ir::AstNodeType::IDENTIFIER && node->Parent()->IsTSModuleDeclaration()) ||
           node->IsArrowFunctionExpression() ||
           (node->IsETSStringLiteralType() && TryGetImportFromModuleSpecifier(node) != nullptr) ||
           GetTargetClassDeclaration(node) || IsImportExportDeletable(node) || IsVariableDeclaration(node) ||
           IsScriptFunction(node);
}

bool GetSafeDeleteInfoImpl(es2panda_Context *context, DeclInfo *declInfo)
{
    DeclInfoType declInfoData = {declInfo->fileName, declInfo->fileText};
    std::vector<ir::AstNode *> nodes;
    auto ctx = reinterpret_cast<ark::es2panda::public_lib::Context *>(context);
    if (ctx->parserProgram == nullptr || ctx->parserProgram->Ast() == nullptr) {
        return false;
    }
    auto astNode = reinterpret_cast<ir::AstNode *>(ctx->parserProgram->Ast());
    astNode->IterateRecursively([declInfoData, &nodes](ir::AstNode *child) {
        auto info = GetDeclInfoImpl(child);
        if (info == declInfoData) {
            nodes.push_back(child);
        }
    });
    std::vector<ir::AstNode *> filterNodes;
    std::for_each(nodes.begin(), nodes.end(), [&filterNodes](ir::AstNode *node) {
        if (IsAllowToDeleteDeclaration(node)) {
            filterNodes.push_back(node);
        }
    });

    return !filterNodes.empty();
}

bool NodeIsEligibleForSafeDeleteImpl(es2panda_Context *context, size_t position)
{
    auto astNode = GetTouchingToken(context, position, false);
    return NodeIsEligibleForSafeDelete(astNode);
}

bool IsTypeParameterDeclaration(ir::AstNode *node)
{
    auto tmp = node;
    while (tmp != nullptr) {
        if (tmp->IsTSTypeParameterDeclaration()) {
            return true;
        }
        tmp = tmp->Parent();
    }
    return false;
}

bool IsTouchingNodeLibraryDefinedOrTypeParamImpl(es2panda_Context *context, size_t position, const std::string &path)
{
    auto astNode = GetTouchingToken(context, position, false);
    return IsLibrayFile(astNode, path) || IsTypeParameterDeclaration(astNode);
}
}  // namespace ark::es2panda::lsp
