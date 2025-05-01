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

#include "annotationDeclaration.h"
#include "checker/TSchecker.h"
#include "compiler/core/ETSGen.h"
#include "compiler/core/pandagen.h"
#include "ir/astDump.h"
#include "ir/srcDump.h"

namespace ark::es2panda::ir {
void AnnotationDeclaration::TransformChildren(const NodeTransformer &cb, std::string_view const transformationName)
{
    auto &properties = Properties();
    for (size_t ix = 0; ix < properties.size(); ix++) {
        if (auto *transformedNode = cb(properties[ix]); properties[ix] != transformedNode) {
            properties[ix]->SetTransformedNode(transformationName, transformedNode);
            properties[ix] = transformedNode;
        }
    }

    auto expr = Expr();
    if (expr != nullptr) {
        if (auto *transformedNode = cb(expr); expr != transformedNode) {
            expr->SetTransformedNode(transformationName, transformedNode);
            SetExpr(transformedNode->AsIdentifier());
        }
    }

    TransformAnnotations(cb, transformationName);
}
void AnnotationDeclaration::Iterate(const NodeTraverser &cb) const
{
    auto expr = GetHistoryNode()->AsAnnotationDeclaration()->expr_;
    if (expr != nullptr) {
        cb(expr);
    }

    for (auto *it : VectorIterationGuard(Properties())) {
        cb(it);
    }

    for (auto *it : VectorIterationGuard(Annotations())) {
        cb(it);
    }
}

void AnnotationDeclaration::Dump(ir::AstDumper *dumper) const
{
    dumper->Add({{"Expr", Expr()}, {"properties", Properties()}, {"annotations", AstDumper::Optional(Annotations())}});
}
void AnnotationDeclaration::Dump(ir::SrcDumper *dumper) const
{  // re-understand
    for (auto *anno : Annotations()) {
        anno->Dump(dumper);
    }
    auto expr = Expr();
    ES2PANDA_ASSERT(expr != nullptr);
    dumper->Add("@interface ");
    expr->Dump(dumper);
    dumper->Add(" {");

    auto const &properties = Properties();
    if (!properties.empty()) {
        dumper->IncrIndent();
        dumper->Endl();
        for (auto elem : properties) {
            elem->Dump(dumper);
            if (elem == properties.back()) {
                dumper->DecrIndent();
            }
        }
    }
    dumper->Add("}");
    dumper->Endl();
}
void AnnotationDeclaration::Compile(compiler::PandaGen *pg) const
{
    pg->GetAstCompiler()->Compile(this);
}

void AnnotationDeclaration::Compile(compiler::ETSGen *etsg) const
{
    etsg->GetAstCompiler()->Compile(this);
}

checker::Type *AnnotationDeclaration::Check(checker::TSChecker *checker)
{
    return checker->GetAnalyzer()->Check(this);
}

checker::VerifiedType AnnotationDeclaration::Check(checker::ETSChecker *checker)
{
    return {this, checker->GetAnalyzer()->Check(this)};
}

Identifier *AnnotationDeclaration::GetBaseName() const
{
    auto const expr = GetHistoryNode()->AsAnnotationDeclaration()->expr_;
    if (expr->IsIdentifier()) {
        return expr->AsIdentifier();
    }
    auto *part = expr->AsETSTypeReference()->Part();
    return part->Name()->AsTSQualifiedName()->Right();
}

AstNode *AnnotationDeclaration::Construct(ArenaAllocator *allocator)
{
    return allocator->New<AnnotationDeclaration>(allocator, history_);
}

void AnnotationDeclaration::CopyTo(AstNode *other) const
{
    auto otherImpl = other->AsAnnotationDeclaration();

    otherImpl->internalName_ = internalName_;
    otherImpl->scope_ = scope_;
    otherImpl->expr_ = expr_;
    otherImpl->properties_ = properties_;
    otherImpl->policy_ = policy_;

    AnnotationAllowed<Statement>::CopyTo(other);
}

}  // namespace ark::es2panda::ir