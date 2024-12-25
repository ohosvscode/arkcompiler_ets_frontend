#ifndef LANGUAGESERVER_DEFINITION_H
#define LANGUAGESERVER_DEFINITION_H
#include "parser/program/program.h"
#include "lexer/token/sourceLocation.h"

namespace ark::es2panda::demo {
struct DefinitionInfo {
    // The name of the symbol.
    std::string Name = "";
    // Where the symbol is defined.
    lexer::SourceRange Definition;
};

class Definition {
public:
    explicit Definition(parser::Program *program) : program_(program) {}
    void getDefinitionAtPosition(std::string fileName, size_t offset);

private:
    void findDefinition(std::string fileName, size_t offset, parser::Program *program, DefinitionInfo &result);

    parser::Program *program_;
};
}  // namespace ark::es2panda::demo

#endif
