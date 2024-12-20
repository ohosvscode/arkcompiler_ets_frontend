#include "util/options.h"
#include "util/options.h"
#include "parser/program/program.h"
#include "varbinder/ETSBinder.h"
#include "parser/ETSparser.h"
#include "lexer/lexer.h"
#include "ir/statements/blockStatement.h"
#include "lexer/token/sourceLocation.h"
#include "ir/statement.h"
#include "definition.h"
#include "AST.h"
#include "diagnostic.h"

#include <iostream>
#include <memory>
#include <optional>

namespace ark::es2panda::demo {
using mem::MemConfig;

class MemManager {
public:
    explicit MemManager()
    {
        constexpr auto COMPILER_SIZE = sizeof(size_t) <= 4 ? 2_GB : 32_GB;

        MemConfig::Initialize(0, 0, COMPILER_SIZE, 0, 0, 0);
        PoolManager::Initialize(PoolType::MMAP);
    }

    NO_COPY_SEMANTIC(MemManager);
    NO_MOVE_SEMANTIC(MemManager);

    ~MemManager()
    {
        PoolManager::Finalize();
        MemConfig::Finalize();
    }
};

static int Run(Span<const char *const> args)
{
    auto options = std::make_unique<util::Options>(args[0]);
    if (!options->Parse(args)) {
        std::cerr << options->ErrorMsg() << std::endl;
        return 1;
    }
    auto [buf, size] = options->CStrParserInputContents();
    es2panda::SourceFile input(options->SourceFileName(), std::string_view(buf, size), options->IsModule());
    ArenaAllocator allocator(SpaceType::SPACE_TYPE_COMPILER, nullptr, true);
    auto program = parser::Program::NewProgram<varbinder::ETSBinder>(&allocator);
    program.MarkEntry();
    auto parser = parser::ETSParser(&program, *options.get(), static_cast<parser::ParserStatus>(0));
    parser.ParseScript(input, options->GetCompilationMode() == CompilationMode::GEN_STD_LIB);
    auto ast = AST(&program);
    ast.showTokens();
    ast.getCurTokenByPos(10);
    int tokenIndex = ast.getCurTokenByPos(10);
    std::cout << "tokenIndex = " << tokenIndex << std::endl;
    if (tokenIndex >= 0) {
        std::cout << "targetToken src = " << ast.Tokens()[tokenIndex].Ident().Utf8() << std::endl;
        std::cout << "targetToken start line = " << ast.Tokens()[tokenIndex].Start().line << std::endl;
        std::cout << "targetToken start index = " << ast.Tokens()[tokenIndex].Start().index << std::endl;
        std::cout << "targetToken end line = " << ast.Tokens()[tokenIndex].End().line << std::endl;
        std::cout << "targetToken end index = " << ast.Tokens()[tokenIndex].End().index << std::endl;
    }
    // Definition definition(&program);
    // definition.getDefinitionAtPosition("1.sts", 10);

    Position startPos(5, 10);
    Position endPos(5, 15);

    Range range(startPos, endPos);
    Diagnostic diagnostic(range, DiagnosticSeverity::Error, 404, "Syntax error");

    // Print the diagnostic
    diagnostic.print();
    return 0;
}
}  // namespace ark::es2panda::demo

int main(int argc, const char **argv)
{
    ark::es2panda::demo::MemManager mm;
    return ark::es2panda::demo::Run(ark::Span<const char *const>(argv, argc));
}
