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

#include "tsThisType.h"

#include "checker/TSchecker.h"
#include "compiler/core/ETSGen.h"
#include "compiler/core/pandagen.h"

namespace ark::es2panda::ir {
void TSThisType::TransformChildren([[maybe_unused]] const NodeTransformer &cb,
                                   [[maybe_unused]] std::string_view const transformationName)
{
    for (auto *&it : VectorIterationGuard(Annotations())) {
        if (auto *transformedNode = cb(it); it != transformedNode) {
            it->SetTransformedNode(transformationName, transformedNode);
            it = transformedNode->AsAnnotationUsage();
        }
    }
}

void TSThisType::Iterate([[maybe_unused]] const NodeTraverser &cb) const
{
    for (auto *it : VectorIterationGuard(Annotations())) {
        cb(it);
    }
}

void TSThisType::Dump(ir::AstDumper *dumper) const
{
    dumper->Add({{"type", "TSThisType"}});
}

void TSThisType::Dump(ir::SrcDumper *dumper) const
{
    dumper->Add("this");
}

void TSThisType::Compile(compiler::PandaGen *pg) const
{
    pg->GetAstCompiler()->Compile(this);
}
void TSThisType::Compile(compiler::ETSGen *etsg) const
{
    etsg->GetAstCompiler()->Compile(this);
}

checker::Type *TSThisType::Check(checker::TSChecker *checker)
{
    return checker->GetAnalyzer()->Check(this);
}

checker::Type *TSThisType::GetType([[maybe_unused]] checker::TSChecker *checker)
{
    return nullptr;
}

checker::VerifiedType TSThisType::Check(checker::ETSChecker *checker)
{
    return {this, checker->GetAnalyzer()->Check(this)};
}

checker::Type *TSThisType::GetType(checker::ETSChecker *checker)
{
    return checker->Context().ContainingClass();
}

TSThisType *TSThisType::CloneImpl(ArenaAllocator *const allocator, AstNode *const parent)
{
    if (clone_ = allocator->New<TSThisType>(allocator); clone_ != nullptr) {
        if (parent != nullptr) {
            clone_->SetParent(parent);
        }

        auto cloneImpl = clone_->AsTSThisType();
        if (!Annotations().empty()) {
            ArenaVector<AnnotationUsage *> annotations {allocator->Adapter()};
            for (auto annotation : Annotations()) {
                annotations.push_back(annotation->Clone(allocator, cloneImpl)->AsAnnotationUsage());
            }
            cloneImpl->SetAnnotations(std::move(annotations));
        }

        cloneImpl->SetRange(Range());
        return cloneImpl;
    }

    throw Error(ErrorType::GENERIC, "", CLONE_ALLOCATION_ERROR);
}
}  // namespace ark::es2panda::ir
