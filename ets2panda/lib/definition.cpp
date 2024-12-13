#include "definition.h"

namespace ark::es2panda::demo {
void Definition::getDefinitionAtPosition(std::string fileName, size_t offset)
{
    DefinitionInfo result;
    this->findDefinition(fileName, offset, this->program_, result);
    std::cout << "hihi" << std::endl;
}
void Definition::findDefinition([[maybe_unused]] std::string fileName, [[maybe_unused]] size_t offset,
                                [[maybe_unused]] parser::Program *program, [[maybe_unused]] DefinitionInfo &result)
{
    std::cout << "hi" << std::endl;
}
}  // namespace ark::es2panda::demo
