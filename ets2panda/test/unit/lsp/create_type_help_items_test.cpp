#include <gtest/gtest.h>
#include "lsp/include/create_type_help_items.h"
#include "ir/ts/tsTypeParameter.h"
#include "ir/ts/tsInterfaceDeclaration.h"
#include "utils/arena_allocator.h"
#include "utils/arena_containers.h"

using namespace ark::es2panda;
using namespace ark::es2panda::lsp;

class CreateTypeHelpItemsTest : public testing::Test {
protected:
    ArenaAllocator allocator;
};

TEST_F(CreateTypeHelpItemsTest, EmptyTypeParameters) {
    ArenaVector<Type*> typeParams(&allocator);
    auto item = GetTypeHelpItem(&typeParams, nullptr, &allocator);
    EXPECT_TRUE(item.parameters.empty());
}

TEST_F(CreateTypeHelpItemsTest, CreateDisplayParts) {
    // Test helper functions
    auto keyword = CreateKeyword("class");
    EXPECT_EQ(keyword.text, "class");
    EXPECT_EQ(keyword.kind, "keyword");

    auto punctuation = CreatePunctuation("<");
    EXPECT_EQ(punctuation.text, "<");
    EXPECT_EQ(punctuation.kind, "punctuation");
}

TEST_F(CreateTypeHelpItemsTest, GetLocalTypeParameters) {
    auto result = GetLocalTypeParametersOfClassOrInterfaceOrTypeAlias(nullptr, &allocator);
    EXPECT_TRUE(result.empty());
}
