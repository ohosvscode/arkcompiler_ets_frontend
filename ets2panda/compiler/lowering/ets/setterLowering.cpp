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

#include "setterLowering.h"

#include "checker/ETSchecker.h"
#include "compiler/lowering/util.h"
#include "compiler/lowering/scopesInit/scopesInitPhase.h"
namespace ark::es2panda::compiler {

static ir::Expression *GetClone(ArenaAllocator *allocator, ir::Expression *node)
{
    return node == nullptr ? nullptr : node->Clone(allocator, nullptr)->AsExpression();
}

static std::string GetFormatPlaceholder(const ir::Expression *expr, const size_t counter)
{
    if (expr->IsIdentifier()) {
        return "@@I" + std::to_string(counter);
    }

    return "@@E" + std::to_string(counter);
}

static bool IsSetterCall(checker::ETSChecker *checker, ir::Expression *expr)
{
    if (!expr->IsMemberExpression()) {
        return false;
    }

    auto memberExpr = expr->AsMemberExpression();
    auto property = memberExpr->Property();
    ES2PANDA_ASSERT(property != nullptr);

    auto variable = property->Variable();
    if (!checker->IsVariableGetterSetter(variable) || variable->Declaration() == nullptr ||
        variable->Declaration()->Node() == nullptr) {
        return false;
    }

    auto propDeclNode = variable->Declaration()->Node();

    return propDeclNode->IsMethodDefinition() && propDeclNode->AsMethodDefinition()->Function()->IsSetter();
}

static ir::AstNode *TransformSetterCall(public_lib::Context *ctx, ir::AssignmentExpression *const assignmentExpression)
{
    auto *const allocator = ctx->Allocator();
    auto *parser = ctx->parser->AsETSParser();

    ES2PANDA_ASSERT(assignmentExpression->Left()->IsMemberExpression());
    auto memberExpr = assignmentExpression->Left()->AsMemberExpression();
    ir::Identifier *id1 = Gensym(allocator);
    std::string newAssignmentStatement = "const @@I1 = " + GetFormatPlaceholder(assignmentExpression->Right(), 2U) +
                                         ";(" + GetFormatPlaceholder(memberExpr->Object(), 3U) + "." +
                                         GetFormatPlaceholder(memberExpr->Property(), 4U) +
                                         ") = " + GetFormatPlaceholder(assignmentExpression->Right(), 5U) + "; @@I6;";

    auto formattedExpr = parser->CreateFormattedExpression(
        newAssignmentStatement, id1, assignmentExpression->Right(), memberExpr->Object(), memberExpr->Property(),
        GetClone(allocator, assignmentExpression->Right()), GetClone(allocator, id1));

    return formattedExpr;
}

using AstNodePtr = ir::AstNode *;

bool SetterLowering::PerformForModule(public_lib::Context *ctx, parser::Program *program)
{
    program->Ast()->TransformChildrenRecursively(
        [ctx](ir::AstNode *const node) -> AstNodePtr {
            // When a setter call appears in an expression where the value depends on another variable
            // such as in an assignment or a comparison, a getter call would required to retrieve that value.
            // With saving the value into a temporary variable, it can be avoided, so thats why this setter call
            // is transformed during this lowering step
            // Example:
            //  y = c.field = 10; -> Both the getter and the setter are required here
            // It will be transformed to -> y = ({const gensym%%_67 = 10; c.field = 10; gensym%%_67});
            if (!node->IsAssignmentExpression()) {
                return node;
            }

            auto assignmentExpr = node->AsAssignmentExpression();
            auto left = assignmentExpr->Left();
            auto *checker = ctx->GetChecker()->AsETSChecker();
            if (!IsSetterCall(checker, left)) {
                return node;
            }

            auto loweringResult = TransformSetterCall(ctx, assignmentExpr);
            loweringResult->SetParent(assignmentExpr->Parent());

            auto *const scope = NearestScope(assignmentExpr);
            auto expressionCtx = varbinder::LexicalScope<varbinder::Scope>::Enter(checker->VarBinder(), scope);
            InitScopesPhaseETS::RunExternalNode(loweringResult, checker->VarBinder());
            checker->VarBinder()->AsETSBinder()->ResolveReferencesForScopeWithContext(loweringResult, scope);

            checker::SavedCheckerContext scc {checker, checker::CheckerStatus::IGNORE_VISIBILITY,
                                              ContainingClass(assignmentExpr)};
            checker::ScopeContext sc {checker, scope};
            loweringResult->Check(checker);

            return loweringResult;
        },
        Name());

    return true;
}

}  // namespace ark::es2panda::compiler
