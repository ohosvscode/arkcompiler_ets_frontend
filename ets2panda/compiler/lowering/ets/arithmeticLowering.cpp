/**
 * Copyright (c) 2023-2024 Huawei Device Co., Ltd.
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

#include "arithmeticLowering.h"
#include <string_view>

#include "compiler/lowering/scopesInit/scopesInitPhase.h"
#include "checker/types/globalTypesHolder.h"
#include "compiler/lowering/util.h"

namespace ark::es2panda::compiler {

std::string_view ArithmeticLowering::Name() const
{
    return "Arithmetic";
}

bool CheckTypeRelation(checker::ETSChecker *checker, checker::Type *super, checker::Type *sub)
{
    return checker->Relation()->IsSupertypeOf(super, sub);
}

std::string GetUnboxingExpression(checker::Type *type)
{
    auto type_str = type->ToString();
    std::transform(type_str.begin(), type_str.end(), type_str.begin(), ::tolower);
    std::string expr;
    if (type_str == "boolean") {
        expr = "@@E1.unboxed()";
    } else {
        expr = "@@E1." + type_str + "Value()";
    }
    return expr;
}

std::string GetBoxingExpression(checker::Type *type)
{
    auto type_str = type->ToString();
    std::string expr = "new " + type_str + "(@@E1)";
    return expr;
}

bool IsGlobalBuiltIn(checker::Type *type, checker::ETSChecker *checker)
{
    if (!checker->CheckIfNumeric(type)) {
        return false;
    }
    return CheckTypeRelation(checker, type, checker->GetGlobalTypesHolder()->GlobalIntegerBuiltinType()) ||
           CheckTypeRelation(checker, type, checker->GetGlobalTypesHolder()->GlobalShortBuiltinType()) ||
           CheckTypeRelation(checker, type, checker->GetGlobalTypesHolder()->GlobalByteBuiltinType()) ||
           CheckTypeRelation(checker, type, checker->GetGlobalTypesHolder()->GlobalETSBooleanBuiltinType()) ||
           CheckTypeRelation(checker, type, checker->GetGlobalTypesHolder()->GlobalLongBuiltinType()) ||
           CheckTypeRelation(checker, type, checker->GetGlobalTypesHolder()->GlobalDoubleBuiltinType()) ||
           CheckTypeRelation(checker, type, checker->GetGlobalTypesHolder()->GlobalFloatBuiltinType());
}

bool CheckIfBoxedNode(ir::AstNode *ast, checker::ETSChecker *checker)
{
    return (ast != nullptr && ast->IsTyped() && ast->AsTyped()->TsType() != nullptr &&
            IsGlobalBuiltIn(ast->AsTyped()->TsType(), checker));
}

bool CheckIfBoxedNumericOperation(ir::AstNode *ast, checker::ETSChecker *checker)
{
    return IsGlobalBuiltIn(ast->AsBinaryExpression()->OperationType(), checker) &&
           !ast->AsBinaryExpression()->OperationType()->IsETSUnionType();
}

ir::Expression *UnboxNode(public_lib::Context *ctx, ir::Expression *node)
{
    auto *checker = ctx->checker->AsETSChecker();
    if (!CheckIfBoxedNode(node, checker)) {
        return node;
    }

    auto *parser = ctx->parser->AsETSParser();
    auto *binder = ctx->checker->VarBinder()->AsETSBinder();
    auto *parent = node->Parent();

    auto *unboxed = parser->CreateFormattedExpression(GetUnboxingExpression(node->AsTyped()->TsType()), node);
    unboxed->SetParent(parent);

    CheckLoweredNode(binder, checker, unboxed);
    return unboxed;
}

ir::Expression *BoxNode(public_lib::Context *ctx, ir::Expression *node)
{
    auto *parser = ctx->parser->AsETSParser();
    auto *checker = ctx->checker->AsETSChecker();
    auto *binder = checker->VarBinder()->AsETSBinder();
    auto *parent = node->Parent();

    auto expr = GetBoxingExpression(node->AsTyped()->TsType());

    node->SetTsType(nullptr);
    auto *boxed = parser->CreateFormattedExpression(expr, node);
    boxed->SetParent(parent);

    CheckLoweredNode(binder, checker, boxed);
    return boxed;
}

bool CheckIfLogicalExpr(ir::AstNode *ast)
{
    return ast != nullptr && ast->IsBinaryExpression() && ast->AsBinaryExpression()->IsLogicalExtended() &&
           ((ast->AsBinaryExpression()->OperatorType() == lexer::TokenType::PUNCTUATOR_LOGICAL_AND) ||
            (ast->AsBinaryExpression()->OperatorType() == lexer::TokenType::PUNCTUATOR_LOGICAL_OR));
}

bool CheckIfBitwiseExpr(ir::AstNode *ast)
{
    return ast != nullptr && ast->IsBinaryExpression() && ast->AsBinaryExpression()->IsBitwise() &&
           ((ast->AsBinaryExpression()->OperatorType() == lexer::TokenType::PUNCTUATOR_BITWISE_OR) ||
            (ast->AsBinaryExpression()->OperatorType() == lexer::TokenType::PUNCTUATOR_BITWISE_OR_EQUAL) ||
            (ast->AsBinaryExpression()->OperatorType() == lexer::TokenType::PUNCTUATOR_BITWISE_AND) ||
            (ast->AsBinaryExpression()->OperatorType() == lexer::TokenType::PUNCTUATOR_BITWISE_AND_EQUAL) ||
            (ast->AsBinaryExpression()->OperatorType() == lexer::TokenType::PUNCTUATOR_BITWISE_XOR) ||
            (ast->AsBinaryExpression()->OperatorType() == lexer::TokenType::PUNCTUATOR_BITWISE_XOR_EQUAL));
}

bool CheckIfCondExpr(ir::AstNode *ast)
{
    return ast != nullptr && ast->IsBinaryExpression() &&
           ((ast->AsBinaryExpression()->OperatorType() == lexer::TokenType::PUNCTUATOR_LESS_THAN) ||
            (ast->AsBinaryExpression()->OperatorType() == lexer::TokenType::PUNCTUATOR_LESS_THAN_EQUAL) ||
            (ast->AsBinaryExpression()->OperatorType() == lexer::TokenType::PUNCTUATOR_GREATER_THAN) ||
            (ast->AsBinaryExpression()->OperatorType() == lexer::TokenType::PUNCTUATOR_GREATER_THAN_EQUAL));
}

bool CheckIfBinExpr(ir::AstNode *ast)
{
    return (ast != nullptr && ast->IsBinaryExpression() &&
            ((ast->AsBinaryExpression()->OperatorType() == lexer::TokenType::PUNCTUATOR_LEFT_SHIFT) ||
             (ast->AsBinaryExpression()->OperatorType() == lexer::TokenType::PUNCTUATOR_UNSIGNED_RIGHT_SHIFT) ||
             (ast->AsBinaryExpression()->OperatorType() == lexer::TokenType::PUNCTUATOR_RIGHT_SHIFT) ||
             (ast->AsBinaryExpression()->OperatorType() == lexer::TokenType::PUNCTUATOR_EQUAL) ||
             (ast->AsBinaryExpression()->OperatorType() == lexer::TokenType::PUNCTUATOR_NOT_EQUAL)));
}

bool CheckIfArithmExpr(ir::AstNode *ast)
{
    return (ast != nullptr && ast->IsBinaryExpression() && ast->AsBinaryExpression()->IsArithmetic() &&
            ((ast->AsBinaryExpression()->OperatorType() == lexer::TokenType::PUNCTUATOR_PLUS) ||
             (ast->AsBinaryExpression()->OperatorType() == lexer::TokenType::PUNCTUATOR_MULTIPLY) ||
             (ast->AsBinaryExpression()->OperatorType() == lexer::TokenType::PUNCTUATOR_DIVIDE) ||
             (ast->AsBinaryExpression()->OperatorType() == lexer::TokenType::PUNCTUATOR_MOD) ||
             (ast->AsBinaryExpression()->OperatorType() == lexer::TokenType::PUNCTUATOR_MINUS)));
}

bool ArithmeticLowering::Perform(public_lib::Context *const ctx, parser::Program *const program)
{
    auto checker = ctx->checker->AsETSChecker();
    if (ctx->config->options->GetCompilationMode() == CompilationMode::GEN_STD_LIB) {
        for (auto &[_, ext_programs] : program->ExternalSources()) {
            (void)_;
            for (auto *extProg : ext_programs) {
                Perform(ctx, extProg);
            }
        }
    }

    program->Ast()->TransformChildrenRecursively(
        // CC-OFFNXT(G.FMT.14-CPP) project code style
        [ctx, checker](ir::AstNode *ast) -> ir::AstNode * {
            if ((CheckIfLogicalExpr(ast) || CheckIfBitwiseExpr(ast) || CheckIfBinExpr(ast) || CheckIfCondExpr(ast) ||
                 CheckIfArithmExpr(ast)) && CheckIfBoxedNumericOperation(ast, checker)) {
                ast->AsBinaryExpression()->SetLeft(UnboxNode(ctx, ast->AsBinaryExpression()->Left()));
                ast->AsBinaryExpression()->SetRight(UnboxNode(ctx, ast->AsBinaryExpression()->Right()));

                auto *const unboxedT = checker->MaybeUnboxInRelation(ast->AsBinaryExpression()->OperationType());
                ast->AsBinaryExpression()->SetOperationType(unboxedT);

                if (ast->AsExpression()->GetBoxingUnboxingFlags() & ir::BoxingUnboxingFlags::UNBOXING_FLAG) {
                    ast->RemoveBoxingUnboxingFlags(ast->GetBoxingUnboxingFlags());
                    ast->AsExpression()->SetTsType(unboxedT);
                    ast->AsBinaryExpression()->SetOperationType(unboxedT);
                    return ast;
                }

                if (CheckIfCondExpr(ast)) {
                    return ast;
                }
                return BoxNode(ctx, ast->AsExpression());
            }

            return ast;
        },
        Name());

    return true;
}

}  // namespace ark::es2panda::compiler
