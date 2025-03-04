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

#include "restoreASTCache.h"
#include <utility>
#include "utils/arena_containers.h"
#include "varbinder/varbinder.h"
#include "varbinder/ETSBinder.h"

namespace ark::es2panda::compiler {
bool ReStoreASTCache::Perform(public_lib::Context *ctx, parser::Program *program)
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

    return true;
}

void ReStoreASTCache::HandleProgram([[maybe_unused]] public_lib::Context *ctx,
                                    [[maybe_unused]] parser::Program *program)
{
    auto key = program->SourceFile().GetAbsolutePath();
    ArenaMap<ir::AstNode *, ir::AstNode *> nodeMap {ctx->allocator->Adapter()};
    auto found = ctx->cache != nullptr ? ctx->cache->Lookup(key) : nullptr;
    if (found != nullptr) {
        auto script = found->DeepClone(ctx->allocator, nullptr, ir::CloneFlags::NO_OPTS)->AsETSModule();
        program->Ast()->DualTransform(program->Ast(), found->AsETSModule(), nodeMap, [&](auto oldNode, auto newNode) {
            if (oldNode->IsClassDefinition() || oldNode->IsTSInterfaceDeclaration() ||
                oldNode->IsAnnotationDeclaration() || oldNode->IsScriptFunction() ||
                oldNode->IsETSParameterExpression()) {
                nodeMap[oldNode] = newNode;
            }
        });
        program->SetAst(script, true);
    }
    UpdateExternalRecordTables(program, nodeMap);
}

void ReStoreASTCache::UpdateExternalRecordTables(parser::Program *program,
                                                 const ArenaMap<ir::AstNode *, ir::AstNode *> &nodeMap)
{
    auto *binder = static_cast<varbinder::ETSBinder *>(program->VarBinder());
    auto &externalRecordTable = binder->GetExternalRecordTable();
    auto found = externalRecordTable.find(program);
    if (found == externalRecordTable.end()) {
        ES2PANDA_ASSERT(false);
    }

    auto *recordTable = found->second;
    UpdateCollection(program->Allocator(), recordTable->ClassDefinitions(), nodeMap);
    UpdateCollection(program->Allocator(), recordTable->InterfaceDeclarations(), nodeMap);
    UpdateCollection(program->Allocator(), recordTable->AnnotationDeclarations(), nodeMap);
    UpdateVector(program->Allocator(), recordTable->Signatures(), nodeMap);
}

template <typename T>
void ReStoreASTCache::UpdateCollection(ArenaAllocator *allocator, ArenaSet<T *> &set,
                                       const ArenaMap<ir::AstNode *, ir::AstNode *> &nodeMap)
{
    ArenaSet<T *> newSet(allocator->Adapter());
    for (auto *it : set) {
        if (auto found = nodeMap.find(it); found != nodeMap.end()) {
            newSet.insert(static_cast<T *>(found->second));
        } else {
            newSet.insert(it);
        }
    }
    set.swap(newSet);
}

void ReStoreASTCache::UpdateVector(ArenaAllocator *allocator, ArenaVector<varbinder::FunctionScope *> &vec,
                                   const ArenaMap<ir::AstNode *, ir::AstNode *> &nodeMap)
{
    ArenaVector<varbinder::LocalVariable *> params(allocator->Adapter());
    for (auto *funcScope : vec) {
        if (auto *oldNode = funcScope->Node()) {
            if (auto it = nodeMap.find(oldNode); it != nodeMap.end()) {
                funcScope->BindNode(it->second);
            }
        }
        for (auto *var : funcScope->ParamScope()->Params()) {
            if (auto it = nodeMap.find(var->Declaration()->Node()); it != nodeMap.end()) {
                params.push_back(it->second->AsETSParameterExpression()->Ident()->Variable()->AsLocalVariable());
            } else {
                params.push_back(var);
            }
        }
        funcScope->ParamScope()->SetParams(std::move(params));
    }
}
}  // namespace ark::es2panda::compiler
