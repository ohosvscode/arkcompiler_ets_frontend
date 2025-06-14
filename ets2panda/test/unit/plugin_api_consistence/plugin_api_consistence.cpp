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
#include <gtest/gtest.h>
#include <filesystem>
#include <iostream>
#include <fstream>
#include <ratio>
#include <string_view>

#include "plugin_api_consistence_unit_test.h"

using namespace std;

namespace ark::es2panda {

void ReadFile(const char *fileName, std::function<void(string &)> handler)
{
    std::ifstream file(fileName);
    EXPECT_TRUE(file.is_open());

    std::string line;
    while (std::getline(file, line)) {
        handler(line);
    }
    file.close();
}

std::string Trim(const std::string &str)
{
    size_t start = str.find_first_not_of(" \t\n\r");
    if (start == std::string::npos) {
        return "";
    }
    size_t end = str.find_last_not_of(" \t\n\r");
    return str.substr(start, end - start + 1);
}

bool Check(const std::vector<std::string> &vec1, const std::vector<std::string> &vec2, string_view tip)
{
    std::vector<std::string> result;
    for (const auto &str : vec1) {
        if (std::find(vec2.begin(), vec2.end(), str) == vec2.end()) {
            result.push_back(str);
        }
    }
    for (const auto &str : vec2) {
        if (std::find(vec1.begin(), vec1.end(), str) == vec1.end()) {
            result.push_back(str);
        }
    }

    if (!result.empty()) {
        cout << tip << endl;
        for (const auto &str : result) {
            cout << str << endl;
        }
    }

    EXPECT_TRUE(result.empty());

    return result.empty();
}

void ReadCMakeLists(vector<string> &headers, vector<string> &yamls)
{
    static bool isHeader = false;
    static bool isYaml = false;

    ReadFile("../../../../../../tools/es2panda/public/CMakeLists.txt", [&headers, &yamls](string &line) {
        if (line.find(")") != std::string::npos) {
            isHeader = false;
            isYaml = false;
        }

        if (isHeader) {
            auto pos = line.find("/");
            if (pos != std::string::npos) {
                headers.emplace_back(line.substr(pos + 1));
            }
        } else if (isYaml) {
            auto pos = line.find("/");
            if (pos != std::string::npos) {
                yamls.emplace_back(line.substr(pos));
            }
        }

        if (line.find("set (HEADERS_TO_BE_PARSED") != std::string::npos) {
            isHeader = true;
        } else if (line.find("set (ES2PANDA_API_GENERATED") != std::string::npos) {
            isYaml = true;
        }
    });
}

void ReadPublicCMakeLists(vector<string> &cpps)
{
    static bool isCpp = false;
    ReadFile("../../../../../../tools/es2panda/CMakeLists.txt", [&cpps](string &line) {
        if (line.find(")") != std::string::npos) {
            isCpp = false;
        }
        if (isCpp) {
            cpps.emplace_back(Trim(line));
        }
        if (line.find("set(ES2PANDA_LIB_SRC") != std::string::npos) {
            isCpp = true;
        }
    });
}

void ReadBuildGN(vector<string> &headers, vector<string> &yamls, vector<string> &cpps)
{
    static bool isHeader = false;
    static bool isYaml = false;
    static bool isCpp = false;
    static bool isGeneratedHeader = false;
    ReadFile("../../../../../../tools/es2panda/BUILD.gn", [&headers, &yamls, &cpps](string &line) {
        if (line.find("]") != std::string::npos) {
            isHeader = false;
            isYaml = false;
            isCpp = false;
            isGeneratedHeader = false;
        }

        if (isHeader) {
            auto pos = line.find("\"");
            if (pos != std::string::npos) {
                size_t len = line.length() - pos - 3;
                headers.emplace_back(line.substr(pos + 1, len));
            }
        } else if (isCpp) {
            auto pos = line.find("\"");
            if (pos != std::string::npos) {
                size_t len = line.length() - pos - 3;
                cpps.emplace_back(line.substr(pos + 1, len));
            }
        } else if (isGeneratedHeader) {
            auto pos = line.find("generated/");
            if (pos != std::string::npos) {
                size_t len = line.length() - pos - 12;
                const size_t lenOfPrefix = 10;
                headers.emplace_back(line.substr(pos + lenOfPrefix, len));
            }
        } else if (isYaml) {
            auto pos = line.find("/");
            if (pos != std::string::npos) {
                size_t len = line.length() - pos - 2;
                yamls.emplace_back(line.substr(pos, len));
            }
        }
        if (line.find("HEADERS_TO_BE_PARSED = [") != std::string::npos) {
            isHeader = true;
        } else if (line.find("generated_headers = [") != std::string::npos) {
            isGeneratedHeader = true;
        } else if (line.find("ES2PANDA_API_GENERATED = [") != std::string::npos) {
            isYaml = true;
        } else if (line.find("libes2panda_sources = [") != std::string::npos) {
            isCpp = true;
        }
    });
}

TEST_F(PluginAPIConsistenceUnitTest, APIConsistence)
{
    static vector<string> headers1;
    static vector<string> yamls1;
    static vector<string> cpps1 {"util/plugin.cpp"};

    static vector<string> headers2;
    static vector<string> yamls2;
    static vector<string> cpps2 {"test/utils/panda_executable_path_getter.cpp"};

    ReadCMakeLists(headers1, yamls1);

    ReadPublicCMakeLists(cpps1);

    ReadBuildGN(headers2, yamls2, cpps2);

    if (!Check(headers1, headers2, "the following headers is't consistence")) {
        return;
    }

    if (!Check(yamls1, yamls2, "the following yamls is't consistence")) {
        return;
    }

    if (!Check(cpps1, cpps2, "the following cpps is't consistence")) {
        return;
    }
}
}  // namespace ark::es2panda