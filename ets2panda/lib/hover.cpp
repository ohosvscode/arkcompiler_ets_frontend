#include "hover.h"

namespace ark::es2panda::demo{
    QuickInfo Hover::getQuickInfoAtPosition([[maybe_unused]] std::string filename, [[maybe_unused]] size_t offset){
        auto token = getTokenForQuickInfo(offset);
        token.Type();
        QuickInfo q = {};
        return q;
    }

    bool Hover::isIncludedToken(const lexer::Token& token){
        
        static const std::unordered_set<lexer::TokenType> includedTokenTypes = {
        lexer::TokenType::LITERAL_IDENT,
        lexer::TokenType::LITERAL_STRING,
        lexer::TokenType::KEYW_FUNCTION,
        lexer::TokenType::KEYW_CLASS,
        lexer::TokenType::KEYW_CONSTRUCTOR,
        lexer::TokenType::KEYW_NEW,
        };

        return excludedTokenTypes.find(token.Type()) != includedTokenTypes.end();
    }

`
    lexer::Token Hover::getTokenForQuickInfo(size_t offset){
        auto ast = AST(this->program_);
        auto tokens = ast.Tokens();
        auto tokenIndex = ast.getCurTokenByPos(offset);
        if(tokenIndex == -1){
            return {};
        }

        auto curToken = tokens[tokenIndex];
        
        if (!isIncludedToken(curToken)) {
            return {}; 
        }
    
        return curToken;
    }
}

    