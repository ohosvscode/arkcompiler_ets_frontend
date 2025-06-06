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

#include "gradualTypeNarrowing.h"

#include "checker/ETSchecker.h"
#include "es2panda.h"
#include "ir/astNode.h"
#include "ir/opaqueTypeNode.h"
#include "ir/typed.h"
#include "util/language.h"

namespace ark::es2panda::compiler {

bool GradualTypeNarrowing::IsETSCommonType(checker::Type *type)
{
    if (!type->IsETSObjectType()) {
        return true;
    }
    auto declNode = type->AsETSObjectType()->GetDeclNode();
    return declNode->IsClassDefinition() && declNode->AsClassDefinition()->Language() == Language::Id::ETS;
}

void GradualTypeNarrowing::NarrowGradualType(ir::AstNode *node)
{
    auto typedNode = node->AsTyped();
    if (typedNode->TsType() == nullptr || !typedNode->TsType()->IsGradualType()) {
        return;
    }
    auto underlyingType = typedNode->TsType()->GetUnderlyingType();
    if (IsETSCommonType(underlyingType)) {
        typedNode->SetTsType(underlyingType);
    } else {
        typedNode->SetTsType(checker_->GlobalETSAnyType());
    }
}

ir::AstNode *GradualTypeNarrowing::ProcessGradualTypeNode(ir::ETSTypeReference *node)
{
    auto type = node->GetType(checker_);
    if (!type->IsGradualType()) {
        return node;
    }

    // Only narrow explicit type annotation of gradual<T> to T or to Any
    if (!node->Part()->Name()->IsIdentifier() ||
        !(node->Part()->Name()->AsIdentifier()->Name() == compiler::Signatures::GRADUAL_TYPE_NAME)) {
        return node;
    }

    auto underlyingType = type->GetUnderlyingType();
    ir::AstNode *loweredNode = nullptr;
    if (IsETSCommonType(underlyingType)) {
        loweredNode = context_->AllocNode<ir::OpaqueTypeNode>(underlyingType, context_->Allocator());
    } else {
        loweredNode = context_->AllocNode<ir::OpaqueTypeNode>(checker_->GlobalETSAnyType(), context_->Allocator());
    }
    loweredNode->SetRange(node->Range());
    loweredNode->SetParent(node->Parent());
    loweredNode->Check(checker_);
    return loweredNode;
}

bool GradualTypeNarrowing::PerformForModule(public_lib::Context *ctx, parser::Program *program)
{
    context_ = ctx;
    checker_ = ctx->GetChecker()->AsETSChecker();

    program->Ast()->TransformChildrenRecursively(
        // CC-OFFNXT(G.FMT.14-CPP) project code style
        [this](ir::AstNode *ast) -> ir::AstNode * {
            if (ast->IsETSTypeReference()) {
                return ProcessGradualTypeNode(ast->AsETSTypeReference());
            }
            return ast;
        },
        Name());

    program->Ast()->IterateRecursively([this](ir::AstNode *ast) {
        if (ast->IsTyped()) {
            NarrowGradualType(ast);
        }
    });
    return true;
}
}  // namespace ark::es2panda::compiler