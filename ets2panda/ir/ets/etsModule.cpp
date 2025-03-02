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

#include "etsModule.h"

namespace ark::es2panda::ir {

void ETSModule::Dump(ir::SrcDumper *dumper) const
{
    if (IsNamespace()) {
        if (IsExported()) {
            dumper->Add("export ");
        }

        if (IsDefaultExported()) {
            dumper->Add("export default ");
        }

        if (IsDeclare()) {
            dumper->Add("declare ");
        }

        dumper->Add("namespace ");
        ident_->Dump(dumper);
        dumper->Add(" {");
        dumper->IncrIndent();
    }

    if (!Statements().empty()) {
        dumper->Endl();
        for (auto elem : Statements()) {
            elem->Dump(dumper);
            if (elem == Statements().back()) {
                dumper->DecrIndent();
            }
            dumper->Endl();
        }
    }
    if (IsNamespace()) {
        dumper->Add("}");
    }
}

AstNode *ETSModule::CloneImpl(ArenaAllocator *allocator, AstNode *parent, [[maybe_unused]] CloneFlags options)
{
    bool allowAllocatorMismatch = options & ir::CloneFlags::ALLOW_ALLOCATOR_MISMATCH;

    if ((options & ir::CloneFlags::SKIP_MODULES) != 0) {
        return (cloneAllocator_ == allocator || allowAllocatorMismatch) ? clone_ : nullptr;
    }

    if ((options & ir::CloneFlags::SINGLE_MODULE_ONLY) != 0) {
        options |= ir::CloneFlags::SKIP_MODULES;
    }

    ArenaVector<Statement *> statements {allocator->Adapter()};

    /// NOTE(mivanov): program_ not cloned
    if (clone_ = allocator->New<ir::ETSModule>(allocator, std::move(statements), nullptr, flag_, program_,
                                               util::UString {moduleName_, allocator}.View());
        clone_ != nullptr) {
        if (parent != nullptr) {
            clone_->SetParent(parent);
        }

        cloneAllocator_ = allocator;
        auto cloneImpl = clone_->AsETSModule();
        cloneImpl->ident_ =
            ident_ == nullptr ? nullptr : ident_->DeepClone(allocator, cloneImpl, options)->AsIdentifier();

        return cloneImpl;
    }

    throw util::ThrowableDiagnostic(util::DiagnosticType::FATAL, CLONE_ALLOCATION_ERROR);;
}
}  // namespace ark::es2panda::ir
