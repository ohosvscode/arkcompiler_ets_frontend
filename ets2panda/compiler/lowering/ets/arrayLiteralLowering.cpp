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

#include "arrayLiteralLowering.h"
#include <sstream>
#include <utility>
#include <vector>

#include "compiler/lowering/util.h"
#include "ir/expressions/literals/numberLiteral.h"
#include "lexer/token/number.h"
#include "util/es2pandaMacros.h"
#include "checker/ETSchecker.h"
#include "utils/arena_containers.h"

namespace ark::es2panda::compiler {

using AstNodePtr = ir::AstNode *;

std::string_view ArrayLiteralLowering::Name() const
{
    return "ArrayLiteralLowering";
}

checker::Type *ArrayLiteralLowering::GetArrayElementType(checker::ETSResizableArrayType *arrayType)
{
    return checker_->MaybeBoxType(arrayType->ElementType());
}

ir::AstNode *ArrayLiteralLowering::TryTransformLiteralArrayToRefArray(ir::ArrayExpression *literalArray)
{
    auto literalArrayType =
        literalArray->TsType() != nullptr ? literalArray->TsType() : literalArray->GetPreferredType();
    if (literalArrayType->IsETSArrayType() || literalArrayType->IsETSTupleType()) {
        return literalArray;
    }
    auto *arrayType = GetArrayElementType(literalArrayType->AsETSResizableArrayType());
    std::vector<ir::AstNode *> newStmts;
    std::stringstream ss;
    auto *genSymIdent = Gensym(Allocator());
    auto *type = checker_->AllocNode<ir::OpaqueTypeNode>(arrayType, Allocator());
    ss << "let @@I1 : FixedArray<@@T2> = @@E3;";
    ss << "Array.from<@@T4>(@@I5);";
    newStmts.emplace_back(genSymIdent);
    newStmts.emplace_back(type);
    literalArray->SetTsType(nullptr);
    newStmts.emplace_back(literalArray);
    newStmts.emplace_back(type->Clone(Allocator(), nullptr));
    newStmts.emplace_back(genSymIdent->Clone(Allocator(), nullptr));

    auto *parent = literalArray->Parent();
    auto *loweringResult = parser_->CreateFormattedExpression(ss.str(), newStmts);
    loweringResult->SetRange(literalArray->Range());
    loweringResult->SetParent(parent);

    auto *scope = NearestScope(loweringResult->Parent());
    auto bscope = varbinder::LexicalScope<varbinder::Scope>::Enter(varbinder_, scope);
    CheckLoweredNode(varbinder_, checker_, loweringResult);
    return loweringResult;
}

ir::AstNode *ArrayLiteralLowering::TryTransformNewArrayExprToRefArray(ir::ETSNewArrayInstanceExpression *newExpr)
{
    if (newExpr->TsType()->IsETSArrayType()) {
        return newExpr;
    }
    ES2PANDA_ASSERT(newExpr->TsType()->IsETSResizableArrayType());

    auto *arrayType = GetArrayElementType(newExpr->TsType()->AsETSResizableArrayType());
    std::vector<ir::AstNode *> newStmts;
    auto *genSymIdent = Gensym(Allocator());
    auto *indexSymbol = Gensym(Allocator());
    auto *lengthSymbol = Gensym(Allocator());
    std::stringstream ss;
    ss << "let @@I1 = new Array<@@T2>(@@E3);";
    auto *type = checker_->AllocNode<ir::OpaqueTypeNode>(arrayType, Allocator());
    auto *dimension = newExpr->Dimension()->Clone(Allocator(), nullptr);
    newStmts.emplace_back(genSymIdent);
    newStmts.emplace_back(type);
    newStmts.emplace_back(dimension);
    if (!arrayType->IsETSUnionType()) {
        ss << "let @@I4 : int = @@I5.length as int;";
        newStmts.emplace_back(lengthSymbol);
        newStmts.emplace_back(genSymIdent->Clone(Allocator(), nullptr));
        ss << "for (let @@I6 = 0; @@I7 < @@E8; @@I9++) {";
        newStmts.emplace_back(indexSymbol);
        newStmts.emplace_back(indexSymbol->Clone(Allocator(), nullptr));
        newStmts.emplace_back(lengthSymbol->Clone(Allocator(), nullptr));
        newStmts.emplace_back(indexSymbol->Clone(Allocator(), nullptr));
        ss << "@@I10[@@I11] = new @@T12() }";
        newStmts.emplace_back(genSymIdent->Clone(Allocator(), nullptr));
        newStmts.emplace_back(indexSymbol->Clone(Allocator(), nullptr));
        newStmts.emplace_back(type->Clone(Allocator(), nullptr));
        ss << "@@I13;";
    } else {
        ss << "@@I4;";
    }

    newStmts.emplace_back(genSymIdent->Clone(Allocator(), nullptr));

    auto *loweringResult = parser_->CreateFormattedExpression(ss.str(), newStmts);
    loweringResult->SetRange(newExpr->Range());
    loweringResult->SetParent(newExpr->Parent());
    auto *scope = NearestScope(loweringResult->Parent());
    auto bscope = varbinder::LexicalScope<varbinder::Scope>::Enter(varbinder_, scope);
    CheckLoweredNode(varbinder_, checker_, loweringResult);
    return loweringResult;
}

ir::Statement *ArrayLiteralLowering::CreateNestedArrayCreationStatement(ArenaVector<ir::Identifier *> identDims,
                                                                        size_t currentDim, checker::Type *type,
                                                                        ir::Expression *expr)
{
    auto *genSymIdent = Gensym(Allocator());
    auto *lastDimIdent = identDims[currentDim - 1];
    auto *currentDimIdent = identDims[currentDim];
    auto *arrayType = GetArrayElementType(type->AsETSResizableArrayType());
    auto typeNode = checker_->AllocNode<ir::OpaqueTypeNode>(arrayType, Allocator());
    auto arrayAccessExpr = checker_->AllocNode<ir::MemberExpression>(
        expr->Clone(Allocator(), nullptr)->AsExpression(), genSymIdent->Clone(Allocator(), nullptr),
        ir::MemberExpressionKind::ELEMENT_ACCESS, true, false);

    std::string creationTemplate = "for (let @@I1 = 0; @@I2 < @@I3; @@I4++) { @@E5 = new Array<@@T6>(@@E7) }";
    ir::Statement *forUpdateStmt = parser_->CreateFormattedStatement(
        creationTemplate, genSymIdent, genSymIdent->Clone(Allocator(), nullptr),
        lastDimIdent->Clone(Allocator(), nullptr), genSymIdent->Clone(Allocator(), nullptr), arrayAccessExpr, typeNode,
        currentDimIdent->Clone(Allocator(), nullptr));
    if (identDims.size() > currentDim + 1) {
        auto consequentStmt = CreateNestedArrayCreationStatement(identDims, currentDim + 1, arrayType, arrayAccessExpr);
        forUpdateStmt->AsForUpdateStatement()->Body()->AsBlockStatement()->AddStatement(consequentStmt);
    }
    return forUpdateStmt;
}

ArenaVector<ir::Identifier *> ArrayLiteralLowering::TransformDimVectorToIdentVector(
    ArenaVector<ir::Expression *> &dimVector, ArenaVector<ir::Statement *> &stmts)
{
    std::vector<ir::AstNode *> statements;
    ArenaVector<ir::Identifier *> idents(Allocator()->Adapter());
    auto addNode = [&statements](ir::AstNode *node) -> int {
        statements.emplace_back(node);
        return statements.size();
    };

    std::stringstream ss;
    for (size_t i = 0; i < dimVector.size(); ++i) {
        idents.emplace_back(Gensym(Allocator()));
        ss << "let @@I" << addNode(idents[i]) << " = @@E" << addNode(dimVector[i]->Clone(Allocator(), nullptr)) << ";";
    }
    auto parsedStatement = parser_->CreateFormattedStatements(ss.str(), statements);
    stmts.insert(stmts.end(), parsedStatement.begin(), parsedStatement.end());
    return idents;
}

ir::AstNode *ArrayLiteralLowering::TryTransformNewMultiDimArrayToRefArray(
    ir::ETSNewMultiDimArrayInstanceExpression *newExpr)
{
    if (newExpr->TsType()->IsETSArrayType()) {
        return newExpr;
    }
    ES2PANDA_ASSERT(newExpr->TsType()->IsETSResizableArrayType());
    ArenaVector<ir::Statement *> statements(Allocator()->Adapter());
    // Create outer forloop
    auto arrayType = GetArrayElementType(newExpr->TsType()->AsETSResizableArrayType());
    auto *type = checker_->AllocNode<ir::OpaqueTypeNode>(arrayType, Allocator());
    auto *genSymIdent = Gensym(Allocator());
    std::string newArray = "let @@I1 = new Array<@@T2>(@@I3)";
    auto idents = TransformDimVectorToIdentVector(newExpr->Dimensions(), statements);
    auto newArraystatement =
        parser_->CreateFormattedStatements(newArray, genSymIdent, type, idents[0]->Clone(Allocator(), nullptr));
    auto nestedArrayCreationStmt = CreateNestedArrayCreationStatement(idents, 1, arrayType, genSymIdent);
    auto returnStmt = parser_->CreateFormattedStatement("@@I1", genSymIdent->Clone(Allocator(), nullptr));
    statements.insert(statements.end(), newArraystatement.begin(), newArraystatement.end());
    statements.push_back(nestedArrayCreationStmt);
    statements.push_back(returnStmt);
    auto loweringResult = checker_->AllocNode<ir::BlockExpression>(std::move(statements));
    loweringResult->SetRange(newExpr->Range());
    loweringResult->SetParent(newExpr->Parent());
    auto *scope = NearestScope(loweringResult->Parent());
    auto bscope = varbinder::LexicalScope<varbinder::Scope>::Enter(varbinder_, scope);
    CheckLoweredNode(varbinder_, checker_, loweringResult);
    return loweringResult;
}

bool ArrayLiteralLowering::PerformForModule(public_lib::Context *ctx, parser::Program *program)
{
    parser_ = ctx->parser->AsETSParser();
    varbinder_ = ctx->parserProgram->VarBinder()->AsETSBinder();
    checker_ = ctx->checker->AsETSChecker();
    program->Ast()->TransformChildrenRecursively(
        [this](ir::AstNode *ast) -> AstNodePtr {
            if (ast->IsArrayExpression()) {
                return TryTransformLiteralArrayToRefArray(ast->AsArrayExpression());
            }
            if (ast->IsETSNewArrayInstanceExpression()) {
                return TryTransformNewArrayExprToRefArray(ast->AsETSNewArrayInstanceExpression());
            }
            if (ast->IsETSNewMultiDimArrayInstanceExpression()) {
                return TryTransformNewMultiDimArrayToRefArray(ast->AsETSNewMultiDimArrayInstanceExpression());
            }
            return ast;
        },
        Name());

    return true;
}

ArenaAllocator *ArrayLiteralLowering::Allocator()
{
    return checker_->Allocator();
}

}  // namespace ark::es2panda::compiler