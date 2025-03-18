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

#include "checkForOfStatement.h"
// #include "ir/statements/forOfStatement.h"
// #include "checker/types/ets/etsUnionType.h"
#include "parser/ETSparser.h"
#include "compiler/lowering/util.h"
#include "compiler/lowering/scopesInit/scopesInitPhase.h"
#include "checker/ETSchecker.h"
#include "util/options.h"

namespace ark::es2panda::compiler::ast_verifier {

CheckResult CheckForOfStatement::operator()(const ark::es2panda::ir::AstNode *ast)
{
    auto hasIterator = [](checker::Type const *const exprType) -> bool {
        return exprType != nullptr &&
               ((exprType->IsETSObjectType() && !exprType->IsETSStringType()) || exprType->IsETSTypeParameter());
    };
    if (ast->IsForOfStatement()) {
        if (auto const *const exprType = ast->AsForOfStatement()->Right()->TsType();
            hasIterator(exprType) || (exprType != nullptr && exprType->IsETSUnionType() &&
                                      exprType->AsETSUnionType()->AllOfConstituentTypes(hasIterator))) {
            AddCheckMessage("Ast_Verifier checks For Of Statement", *ast);
            return {CheckDecision::INCORRECT, CheckAction::CONTINUE};
        }
    }
    return {CheckDecision::CORRECT, CheckAction::CONTINUE};
}

}  // namespace ark::es2panda::compiler::ast_verifier
