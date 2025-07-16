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
#include <string>
#include "public/es2panda_lib.h"
#include "util.h"

// NOLINTBEGIN

static es2panda_Impl *impl = nullptr;
es2panda_Context *context = nullptr;
static std::string g_source = R"(
import type {B_test} from "export_type"
)";

static es2panda_AstNode *importTypeB = nullptr;

static void FindImportDecl(es2panda_AstNode *ast, [[maybe_unused]] void *ctx)
{
    if (!impl->IsETSImportDeclaration(ast) && !impl->IsImportDeclaration(ast)) {
        return;
    }

    if (impl->IsImportTypeKind(context, ast)) {
        importTypeB = ast;
    }
}

int main(int argc, char **argv)
{
    if (argc < MIN_ARGC) {
        return INVALID_ARGC_ERROR_CODE;
    }

    if (GetImpl() == nullptr) {
        return NULLPTR_IMPL_ERROR_CODE;
    }
    impl = GetImpl();
    std::cout << "LOAD SUCCESS" << std::endl;

    const char **args = const_cast<const char **>(&(argv[1]));
    auto config = impl->CreateConfig(argc - 1, args);
    context = impl->CreateContextFromString(config, g_source.data(), argv[argc - 1]);
    if (context == nullptr) {
        std::cerr << "FAILED TO CREATE CONTEXT" << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);

    auto *program = impl->ContextProgram(context);
    auto *entryAst = impl->ProgramAst(context, program);
    impl->AstNodeForEach(entryAst, FindImportDecl, context);;
    ASSERT(importTypeB != nullptr);
    impl->DestroyConfig(config);
}

// NOLINTEND