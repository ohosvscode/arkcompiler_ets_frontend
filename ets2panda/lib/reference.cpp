#include "reference.h"

namespace ark::es2panda::demo {
void Definition::getReferencesAtPosition(std::string fileName, size_t offset)
{
    DefinitionInfo result;
    this->findReference(fileName, offset, this->program_, result);
    std::cout << "test" << std::endl;
}
void Definition::findReference([[maybe_unused]] std::string fileName, [[maybe_unused]] size_t offset,
                                [[maybe_unused]] parser::Program *program, [[maybe_unused]] DefinitionInfo &result)
{
    std::cout << "reference entry" << std::endl;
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
}
}  // namespace ark::es2panda::demo
