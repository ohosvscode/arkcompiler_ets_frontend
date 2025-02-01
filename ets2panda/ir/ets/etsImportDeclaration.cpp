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
#include "ir/astNode.h"

namespace ark::es2panda::ir {
AstNode *ETSImportDeclaration::CloneImpl(ArenaAllocator *const allocator, AstNode *const parent)
{
    auto source =
        source_ == nullptr
            ? nullptr
            : allocator->New<ImportSource>(
                  source_->Source() == nullptr ? nullptr
                                               : source_->Source()->Clone(allocator, nullptr)->AsStringLiteral(),
                  source_->ResolvedSource() == nullptr
                      ? nullptr
                      : source_->ResolvedSource()->Clone(allocator, nullptr)->AsStringLiteral(),
                  source_->Language(), source_->HasDecl());
    ArenaVector<AstNode *> specifiers(allocator->Adapter());

    if (clone_ = allocator->New<ETSImportDeclaration>(source, specifiers, ImportKind()); clone_ != nullptr) {
        if (parent != nullptr) {
            clone_->SetParent(parent);
        }

        auto cloneImpl = clone_->AsETSImportDeclaration();
        for (auto specifier : this->Specifiers()) {
            cloneImpl->Specifiers().push_back(specifier->Clone(allocator, cloneImpl));
        }

        if (source->Source() != nullptr) {
            source->Source()->SetParent(cloneImpl);
        }

        if (source->ResolvedSource() != nullptr) {
            source->ResolvedSource()->SetParent(cloneImpl);
        }

        return cloneImpl;
    }

    throw Error(ErrorType::GENERIC, "", CLONE_ALLOCATION_ERROR);
}
}  // namespace ark::es2panda::ir
