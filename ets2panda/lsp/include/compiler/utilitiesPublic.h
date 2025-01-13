//
// Created by y00841964 on 12/30/2024.
//

#ifndef UTILITIESPUBLIC_H
#define UTILITIESPUBLIC_H
#include "../../include/compiler/inlayHints.h"
#include "../../include/compiler/scanner.h"

namespace utilities {
    bool isLiteralKind(GlobalEnums::SyntaxKind kind)

    bool isLiteralExpression(const ir::AstNode *node);

    static ir::AstNode *walkUpBindingElementsAndPatterns(ir::AstNode *binding);

    int GetCombinedFlags(ir::AstNode* node, const std::function<int(ir::AstNode*)>& getFlags);

    static int GetCombinedNodeFlags(ir::AstNode* node);

    GlobalEnums::NodeFlags getCombinedNodeFlags(ir::AstNode* node);
}


#endif //UTILITIESPUBLIC_H
