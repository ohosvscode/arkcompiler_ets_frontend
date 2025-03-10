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

#include "storeASTCache.h"

namespace ark::es2panda::compiler {
bool StoreASTCache::Perform(public_lib::Context *ctx, parser::Program *program)
{
    for (auto &[name, extPrograms] : program->ExternalSources()) {
        for (auto extProgram : extPrograms) {
            if (util::Helpers::IsStdLib(extProgram)) {
                HandleProgram(ctx, extProgram);
            }
        }
    }

    for (auto &[name, extPrograms] : program->ExternalSources()) {
        for (auto extProgram : extPrograms) {
            if (!util::Helpers::IsStdLib(extProgram)) {
                HandleProgram(ctx, extProgram);
            }
        }
    }

    HandleProgram(ctx, program);

#if defined(AST_CACHE_VER_2)
    if (ctx->cache != nullptr) {
        ctx->cache->Optimize();
    }
#endif

    return true;
}

void StoreASTCache::HandleProgram(public_lib::Context *ctx, parser::Program *program)
{
    if (ctx->cache == nullptr) {
        return;
    }

    auto key = program->SourceFile().GetAbsolutePath();
    if (ctx->cache->Lookup(state_, key) == nullptr) {
        if (util::Helpers::IsStdLib(program)) {
            ctx->cache->StorePermanent(state_, key, program->Ast(), storeOptions_);
        } else {
            ctx->cache->StoreLimited(state_, key, program->Ast(), storeOptions_);
        }
    }
}
}  // namespace ark::es2panda::compiler
