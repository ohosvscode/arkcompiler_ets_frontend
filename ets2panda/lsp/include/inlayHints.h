//
// Created by y00841964 on 12/29/2024.
//

#include <memory>

#include "core.h"
#include "scanner.h"
#include "utilities.h"

#ifndef INLAYHINTS_H
#define INLAYHINTS_H

namespace InlayHint {

    using NodeId = uint64_t;  // Unique ID for the node

    bool isHintableDeclaration(ir::AstNode *node);
    bool isHintableLiteral(ir::AstNode *node);
    bool isUndefined(std::string name);
    bool leadingCommentsContainsParameterName(ir::AstNode *node, std::string name);
    std::regex leadingParameterNameCommentRegexFactory(const std::string& name);

}
#endif //INLAYHINTS_H
