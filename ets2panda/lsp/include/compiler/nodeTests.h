//
// Created by y00841964 on 12/30/2024.
//

#ifndef NODETESTS_H
#define NODETESTS_H
#include "../../include/compiler/inlayHints.h"
#include "../../include/compiler/nodeTests.h"

namespace ark::es2panda::lsp {
    bool isIdentifier(const ir::AstNode *node);
    bool isBindingElement(const ir::AstNode *node);
    bool isPropertyAccessExpression(const ir::AstNode *node);
    bool isParenthesizedExpression(const ir::AstNode *node);
    bool isVariableDeclaration(const ir::AstNode *node);
    bool isJSDocTypeTag(const ir::AstNode *node);
    bool isJSDoc(const ir::AstNode *node);
    bool isFunctionExpression(const ir::AstNode *node);
    bool isArrowFunction(const ir::AstNode *node);
    bool isFunctionDeclaration(const ir::AstNode *node);
    bool isMethodDeclaration(const ir::AstNode *node);
    bool isGetAccessorDeclaration(const ir::AstNode *node);

    bool isNewExpression(const ir::AstNode *node)
    bool isObjectLiteralExpression(const ir::AstNode *node)
}

#endif //NODETESTS_H
