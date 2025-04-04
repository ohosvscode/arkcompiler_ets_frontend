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

common::Params<bool> EmptyExcludeNeg()
{
    std::string jsonPath =
        ark::es2panda::JoinPaths(common::CurrentSourceFileDir(__FILE__), "arktsconfig_exclude_empty.json");
    return common::Params<bool> {
        R"({
        "compilerOptions": {
            "exclude": []
        }
        })",
        jsonPath, false};
}

common::Params<bool> ExcludeStringNeg()
{
    std::string jsonPath =
        ark::es2panda::JoinPaths(common::CurrentSourceFileDir(__FILE__), "arktsconfig_exclude_string.json");
    return common::Params<bool> {
        R"({
        "compilerOptions": {
            "exclude": "abc"
        }
        })",
        jsonPath, false};
}

common::Params<bool> ExcludeSomethingNeg()
{
    std::string jsonPath =
        ark::es2panda::JoinPaths(common::CurrentSourceFileDir(__FILE__), "arktsconfig_exclude_something.json");
    return common::Params<bool> {
        R"({
        "compilerOptions": {
            "exclude": null
        }
        })",
        jsonPath, false};
}

common::Params<bool> ExcludeCorrect()
{
    std::string jsonPath =
        ark::es2panda::JoinPaths(common::CurrentSourceFileDir(__FILE__), "arktsconfig_exclude_correct.json");
    return common::Params<bool> {
        R"({
        "compilerOptions": {
            "exclude": [
                    "foo",
                    "bar"
            ]
        }
        })",
        jsonPath, true};
}

class ArkTsConfigExclude : public ::testing::TestWithParam<common::Params<bool>> {};

TEST_P(ArkTsConfigExclude, CheckExclude)
{
    auto param = GetParam();
    ark::es2panda::util::DiagnosticEngine de;
    auto config = ark::es2panda::ArkTsConfig {*param.path, de};
    std::unordered_set<std::string> parsedSet;
    ASSERT_EQ(config.Parse(parsedSet), param.expected);
}

INSTANTIATE_TEST_SUITE_P(ArkTsConfigExcludeSuite, ArkTsConfigExclude,
                         ::testing::Values(EmptyExcludeNeg(), ExcludeStringNeg(), ExcludeSomethingNeg(),
                                           ExcludeCorrect()));

}  // namespace
