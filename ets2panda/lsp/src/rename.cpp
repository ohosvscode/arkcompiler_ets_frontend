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

#include "rename.h"
#include "internal_api.h"
#include "checker/types/type.h"
#include "ir/astNode.h"
#include "public/es2panda_lib.h"
#include "parser/program/program.h"
#include "public/public.h"

using ark::es2panda::public_lib::Context;

namespace ark::es2panda::lsp {
    RenameInfo getRenameInfo(es2panda_Context *context, size_t pos){
        auto checker = reinterpret_cast<Context *>(context)->checker->AsETSChecker();
        auto program = reinterpret_cast<Context *>(context)->program;

        const node = getAdjustedRenameLocation(getTouchingPropertyName(context, pos));
        if(nodeIsEligibleForRename(node)){
            const renameInfo = getRenameInfoForNode(node, checker, context, program);
            if(renameInfo){
                return renameInfo;
            }
        }
        return getRenameInfoError("You cannot rename this element");
    }

    RenameInfoFailure getRenameInfoError(const std::string& message){
        RenameInfoFailure error = {false, message};
        return error;
    }

    RenameInfoSuccess getRenameInfoSuccess(){
    }
}