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

AstNode *ClassElement::CloneImpl(ArenaAllocator *const allocator, AstNode *const parent)
{
    if (clone_ = allocator->New<ClassElement>(type_, nullptr, nullptr, flags_, allocator, isComputed_);
        clone_ != nullptr) {
        if (parent != nullptr) {
            clone_->SetParent(parent);
        }

        auto cloneImpl = clone_->AsClassElement();
        cloneImpl->key_ = key_ == nullptr ? nullptr : key_->Clone(allocator, cloneImpl)->AsExpression();
        cloneImpl->value_ = value_ == nullptr ? nullptr : value_->Clone(allocator, cloneImpl)->AsExpression();

        for (auto decorator : decorators_) {
            cloneImpl->AddDecorator(decorator->Clone(allocator, cloneImpl)->AsDecorator());
        }

        return cloneImpl;
    }

    throw Error(ErrorType::GENERIC, "", CLONE_ALLOCATION_ERROR);
}
}  // namespace ark::es2panda::ir
