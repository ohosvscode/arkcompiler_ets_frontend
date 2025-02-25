/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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
            HandleProgram(ctx, extProgram);
        }
    }

    HandleProgram(ctx, program);

#if defined(AST_CACHE_VER_2)
    ctx->cache->Optimize();
#endif

    return true;
}

void StoreASTCache::HandleProgram(public_lib::Context *ctx, parser::Program *program)
{
    auto key = program->SourceFile().GetAbsolutePath();

#if defined(AST_CACHE_VER_1)

    if (ctx->cache->Lookup(key) == nullptr) {
        ctx->cache->Store(key, program->Ast());
    }

#elif defined(AST_CACHE_VER_2)

    if (util::Helpers::IsStdLib(program)) {
        if (ctx->cache->LookupPermanent(key) == nullptr) {
            ctx->cache->StorePermanent(key, program->Ast());
        }
    } else {
        if (ctx->cache->LookupLimited(key) == nullptr) {
            ctx->cache->StoreLimited(key, program->Ast());
        }
    }

#endif
}
}  // namespace ark::es2panda::compiler
