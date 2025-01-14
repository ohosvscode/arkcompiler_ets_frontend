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

#include <cstddef>
#include <iostream>
#include <ostream>
#include <sstream>
#include <string>

#include "public/es2panda_lib.h"
#include "util.h"

// NOLINTBEGIN

static es2panda_Impl *g_impl = nullptr;

int PrintErr(const std::string &errStr, es2panda_Context *context, es2panda_Config *config)
{
    std::cout << "PROCEED TO " << errStr << " ERROR" << std::endl;
    std::cout << g_impl->ContextErrorMessage(context) << std::endl;
    g_impl->DestroyContext(context);
    g_impl->DestroyConfig(config);
    return TEST_ERROR_CODE;  // TEST_ERROR_CODE: Exit abnormally
}

int TestThrowPluginMsg(es2panda_Context *context, std::stringstream &ss, const std::string &msg,
                       es2panda_Config *config)
{
    CheckForErrors(msg, context);
    size_t foundPos = ss.str().find(msg);
    if (foundPos == std::string::npos) {
        return PrintErr(msg, context, config);
    }
    ss.clear();
    return 0;
}

int main(int argc, char **argv)
{
    if (argc < MIN_ARGC) {
        return 1;
    }
    g_impl = GetImpl();
    if (g_impl == nullptr) {
        return NULLPTR_IMPL_ERROR_CODE;
    }
    auto config = g_impl->CreateConfig(argc - 1, argv + 1);
    auto src = std::string("function foo(builder: () => void) {}\nfoo(() => {})");
    auto context = g_impl->CreateContextFromString(config, src.c_str(), argv[argc - 1]);
    if (context != nullptr) {
        std::cout << "CREATE CONTEXT SUCCESS" << std::endl;
    }
    std::stringstream ss;
    std::streambuf *buf = std::cerr.rdbuf();
    std::cerr.rdbuf(ss.rdbuf());
    es2panda_SourcePosition *pos = g_impl->CreateSourcePosition(context, 2, 5);
    std::string errMsg = "test LogTypeError";
    g_impl->LogTypeError(context, errMsg.c_str(), pos);
    std::cerr.rdbuf(buf);
    if (TestThrowPluginMsg(context, ss, errMsg, config) == TEST_ERROR_CODE) {
        return TEST_ERROR_CODE;
    }
    buf = std::cout.rdbuf();
    std::cout.rdbuf(ss.rdbuf());
    std::string warnMsg = "test LogWarning";
    g_impl->LogWarning(context, warnMsg.c_str(), pos);
    std::cout.rdbuf(buf);
    if (TestThrowPluginMsg(context, ss, warnMsg, config) == TEST_ERROR_CODE) {
        return TEST_ERROR_CODE;
    }
    std::cout.rdbuf(ss.rdbuf());
    std::string synMsg = "test LogSyntaxError";
    g_impl->LogSyntaxError(context, synMsg.c_str(), pos);
    std::cout.rdbuf(buf);
    if (TestThrowPluginMsg(context, ss, synMsg, config) == TEST_ERROR_CODE) {
        return TEST_ERROR_CODE;
    }
    g_impl->DestroyContext(context);
    g_impl->DestroyConfig(config);
    return 0;
}

// NOLINTEND
