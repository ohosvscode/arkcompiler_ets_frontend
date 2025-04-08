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

#include "checkInterfaceObjectType.h"
#include "checker/types/ets/etsObjectType.h"
#include "checker/types/type.h"
#include "ir/expressions/objectExpression.h"

namespace ark::es2panda::compiler::ast_verifier {

CheckResult CheckInterfaceObjectType::operator()(const ir::AstNode *ast)
{
    if (!ast->IsObjectExpression()) {
        return {CheckDecision::CORRECT, CheckAction::CONTINUE};
    }
    auto tsType = ast->AsObjectExpression()->TsType();
    if ((tsType != nullptr) && tsType->IsETSObjectType()) {
        auto objectType = tsType->AsETSObjectType();
        if (objectType->HasObjectFlag(checker::ETSObjectFlags::DYNAMIC)) {
            return {CheckDecision::CORRECT, CheckAction::CONTINUE};
        }
        if (objectType->HasObjectFlag(checker::ETSObjectFlags::INTERFACE) ||
            objectType->HasObjectFlag(checker::ETSObjectFlags::ABSTRACT)) {
            AddCheckMessage("There is no object literal of interface type after Lowerings", *ast);
            return {CheckDecision::INCORRECT, CheckAction::CONTINUE};
        }
    }
    return {CheckDecision::CORRECT, CheckAction::CONTINUE};
}

}  // namespace ark::es2panda::compiler::ast_verifier
