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

#include "etsExtensionFuncHelperType.h"

#include "etsFunctionType.h"

namespace ark::es2panda::checker {
/*
    !NB etsExtensionFuncHelperType is to support function with receiver(extension function)
    when we try to resolve a member expression like "a.b", there are different cases:
        1. there is a method or prop whose name is "b" in class A
        2. there is an instance extension of class A, function b(this:A) {}
        3. both 1 and 2 existed
    in order to figure out a representation for case 3, we need the etsExtensionFuncHelperType
*/

void ETSExtensionFuncHelperType::ToString(std::stringstream &ss, bool precise) const
{
    classMethodType_->ToString(ss, precise);
    ss << " | ";
    extensionFunctionType_->ToString(ss, precise);
}

void ETSExtensionFuncHelperType::AssignmentTarget(TypeRelation *relation, Type *source)
{
    if (!source->IsETSFunctionType()) {
        return;
    }

    if (relation->IsAssignableTo(source->AsETSFunctionType(), classMethodType_)) {
        return;
    }

    if (relation->IsAssignableTo(source->AsETSFunctionType(), extensionFunctionType_)) {
        return;
    }
}

Type *ETSExtensionFuncHelperType::CloneImpl(ArenaAllocator *allocator, [[maybe_unused]] ir::CloneFlags options)
{
    if (clone_ = allocator->New<ETSExtensionFuncHelperType>(nullptr, nullptr); clone_ != nullptr) {
        cloneAllocator_ = allocator;
        auto cloneImpl = clone_->AsETSExtensionFuncHelperType();
        cloneImpl->classMethodType_ = classMethodType_ == nullptr
                                          ? nullptr
                                          : classMethodType_->DeepClone(allocator, options)->AsETSFunctionType();
        cloneImpl->extensionFunctionType_ =
            extensionFunctionType_ == nullptr
                ? nullptr
                : extensionFunctionType_->DeepClone(allocator, options)->AsETSFunctionType();

        return cloneImpl;
    }

    throw Error(ErrorType::FATAL, "", CLONE_ALLOCATION_ERROR);
}
}  // namespace ark::es2panda::checker
