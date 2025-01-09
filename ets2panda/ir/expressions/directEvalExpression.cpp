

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

#include "directEvalExpression.h"

#include "checker/TSchecker.h"
#include "compiler/core/ETSGen.h"
#include "compiler/core/pandagen.h"

namespace ark::es2panda::ir {
void DirectEvalExpression::Compile(compiler::PandaGen *pg) const
{
    pg->GetAstCompiler()->Compile(this);
}

void DirectEvalExpression::Compile(compiler::ETSGen *etsg) const
{
    etsg->GetAstCompiler()->Compile(this);
}

checker::Type *DirectEvalExpression::Check(checker::TSChecker *checker)
{
    return checker->GetAnalyzer()->Check(this);
}

checker::VerifiedType DirectEvalExpression::Check(checker::ETSChecker *checker)
{
    return {this, checker->GetAnalyzer()->Check(this)};
}

DirectEvalExpression *DirectEvalExpression::CloneImpl(ArenaAllocator *const allocator, AstNode *const parent)
{
    ArenaVector<Expression *> arguments {allocator->Adapter()};
    if (clone_ =
            allocator->New<DirectEvalExpression>(nullptr, std::move(arguments), nullptr, IsOptional(), parserStatus_);
        clone_ != nullptr) {
        if (parent != nullptr) {
            clone_->SetParent(parent);
        }

        auto cloneImpl = clone_->AsDirectEvalExpression();
        cloneImpl->callee_ = callee_ == nullptr ? nullptr : callee_->Clone(allocator, cloneImpl)->AsExpression();
        cloneImpl->typeParams_ = typeParams_ == nullptr
                                     ? nullptr
                                     : typeParams_->Clone(allocator, cloneImpl)->AsTSTypeParameterInstantiation();

        for (auto argument : this->arguments_) {
            cloneImpl->arguments_.push_back(argument->Clone(allocator, cloneImpl)->AsExpression());
        }
        return cloneImpl;
    }

    throw Error(ErrorType::GENERIC, "", CLONE_ALLOCATION_ERROR);
}
}  // namespace ark::es2panda::ir
