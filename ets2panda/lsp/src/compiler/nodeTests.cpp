//
// Created by y00841964 on 12/30/2024.
//

#include "nodeTests.h"
#include "public/public.h"
#include "api.h"
#include "scanner.h"

namespace ark::es2panda::lsp {
    bool isIdentifier(const ir::AstNode *node){
        return node->kind == GlobalEnums::Identifier;
    }
    bool isBindingElement(const ir::AstNode *node){
        return node->kind == GlobalEnums::BindingElement;
    }

    bool isPropertyAccessExpression(const ir::AstNode *node){
        return node->kind == GlobalEnums::PropertyAccessExpression;
    }

    bool isParenthesizedExpression(const ir::AstNode *node){
        return node->kind == GlobalEnums::ParenthesizedExpression;
    }

    bool isVariableDeclaration(const ir::AstNode *node){
        return node->kind == GlobalEnums::VariableDeclaration;
    }

    bool isJSDocTypeTag(const ir::AstNode *node){
        return node->kind == GlobalEnums::JSDocTypeTag;
    }

    bool isJSDoc(const ir::AstNode *node){
        return node->kind == GlobalEnums::JSDoc;
    }

    bool isNewExpression(const ir::AstNode *node){
        return node->kind == GlobalEnums::NewExpression;
    }

    bool isObjectLiteralExpression(const ir::AstNode *node){
        return node->kind == GlobalEnums::ObjectLiteralExpression;
    }
}