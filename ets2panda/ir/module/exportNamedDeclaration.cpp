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

#include "exportNamedDeclaration.h"

#include "checker/TSchecker.h"
#include "compiler/core/ETSGen.h"
#include "compiler/core/pandagen.h"
#include "ir/astDump.h"
#include "ir/srcDump.h"

namespace ark::es2panda::ir {
void ExportNamedDeclaration::TransformChildren(const NodeTransformer &cb, std::string_view transformationName)
{
    for (auto *&it : VectorIterationGuard(decorators_)) {
        if (auto *transformedNode = cb(it); it != transformedNode) {
            it->SetTransformedNode(transformationName, transformedNode);
            it = transformedNode->AsDecorator();
        }
    }

    if (decl_ != nullptr) {
        if (auto *transformedNode = cb(decl_); decl_ != transformedNode) {
            decl_->SetTransformedNode(transformationName, transformedNode);
            decl_ = transformedNode;
        }
    } else {
        if (source_ != nullptr) {
            if (auto *transformedNode = cb(source_); source_ != transformedNode) {
                source_->SetTransformedNode(transformationName, transformedNode);
                source_ = transformedNode->AsStringLiteral();
            }
        }

        for (auto *&it : VectorIterationGuard(specifiers_)) {
            if (auto *transformedNode = cb(it); it != transformedNode) {
                it->SetTransformedNode(transformationName, transformedNode);
                it = transformedNode->AsExportSpecifier();
            }
        }
    }
}

void ExportNamedDeclaration::Iterate(const NodeTraverser &cb) const
{
    for (auto *it : VectorIterationGuard(decorators_)) {
        cb(it);
    }

    if (decl_ != nullptr) {
        cb(decl_);
    } else {
        if (source_ != nullptr) {
            cb(source_);
        }

        for (auto *it : VectorIterationGuard(specifiers_)) {
            cb(it);
        }
    }
}

void ExportNamedDeclaration::Dump(ir::AstDumper *dumper) const
{
    dumper->Add({{"type", "ExportNamedDeclaration"},
                 {"decorators", AstDumper::Optional(decorators_)},
                 {"declaration", AstDumper::Nullish(decl_)},
                 {"source", AstDumper::Nullish(source_)},
                 {"specifiers", specifiers_}});
}

void ExportNamedDeclaration::Dump(ir::SrcDumper *dumper) const
{
    dumper->Add("export { ");
    for (const auto *spec : specifiers_) {
        spec->Dump(dumper);

        if (spec != specifiers_.back()) {
            dumper->Add(", ");
        }
    }
    dumper->Add(" }");
}

void ExportNamedDeclaration::Compile(compiler::PandaGen *pg) const
{
    pg->GetAstCompiler()->Compile(this);
}

void ExportNamedDeclaration::Compile(compiler::ETSGen *etsg) const
{
    etsg->GetAstCompiler()->Compile(this);
}

checker::Type *ExportNamedDeclaration::Check(checker::TSChecker *checker)
{
    return checker->GetAnalyzer()->Check(this);
}

checker::VerifiedType ExportNamedDeclaration::Check(checker::ETSChecker *checker)
{
    return {this, checker->GetAnalyzer()->Check(this)};
}

AstNode *ExportNamedDeclaration::CloneImpl(ArenaAllocator *allocator, AstNode *parent,
                                           [[maybe_unused]] CloneFlags options)
{
    if (clone_ = allocator->New<ExportNamedDeclaration>(allocator, nullptr); clone_ != nullptr) {
        if (parent != nullptr) {
            clone_->SetParent(parent);
        }

        cloneAllocator_ = allocator;
        auto cloneImpl = clone_->AsExportNamedDeclaration();
        cloneImpl->source_ =
            source_ == nullptr ? nullptr : source_->DeepClone(allocator, cloneImpl, options)->AsStringLiteral();
        cloneImpl->decl_ = decl_ == nullptr ? nullptr : decl_->DeepClone(allocator, cloneImpl, options);

        for (auto specifier : this->specifiers_) {
            cloneImpl->specifiers_.push_back(specifier->DeepClone(allocator, cloneImpl, options)->AsExportSpecifier());
        }

        for (auto decorator : this->decorators_) {
            cloneImpl->decorators_.push_back(decorator->DeepClone(allocator, cloneImpl, options)->AsDecorator());
        }

        return cloneImpl;
    }

    throw util::ThrowableDiagnostic(util::DiagnosticType::FATAL, CLONE_ALLOCATION_ERROR);;
}
}  // namespace ark::es2panda::ir
