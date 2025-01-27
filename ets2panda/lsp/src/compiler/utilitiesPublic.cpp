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

#include "utilitiesPublic.h"

#include "inlayHints.h"
#include "scanner.h"
#include "./nodeTests.h"

namespace ark::es2panda::lsp {
    bool  isLiteralKind(GlobalEnums::SyntaxKind kind) {
        return GlobalEnums::FirstLiteralToken <= kind && kind <= GlobalEnums::LastLiteralToken;
    }

    bool isLiteralExpression(const ir::AstNode *node) {
        return isLiteralKind(node->getKind());
    }

    static ir::AstNode *walkUpBindingElementsAndPatterns(ir::AstNode *binding) {
        auto node = binding->Parent();
        while (isBindingElement(node->Parent())) {
            node = node->Parent()->Parent();
        }
        return node->Parent();
    }

    GlobalEnums::NodeFlags getCombinedNodeFlags(ir::AstNode* node) {
        return static_cast<GlobalEnums::NodeFlags>(utilitiesPublic::GetCombinedFlags(node, [](const ir::AstNode* n) { return n->flags; }));
    }

    int GetCombinedFlags(ir::AstNode* node, const std::function<int(ir::AstNode*)>& getFlags) {
        if (isBindingElement(node)) {
            node = walkUpBindingElementsAndPatterns(node);
        }

        if (node == nullptr) {
            return 0;
        }

        int flags = getFlags(node);

        if (node->getKind() == GlobalEnums::VariableDeclaration) {
            node = node->Parent();
        }

        if (node != nullptr && node->getKind() == GlobalEnums::VariableDeclarationList) {
            flags |= getFlags(node);
            node = node->Parent();
        }

        if (node != nullptr && node->getKind() == GlobalEnums::VariableStatement) {
            flags |= getFlags(node);
        }

        return flags;
    }

    bool isAssertionExpression(ir::AstNode* node) {
        auto kind = node->getKind();
        return kind == GlobalEnums::TypeAssertionExpression
            || kind == GlobalEnums::AsExpression;
    }

    static int GetCombinedNodeFlags(ir::AstNode* node) {
        return GetCombinedFlags(node, [](ir::AstNode* n) -> int { return n->flags_; });
    }

    std::string unescapeLeadingUnderscores(std::string identifier) {
        auto id = std::to_string(identifier);
        return id.length >= 3 && id.charCodeAt(0) == GlobalEnums::CharacterCodes::_ && id.charCodeAt(1) == GlobalEnums::CharacterCodes::_ && id.charCodeAt(2) == GlobalEnums::CharacterCodes::_ ? id.substr(1) : id;
    }
}