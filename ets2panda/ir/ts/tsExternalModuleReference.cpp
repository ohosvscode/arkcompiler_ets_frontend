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

#include "tsExternalModuleReference.h"

#include "checker/TSchecker.h"
#include "compiler/core/ETSGen.h"
#include "compiler/core/pandagen.h"
#include "ir/astDump.h"
#include "ir/srcDump.h"

namespace ark::es2panda::ir {
void TSExternalModuleReference::TransformChildren(const NodeTransformer &cb, std::string_view transformationName)
{
    if (auto *transformedNode = cb(expr_); expr_ != transformedNode) {
        expr_->SetTransformedNode(transformationName, transformedNode);
        expr_ = transformedNode->AsExpression();
    }
}

void TSExternalModuleReference::Iterate(const NodeTraverser &cb) const
{
    cb(expr_);
}

void TSExternalModuleReference::Dump(ir::AstDumper *dumper) const
{
    dumper->Add({{"type", "TSExternalModuleReference"}, {"expression", expr_}});
}

void TSExternalModuleReference::Dump(ir::SrcDumper *dumper) const
{
    dumper->Add("TSExternalModuleReference");
}

void TSExternalModuleReference::Compile(compiler::PandaGen *pg) const
{
    pg->GetAstCompiler()->Compile(this);
}

void TSExternalModuleReference::Compile(compiler::ETSGen *etsg) const
{
    etsg->GetAstCompiler()->Compile(this);
}

checker::Type *TSExternalModuleReference::Check(checker::TSChecker *checker)
{
    return checker->GetAnalyzer()->Check(this);
}

checker::VerifiedType TSExternalModuleReference::Check(checker::ETSChecker *checker)
{
    return {this, checker->GetAnalyzer()->Check(this)};
}

AstNode *TSExternalModuleReference::CloneImpl(ArenaAllocator *allocator, AstNode *parent,
                                              [[maybe_unused]] CloneFlags options)
{
    if (clone_ = allocator->New<TSExternalModuleReference>(nullptr); clone_ != nullptr) {
        if (parent != nullptr) {
            clone_->SetParent(parent);
        }

        cloneAllocator_ = allocator;
        auto cloneImpl = clone_->AsTSExternalModuleReference();
        cloneImpl->expr_ = expr_ == nullptr ? nullptr : expr_->DeepClone(allocator, cloneImpl, options)->AsExpression();

        return cloneImpl;
    }

    throw util::ThrowableDiagnostic(util::DiagnosticType::FATAL, CLONE_ALLOCATION_ERROR);;
}
}  // namespace ark::es2panda::ir
