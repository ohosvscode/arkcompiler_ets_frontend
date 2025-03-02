/**
 * Copyright (c) 2021-2025 Huawei Device Co., Ltd.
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

#include "tsParenthesizedType.h"

#include "compiler/core/ETSGen.h"
#include "compiler/core/pandagen.h"
#include "ir/astDump.h"
#include "ir/srcDump.h"
#include "checker/TSchecker.h"

namespace ark::es2panda::ir {
void TSParenthesizedType::TransformChildren(const NodeTransformer &cb, std::string_view transformationName)
{
    if (auto *transformedNode = cb(type_); type_ != transformedNode) {
        type_->SetTransformedNode(transformationName, transformedNode);
        type_ = static_cast<TypeNode *>(transformedNode);
    }
    for (auto *&it : VectorIterationGuard(Annotations())) {
        if (auto *transformedNode = cb(it); it != transformedNode) {
            it->SetTransformedNode(transformationName, transformedNode);
            it = transformedNode->AsAnnotationUsage();
        }
    }
}

void TSParenthesizedType::Iterate(const NodeTraverser &cb) const
{
    cb(type_);
    for (auto *it : VectorIterationGuard(Annotations())) {
        cb(it);
    }
}

void TSParenthesizedType::Dump(ir::AstDumper *dumper) const
{
    dumper->Add({{"type", "TSParenthesizedType"},
                 {"typeAnnotation", type_},
                 {"annotations", AstDumper::Optional(Annotations())}});
}

void TSParenthesizedType::Dump(ir::SrcDumper *dumper) const
{
    for (auto *anno : Annotations()) {
        anno->Dump(dumper);
    }
    dumper->Add("TSParenthesizedType");
}

void TSParenthesizedType::Compile([[maybe_unused]] compiler::PandaGen *pg) const
{
    pg->GetAstCompiler()->Compile(this);
}

void TSParenthesizedType::Compile(compiler::ETSGen *etsg) const
{
    etsg->GetAstCompiler()->Compile(this);
}

checker::Type *TSParenthesizedType::Check([[maybe_unused]] checker::TSChecker *checker)
{
    return checker->GetAnalyzer()->Check(this);
}

checker::Type *TSParenthesizedType::GetType([[maybe_unused]] checker::TSChecker *checker)
{
    if (TsType() != nullptr) {
        return TsType();
    }

    SetTsType(type_->GetType(checker));
    return TsType();
}

checker::VerifiedType TSParenthesizedType::Check([[maybe_unused]] checker::ETSChecker *checker)
{
    return {this, checker->GetAnalyzer()->Check(this)};
}

AstNode *TSParenthesizedType::CloneImpl(ArenaAllocator *allocator, AstNode *parent, [[maybe_unused]] CloneFlags options)
{
    if (clone_ = allocator->New<TSParenthesizedType>(nullptr, allocator); clone_ != nullptr) {
        if (parent != nullptr) {
            clone_->SetParent(parent);
        }

        cloneAllocator_ = allocator;
        auto cloneImpl = clone_->AsTSParenthesizedType();
        cloneImpl->type_ =
            type_ == nullptr ? nullptr : type_->DeepClone(allocator, cloneImpl, options)->AsExpression()->AsTypeNode();

        return cloneImpl;
    }

    throw util::ThrowableDiagnostic(util::DiagnosticType::FATAL, CLONE_ALLOCATION_ERROR);;
}
}  // namespace ark::es2panda::ir
