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

common::Params<bool> EmptyFilesNeg()
{
    std::string jsonPath =
        ark::es2panda::JoinPaths(common::CurrentSourceFileDir(__FILE__), "arktsconfig_files_empty.json");
    return common::Params<bool> {
        R"({
        "compilerOptions": {
            "files": []
        }
        })",
        jsonPath, false};
}

common::Params<bool> FilesStringNeg()
{
    std::string jsonPath =
        ark::es2panda::JoinPaths(common::CurrentSourceFileDir(__FILE__), "arktsconfig_files_string.json");
    return common::Params<bool> {
        R"({
        "compilerOptions": {
            "files": "abc"
        }
        })",
        jsonPath, false};
}

common::Params<bool> FilesSomethingNeg()
{
    std::string jsonPath =
        ark::es2panda::JoinPaths(common::CurrentSourceFileDir(__FILE__), "arktsconfig_files_something.json");
    return common::Params<bool> {
        R"({
        "compilerOptions": {
            "files": null
        }
        })",
        jsonPath, false};
}

common::Params<bool> FilesCorrect()
{
    std::string jsonPath =
        ark::es2panda::JoinPaths(common::CurrentSourceFileDir(__FILE__), "arktsconfig_files_correct.json");
    return common::Params<bool> {
        R"({
        "compilerOptions": {
            "files": [
                    "foo",
                    "bar"
            ]
        }
        })",
        jsonPath, true};
}

class ArkTsConfigFiles : public ::testing::TestWithParam<common::Params<bool>> {};

TEST_P(ArkTsConfigFiles, CheckFiles)
{
    auto param = GetParam();
    ark::es2panda::util::DiagnosticEngine de;
    auto config = ark::es2panda::ArkTsConfig {*param.path, de};
    std::unordered_set<std::string> parsedSet;
    ASSERT_EQ(config.Parse(parsedSet), param.expected);
}

INSTANTIATE_TEST_SUITE_P(ArkTsConfigFilesSuite, ArkTsConfigFiles,
                         ::testing::Values(EmptyFilesNeg(), FilesStringNeg(), FilesSomethingNeg(), FilesCorrect()));

}  // namespace
