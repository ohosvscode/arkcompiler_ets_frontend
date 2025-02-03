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
#include "internal_api.h"
#include "public/public.h"

namespace ark::es2panda::lsp {
std::optional<ArenaVector<ImplementationLocation>> getImplementationLocationAtPosition(
    std::string filename, int position, CancellationToken cancellationToken)
{
    Initializer &initializer = Initializer::GetInstance();

    auto context = initializer.CreateContext(filename.c_str(), ES2PANDA_STATE_CHECKED);
    auto ctx = reinterpret_cast<public_lib::Context *>(context);

    auto options = reinterpret_cast<public_lib::Context *>(context)->config->options;
    auto sourceFiles = options->ArkTSConfig()->Files();
    initializer.DestroyContext(context);

    (void)position;
    (void)cancellationToken;

    if (options->GetExtension() != ScriptExtension::STS /* or ETS*/) {

        return std::nullopt;
    }

    auto result = ArenaVector<ImplementationLocation>(ctx->allocator->Adapter());
    // TODO: ImplementationLocations // BLOCKED by RU team task: #21370
    // return implementationLocations?.filter(location.node);
    // auto implementation = GetImplementationAtPosition(context,(size_t)position);
    return result;
}

}  // namespace ark::es2panda::lsp
