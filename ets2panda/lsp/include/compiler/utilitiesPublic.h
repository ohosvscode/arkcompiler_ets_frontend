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

#ifndef UTILITIESPUBLIC_H
#define UTILITIESPUBLIC_H
#include "../../include/compiler/inlayHints.h"
#include "../../include/compiler/scanner.h"

namespace utilitiesPublic {
    bool isLiteralKind(GlobalEnums::SyntaxKind kind)

    bool isLiteralExpression(const ir::AstNode *node);

    ir::AstNode *walkUpBindingElementsAndPatterns(ir::AstNode *binding);

    int GetCombinedFlags(ir::AstNode* node, const std::function<int(ir::AstNode*)>& getFlags);

    int GetCombinedNodeFlags(ir::AstNode* node);

    GlobalEnums::NodeFlags getCombinedNodeFlags(ir::AstNode* node);

    std::string unescapeLeadingUnderscores(std::string identifier);
}


#endif //UTILITIESPUBLIC_H
