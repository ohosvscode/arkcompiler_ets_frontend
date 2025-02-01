/*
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

#include "etsFunctionType.h"

#include "checker/TSchecker.h"
#include "checker/ETSchecker.h"
#include "compiler/core/ETSGen.h"
#include "compiler/core/pandagen.h"

namespace ark::es2panda::ir {
void ETSFunctionType::TransformChildren(const NodeTransformer &cb, std::string_view transformationName)
{
    signature_.TransformChildren(cb, transformationName);
    for (auto *&it : VectorIterationGuard(Annotations())) {
        if (auto *transformedNode = cb(it); it != transformedNode) {
            it->SetTransformedNode(transformationName, transformedNode);
            it = transformedNode->AsAnnotationUsage();
        }
    }
}

void ETSFunctionType::Iterate(const NodeTraverser &cb) const
{
    signature_.Iterate(cb);
    for (auto *it : VectorIterationGuard(Annotations())) {
        cb(it);
    }
}

void ETSFunctionType::Dump(ir::AstDumper *dumper) const
{
    const char *throwMarker = nullptr;
    if (IsThrowing()) {
        throwMarker = "throws";
    } else if (IsRethrowing()) {
        throwMarker = "rethrows";
    }
    dumper->Add({{"type", "ETSFunctionType"},
                 {"params", signature_.Params()},
                 {"typeParameters", AstDumper::Optional(signature_.TypeParams())},
                 {"returnType", signature_.ReturnType()},
                 {"throwMarker", AstDumper::Optional(throwMarker)},
                 {"annotations", AstDumper::Optional(Annotations())}});
}

void ETSFunctionType::Dump(ir::SrcDumper *dumper) const
{
    for (auto *anno : Annotations()) {
        anno->Dump(dumper);
    }
    dumper->Add("((");
    for (auto *param : Params()) {
        param->Dump(dumper);
        if (param != Params().back()) {
            dumper->Add(", ");
        }
    }
    dumper->Add(")");

    if (TypeParams() != nullptr) {
        TypeParams()->Dump(dumper);
    }

    if (ReturnType() != nullptr) {
        dumper->Add("=> ");
        ReturnType()->Dump(dumper);
    }

    if (IsThrowing()) {
        dumper->Add(" throws");
    } else if (IsRethrowing()) {
        dumper->Add(" rethrows");
    }

    dumper->Add(")");
}

void ETSFunctionType::Compile(compiler::PandaGen *pg) const
{
    pg->GetAstCompiler()->Compile(this);
}

void ETSFunctionType::Compile(compiler::ETSGen *etsg) const
{
    etsg->GetAstCompiler()->Compile(this);
}

checker::Type *ETSFunctionType::Check(checker::TSChecker *checker)
{
    return checker->GetAnalyzer()->Check(this);
}

checker::Type *ETSFunctionType::GetType([[maybe_unused]] checker::TSChecker *checker)
{
    return nullptr;
}

checker::VerifiedType ETSFunctionType::Check(checker::ETSChecker *checker)
{
    return {this, checker->GetAnalyzer()->Check(this)};
}

checker::Type *ETSFunctionType::GetType(checker::ETSChecker *checker)
{
    return Check(checker);
}

ETSFunctionType *ETSFunctionType::CloneImpl(ArenaAllocator *const allocator, AstNode *const parent)
{
    ArenaVector<Expression *> params {allocator->Adapter()};
    FunctionSignature signature {nullptr, std::move(params), nullptr};
    if (clone_ = allocator->New<ETSFunctionType>(std::move(signature), funcFlags_, allocator); clone_ != nullptr) {
        if (parent != nullptr) {
            clone_->SetParent(parent);
        }

        auto cloneImpl = clone_->AsETSFunctionType();
        cloneImpl->signature_ = signature_.Clone(allocator);

        if (cloneImpl->TypeParams() != nullptr) {
            cloneImpl->TypeParams()->SetParent(cloneImpl);
        }

        if (cloneImpl->ReturnType() != nullptr) {
            cloneImpl->ReturnType()->SetParent(cloneImpl);
        }

        for (auto param : cloneImpl->Params()) {
            param->SetParent(cloneImpl);
        }

        cloneImpl->SetTsType(TsType() == nullptr ? nullptr : TsType()->Clone(allocator));

        // Reset scope for clone
        // Using old scopes with clone may lead to incorrect ast-structure
        cloneImpl->SetScope(nullptr);

        return cloneImpl;
    }

    throw Error(ErrorType::GENERIC, "", CLONE_ALLOCATION_ERROR);
}
}  // namespace ark::es2panda::ir
