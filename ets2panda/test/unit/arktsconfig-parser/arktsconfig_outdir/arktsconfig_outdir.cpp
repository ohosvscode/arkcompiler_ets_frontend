/**
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include "test/unit/arktsconfig-parser/common.h"
#include "util/arktsconfig.h"
#include "util/diagnosticEngine.h"

namespace {

// NOTE(morlovsky): change to non-sideeffect ones (without opening the file)
// This will help with this nonsense of file opening on every parse
common::Params<std::string> NoOutDir()
{
    std::string jsonPath =
        ark::es2panda::JoinPaths(common::CurrentSourceFileDir(__FILE__), "arktsconfig_outdir_notexist.json");
    std::string expected = common::CurrentSourceFileDir(__FILE__) + "/";
    return common::Params<std::string> {
        R"({
        "compilerOptions": {
        }
        })",
        jsonPath, expected};
}

common::Params<std::string> EmptyOutDir()
{
    std::string jsonPath =
        ark::es2panda::JoinPaths(common::CurrentSourceFileDir(__FILE__), "arktsconfig_outdir_empty.json");
    std::string expected = common::CurrentSourceFileDir(__FILE__) + "/";
    return common::Params<std::string> {
        R"({
        "compilerOptions": {
            "outDir": ""
        }
        })",
        jsonPath, expected};
}

common::Params<std::string> OutDirSomewhere()
{
    std::string jsonPath =
        ark::es2panda::JoinPaths(common::CurrentSourceFileDir(__FILE__), "arktsconfig_outdir_somewhere.json");
    std::string expected = common::CurrentSourceFileDir(__FILE__) + "/dir";
    return common::Params<std::string> {
        R"({
        "compilerOptions": {
            "outDir": "./dir"
        }
        })",
        jsonPath, expected};
}

class ArkTsConfigOutDir : public ::testing::TestWithParam<common::Params<std::string>> {};

TEST_P(ArkTsConfigOutDir, CheckOutDir)
{
    auto param = GetParam();
    ark::es2panda::util::DiagnosticEngine de;
    auto config = ark::es2panda::ArkTsConfig {*param.path, de};
    std::unordered_set<std::string> parsedSet;
    ASSERT_EQ(config.Parse(parsedSet), true);
    ASSERT_EQ(config.OutDir(), param.expected);
}

INSTANTIATE_TEST_SUITE_P(ArkTsConfigOutDirSuite, ArkTsConfigOutDir,
                         ::testing::Values(NoOutDir(), EmptyOutDir(), OutDirSomewhere()));

}  // namespace
