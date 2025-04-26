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

#include <cstdint>
#include <memory>
#include "file.h"
#include "macros.h"
#include "os/file.h"
#include "public/es2panda_lib.h"
#include "util.h"
#include "parser/program/program.h"
#include "ir/statements/blockStatement.h"
#include "ir/astNode.h"
#include "ir/statements/classDeclaration.h"
#include "ir/base/classDefinition.h"
#include "ir/base/methodDefinition.h"
#include "public/public.h"
#include "util/options.h"
#include "abc2program/abc2program_driver.h"

// NOLINTBEGIN

static es2panda_Impl *impl = nullptr;

namespace {

const std::string SOURCE_CODE =
    "   /** \n"
    "   * @tt {aa} cc\n"
    "   * @t1 {aa} cc\n"
    "   */\n"
    "   class A{}\n";

}  // namespace

int main(int argc, char **argv)
{
    if (argc < MIN_ARGC) {
        return INVALID_ARGC_ERROR_CODE;
    }

    if (GetImpl() == nullptr) {
        return NULLPTR_IMPL_ERROR_CODE;
    }
    impl = GetImpl();
    const char **args = const_cast<const char **>(&(argv[1]));
    auto config = impl->CreateConfig(argc - 1, args);
    auto context = impl->CreateContextFromString(config, SOURCE_CODE.data(), argv[argc - 1]);
    if (context == nullptr) {
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);

    auto jsdocInfo = impl->JSDocAllowedJSDocInformation(context,? , ?);

    // impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
    // CheckForErrors("BOUND", context);

    // impl->ProceedToState(context, ES2PANDA_STATE_CHECKED);
    // CheckForErrors("CHECKED", context);

    // auto program = impl->ContextProgram(context);
    // auto programPtr = reinterpret_cast<ark::es2panda::parser::Program *>(program);
    // ProcessProgram(programPtr);

    // impl->ProceedToState(context, ES2PANDA_STATE_LOWERED);
    // CheckForErrors("LOWERED", context);

    // impl->ProceedToState(context, ES2PANDA_STATE_ASM_GENERATED);
    // CheckForErrors("ASM", context);

    // impl->ProceedToState(context, ES2PANDA_STATE_BIN_GENERATED);
    // CheckForErrors("BIN", context);

    // auto *ctx = reinterpret_cast<ark::es2panda::public_lib::Context *>(context);
    // auto abc2program = new ark::abc2program::Abc2ProgramDriver();
    // abc2program->Compile("./use_plugin_to_test_export_table.abc");
    // auto res = CheckLiteralValues(ctx, abc2program->GetProgram());
    // impl->DestroyConfig(config);
    // return res;
}

// NOLINTEND