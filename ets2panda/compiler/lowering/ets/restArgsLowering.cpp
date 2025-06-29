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

#include "restArgsLowering.h"
#include "compiler/lowering/util.h"
#include "ir/astNode.h"
#include "ir/expression.h"
#include "ir/expressions/arrayExpression.h"
#include "util/es2pandaMacros.h"

#include <checker/ETSchecker.h>
#include <sstream>

namespace ark::es2panda::compiler {

using AstNodePtr = ir::AstNode *;

static bool ShouldProcessRestParameters(checker::Signature *signature, const ArenaVector<ir::Expression *> &arguments)
{
    return signature != nullptr && signature->HasRestParameter() && arguments.size() >= signature->Params().size() &&
           !signature->RestVar()->TsType()->IsETSTupleType();
}

static ir::Expression *CreateRestArgsFixedArray(public_lib::Context *context, ArenaVector<ir::Expression *> &arguments,
                                                checker::Signature *signature, ir::Expression *parent)
{
    auto *allocator = context->allocator;
    auto *parser = context->parser->AsETSParser();
    auto *checker = context->GetChecker()->AsETSChecker();
    std::size_t const argumentCount = arguments.size();
    std::size_t const parameterCount = signature->Params().size();
    const size_t extraArgs = argumentCount - parameterCount;
    ES2PANDA_ASSERT(argumentCount >= parameterCount);

    auto *arrayIdent = Gensym(allocator);
    checker::Type *arrayType = signature->RestVar()->TsType();
    auto *type = checker->AllocNode<ir::OpaqueTypeNode>(
        checker->GetApparentType(checker->GetElementTypeOfArray(arrayType)), allocator);
    if (extraArgs == 0) {
        auto expr = parser->CreateFormattedExpression("let @@I1 : FixedArray<@@T2> = []; @@I3", arrayIdent, type,
                                                      arrayIdent->Clone(allocator, nullptr));
        expr->SetParent(parent);
        return expr;
    }
    ArenaVector<ir::Expression *> elements(checker->Allocator()->Adapter());

    for (std::size_t i = parameterCount; i < argumentCount; ++i) {
        elements.emplace_back(arguments[i]);
    }
    auto *arrayExpression = checker->AllocNode<ir::ArrayExpression>(std::move(elements), checker->Allocator());
    auto loweringResult =
        parser->CreateFormattedExpression("let @@I1 : FixedArray<@@T2> = @@E3; @@I4", arrayIdent, type, arrayExpression,
                                          arrayIdent->Clone(allocator, nullptr));
    loweringResult->SetParent(parent);
    return loweringResult;
}

static ir::Expression *CreateRestArgsArray(public_lib::Context *context, ArenaVector<ir::Expression *> &arguments,
                                           checker::Signature *signature, ir::Expression *parent)
{
    checker::Type *arrayType = signature->RestVar()->TsType();
    if (arrayType->IsETSArrayType()) {
        return CreateRestArgsFixedArray(context, arguments, signature, parent);
    }
    ES2PANDA_ASSERT(arrayType->IsETSResizableArrayType());
    auto *allocator = context->allocator;
    auto *parser = context->parser->AsETSParser();
    auto *checker = context->GetChecker()->AsETSChecker();

    // Handle single spread element case
    const size_t extraArgs = arguments.size() - signature->Params().size();
    // Determine array type
    auto *type = checker->AllocNode<ir::OpaqueTypeNode>(checker->GetElementTypeOfArray(arrayType), allocator);
    if (extraArgs == 0) {
        return parser->CreateFormattedExpression("new Array<@@T1>(0)", type);
    }

    ArenaVector<ir::Expression *> copiedArguments(arguments.begin() + signature->Params().size(), arguments.end(),
                                                  allocator->Adapter());

    std::stringstream ss;
    auto *genSymIdent = Gensym(allocator);
    auto *genSymIdent2 = Gensym(allocator);
    // Was:
    // ss << "let @@I1 : FixedArray<@@T2> = @@E3;";
    // ss << "Array.from<@@T4>(@@I5);";
    // Now:
    // NOTE: refactor me!
    ss << "let @@I1 : FixedArray<@@T2> = @@E3;";
    ss << "let @@I4 : Array<@@T5> = new Array<@@T6>(@@I7.length);";
    ss << "for (let i = 0; i < @@I8.length; ++i) { @@I9[i] = @@I10[i]}";
    ss << "@@I11;";
    auto *arrayExpr = checker->AllocNode<ir::ArrayExpression>(std::move(copiedArguments), allocator);
    auto *loweringResult = parser->CreateFormattedExpression(
        ss.str(), genSymIdent, type->Clone(allocator, nullptr), arrayExpr, genSymIdent2, type,
        type->Clone(allocator, nullptr), genSymIdent->Clone(allocator, nullptr), genSymIdent->Clone(allocator, nullptr),
        genSymIdent2->Clone(allocator, nullptr), genSymIdent->Clone(allocator, nullptr),
        genSymIdent2->Clone(allocator, nullptr));
    return loweringResult;
}

static ir::CallExpression *RebuildCallExpression(public_lib::Context *context, ir::CallExpression *originalCall,
                                                 checker::Signature *signature, ir::Expression *restArgsArray)
{
    auto *allocator = context->allocator;
    auto *varbinder = context->GetChecker()->VarBinder()->AsETSBinder();
    ArenaVector<ir::Expression *> newArgs(allocator->Adapter());

    for (size_t i = 0; i < signature->Params().size(); ++i) {
        newArgs.push_back(originalCall->Arguments()[i]);
    }

    newArgs.push_back(restArgsArray);

    auto *newCall = util::NodeAllocator::ForceSetParent<ir::CallExpression>(allocator, originalCall->Callee(),
                                                                            std::move(newArgs), nullptr, false);

    restArgsArray->SetParent(newCall);
    newCall->SetParent(originalCall->Parent());
    newCall->AddModifier(originalCall->Modifiers());
    newCall->SetTypeParams(originalCall->TypeParams());
    newCall->AddAstNodeFlags(ir::AstNodeFlags::RESIZABLE_REST);

    auto *scope = NearestScope(newCall->Parent());
    auto bscope = varbinder::LexicalScope<varbinder::Scope>::Enter(varbinder, scope);
    CheckLoweredNode(context->GetChecker()->VarBinder()->AsETSBinder(), context->GetChecker()->AsETSChecker(), newCall);
    newCall->RemoveAstNodeFlags(ir::AstNodeFlags::RESIZABLE_REST);
    return newCall;
}

static ir::ETSNewClassInstanceExpression *RebuildNewClassInstanceExpression(
    public_lib::Context *context, ir::ETSNewClassInstanceExpression *originalCall, checker::Signature *signature,
    ir::Expression *restArgsArray)
{
    auto *allocator = context->allocator;
    ArenaVector<ir::Expression *> newArgs(allocator->Adapter());

    for (size_t i = 0; i < signature->Params().size(); ++i) {
        newArgs.push_back(originalCall->GetArguments()[i]);
    }

    newArgs.push_back(restArgsArray);

    auto *newCall = util::NodeAllocator::ForceSetParent<ir::ETSNewClassInstanceExpression>(
        allocator, originalCall->GetTypeRef()->Clone(allocator, nullptr)->AsETSTypeReference(), std::move(newArgs));

    restArgsArray->SetParent(newCall);
    newCall->SetParent(originalCall->Parent());
    newCall->AddModifier(originalCall->Modifiers());
    auto *scope = NearestScope(newCall->Parent());
    auto bscope =
        varbinder::LexicalScope<varbinder::Scope>::Enter(context->GetChecker()->VarBinder()->AsETSBinder(), scope);
    CheckLoweredNode(context->GetChecker()->VarBinder()->AsETSBinder(), context->GetChecker()->AsETSChecker(), newCall);
    return newCall;
}

ir::ETSNewClassInstanceExpression *RestArgsLowering::TransformCallConstructWithRestArgs(
    ir::ETSNewClassInstanceExpression *expr, public_lib::Context *context)
{
    checker::Signature *signature = expr->GetSignature();
    if (!ShouldProcessRestParameters(signature, expr->GetArguments())) {
        return expr;
    }

    auto *restArgsArray = CreateRestArgsArray(context, expr->GetArguments(), signature, expr);
    restArgsArray->AddAstNodeFlags(ir::AstNodeFlags::RESIZABLE_REST);

    return RebuildNewClassInstanceExpression(context, expr, signature, restArgsArray);
}

ir::CallExpression *RestArgsLowering::TransformCallExpressionWithRestArgs(ir::CallExpression *callExpr,
                                                                          public_lib::Context *context)
{
    checker::Type *calleeType = callExpr->Callee()->TsType();
    if (calleeType == nullptr || calleeType->IsETSArrowType() ||
        (callExpr->Callee()->IsMemberExpression() && callExpr->Callee()->AsMemberExpression()->PropVar() != nullptr &&
         callExpr->Callee()->AsMemberExpression()->PropVar()->HasFlag(varbinder::VariableFlags::DYNAMIC))) {
        return callExpr;
    }

    checker::Signature *signature = callExpr->Signature();
    if (!ShouldProcessRestParameters(signature, callExpr->Arguments())) {
        return callExpr;
    }

    auto *restArgsArray = CreateRestArgsArray(context, callExpr->Arguments(), signature, callExpr);
    restArgsArray->AddAstNodeFlags(ir::AstNodeFlags::RESIZABLE_REST);

    return RebuildCallExpression(context, callExpr, signature, restArgsArray);
}

bool RestArgsLowering::PerformForModule(public_lib::Context *ctx, parser::Program *program)
{
    program->Ast()->TransformChildrenRecursively(
        [this, ctx](ir::AstNode *node) -> AstNodePtr {
            if (node->IsCallExpression()) {
                return TransformCallExpressionWithRestArgs(node->AsCallExpression(), ctx);
            }
            if (node->IsETSNewClassInstanceExpression()) {
                return TransformCallConstructWithRestArgs(node->AsETSNewClassInstanceExpression(), ctx);
            }
            return node;
        },
        Name());
    return true;
}
}  // namespace ark::es2panda::compiler
