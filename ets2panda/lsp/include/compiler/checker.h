//
// Created by yunus on 23.01.2025.
//
#include "global_constants.h"
#include "global_enums.h"

#ifndef CHECKER_H
#define CHECKER_H

Signature getSignatureFromDeclaration(ir::AstNode* declaration);
NodeLinks getNodeLinks(ir::AstNode* node);
int getNodeId(ir::AstNode node);

#endif //CHECKER_H
