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

#include "nodeTests.h"
#include "public/public.h"
#include "api.h"
#include "scanner.h"

namespace ark::es2panda::lsp {
    bool isIdentifier(const ir::AstNode *node){
        return node->Kind() == GlobalEnums::SyntaxKind::Identifier;
    }
    bool isBindingElement(const ir::AstNode *node){
        return node->Kind() == GlobalEnums::SyntaxKind::BindingElement;
    }

    bool isPropertyAccessExpression(const ir::AstNode *node){
        return node->Kind() == GlobalEnums::SyntaxKind::PropertyAccessExpression;
    }

    bool isParenthesizedExpression(const ir::AstNode *node){
        return node->Kind() == GlobalEnums::SyntaxKind::ParenthesizedExpression;
    }

    bool isVariableDeclaration(const ir::AstNode *node){
        return node->Kind() == GlobalEnums::SyntaxKind::VariableDeclaration;
    }

    bool isJSDocTypeTag(const ir::AstNode *node){
        return node->Kind() == GlobalEnums::SyntaxKind::JSDocTypeTag;
    }

    bool isJSDoc(const ir::AstNode *node){
        return node->Kind() == GlobalEnums::JSDoc;
    }

    bool isNewExpression(const ir::AstNode *node){
        return node->Kind() == GlobalEnums::SyntaxKind::NewExpression;
    }

    bool isObjectLiteralExpression(const ir::AstNode *node){
        return node->Kind() == GlobalEnums::SyntaxKind::ObjectLiteralExpression;
    }

    bool isFunctionExpression(const ir::AstNode *node) {
        return node->Kind() == GlobalEnums::SyntaxKind::FunctionExpression;
    }

    bool isArrowFunction(const ir::AstNode *node) {
        return node->Kind() == GlobalEnums::SyntaxKind::ArrowFunction;
    }

    bool isFunctionDeclaration(const ir::AstNode *node) {
        return node->Kind() == GlobalEnums::SyntaxKind::FunctionDeclaration;
    }
    bool isMethodDeclaration(const ir::AstNode *node) {
        return node->Kind() == GlobalEnums::SyntaxKind::MethodDeclaration;
    }
    bool isGetAccessorDeclaration(const ir::AstNode *node) {
        return node->Kind() == GlobalEnums::SyntaxKind::GetAccessor;
    }
}