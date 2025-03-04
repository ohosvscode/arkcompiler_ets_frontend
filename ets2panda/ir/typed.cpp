/**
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

#include "typed.h"
#include "checker/types/type.h"

namespace ark::es2panda::ir {
template <>
AstNode *Typed<AstNode>::CloneBase(ArenaAllocator *allocator, AstNode *clone, [[maybe_unused]] CloneFlags options)
{
    auto cloneImpl = clone->AsTyped();
    cloneImpl->tsType_ = tsType_ == nullptr ? nullptr : tsType_->DeepClone(allocator, options);
    return AstNode::CloneBase(allocator, clone, options);
}

template <>
AstNode *Typed<Statement>::CloneBase(ArenaAllocator *allocator, AstNode *clone, [[maybe_unused]] CloneFlags options)
{
    auto cloneImpl = static_cast<Typed<Statement> *>(clone);
    cloneImpl->tsType_ = tsType_ == nullptr ? nullptr : tsType_->DeepClone(allocator, options);
    return Statement::CloneBase(allocator, clone, options);
}
}  // namespace ark::es2panda::ir
