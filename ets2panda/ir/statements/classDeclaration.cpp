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

#include "classDeclaration.h"

#include "checker/TSchecker.h"
#include "compiler/core/ETSGen.h"
#include "compiler/core/pandagen.h"
#include "ir/astDump.h"
#include "ir/srcDump.h"

namespace ark::es2panda::ir {
void ClassDeclaration::TransformChildren(const NodeTransformer &cb, std::string_view const transformationName)
{
    for (auto *&it : VectorIterationGuard(decorators_)) {
        if (auto *transformedNode = cb(it); it != transformedNode) {
            it->SetTransformedNode(transformationName, transformedNode);
            it = transformedNode->AsDecorator();
        }
    }

    if (auto *transformedNode = cb(def_); def_ != transformedNode) {
        def_->SetTransformedNode(transformationName, transformedNode);
        def_ = transformedNode->AsClassDefinition();
    }
}

void ClassDeclaration::Iterate(const NodeTraverser &cb) const
{
    for (auto *it : VectorIterationGuard(decorators_)) {
        cb(it);
    }

    cb(def_);
}

void ClassDeclaration::Dump(ir::AstDumper *dumper) const
{
    dumper->Add({{"type", "ClassDeclaration"}, {"definition", def_}, {"decorators", AstDumper::Optional(decorators_)}});
}

void ClassDeclaration::Dump(ir::SrcDumper *dumper) const
{
    if (def_ != nullptr) {
        def_->Dump(dumper);
    }
    // NOTE(nsizov): support decorators when supported in ArkTS
    ASSERT(decorators_.empty());
}

void ClassDeclaration::Compile(compiler::PandaGen *pg) const
{
    pg->GetAstCompiler()->Compile(this);
}

void ClassDeclaration::Compile(compiler::ETSGen *etsg) const
{
    etsg->GetAstCompiler()->Compile(this);
}

checker::Type *ClassDeclaration::Check(checker::TSChecker *checker)
{
    return checker->GetAnalyzer()->Check(this);
}

checker::VerifiedType ClassDeclaration::Check(checker::ETSChecker *checker)
{
    return {this, checker->GetAnalyzer()->Check(this)};
}

void ClassDeclaration::CloneInternals(ArenaAllocator *allocator)
{
    auto cloneImpl = clone_->AsClassDeclaration();
    cloneImpl->def_ = def_ == nullptr ? nullptr : def_->Clone(allocator, cloneImpl)->AsClassDefinition();

    ArenaVector<Decorator *> decorators(allocator->Adapter());
    for (auto decorator : this->decorators_) {
        decorators.push_back(decorator->Clone(allocator, cloneImpl)->AsDecorator());
    }
    cloneImpl->AddDecorators(std::move(decorators));
}

AstNode *ClassDeclaration::CloneImpl(ArenaAllocator *const allocator, AstNode *const parent)
{
    if (clone_ = allocator->New<ClassDeclaration>(nullptr, allocator); clone_ != nullptr) {
        if (parent != nullptr) {
            clone_->SetParent(parent);
        }

        auto cloneImpl = clone_->AsClassDeclaration();
        CloneInternals(allocator);

        return cloneImpl;
    }

    throw Error(ErrorType::GENERIC, "", CLONE_ALLOCATION_ERROR);
}
}  // namespace ark::es2panda::ir
