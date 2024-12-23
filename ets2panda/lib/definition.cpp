#include "AST.h"
#include "definition.h"
#include <cstddef>
#include <string>
#include <string_view>
#include "ir/module/importDeclaration.h"
#include "ir/statements/classDeclaration.h"
#include "ir/base/classDefinition.h"
#include "ir/statements/functionDeclaration.h"
#include "ir/statements/blockStatement.h"
#include "ir/base/methodDefinition.h"
#include "ir/expressions/functionExpression.h"
#include "ir/base/scriptFunction.h"
#include "ir/expressions/callExpression.h"

namespace ark::es2panda::demo {
void getDefinitionAtPosition([[maybe_unused]] std::string fileName, [[maybe_unused]] const size_t offset,
                             [[maybe_unused]] parser::Program *program)
{
    DefinitionInfo result;
    auto t = AST(program);
    auto tokens = t.Tokens();
    int idx = t.getCurTokenByPos(offset);
    auto curToken = tokens[idx];
    auto ast = program->Ast();
    // std::string_view targetName = curToken.Ident().Utf8();
    size_t pos = curToken.Loc().start.index;
    size_t end = curToken.Loc().end.index;
    std::string_view tokenName = curToken.Ident().Utf8();
    auto node = ast->FindChild([&pos, &end, &tokenName](ir::AstNode *node) {
        return node->IsIdentifier() && node->AsIdentifier()->Start().index == pos &&
               node->AsIdentifier()->End().index == end && node->AsIdentifier()->Name() == tokenName &&
               node->Parent() != nullptr;
    });
    std::cout << node->DumpJSON() << std::endl;
    std::cout << node->Range().start.index << " " << node->Range().end.index << std::endl;

    auto parent = node->Parent();
    if (parent->IsCallExpression()) {
        // std::cout << parent->DumpJSON() << std::endl;
        auto signature = parent->AsCallExpression()->Signature();
        auto func = signature->Function();
        std::cout << func->DumpJSON() << std::endl;
        std::cout << func->Start().index << " " << func->End().index << std::endl;
    }
}
}  // namespace ark::es2panda::demo
