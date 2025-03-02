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

#include "tsMethodSignature.h"
#include "ir/astDump.h"
#include "ir/srcDump.h"
#include "checker/TSchecker.h"
#include "compiler/core/ETSGen.h"
#include "compiler/core/pandagen.h"

namespace ark::es2panda::ir {
void TSMethodSignature::TransformChildren(const NodeTransformer &cb, std::string_view const transformationName)
{
    if (auto *transformedNode = cb(key_); key_ != transformedNode) {
        key_->SetTransformedNode(transformationName, transformedNode);
        key_ = transformedNode->AsExpression();
    }

    signature_.TransformChildren(cb, transformationName);
}

void TSMethodSignature::Iterate(const NodeTraverser &cb) const
{
    cb(key_);
    signature_.Iterate(cb);
}

void TSMethodSignature::Dump(ir::AstDumper *dumper) const
{
    dumper->Add({{"type", "TSMethodSignature"},
                 {"computed", computed_},
                 {"optional", optional_},
                 {"key", key_},
                 {"params", Params()},
                 {"typeParameters", AstDumper::Optional(TypeParams())},
                 {"typeAnnotation", AstDumper::Optional(ReturnTypeAnnotation())}});
}

void TSMethodSignature::Dump(ir::SrcDumper *dumper) const
{
    dumper->Add("TSMethodSignature");
}

void TSMethodSignature::Compile(compiler::PandaGen *pg) const
{
    pg->GetAstCompiler()->Compile(this);
}

void TSMethodSignature::Compile(compiler::ETSGen *etsg) const
{
    etsg->GetAstCompiler()->Compile(this);
}

checker::Type *TSMethodSignature::Check(checker::TSChecker *checker)
{
    return checker->GetAnalyzer()->Check(this);
}

checker::VerifiedType TSMethodSignature::Check(checker::ETSChecker *checker)
{
    return {this, checker->GetAnalyzer()->Check(this)};
}

AstNode *TSMethodSignature::CloneImpl(ArenaAllocator *allocator, AstNode *parent, [[maybe_unused]] CloneFlags options)
{
    ArenaVector<Expression *> params {allocator->Adapter()};
    FunctionSignature signature {nullptr, std::move(params), nullptr};
    if (clone_ = allocator->New<TSMethodSignature>(nullptr, std::move(signature), computed_, optional_);
        clone_ != nullptr) {
        if (parent != nullptr) {
            clone_->SetParent(parent);
        }
        cloneAllocator_ = allocator;
        auto cloneImpl = clone_->AsTSMethodSignature();
        cloneImpl->key_ = key_ == nullptr ? nullptr : key_->DeepClone(allocator, cloneImpl, options)->AsExpression();
        cloneImpl->signature_ = signature_.DeepClone(allocator, options);

        if (cloneImpl->TypeParams() != nullptr) {
            cloneImpl->TypeParams()->SetParent(cloneImpl);
        }

        if (cloneImpl->ReturnTypeAnnotation() != nullptr) {
            cloneImpl->ReturnTypeAnnotation()->SetParent(cloneImpl);
        }

        for (auto param : cloneImpl->Params()) {
            param->SetParent(cloneImpl);
        }

        return cloneImpl;
    }

    throw util::ThrowableDiagnostic(util::DiagnosticType::FATAL, CLONE_ALLOCATION_ERROR);;
}
}  // namespace ark::es2panda::ir
