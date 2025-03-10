/*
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

#include "restoreASTCache.h"

namespace ark::es2panda::compiler {
bool RestoreASTCache::Perform(public_lib::Context *ctx, parser::Program *program)
{
    for (auto &[name, extPrograms] : program->ExternalSources()) {
        for (auto extProgram : extPrograms) {
            HandleProgram(ctx, extProgram);
        }
    }

    return true;
}

void RestoreASTCache::HandleProgram(public_lib::Context *ctx, parser::Program *program)
{
    if (ctx->cache == nullptr) {
        return;
    }

    auto key = program->SourceFile().GetAbsolutePath();
    if (auto script = ctx->cache->Lookup(state_, key); script != nullptr) {
        // if (!util::Helpers::IsStdLib(program)) {
        //     script = script->DeepClone(ctx->allocator, nullptr, ir::CloneFlags::NO_OPTS)->AsETSModule();
        // }
        script->AsETSModule()->SetProgram(program);
        program->SetAst(script, state_);
    }
}
}  // namespace ark::es2panda::compiler
