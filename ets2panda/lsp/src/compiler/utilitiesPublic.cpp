//
// Created by y00841964 on 12/30/2024.
//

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
}