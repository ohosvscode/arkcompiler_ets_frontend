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

#include "loopStatement.h"

#include "varbinder/scope.h"
#include "checker/checker.h"

namespace ark::es2panda::ir {
checker::VerifiedType LoopStatement::Check([[maybe_unused]] checker::ETSChecker *checker)
{
    UNREACHABLE();
    return {this, nullptr};
}

AstNode *LoopStatement::CloneBase(ArenaAllocator *allocator, AstNode *clone, [[maybe_unused]] CloneFlags options)
{
    auto cloneImpl = static_cast<LoopStatement *>(clone);
    cloneImpl->scope_ = scope_ == nullptr ? nullptr : scope_->DeepClone<varbinder::LoopScope>(allocator, options);

    return Statement::CloneBase(allocator, clone, options);
}

AstNode *LoopStatement::CloneImpl(ArenaAllocator *allocator, AstNode *parent, [[maybe_unused]] CloneFlags options)
{
    if (clone_ = allocator->New<LoopStatement>(type_); clone_ != nullptr) {
        if (parent != nullptr) {
            clone_->SetParent(parent);
        }

        cloneAllocator_ = allocator;
        return clone_;
    }

    throw util::ThrowableDiagnostic(util::DiagnosticType::FATAL, CLONE_ALLOCATION_ERROR);;
}
}  // namespace ark::es2panda::ir
