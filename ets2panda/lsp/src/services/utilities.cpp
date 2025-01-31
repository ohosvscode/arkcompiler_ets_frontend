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

#include "services/utilities.h"

namespace ark::es2panda::lsp {

bool isValidImplementation(ir::AstNode *astNode)
{
    if (astNode == nullptr) {
        return false;
    }

    return !isThis(astNode) && !isInitializer(astNode) && !isReturnNode(astNode) && !isAsTypeNode(astNode);
}

bool isInitializer(ir::AstNode *astNode)
{
    return astNode && astNode->Parent() &&
           (astNode->Parent()->IsIdentifier() || astNode->Parent()->IsVariableDeclaration()) &&
           astNode->AsExpression() == astNode->Parent()->AsExpression();
}

bool isThis(ir::AstNode *astNode)
{
    if (astNode->IsThisExpression()) {
        return true;
    } else if (astNode->IsIdentifier()) {
        // TODO: This as a identifier check
        return astNode->Parent()->Type() == ir::AstNodeType::ETS_PARAMETER_EXPRESSION;
    }

    return false;
}

bool isReturnNode(ir::AstNode *astNode)
{
    return astNode && astNode->Parent() && astNode->Parent()->IsReturnStatement();
}

bool isAsTypeNode(ir::AstNode *astNode)
{
    return astNode && astNode->IsObjectExpression() && astNode->Parent() && astNode->Parent()->IsExpression() &&
           astNode->Parent()->AsExpression() == astNode->AsExpression();
}

};  // namespace ark::es2panda::lsp
