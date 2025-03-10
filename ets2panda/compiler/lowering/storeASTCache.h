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

#ifndef ES2PANDA_COMPILER_LOWERING_STORE_AST_CACHE_H
#define ES2PANDA_COMPILER_LOWERING_STORE_AST_CACHE_H

#include "compiler/lowering/phase.h"

namespace ark::es2panda::compiler {
class StoreASTCache : public Phase {
public:
    StoreASTCache(parser::ProgramState state, ir::CloneFlags storeOptions)
        : state_ {state}, storeOptions_ {storeOptions}
    {
    }

    std::string_view Name() const override
    {
        return "StoreASTCache";
    }

    bool Perform(public_lib::Context *ctx, parser::Program *program) override;

private:
    void HandleProgram(public_lib::Context *ctx, parser::Program *program);

    parser::ProgramState state_;
    ir::CloneFlags storeOptions_;
};
}  // namespace ark::es2panda::compiler

#endif
