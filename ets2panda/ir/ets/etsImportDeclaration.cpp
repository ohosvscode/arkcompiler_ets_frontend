/*
 * Copyright (c) 2021-2024 Huawei Device Co., Ltd.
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
AstNode *ETSImportDeclaration::Clone(ArenaAllocator *const allocator, AstNode *const parent)
{
    auto source = allocator->New<ImportSource>(source_->Source(), source_->ResolvedSource(), source_->Language(),
                                               source_->HasDecl());
    ArenaVector<AstNode *> specifiers(allocator->Adapter());
    for (auto specifier : this->Specifiers()) {
        specifiers.push_back(specifier->Clone(allocator, parent));
    }

    if (auto clone = allocator->New<ETSImportDeclaration>(source, specifiers, ImportKind()); clone != nullptr) {
        if (parent != nullptr) {
            clone->SetParent(parent);
        }

        return clone;
    }

    throw Error(ErrorType::GENERIC, "", CLONE_ALLOCATION_ERROR);
}
}  // namespace ark::es2panda::ir
