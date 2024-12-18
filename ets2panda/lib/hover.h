#ifndef LANGUAGESERVER_HOVER_H
#define LANGUAGESERVER_HOVER_H
#include "lexer/lexer.h"
#include "parser/program/program.h"
#include "lexer/token/sourceLocation.h"
#include "AST.h"
namespace ark::es2panda::demo{
struct QuickInfo{
        
};


class Hover{
public:
    explicit Hover(parser::Program *program) : program_(program){}
    QuickInfo getQuickInfoAtPosition(std::string filename, size_t offset);

private:
    lexer::Token getTokenForQuickInfo(size_t offset);
    bool isIncludedToken(const lexer::Token& token);
    parser::Program *program_;
};
}


#endif
