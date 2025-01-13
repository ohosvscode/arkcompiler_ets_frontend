#include "../include/api.h"

// use gtest library 
class LSPAPITests : public testing::Test {
public:
    LSPAPITests() = default;
    ~LSPAPITests() override = default;
private:
};

// use gtest library 
TEST_F(LSPAPITests, test_getDefinitionAtPosition)
{
    // reuse es2panda plugin API for convenience
    es2panda_Impl *impl = GetImpl();
    auto config = impl->CreateConfig(/* args */);
    auto context = impl->CreateContextFromString(config, /* args */);

    impl->ProceedToState(context, ES2PANDA_STATE_CHECKED);

    LSPAPI const *lspApi = lspApi_GetImpl(0);

    DefinitionInfo* result = lspApi->getDefinitionAtPosition("file1.sts", 42);
    // check result
}