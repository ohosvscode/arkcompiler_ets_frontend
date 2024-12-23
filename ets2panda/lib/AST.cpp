#include "AST.h"

namespace ark::es2panda::demo {

void AST::doLexer(parser::ParserContext context)
{
    auto lexer = std::make_unique<lexer::Lexer>(&context, &errorLogger_);
    lexer->NextToken();
    while (true) {
        lexer::Token token = lexer->GetToken();
        if (token.Type() == lexer::TokenType::EOS) {
            break;
        }
        if (token.Type() != lexer::TokenType::LITERAL_IDENT) {
            token.SetTokenStr(lexer::TokenToString(token.Type()));
        }
        tokens_.push_back(token);
        lexer->NextToken();
    }
}

// token range: [start, end)
int AST::getCurTokenByPosImpl(const size_t pos, size_t start, size_t end) const
{
    if (start > end) {
        return -1;
    }
    size_t mid = (start + end) / 2;
    lexer::Token midToken = tokens_[mid];
    if (pos < midToken.Start().index) {
        return getCurTokenByPosImpl(pos, start, mid - 1);
    } else if (pos < midToken.End().index && pos >= midToken.Start().index) {
        return mid;
    } else {
        return getCurTokenByPosImpl(pos, mid + 1, end);
    }
    return -1;
}

void AST::showTokens() const
{
    for (auto tok : tokens_) {
        std::cout << "token src = " << tok.Ident().Utf8() << std::endl;
        std::cout << "token start line = " << tok.Start().line << std::endl;
        std::cout << "token start index = " << tok.Start().index << std::endl;
        std::cout << "token end line = " << tok.End().line << std::endl;
        std::cout << "token end index = " << tok.End().index << std::endl;
        std::cout << std::endl;
    }
}

int AST::getCurTokenByPos(const size_t pos) const
{
    size_t start = 0, end = tokens_.size() - 1;
    return getCurTokenByPosImpl(pos, start, end);
}

std::vector<lexer::Token> AST::Tokens() const
{
    return tokens_;
}

}  // namespace ark::es2panda::demo
