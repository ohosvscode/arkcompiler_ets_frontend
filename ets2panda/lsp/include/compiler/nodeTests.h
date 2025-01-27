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
