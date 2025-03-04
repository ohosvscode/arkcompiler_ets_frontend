/**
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

#include "typeParameter.h"

#include "es2panda.h"

namespace ark::es2panda::checker {
void TypeParameter::ToString([[maybe_unused]] std::stringstream &ss, [[maybe_unused]] bool precise) const
{
    UNREACHABLE();
}

void TypeParameter::Identical([[maybe_unused]] TypeRelation *relation, [[maybe_unused]] Type *other)
{
    UNREACHABLE();
}

void TypeParameter::AssignmentTarget([[maybe_unused]] TypeRelation *relation, [[maybe_unused]] Type *source)
{
    UNREACHABLE();
}

TypeFacts TypeParameter::GetTypeFacts() const
{
    UNREACHABLE();
    return TypeFacts::NONE;
}

Type *TypeParameter::Instantiate([[maybe_unused]] ArenaAllocator *allocator, [[maybe_unused]] TypeRelation *relation,
                                 [[maybe_unused]] GlobalTypesHolder *globalTypes)
{
    UNREACHABLE();
    return nullptr;
}

Type *TypeParameter::CloneImpl(ArenaAllocator *allocator, [[maybe_unused]] ir::CloneFlags options)
{
    if (clone_ = allocator->New<TypeParameter>(nullptr, nullptr); clone_ != nullptr) {
        cloneAllocator_ = allocator;
        auto cloneImpl = clone_->AsTypeParameter();
        cloneImpl->constraint_ = constraint_ == nullptr ? nullptr : constraint_->DeepClone(allocator, options);
        cloneImpl->default_ = default_ == nullptr ? nullptr : constraint_->DeepClone(allocator, options);

        return cloneImpl;
    }

    throw util::ThrowableDiagnostic(util::DiagnosticType::FATAL, CLONE_ALLOCATION_ERROR);;
}
}  // namespace ark::es2panda::checker
