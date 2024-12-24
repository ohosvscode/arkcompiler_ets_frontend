/**
 * Copyright (c) 2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "lsp/include/api.h"
#include <gtest/gtest.h>

#include "macros.h"
#include "public/es2panda_lib.h"
#include "test/utils/panda_executable_path_getter.h"

// use gtest library
class LSPAPITests : public testing::Test {
public:
    LSPAPITests()
    {
        impl_ = es2panda_GetImpl(ES2PANDA_LIB_VERSION);
        auto es2pandaPath = test::utils::PandaExecutablePathGetter::Get()[0];
        std::array argv = {es2pandaPath};
        cfg_ = impl_->CreateConfig(argv.size(), argv.data());
    }

    ~LSPAPITests() override
    {
        impl_->DestroyConfig(cfg_);
    }

    es2panda_Context *CreateContextAndProceedToState(const es2panda_Impl *impl, es2panda_Config *config,
                                                     char const *source, char const *fileName,
                                                     es2panda_ContextState state)
    {
        es2panda_Context *ctx = impl->CreateContextFromString(config, source, fileName);
        impl->ProceedToState(ctx, state);
        return ctx;
    }

    template <typename Ast>
    Ast *GetAstFromContext(const es2panda_Impl *impl, es2panda_Context *ctx)
    {
        auto ast = reinterpret_cast<Ast *>(impl->ProgramAst(impl->ContextProgram(ctx)));
        return ast;
    }
    NO_COPY_SEMANTIC(LSPAPITests);
    NO_MOVE_SEMANTIC(LSPAPITests);

protected:
    // NOLINTBEGIN(misc-non-private-member-variables-in-classes)
    es2panda_Impl const *impl_;
    es2panda_Config *cfg_;
    // NOLINTEND(misc-non-private-member-variables-in-classes)
};

TEST_F(LSPAPITests, GetDefinitionAtPosition)
{
    es2panda_Context *ctx =
        CreateContextAndProceedToState(impl_, cfg_, "function main() {}", "no-error.sts", ES2PANDA_STATE_CHECKED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_CHECKED);
    LSPAPI const *lspApi = lspApi_GetImpl();

    DefinitionInfo *result = lspApi->GetDefinitionAtPosition("file1.sts", 42);
    ASSERT_EQ(result, nullptr);
    impl_->DestroyContext(ctx);
}
