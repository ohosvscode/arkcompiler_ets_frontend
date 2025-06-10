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

#include "overloadMappingLoweing.h"
#include "checker/ETSchecker.h"
#include "compiler/lowering/util.h"

namespace ark::es2panda::compiler {

std::string_view OverloadMappingLowering::Name() const
{
    return "OverloadMappingLowering";
}

static ir::CallExpression *MethodMapping(public_lib::Context *ctx, ir::CallExpression *callExpression)
{
    auto *checker = ctx->GetChecker()->AsETSChecker();

    auto *signature = callExpression->Signature();
    ES2PANDA_ASSERT(signature->OwnerVar()->Declaration()->Node()->IsMethodDefinition());
    auto *methodDef = signature->OwnerVar()->Declaration()->Node()->AsMethodDefinition();
    auto oldReturnType = callExpression->TsType();

    ES2PANDA_ASSERT(callExpression->Callee()->IsMemberExpression())
    ir::AstNode *callee = callExpression->Callee()->AsMemberExpression();
    while (callee->IsMemberExpression() && callee->AsMemberExpression()->Property()->IsMemberExpression()) {
        callee = callee->AsMemberExpression()->Property()->AsMemberExpression()->Property();
    }
    auto *ident = callee->AsMemberExpression()->Property()->AsIdentifier();
    ident->SetName(methodDef->Key()->AsIdentifier()->Name());
    Recheck(ctx->phaseManager, checker->VarBinder()->AsETSBinder(), checker, callExpression);
    // TODO modifier error
    if (!checker->Relation()->IsIdenticalTo(callExpression->TsType(), oldReturnType)) {
        checker->LogError(diagnostic::OVERLOAD_NAME_MUST_BE_IDENTIFIER, {},callExpression->Start());
    }
    return callExpression;
}

bool OverloadMappingLowering::PerformForModule(public_lib::Context *ctx, parser::Program *program)
{
    program->Ast()->TransformChildrenRecursively(
        // CC-OFFNXT(G.FMT.14-CPP) project code style
        [ctx](ir::AstNode *const node) -> ir::AstNode * {
            if (node->IsCallExpression() && node->AsCallExpression()->Callee()->TsType() != nullptr && 
                node->AsCallExpression()->Callee()->TsType()->AsETSFunctionType()->IsOverloadDefinition()) {
                return MethodMapping(ctx, node->AsCallExpression());
            }
            return node;
        },
        Name());

    return true;
}

}  // namespace ark::es2panda::compiler
