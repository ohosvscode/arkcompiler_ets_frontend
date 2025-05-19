/* *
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

#include <algorithm>
#include <cstddef>
#include <cstring>
#include <iostream>
#include <ostream>
#include <string>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/*
 * Covered C API List:
 * AstNodeDumpEtsSrcConst
 * AstNodeDumpJSONConst
 * AstNodeIterateConst
 * ClassStaticBlockFunction
 * ClassStaticBlockFunctionConst
 * ClassStaticBlockNameConst
 * CreateConfig
 * CreateContextFromString
 * DestroyConfig
 * IsClassStaticBlock
 */

static std::string source = R"(
class C {
  public static x: int;

  static {
    C.x = 30;
  }
}
)";

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *classStaticBlock = nullptr;

static void FindClassStaticBlock(es2panda_AstNode *ast)
{
    if (!g_impl->IsClassStaticBlock(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindClassStaticBlock);
        return;
    }
    classStaticBlock = ast;
}

static bool ClassStaticBlockHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    std::cout << g_impl->AstNodeDumpJSONConst(context, ast) << std::endl;
    g_impl->AstNodeIterateConst(context, ast, FindClassStaticBlock);
    if (classStaticBlock == nullptr) {
        return false;
    }
    es2panda_AstNode *blockFunc = g_impl->ClassStaticBlockFunction(context, classStaticBlock);
    std::string func(g_impl->AstNodeDumpEtsSrcConst(context, blockFunc));
    if (func.find("C.x = 30;") == std::string::npos) {
        return false;
    }
    const es2panda_AstNode *blockFuncConst = g_impl->ClassStaticBlockFunctionConst(context, classStaticBlock);
    std::string funcConst(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(blockFuncConst)));
    if (funcConst.find("C.x = 30;") == std::string::npos) {
        return false;
    }
    const char *name = g_impl->ClassStaticBlockNameConst(context, classStaticBlock);
    if (!(strcmp(const_cast<char *>(name), "<cctor>") == 0)) {
        return false;
    }
    return true;
}

int main(int argc, char **argv)
{
    if (argc < MIN_ARGC) {
        return INVALID_ARGC_ERROR_CODE;
    }

    if (GetImpl() == nullptr) {
        return NULLPTR_IMPL_ERROR_CODE;
    }

    g_impl = GetImpl();

    const char **args = const_cast<const char **>(&(argv[1]));
    auto config = g_impl->CreateConfig(argc - 1, args);

    g_ctx = g_impl->CreateContextFromString(config, source.data(), argv[argc - 1]);
    if (g_ctx == nullptr) {
        std::cerr << "Fail to create context." << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, ClassStaticBlockHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
