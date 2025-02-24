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
#include "iostream"
#include "ir/statements/blockStatement.h"

namespace ark::es2panda::compiler::ast_verifier {

CheckResult OnlyHaveGettersAndSetters::operator()(const ir::AstNode *ast)
{
    if (!ast->IsMethodDefinition()) {
       // std::cout<<"aaaaaaaaaaaaa"<<std::endl;
        return {CheckDecision::CORRECT, CheckAction::CONTINUE};
    }
    auto const *const function = ast->AsMethodDefinition()->Value()->AsFunctionExpression()->Function();
    if (!function->IsGetter() && !function->IsSetter()) {
        //std::cout<<"AddCheckMessage"<<std::endl;
        AddCheckMessage("Have Interfaces With Properties.", *ast);
        return {CheckDecision::INCORRECT, CheckAction::CONTINUE};
    }
    //std::cout<<"IsMethodDefinition"<<std::endl;
    return {CheckDecision::CORRECT, CheckAction::CONTINUE};
}
}  // namespace ark::es2panda::compiler::ast_verifier
 