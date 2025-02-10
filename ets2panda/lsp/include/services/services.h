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

#ifndef ES2PANDA_LSP_INCLUDE_SERVICES_SERVICES_H
#define ES2PANDA_LSP_INCLUDE_SERVICES_SERVICES_H

#include "ir/astNode.h"
#include "cancellation_token.h"
#include "utils/arena_containers.h"
#include <optional>

namespace ark::es2panda::lsp {

// TODO: Replace with ozerovs implementation
struct ImplementationLocation {
    ir::AstNode *node;
};

std::optional<ArenaVector<ImplementationLocation>> getImplementationLocationAtPosition(
    std::string filename, int position, CancellationToken cancellationToken);

}  // namespace ark::es2panda::lsp

#endif
