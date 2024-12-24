/**
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "api.h"
#include <cstddef>
#include <cstring>

#include "ir/astNode.h"
#include "parser/context/parserContext.h"
#include "public/public.h"
#include "public/es2panda_lib.h"
#include "varbinder/varbinder.h"

namespace ark::es2panda::lsp {

ir::AstNode *GetTouchingToken(es2panda_Context *context, size_t pos, bool FlagFindFirstMatch)
{
    auto ctx = reinterpret_cast<public_lib::Context *>(context);
    auto ast = reinterpret_cast<ir::AstNode *>(ctx->parserProgram->Ast());
    auto CheckFunc = [&pos](ir::AstNode *ast) { return pos >= ast->Start().index && pos < ast->End().index; };
    auto found = ast->FindChild(CheckFunc);
    while (found && !FlagFindFirstMatch) {
        auto *nested_found = found->FindChild(CheckFunc);
        if (nested_found == nullptr) {
            break;
        }
        found = nested_found;
    }
    return found;
}

extern "C" DefinitionInfo *GetDefinitionAtPositionImpl([[maybe_unused]] char const *fileName,
                                                       [[maybe_unused]] size_t position)
{
    return nullptr;
}

extern "C" DefinitionInfo *GetDefinitionAtPosition(char const *fileName, size_t position)
{
    return GetDefinitionAtPositionImpl(fileName, position);
}

LSPAPI lsp_impl = {
    GetDefinitionAtPosition,
};
}  // namespace ark::es2panda::lsp

LSPAPI const *lspApi_GetImpl()
{
    return &ark::es2panda::lsp::lsp_impl;
}
