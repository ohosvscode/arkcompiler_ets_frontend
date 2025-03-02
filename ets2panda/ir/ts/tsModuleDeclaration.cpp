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

#include "tsModuleDeclaration.h"

#include "checker/TSchecker.h"
#include "compiler/core/ETSGen.h"
#include "compiler/core/pandagen.h"
#include "ir/astDump.h"
#include "ir/srcDump.h"
#include "ir/base/decorator.h"

namespace ark::es2panda::ir {
void TSModuleDeclaration::TransformChildren(const NodeTransformer &cb, std::string_view transformationName)
{
    for (auto *&it : VectorIterationGuard(decorators_)) {
        if (auto *transformedNode = cb(it); it != transformedNode) {
            it->SetTransformedNode(transformationName, transformedNode);
            it = transformedNode->AsDecorator();
        }
    }

    if (auto *transformedNode = cb(name_); name_ != transformedNode) {
        name_->SetTransformedNode(transformationName, transformedNode);
        name_ = transformedNode->AsExpression();
    }

    if (body_ != nullptr) {
        if (auto *transformedNode = cb(body_); body_ != transformedNode) {
            body_->SetTransformedNode(transformationName, transformedNode);
            body_ = transformedNode->AsStatement();
        }
    }
}

void TSModuleDeclaration::Iterate(const NodeTraverser &cb) const
{
    for (auto *it : VectorIterationGuard(decorators_)) {
        cb(it);
    }

    cb(name_);

    if (body_ != nullptr) {
        cb(body_);
    }
}

void TSModuleDeclaration::Dump(ir::AstDumper *dumper) const
{
    dumper->Add({{"type", "TSModuleDeclaration"},
                 {"decorators", AstDumper::Optional(decorators_)},
                 {"id", name_},
                 {"body", AstDumper::Optional(body_)},
                 {"global", global_}});
}

void TSModuleDeclaration::Dump(ir::SrcDumper *dumper) const
{
    dumper->Add("TSModuleDeclaration");
}

void TSModuleDeclaration::Compile([[maybe_unused]] compiler::PandaGen *pg) const
{
    pg->GetAstCompiler()->Compile(this);
}

void TSModuleDeclaration::Compile(compiler::ETSGen *etsg) const
{
    etsg->GetAstCompiler()->Compile(this);
}

checker::Type *TSModuleDeclaration::Check([[maybe_unused]] checker::TSChecker *checker)
{
    return checker->GetAnalyzer()->Check(this);
}

checker::VerifiedType TSModuleDeclaration::Check([[maybe_unused]] checker::ETSChecker *checker)
{
    return {this, checker->GetAnalyzer()->Check(this)};
}

AstNode *TSModuleDeclaration::CloneImpl(ArenaAllocator *allocator, AstNode *parent, [[maybe_unused]] CloneFlags options)
{
    ConstructorFlags flags;
    flags.global = Global();
    flags.isExternalAmbient = IsExternalOrAmbient();
    if (clone_ = allocator->New<TSModuleDeclaration>(allocator, nullptr, nullptr, std::move(flags));
        clone_ != nullptr) {
        if (parent != nullptr) {
            clone_->SetParent(parent);
        }

        cloneAllocator_ = allocator;
        auto cloneImpl = clone_->AsTSModuleDeclaration();
        cloneImpl->name_ = name_ == nullptr ? nullptr : name_->DeepClone(allocator, cloneImpl, options)->AsExpression();
        cloneImpl->body_ = body_ == nullptr ? nullptr : body_->DeepClone(allocator, cloneImpl, options)->AsStatement();
        cloneImpl->scope_ = scope_ == nullptr ? nullptr : scope_->DeepClone<varbinder::LocalScope>(allocator, options);

        for (auto decorator : decorators_) {
            cloneImpl->decorators_.push_back(decorator->DeepClone(allocator, cloneImpl, options)->AsDecorator());
        }

        return cloneImpl;
    }

    throw util::ThrowableDiagnostic(util::DiagnosticType::FATAL, CLONE_ALLOCATION_ERROR);;
}
}  // namespace ark::es2panda::ir
