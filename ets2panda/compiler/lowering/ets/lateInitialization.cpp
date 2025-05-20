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

#include "lateInitialization.h"
#include "compiler/lowering/util.h"
#include "ir/ets/etsUnionType.h"
#include "checker/ETSchecker.h"

namespace ark::es2panda::compiler {

ir::ClassProperty *TransformerClassProperty(public_lib::Context *ctx, ir::ClassProperty *property)
{
    auto checker = ctx->checker->AsETSChecker();
    auto allocator = ctx->allocator;
    if (property->TsType()->IsETSPrimitiveType()) {
        return property;
    }
    property->SetTypeAnnotation(util::NodeAllocator::ForceSetParent<ir::ETSUnionType>(
        allocator,
        ArenaVector<ir::TypeNode *>({property->TypeAnnotation(), allocator->New<ir::ETSUndefinedType>(allocator)},
                                    allocator->Adapter()),
        allocator));
    property->TypeAnnotation()->SetParent(property);

    ArenaVector<checker::Type *> annotationTypes(allocator->Adapter());
    for (auto type : property->TypeAnnotation()->AsETSUnionType()->Types()) {
        if (type->IsETSUndefinedType()) {
            type->SetTsType(checker->GlobalETSUndefinedType());
        }
        annotationTypes.push_back(type->TsType());
    }

    auto *annotationType = checker->CreateETSUnionType(std::move(annotationTypes));
    property->SetTsType(annotationType);
    property->TypeAnnotation()->SetTsType(annotationType);
    property->Key()->Variable()->SetTsType(annotationType);
    return property;
}

static ir::AstNode *TransformerMemberExpression(ir::MemberExpression *memberExpr, public_lib::Context *ctx)
{
    auto checker = ctx->checker->AsETSChecker();
    auto varbinder = ctx->checker->VarBinder()->AsETSBinder();
    auto propertyType = memberExpr->Property()->Variable()->TsType();
    memberExpr->SetTsType(propertyType);
    if (propertyType->IsETSPrimitiveType()) {
        return memberExpr;
    }
    auto parent = memberExpr->Parent();
    if (parent->IsAssignmentExpression() && parent->AsAssignmentExpression()->Left() == memberExpr &&
        parent->AsAssignmentExpression()->OperatorType() == lexer::TokenType::PUNCTUATOR_SUBSTITUTION) {
        memberExpr->SetTsType(checker->MaybeBoxType(memberExpr->TsType()));
        parent->AsAssignmentExpression()->SetTsType(checker->MaybeBoxType(memberExpr->TsType()));
        return memberExpr;
    }
    auto res = ctx->AllocNode<ir::TSNonNullExpression>(memberExpr);
    res->SetParent(parent);
    auto scope = varbinder::LexicalScope<varbinder::Scope>::Enter(varbinder, NearestScope(res));
    CheckLoweredNode(varbinder, checker, res);
    return res;
}

bool LateInitializationConvert::PerformForModule(public_lib::Context *ctx, parser::Program *program)
{
    program->Ast()->TransformChildrenRecursively(
        [ctx](ir::AstNode *node) -> ir::AstNode * {
            if (node->IsClassProperty() && node->IsDefinite()) {
                return TransformerClassProperty(ctx, node->AsClassProperty());
            }
            return node;
        },
        Name());

    program->Ast()->TransformChildrenRecursively(
        [ctx](ir::AstNode *node) -> ir::AstNode * {
            if (node->IsMemberExpression()) {
                auto property = node->AsMemberExpression()->Property();
                if (property->IsIdentifier() && property->AsIdentifier()->Variable() != nullptr &&
                    property->AsIdentifier()->Variable()->Declaration() != nullptr &&
                    property->AsIdentifier()->Variable()->Declaration()->Node() != nullptr &&
                    property->AsIdentifier()->Variable()->Declaration()->Node()->IsClassProperty() &&
                    property->AsIdentifier()->Variable()->Declaration()->Node()->IsDefinite()) {
                    return TransformerMemberExpression(node->AsMemberExpression(), ctx);
                }
            }
            return node;
        },
        Name());

    return true;
}
}  // namespace ark::es2panda::compiler
