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

bool RestArgsLowering::PerformForModule(public_lib::Context *context, parser::Program *program)
{
    program->Ast()->TransformChildrenRecursively(
        [this, context](ir::AstNode *node) -> ir::AstNode * {
            if (node->IsCallExpression() && !IsRedirectingConstructorCall(node->AsCallExpression())) {
                return TransformCallExpressionWithRestArgs(node->AsCallExpression(), context);
            }
            return node;
        },
        Name());

    return true;
}

static ir::BlockExpression *CreateRestArgsBlockExpression(public_lib::Context *context,
                                                          ir::SpreadElement *spreadElement)
{
    auto *allocator = context->allocator;
    auto *parser = context->parser->AsETSParser();
    auto *checker = context->checker->AsETSChecker();

    ArenaVector<ir::Statement *> blockStatements(allocator->Adapter());
    std::stringstream loopCodeBuilder;

    auto arraySymbol = Gensym(allocator);
    auto iteratorSymbol = Gensym(allocator);

    auto elementType = checker->GetElementTypeOfArray(spreadElement->Argument()->TsType());
    auto *typeNode = allocator->New<ir::OpaqueTypeNode>(elementType, allocator);

    // Initialize array
    blockStatements.push_back(parser->CreateFormattedStatement("let @@I1 = new Array<@@T2>();", arraySymbol, typeNode));

    // Build for-of loop
    loopCodeBuilder << "for(let @@I1 of " + spreadElement->Argument()->DumpEtsSrc() + ") { @@I2.push(@@I3) }";
    ir::Statement *loopStatement =
        parser->CreateFormattedStatement(loopCodeBuilder.str(), iteratorSymbol, arraySymbol->Clone(allocator, nullptr),
                                         iteratorSymbol->Clone(allocator, nullptr));

    blockStatements.push_back(loopStatement);
    blockStatements.push_back(parser->CreateFormattedStatement("@@I1", arraySymbol->Clone(allocator, nullptr)));

    auto *blockExpr = util::NodeAllocator::ForceSetParent<ir::BlockExpression>(allocator, std::move(blockStatements));
    return blockExpr;
}

static ir::BlockExpression *ConvertSpreadToBlockExpression(public_lib::Context *context,
                                                           ir::SpreadElement *spreadElement)
{
    auto *blockExpression = CreateRestArgsBlockExpression(context, spreadElement);
    blockExpression->SetParent(spreadElement->Parent());
    blockExpression->SetRange(spreadElement->Range());

    for (auto *statement : blockExpression->Statements()) {
        SetSourceRangesRecursively(statement, spreadElement->Range());
    }

    return blockExpression;
}

static ir::Expression *CreateRestArgsArrayExpression(public_lib::Context *context, ir::CallExpression *callExpr,
                                                     checker::Signature *functionSignature)
{
    auto *allocator = context->allocator;
    auto *parser = context->parser->AsETSParser();

    // Handle single spread element case
    const bool hasSingleSpreadArg = callExpr->Arguments().size() - functionSignature->Params().size() == 1 &&
                                    callExpr->Arguments().back()->IsSpreadElement();
    if (hasSingleSpreadArg) {
        return ConvertSpreadToBlockExpression(context, callExpr->Arguments().back()->AsSpreadElement());
    }

    // Build rest arguments array
    std::stringstream restArgsBuilder;
    for (size_t i = functionSignature->Params().size(); i < callExpr->Arguments().size(); ++i) {
        restArgsBuilder << callExpr->Arguments()[i]->DumpEtsSrc();
        if (i != callExpr->Arguments().size() - 1) {
            restArgsBuilder << ", ";
        }
    }

    checker::Type *arrayType = functionSignature->RestVar()->TsType();
    if (arrayType->AsETSObjectType()->GetInstantiationMap().size() != 0) {
        arrayType = arrayType->AsETSObjectType()->GetInstantiationMap().begin()->second;
    }

    auto *elementType = arrayType->AsETSResizableArrayType()->ElementType();
    auto *typeNode = allocator->New<ir::OpaqueTypeNode>(elementType, allocator);

    return parser->CreateFormattedExpression("Array.of<@@T1>( " + restArgsBuilder.str() + ")", typeNode)
        ->AsCallExpression();
}

ir::CallExpression *RestArgsLowering::TransformCallExpressionWithRestArgs(ir::CallExpression *callExpr,
                                                                          public_lib::Context *context)
{
    auto *allocator = context->allocator;
    auto *varBinder = context->checker->VarBinder()->AsETSBinder();
    auto *typeChecker = context->checker->AsETSChecker();

    checker::Type *calleeType = callExpr->Callee()->TsType();
    if (calleeType == nullptr || calleeType->IsETSDynamicType() || calleeType->IsETSArrowType()) {
        return callExpr;
    }

    checker::Signature *functionSignature = callExpr->Signature();

    if (functionSignature->HasRestParameter() && !functionSignature->RestVar()->TsType()->IsETSArrayType()) {
        auto *restArgsArray = CreateRestArgsArrayExpression(context, callExpr, functionSignature);
        restArgsArray->AddAstNodeFlags(ir::AstNodeFlags::RECHECK);

        ArenaVector<ir::Expression *> transformedArgs(allocator->Adapter());
        for (size_t i = 0; i < functionSignature->Params().size(); ++i) {
            transformedArgs.push_back(callExpr->Arguments()[i]);
        }
        transformedArgs.push_back(restArgsArray);

        auto *newCallExpr = util::NodeAllocator::ForceSetParent<ir::CallExpression>(
            allocator, callExpr->Callee(), std::move(transformedArgs), nullptr, false);

        restArgsArray->SetParent(newCallExpr);
        newCallExpr->SetParent(callExpr->Parent());
        newCallExpr->AddModifier(callExpr->Modifiers());
        newCallExpr->AddBoxingUnboxingFlags(callExpr->GetBoxingUnboxingFlags());

        Recheck(varBinder, typeChecker, newCallExpr);
        return newCallExpr;
    }

    return callExpr;
}

}  // namespace ark::es2panda::compiler
