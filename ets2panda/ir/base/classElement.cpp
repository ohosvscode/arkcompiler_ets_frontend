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

AstNode *ClassElement::CloneBase(ArenaAllocator *allocator, AstNode *clone, [[maybe_unused]] CloneFlags options)
{
    auto cloneImpl = clone->AsClassElement();
    cloneImpl->key_ = key_ == nullptr ? nullptr : key_->DeepClone(allocator, cloneImpl, options)->AsExpression();
    cloneImpl->value_ = value_ == nullptr ? nullptr : value_->DeepClone(allocator, cloneImpl, options)->AsExpression();
    cloneImpl->isComputed_ = isComputed_;

    for (auto decorator : decorators_) {
        cloneImpl->decorators_.push_back(decorator->DeepClone(allocator, cloneImpl, options)->AsDecorator());
    }

    return TypedStatement::CloneBase(allocator, clone, options);
}
}  // namespace ark::es2panda::ir
