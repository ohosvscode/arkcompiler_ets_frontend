/*
 * Copyright (c) 2021-2025 Huawei Device Co., Ltd.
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

#include "etsImportDeclaration.h"

#include "es2panda.h"

namespace ark::es2panda::ir {
AstNode *ETSImportDeclaration::CloneImpl(ArenaAllocator *allocator, AstNode *parent,
                                         [[maybe_unused]] CloneFlags options)
{
    /// NOTE(mivanov): source cloned before constructor call (because logic inside constructor) - infinite
    /// recursion possible here
    auto source = source_ == nullptr
                      ? nullptr
                      : allocator->New<ImportSource>(
                            source_->Source() == nullptr
                                ? nullptr
                                : source_->Source()->DeepClone(allocator, nullptr, options)->AsStringLiteral(),
                            source_->ResolvedSource() == nullptr
                                ? nullptr
                                : source_->ResolvedSource()->DeepClone(allocator, nullptr, options)->AsStringLiteral(),
                            source_->Language(), source_->HasDecl());
    ArenaVector<AstNode *> specifiers(allocator->Adapter());

    if (clone_ = allocator->New<ETSImportDeclaration>(source, specifiers, ImportKind()); clone_ != nullptr) {
        if (parent != nullptr) {
            clone_->SetParent(parent);
        }

        cloneAllocator_ = allocator;
        auto cloneImpl = clone_->AsETSImportDeclaration();
        if (!assemblerName_.Empty()) {
            cloneImpl->assemblerName_ = util::UString {assemblerName_, allocator}.View();
        }

        if (source->Source() != nullptr) {
            source->Source()->SetParent(cloneImpl);
        }

        if (source->ResolvedSource() != nullptr) {
            source->ResolvedSource()->SetParent(cloneImpl);
        }

        return cloneImpl;
    }

    throw util::ThrowableDiagnostic(util::DiagnosticType::FATAL, CLONE_ALLOCATION_ERROR);;
}
}  // namespace ark::es2panda::ir
