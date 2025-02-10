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

#include "services/services.h"
#include "services/utilities.h"
#include "internal_api.h"
#include "public/public.h"

namespace ark::es2panda::lsp {
std::optional<ArenaVector<ir::AstNode *>> getImplementationLocationAtPosition(std::string filename, int position)
{
    Initializer &initializer = Initializer::GetInstance();

    auto context = initializer.CreateContext(filename.c_str(), ES2PANDA_STATE_CHECKED);
    auto ctx = reinterpret_cast<public_lib::Context *>(context);

    auto options = reinterpret_cast<public_lib::Context *>(context)->config->options;
    auto sourceFiles = options->ArkTSConfig()->Files();
    initializer.DestroyContext(context);

    if (options->GetExtension() != ScriptExtension::STS) {
        return std::nullopt;
    }

    // NOTE: Currently Ozerovs implementation returns single implementation location.
    // So this section should be updated after the implementation of vector returning
    // function.

    auto implementationList = ArenaVector<ir::AstNode *>(ctx->allocator->Adapter());
    ir::AstNode *implementation = GetImplementationAtPosition(context, (size_t)position);

    if (implementation != nullptr && IsValidImplementation(implementation)) {
        implementationList.push_back(implementation);
    }

    return implementationList;
}

}  // namespace ark::es2panda::lsp
