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

#include "classElement.h"

#include "ir/base/decorator.h"
#include "ir/base/methodDefinition.h"
#include "ir/expressions/identifier.h"

namespace ark::es2panda::ir {

void ClassElement::SetValue(Expression *value) noexcept
{
    if (value != nullptr) {
        value->SetParent(this);
    }
    value_ = value;
}

Identifier *ClassElement::Id() noexcept
{
    return key_ != nullptr && key_->IsIdentifier() ? key_->AsIdentifier() : nullptr;
}

const Identifier *ClassElement::Id() const noexcept
{
    return key_ != nullptr && key_->IsIdentifier() ? key_->AsIdentifier() : nullptr;
}

bool ClassElement::IsPrivateElement() const noexcept
{
    if (IsClassStaticBlock()) {
        return false;
    }

    return key_->IsIdentifier() && key_->AsIdentifier()->IsPrivateIdent();
}

AstNode *ClassElement::Clone(ArenaAllocator *const allocator, AstNode *const parent)
{
    auto value = value_ == nullptr ? nullptr : value_->Clone(allocator, parent)->AsExpression();
    auto key = key_ == nullptr ? nullptr : key_->Clone(allocator, parent)->AsExpression();

    if (auto clone = allocator->New<ClassElement>(type_, key, value, flags_, allocator, isComputed_);
        clone != nullptr) {
        if (parent != nullptr) {
            clone->SetParent(parent);
        }

        ArenaVector<Decorator *> decorators(allocator->Adapter());
        for (auto decorator : this->decorators_) {
            decorators.push_back(decorator->Clone(allocator, parent)->AsDecorator());
        }
        clone->AddDecorators(std::move(decorators));

        return clone;
    }

    throw Error(ErrorType::GENERIC, "", CLONE_ALLOCATION_ERROR);
}
}  // namespace ark::es2panda::ir
