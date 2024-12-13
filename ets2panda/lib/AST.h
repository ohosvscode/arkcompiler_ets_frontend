#ifndef LANGUAGESERVER_AST_H
#define LANGUAGESERVER_AST_H

#include "lexer/lexer.h"
#include "parser/context/parserContext.h"

namespace ark::es2panda::demo {
class AST {
public:
    AST(parser::Program *program, parser::ParserStatus status = parser::ParserStatus::NO_OPTS)
        : context_(program, status)
    {
        doLexer(context_);
    }
    void doLexer(parser::ParserContext context);
    void showTokens() const;

    int getCurTokenByPos(const size_t pos) const;
    int getCurTokenByPosImpl(const size_t pos, size_t start, size_t end) const;
    std::vector<lexer::Token> Tokens() const;

private:
    std::vector<lexer::Token> tokens_;
    util::ErrorLogger errorLogger_;
    parser::ParserContext context_;
};

}  // namespace ark::es2panda::demo

#endif
