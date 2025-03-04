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

#ifndef ES2PANDA_COMPILER_LOWERING_RESTORE_AST_CACHE_H
#define ES2PANDA_COMPILER_LOWERING_RESTORE_AST_CACHE_H

#include "compiler/lowering/phase.h"

namespace ark::es2panda::compiler {
class ReStoreASTCache : public Phase {
public:
    std::string_view Name() const override
    {
        return "RestoreASTCache";
    }

    bool Perform(public_lib::Context *ctx, parser::Program *program) override;

    void UpdateExternalRecordTables(parser::Program *program, const ArenaMap<ir::AstNode *, ir::AstNode *> &nodeMap);
    template <typename T>
    void UpdateCollection(ArenaAllocator *allocator, ArenaSet<T *> &coll,
                          const ArenaMap<ir::AstNode *, ir::AstNode *> &nodeMap);
    void UpdateVector(ArenaAllocator *allocator, ArenaVector<varbinder::FunctionScope *> &vec,
                      const ArenaMap<ir::AstNode *, ir::AstNode *> &nodeMap);

private:
    void HandleProgram(public_lib::Context *ctx, parser::Program *program);
};
}  // namespace ark::es2panda::compiler

#endif
