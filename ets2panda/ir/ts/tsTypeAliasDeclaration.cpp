/**
 * Copyright (c) 2021-2024 Huawei Device Co., Ltd.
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

#include "tsTypeAliasDeclaration.h"

#include "checker/TSchecker.h"
#include "compiler/core/ETSGen.h"
#include "compiler/core/pandagen.h"
#include "ir/astDump.h"
#include "ir/srcDump.h"
#include "ir/typeNode.h"
#include "ir/base/decorator.h"
#include "ir/expressions/identifier.h"
#include "ir/ts/tsTypeParameter.h"
#include "ir/ts/tsTypeParameterDeclaration.h"

namespace ark::es2panda::ir {
void TSTypeAliasDeclaration::TransformChildren(const NodeTransformer &cb, std::string_view transformationName)
{
    for (auto *&it : VectorIterationGuard(decorators_)) {
        if (auto *transformedNode = cb(it); it != transformedNode) {
            it->SetTransformedNode(transformationName, transformedNode);
            it = transformedNode->AsDecorator();
        }
    }

    for (auto *&it : Annotations()) {
        if (auto *transformedNode = cb(it); it != transformedNode) {
            it->SetTransformedNode(transformationName, transformedNode);
            it = transformedNode->AsAnnotationUsage();
        }
    }

    if (auto *transformedNode = cb(id_); id_ != transformedNode) {
        id_->SetTransformedNode(transformationName, transformedNode);
        id_ = transformedNode->AsIdentifier();
    }

    if (typeParams_ != nullptr) {
        if (auto *transformedNode = cb(typeParams_); typeParams_ != transformedNode) {
            typeParams_->SetTransformedNode(transformationName, transformedNode);
            typeParams_ = transformedNode->AsTSTypeParameterDeclaration();
        }
    }

    if (auto *typeAnnotation = TypeAnnotation(); typeAnnotation != nullptr) {
        if (auto *transformedNode = cb(typeAnnotation); typeAnnotation != transformedNode) {
            typeAnnotation->SetTransformedNode(transformationName, transformedNode);
            SetTsTypeAnnotation(static_cast<TypeNode *>(transformedNode));
        }
    }
}

void TSTypeAliasDeclaration::Iterate(const NodeTraverser &cb) const
{
    for (auto *it : VectorIterationGuard(decorators_)) {
        cb(it);
    }

    for (auto *it : Annotations()) {
        cb(it);
    }

    cb(id_);

    if (typeParams_ != nullptr) {
        cb(typeParams_);
    }

    if (TypeAnnotation() != nullptr) {
        cb(TypeAnnotation());
    }
}

void TSTypeAliasDeclaration::Dump(ir::AstDumper *dumper) const
{
    dumper->Add({{"type", "TSTypeAliasDeclaration"},
                 {"decorators", AstDumper::Optional(decorators_)},
                 {"annotations", AstDumper::Optional(Annotations())},
                 {"id", id_},
                 {"typeAnnotation", AstDumper::Optional(TypeAnnotation())},
                 {"typeParameters", AstDumper::Optional(typeParams_)}});
}

void TSTypeAliasDeclaration::Dump(ir::SrcDumper *dumper) const
{
    ASSERT(id_);
    for (auto *anno : Annotations()) {
        anno->Dump(dumper);
    }

    dumper->Add("type ");
    id_->Dump(dumper);
    if (typeParams_ != nullptr) {
        dumper->Add("<");
        typeParams_->Dump(dumper);
        dumper->Add(">");
    }
    dumper->Add(" = ");
    if (id_->IsAnnotatedExpression()) {
        auto type = TypeAnnotation();
        ASSERT(type);
        type->Dump(dumper);
    }
    dumper->Add(";");
    dumper->Endl();
}

void TSTypeAliasDeclaration::Compile(compiler::PandaGen *pg) const
{
    pg->GetAstCompiler()->Compile(this);
}

void TSTypeAliasDeclaration::Compile(compiler::ETSGen *etsg) const
{
    etsg->GetAstCompiler()->Compile(this);
}

checker::Type *TSTypeAliasDeclaration::Check(checker::TSChecker *checker)
{
    return checker->GetAnalyzer()->Check(this);
}

checker::VerifiedType TSTypeAliasDeclaration::Check(checker::ETSChecker *checker)
{
    return {this, checker->GetAnalyzer()->Check(this)};
}

AstNode *TSTypeAliasDeclaration::CloneImpl(ArenaAllocator *const allocator, AstNode *const parent)
{
    if (clone_ = allocator->New<TSTypeAliasDeclaration>(allocator, nullptr, nullptr, nullptr); clone_ != nullptr) {
        if (parent != nullptr) {
            clone_->SetParent(parent);
        }

        auto cloneImpl = clone_->AsTSTypeAliasDeclaration();
        cloneImpl->id_ = id_ == nullptr ? nullptr : id_->Clone(allocator, cloneImpl)->AsIdentifier();
        cloneImpl->typeParams_ =
            typeParams_ == nullptr ? nullptr : typeParams_->Clone(allocator, cloneImpl)->AsTSTypeParameterDeclaration();
        cloneImpl->SetTsTypeAnnotation(
            TypeAnnotation() == nullptr ? nullptr
                                        : TypeAnnotation()->Clone(allocator, cloneImpl)->AsExpression()->AsTypeNode());

        ArenaVector<Decorator *> decorators(allocator->Adapter());
        for (auto decorator : this->decorators_) {
            decorators.push_back(decorator->Clone(allocator, cloneImpl)->AsDecorator());
        }
        cloneImpl->AddDecorators(std::move(decorators));

        ArenaVector<checker::Type *> typeParamTypes(allocator->Adapter());
        for (auto type : this->typeParamTypes_) {
            typeParamTypes.push_back(type->Clone(allocator));
        }
        cloneImpl->SetTypeParameterTypes(std::move(typeParamTypes));

        return cloneImpl;
    }

    throw Error(ErrorType::GENERIC, "", CLONE_ALLOCATION_ERROR);
}
}  // namespace ark::es2panda::ir
