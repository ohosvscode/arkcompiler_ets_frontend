/*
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

#include "onlyHaveGettersAndSetters.h"
#include "ir/ts/tsInterfaceBody.h"
#include "ir/base/methodDefinition.h"
#include "ir/base/scriptFunction.h"

namespace ark::es2panda::compiler::ast_verifier {

CheckResult OnlyHaveGettersAndSetters::operator()(const ir::AstNode *ast)
{
    if (!ast->IsTSInterfaceBody()) {
        return {CheckDecision::CORRECT, CheckAction::CONTINUE};
    }
    auto interface = ast->AsTSInterfaceBody();
    if (interface->Body().empty()) {
        return {CheckDecision::CORRECT, CheckAction::CONTINUE};
    }
    for (const auto &prop : interface->Body()) {
        if (prop->IsMethodDefinition()) {
            auto funtcion = prop->AsMethodDefinition()->Function();
            if (funtcion->IsGetter() || funtcion->IsSetter()) {
                continue;
            }
        }
        AddCheckMessage("Have Interfaces With Properties.", *ast);
        return {CheckDecision::INCORRECT, CheckAction::CONTINUE};
    }
    return {CheckDecision::CORRECT, CheckAction::CONTINUE};
}

}  // namespace ark::es2panda::compiler::ast_verifier
