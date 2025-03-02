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

#include "etsDynamicFunctionType.h"
#include <utility>

#include "es2panda.h"
#include "utils/arena_containers.h"

namespace ark::es2panda::checker {
Type *ETSDynamicFunctionType::CloneImpl(ArenaAllocator *allocator, [[maybe_unused]] ir::CloneFlags options)
{
    auto name = util::UString {name_, allocator}.View();
    ArenaVector<Signature *> signatures {allocator->Adapter()};
    for (auto *sig : CallSignatures()) {
        signatures.push_back(sig->DeepClone(allocator, options));
    }
    if (clone_ = allocator->New<ETSDynamicFunctionType>(util::StringView(name), std::move(signatures), lang_); clone_ != nullptr) {
        cloneAllocator_ = allocator;
        return clone_;
    }

    throw util::ThrowableDiagnostic(util::DiagnosticType::FATAL, CLONE_ALLOCATION_ERROR);
}
}  // namespace ark::es2panda::checker
