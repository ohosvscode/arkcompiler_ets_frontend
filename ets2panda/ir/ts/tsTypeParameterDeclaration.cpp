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

#include "tsTypeParameterDeclaration.h"

#include "checker/TSchecker.h"
#include "compiler/core/ETSGen.h"
#include "compiler/core/pandagen.h"
#include "ir/astDump.h"
#include "ir/srcDump.h"
#include "ir/ts/tsTypeParameter.h"

namespace ark::es2panda::ir {
void TSTypeParameterDeclaration::TransformChildren(const NodeTransformer &cb, std::string_view transformationName)
{
    for (auto *&it : VectorIterationGuard(params_)) {
        if (auto *transformedNode = cb(it); it != transformedNode) {
            it->SetTransformedNode(transformationName, transformedNode);
            it = transformedNode->AsTSTypeParameter();
        }
    }
}

void TSTypeParameterDeclaration::Iterate(const NodeTraverser &cb) const
{
    for (auto *it : VectorIterationGuard(params_)) {
        cb(it);
    }
}

void TSTypeParameterDeclaration::Dump(ir::AstDumper *dumper) const
{
    dumper->Add({{"type", "TSTypeParameterDeclaration"}, {"params", params_}});
}

void TSTypeParameterDeclaration::Dump(ir::SrcDumper *dumper) const
{
    for (auto param : params_) {
        param->Dump(dumper);
        if (param != params_.back()) {
            dumper->Add(", ");
        }
    }
}

void TSTypeParameterDeclaration::Compile([[maybe_unused]] compiler::PandaGen *pg) const
{
    pg->GetAstCompiler()->Compile(this);
}
void TSTypeParameterDeclaration::Compile(compiler::ETSGen *etsg) const
{
    etsg->GetAstCompiler()->Compile(this);
}

checker::Type *TSTypeParameterDeclaration::Check([[maybe_unused]] checker::TSChecker *checker)
{
    return checker->GetAnalyzer()->Check(this);
}

checker::VerifiedType TSTypeParameterDeclaration::Check([[maybe_unused]] checker::ETSChecker *checker)
{
    return {this, checker->GetAnalyzer()->Check(this)};
}

AstNode *TSTypeParameterDeclaration::CloneImpl(ArenaAllocator *allocator, AstNode *parent,
                                               [[maybe_unused]] CloneFlags options)
{
    ArenaVector<TSTypeParameter *> params(allocator->Adapter());
    if (clone_ = allocator->New<TSTypeParameterDeclaration>(std::move(params), requiredParams_); clone_ != nullptr) {
        if (parent != nullptr) {
            clone_->SetParent(parent);
        }

        cloneAllocator_ = allocator;
        auto cloneImpl = clone_->AsTSTypeParameterDeclaration();
        cloneImpl->scope_ = scope_ == nullptr ? nullptr : scope_->DeepClone<varbinder::LocalScope>(allocator, options);

        for (auto param : this->params_) {
            cloneImpl->params_.push_back(param->DeepClone(allocator, cloneImpl, options)->AsTSTypeParameter());
        }

        return cloneImpl;
    }

    throw util::ThrowableDiagnostic(util::DiagnosticType::FATAL, CLONE_ALLOCATION_ERROR);;
}
}  // namespace ark::es2panda::ir
