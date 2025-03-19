/*
 * Copyright (c) 2024-2025 Huawei Device Co., Ltd.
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

#include "restArgsLowering.h"
#include "compiler/lowering/util.h"

namespace ark::es2panda::compiler {
static bool IsRedirectingConstructorCall(ir::CallExpression *expr)
{
    return expr->Callee()->IsThisExpression() || expr->Callee()->IsSuperExpression();
}

bool RestArgsLowering::PerformForModule(public_lib::Context *ctx, parser::Program *program)
{
    program->Ast()->TransformChildrenRecursively(
        [this, ctx](ir::AstNode *node) -> ir::AstNode * {
            if (node->IsCallExpression() && !IsRedirectingConstructorCall(node->AsCallExpression())) {
                return UpdateCallExpression(node->AsCallExpression(), ctx);
            }

            return node;
        },
        Name());

    return true;
}

static ir::ETSNewClassInstanceExpression *CreateConstructorCall(public_lib::Context *ctx, ir::CallExpression *callExpr,
                                                                checker::Signature *sig)
{
    auto *allocator = ctx->allocator;
    auto *parser = ctx->parser->AsETSParser();

    auto args = ArenaVector<ir::Expression *>(allocator->Adapter());
    for (size_t i = sig->Params().size(); i < callExpr->Arguments().size(); ++i) {
        args.push_back(callExpr->Arguments()[i]);
    }
    checker::Type *arrayType = nullptr;
    if (sig->RestVar()->TsType()->AsETSObjectType()->GetInstantiationMap().size() != 0) {
        arrayType = sig->RestVar()->TsType()->AsETSObjectType()->GetInstantiationMap().begin()->second;
    } else {
        arrayType = sig->RestVar()->TsType();
    }
    auto elementType = arrayType->AsETSObjectType()->TypeArguments()[0];;
    auto *type = allocator->New<ir::OpaqueTypeNode>(elementType, allocator);
    auto *typeReference = parser->CreateFormattedExpression("Array<@@T1>()", type);
    auto newExpr = util::NodeAllocator::ForceSetParent<ir::ETSNewClassInstanceExpression>(allocator, typeReference,
                                                                                          std::move(args));
    typeReference->SetParent(newExpr);
    return newExpr;
}

static checker::ETSFunctionType *getFunctionType(checker::Type *type) {
    if(type->IsETSExtensionFuncHelperType()) {
        return type->AsETSExtensionFuncHelperType()->ExtensionMethodType();
    }
    return type->AsETSFunctionType();
}

ir::CallExpression *RestArgsLowering::UpdateCallExpression([[maybe_unused]] ir::CallExpression *callExpr,
                                                           [[maybe_unused]] public_lib::Context *ctx)
{
    auto *allocator = ctx->allocator;
    auto *varBinder = ctx->checker->VarBinder()->AsETSBinder();
    auto *checker = ctx->checker->AsETSChecker();

    auto callee = callExpr->Callee()->TsType();
    if (callee->IsETSDynamicType()) {
        return callExpr;
    }

    auto *sig = getFunctionType(callExpr->Callee()->TsType())->CallSignaturesOfMethodOrArrow()[0];
    if (sig->HasRestParameter() && !sig->RestVar()->TsType()->IsETSArrayType()) {
        auto newExpr = CreateConstructorCall(ctx, callExpr, sig);
        newExpr->AddAstNodeFlags(ir::AstNodeFlags::RECHECK);
        auto args = ArenaVector<ir::Expression *>(allocator->Adapter());
        for (size_t i = 0; i < sig->Params().size(); ++i) {
            args.push_back(callExpr->Arguments()[i]);
        }
        args.push_back(newExpr);
        auto newCall = util::NodeAllocator::ForceSetParent<ir::CallExpression>(allocator, callExpr->Callee(),
                                                                               std::move(args), nullptr, false);
        newExpr->SetParent(newCall);
        newCall->SetParent(callExpr->Parent());
        newCall->AddModifier(callExpr->Modifiers());
        newCall->AddBoxingUnboxingFlags(callExpr->GetBoxingUnboxingFlags());
        Recheck(varBinder, checker, newCall);
        return newCall;
    }

    return callExpr;
}

}  // namespace ark::es2panda::compiler
