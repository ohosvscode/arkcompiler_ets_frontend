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

#include "services.h"
#include "utils/arena_containers.h"
#include "internal_api.h"
#include "public/public.h"

namespace ark::es2panda::lsp {
ArenaVector<ImplementationLocation> getImplementationLocationAtPosition(std::string filename, int position,
                                                                        CancellationToken cancellationToken)
{
    const char *filename_c = filename.c_str();
    Initializer &initializer = Initializer::GetInstance();

    auto context = initializer.CreateContext(filename_c, ES2PANDA_STATE_CHECKED);
    auto options = reinterpret_cast<public_lib::Context *>(context)->config->options;
    auto sourceFiles = options->ArkTSConfig()->Files();
    initializer.DestroyContext(context);

    if (options->GetExtension() != ScriptExtension::STS) {
        // return implementationLocations?.filter(location.node);
        // TODO: ImplementationLocations // BLOCKED by RU team task: #21370
    }

    (void)position;
    (void)cancellationToken;

    ArenaVector<ImplementationLocation> result;
    return result;
}

}  // namespace ark::es2panda::lsp
