/**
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

#include "tryStatement.h"

#include "checker/TSchecker.h"
#include "compiler/core/pandagen.h"
#include "compiler/core/ETSGen.h"
#include "compiler/core/dynamicContext.h"
#include "compiler/base/catchTable.h"
#include "ir/astDump.h"
#include "ir/srcDump.h"
#include "ir/base/catchClause.h"
#include "ir/statements/blockStatement.h"

namespace ark::es2panda::ir {
void TryStatement::TransformChildren(const NodeTransformer &cb, std::string_view transformationName)
{
    if (auto *transformedNode = cb(block_); block_ != transformedNode) {
        block_->SetTransformedNode(transformationName, transformedNode);
        block_ = transformedNode->AsBlockStatement();
    }

    for (auto *&it : VectorIterationGuard(catchClauses_)) {
        if (auto *transformedNode = cb(it); it != transformedNode) {
            it->SetTransformedNode(transformationName, transformedNode);
            it = transformedNode->AsCatchClause();
        }
    }

    if (finalizer_ != nullptr) {
        if (auto *transformedNode = cb(finalizer_); finalizer_ != transformedNode) {
            finalizer_->SetTransformedNode(transformationName, transformedNode);
            finalizer_ = transformedNode->AsBlockStatement();
        }
    }
}

void TryStatement::Iterate(const NodeTraverser &cb) const
{
    cb(block_);

    for (auto *it : VectorIterationGuard(catchClauses_)) {
        cb(it);
    }

    if (finalizer_ != nullptr) {
        cb(finalizer_);
    }
}

void TryStatement::Dump(ir::AstDumper *dumper) const
{
    dumper->Add({{"type", "TryStatement"},
                 {"block", block_},
                 {"handler", catchClauses_},
                 {"finalizer", AstDumper::Nullish(finalizer_)}});
}

void TryStatement::Dump(ir::SrcDumper *dumper) const
{
    ES2PANDA_ASSERT(block_ != nullptr);
    dumper->Add("try {");
    dumper->IncrIndent();
    dumper->Endl();
    block_->Dump(dumper);
    dumper->DecrIndent();
    dumper->Endl();
    dumper->Add("}");
    for (auto clause : catchClauses_) {
        dumper->Add(" catch ");
        clause->Dump(dumper);
    }
    if (finalizer_ != nullptr) {
        dumper->Add(" finally {");
        dumper->IncrIndent();
        dumper->Endl();
        finalizer_->Dump(dumper);
        dumper->DecrIndent();
        dumper->Endl();
        dumper->Add("}");
    }
}

bool TryStatement::HasDefaultCatchClause() const
{
    return (!catchClauses_.empty() && catchClauses_.back()->IsDefaultCatchClause());
}

void TryStatement::Compile([[maybe_unused]] compiler::PandaGen *pg) const
{
    pg->GetAstCompiler()->Compile(this);
}

void TryStatement::Compile(compiler::ETSGen *etsg) const
{
    etsg->GetAstCompiler()->Compile(this);
}

checker::Type *TryStatement::Check([[maybe_unused]] checker::TSChecker *checker)
{
    return checker->GetAnalyzer()->Check(this);
}

checker::VerifiedType TryStatement::Check([[maybe_unused]] checker::ETSChecker *checker)
{
    return {this, checker->GetAnalyzer()->Check(this)};
}

AstNode *TryStatement::CloneImpl(ArenaAllocator *allocator, AstNode *parent, [[maybe_unused]] CloneFlags options)
{
    ArenaVector<CatchClause *> catchClauses {allocator->Adapter()};
    ArenaVector<std::pair<compiler::LabelPair, const Statement *>> finalizerInsertions {{allocator->Adapter()}};
    if (clone_ = allocator->New<TryStatement>(nullptr, std::move(catchClauses), nullptr, finalizerInsertions);
        clone_ != nullptr) {
        if (parent != nullptr) {
            clone_->SetParent(parent);
        }

        cloneAllocator_ = allocator;
        auto cloneImpl = clone_->AsTryStatement();

        cloneImpl->block_ =
            block_ == nullptr ? nullptr : block_->DeepClone(allocator, cloneImpl, options)->AsBlockStatement();
        cloneImpl->finalizer_ =
            finalizer_ == nullptr ? nullptr : finalizer_->DeepClone(allocator, cloneImpl, options)->AsBlockStatement();

        for (auto catchClause : catchClauses_) {
            cloneImpl->catchClauses_.push_back(catchClause->DeepClone(allocator, cloneImpl, options)->AsCatchClause());
        }

        for (auto finalizerInsertion : finalizerInsertions_) {
            cloneImpl->finalizerInsertions_.push_back(
                std::make_pair(finalizerInsertion.first, const_cast<Statement *>(finalizerInsertion.second)
                                                             ->DeepClone(allocator, cloneImpl, options)
                                                             ->AsStatement()));
        }

        cloneImpl->SetFinallyCanCompleteNormally(finallyCanCompleteNormally_);

        return cloneImpl;
    }

    throw util::ThrowableDiagnostic(util::DiagnosticType::FATAL, CLONE_ALLOCATION_ERROR);;
}
}  // namespace ark::es2panda::ir
