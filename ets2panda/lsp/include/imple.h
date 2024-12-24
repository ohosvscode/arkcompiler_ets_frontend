#ifndef LANGUAGESERVER_DEFINITION_H
#define LANGUAGESERVER_DEFINITION_H
#include "parser/program/program.h"
#include "lexer/token/sourceLocation.h"

#include <iostream>
#include <memory>
#include <optional>

namespace ark::es2panda::demo{
    void findNode([[maybe_unused]] size_t& offset, [[maybe_unused]] parser::Program *program);
    void collectionAllNodes(std::deque<ir::AstNode *>& queue, std::vector<string>& visited, std::vector<string>& Base, std::vector<ir::AstNode *>& result);
    void getImplementationAtPosition(std::string fileName, size_t offset, parser::Program *program);
}

#endif