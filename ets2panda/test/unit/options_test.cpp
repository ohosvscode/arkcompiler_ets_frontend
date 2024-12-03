/**
 * Copyright (c) 2021-2024 Huawei Device Co., Ltd.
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

#include <gtest/gtest.h>
#include "macros.h"
#include "es2panda.h"
#include "util/options.h"

namespace ark::es2panda::compiler::test {

class OptionsTest : public testing::Test {
public:
    OptionsTest() = default;
    ~OptionsTest() override = default;

    NO_COPY_SEMANTIC(OptionsTest);
    NO_MOVE_SEMANTIC(OptionsTest);
};

TEST_F(OptionsTest, MissingFileTest)
{
    std::vector<std::string> arguments = {"../../../../bin/es2panda", "dummy.sts"};
    int argc = arguments.size();

    // Build argv
    std::vector<const char *> argv(argc);
    for (size_t i = 0; i < argv.size(); ++i) {
        argv[i] = arguments[i].c_str();
    }
    argv.push_back(nullptr);

    auto options = std::make_unique<es2panda::util::Options>();

    ASSERT_EQ(options->Parse(argc, argv.data()), false);
    ASSERT_EQ(std::string(options->ErrorMsg()), "Failed to resolve path: dummy.sts");
}

}  // namespace ark::es2panda::compiler::test
