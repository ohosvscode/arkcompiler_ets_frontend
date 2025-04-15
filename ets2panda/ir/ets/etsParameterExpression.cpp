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

#include "etsParameterExpression.h"

#include "checker/ETSchecker.h"
#include "checker/TSchecker.h"
#include "compiler/core/ETSGen.h"
#include "compiler/core/pandagen.h"

namespace ark::es2panda::ir {

SETTER_FOR_FIELD(ETSParameterExpression, RequiredParams, extraValue_, size_t);
SETTER_FOR_FIELD(ETSParameterExpression, LexerSaved, savedLexer_, util::StringView);
SETTER_FOR_CHILD(ETSParameterExpression, Spread, spread_, SpreadElement *);

ETSParameterExpression::ETSParameterExpression(AnnotatedExpression *const identOrSpread, bool isOptional,
                                               ArenaAllocator *const allocator)
    : AnnotationAllowed<Expression>(AstNodeType::ETS_PARAMETER_EXPRESSION, allocator)
{
    SetOptional(isOptional);

    if (identOrSpread == nullptr) {
        return;
    }
    identOrSpread->SetParent(this);
    SetRange(identOrSpread->Range());
    if (identOrSpread->IsIdentifier()) {
        ident_ = identOrSpread->AsIdentifier();
    } else if (identOrSpread->IsRestElement()) {
        spread_ = identOrSpread->AsRestElement();
        ES2PANDA_ASSERT(spread_->Argument()->IsIdentifier());
        ident_ = spread_->Argument()->AsIdentifier();
        ident_->SetParent(spread_);
    } else {
        ES2PANDA_UNREACHABLE();
    }

    EnableHistory();
}

ETSParameterExpression::ETSParameterExpression(AnnotatedExpression *const identOrSpread, bool isOptional,
                                               ArenaAllocator *const allocator, AstNodeHistory *history)
    : AnnotationAllowed<Expression>(AstNodeType::ETS_PARAMETER_EXPRESSION, allocator)
{
    SetOptional(isOptional);

    if (identOrSpread == nullptr) {
        return;
    }
    identOrSpread->SetParent(this);
    SetRange(identOrSpread->Range());
    if (identOrSpread->IsIdentifier()) {
        ident_ = identOrSpread->AsIdentifier();
    } else if (identOrSpread->IsRestElement()) {
        spread_ = identOrSpread->AsRestElement();
        ES2PANDA_ASSERT(spread_->Argument()->IsIdentifier());
        ident_ = spread_->Argument()->AsIdentifier();
        ident_->SetParent(spread_);
    } else {
        ES2PANDA_UNREACHABLE();
    }

    if (history != nullptr) {
        history_ = history;
    } else {
        EnableHistory();
    }
}


ETSParameterExpression::ETSParameterExpression(AnnotatedExpression *const identOrSpread, ir::Expression *initializer,
                                               ArenaAllocator *const allocator)
    : ETSParameterExpression(identOrSpread, true, allocator)
{
    SetInitializer(initializer);
    EnableHistory();
}

ETSParameterExpression::ETSParameterExpression(AnnotatedExpression *const identOrSpread, ir::Expression *initializer,
                                               ArenaAllocator *const allocator, AstNodeHistory *history)
    : ETSParameterExpression(identOrSpread, true, allocator)
{
    SetInitializer(initializer);

    if (history != nullptr) {
        history_ = history;
    } else {
        EnableHistory();
    }
}

const util::StringView &ETSParameterExpression::Name() const noexcept
{
    return Ident()->Name();
}

const Identifier *ETSParameterExpression::Ident() const noexcept
{
    RETURN_GET(ETSParameterExpression, ident_);
}

Identifier *ETSParameterExpression::Ident() noexcept
{
    RETURN_GET(ETSParameterExpression, ident_);
}

const SpreadElement *ETSParameterExpression::RestParameter() const noexcept
{
    RETURN_GET(ETSParameterExpression, spread_);
}

SpreadElement *ETSParameterExpression::RestParameter() noexcept
{
    RETURN_GET(ETSParameterExpression, spread_);
}

const Expression *ETSParameterExpression::Initializer() const noexcept
{
    RETURN_GET(ETSParameterExpression, initializer_);
}

Expression *ETSParameterExpression::Initializer() noexcept
{
    RETURN_GET(ETSParameterExpression, initializer_);
}

varbinder::Variable *ETSParameterExpression::Variable() const noexcept
{
    return Ident()->Variable();
}

TypeNode const *ETSParameterExpression::TypeAnnotation() const noexcept
{
    return !IsRestParameter() ? Ident()->TypeAnnotation() : Spread()->TypeAnnotation();
}

TypeNode *ETSParameterExpression::TypeAnnotation() noexcept
{
    return !IsRestParameter() ? Ident()->TypeAnnotation() : Spread()->TypeAnnotation();
}

void ETSParameterExpression::SetTypeAnnotation(TypeNode *typeNode) noexcept
{
    !IsRestParameter() ? Ident()->SetTsTypeAnnotation(typeNode) : Spread()->SetTsTypeAnnotation(typeNode);
}

void ETSParameterExpression::SetVariable(varbinder::Variable *const variable) noexcept
{
    Ident()->SetVariable(variable);
}

util::StringView ETSParameterExpression::LexerSaved() const noexcept
{
    RETURN_GET(ETSParameterExpression, savedLexer_);
}

void ETSParameterExpression::TransformChildren(const NodeTransformer &cb, std::string_view const transformationName)
{
    auto const spread = Spread();
    auto const ident = Ident();
    auto newNode = reinterpret_cast<ETSParameterExpression *>(GetOrCreateHistoryNode());
    if (IsRestParameter()) {
        if (auto *transformedNode = cb(spread); spread != transformedNode) {
            spread->SetTransformedNode(transformationName, transformedNode);
            SetSpread(transformedNode->AsRestElement());
        }
        CHANGEABLE_SET_CHILD(newNode);
        newNode->ident_ = Spread()->Argument()->AsIdentifier();
    } else {
        if (auto *transformedNode = cb(ident); ident != transformedNode) {
            ident->SetTransformedNode(transformationName, transformedNode);
            SetIdent(transformedNode->AsIdentifier());
        }
    }

    auto const initializer = Initializer();
    if (initializer != nullptr) {
        if (auto *transformedNode = cb(initializer); initializer != transformedNode) {
            initializer->SetTransformedNode(transformationName, transformedNode);
            SetInitializer(transformedNode->AsExpression());
        }
    }

    auto const &annotations = Annotations();
    for (size_t index = 0; index < annotations.size(); ++index) {
        if (auto *transformedNode = cb(annotations[index]); annotations[index] != transformedNode) {
            annotations[index]->SetTransformedNode(transformationName, transformedNode);
            SetValueAnnotations(transformedNode->AsAnnotationUsage(), index);
        }
    }
}

void ETSParameterExpression::Iterate(const NodeTraverser &cb) const
{
    if (IsRestParameter()) {
        auto const spread = GetHistoryNode()->AsETSParameterExpression()->spread_;
        cb(spread);
    } else {
        auto const ident = GetHistoryNode()->AsETSParameterExpression()->ident_;
        cb(ident);
    }

    auto const initializer = GetHistoryNode()->AsETSParameterExpression()->initializer_;
    if (initializer != nullptr) {
        cb(initializer);
    }

    for (auto *it : Annotations()) {
        cb(it);
    }
}

void ETSParameterExpression::Dump(ir::AstDumper *const dumper) const
{
    if (!IsRestParameter()) {
        dumper->Add({{"type", "ETSParameterExpression"},
                     {"name", Ident()},
                     {"initializer", AstDumper::Optional(Initializer())},
                     {"annotations", AstDumper::Optional(Annotations())}});
    } else {
        dumper->Add({{"type", "ETSParameterExpression"},
                     {"rest parameter", Spread()},
                     {"annotations", AstDumper::Optional(Annotations())}});
    }
}

void ETSParameterExpression::Dump(ir::SrcDumper *const dumper) const
{
    for (auto *anno : Annotations()) {
        anno->Dump(dumper);
    }

    if (IsRestParameter()) {
        Spread()->Dump(dumper);
    } else {
        auto const ident = Ident();
        auto const initializer= Initializer();
        if (ident != nullptr) {
            ES2PANDA_ASSERT(ident_->IsAnnotatedExpression());
            ident->Dump(dumper);
            if (initializer && initializer == nullptr) {
                dumper->Add("?");
            }
            auto typeAnnotation = ident->AsAnnotatedExpression()->TypeAnnotation();
            if (typeAnnotation != nullptr) {
                dumper->Add(": ");
                typeAnnotation->Dump(dumper);
            }
        }
        if (initializer != nullptr) {
            dumper->Add(" = ");
            initializer->Dump(dumper);
        }
    }
}

void ETSParameterExpression::Compile(compiler::PandaGen *const pg) const
{
    pg->GetAstCompiler()->Compile(this);
}

void ETSParameterExpression::Compile(compiler::ETSGen *const etsg) const
{
    etsg->GetAstCompiler()->Compile(this);
}

checker::Type *ETSParameterExpression::Check(checker::TSChecker *const checker)
{
    return checker->GetAnalyzer()->Check(this);
}

checker::VerifiedType ETSParameterExpression::Check(checker::ETSChecker *const checker)
{
    return {this, checker->GetAnalyzer()->Check(this)};
}

ETSParameterExpression *ETSParameterExpression::Clone(ArenaAllocator *const allocator, AstNode *const parent)
{
    auto *const identOrSpread = Spread() != nullptr ? Spread()->Clone(allocator, nullptr)->AsAnnotatedExpression()
                                                   : Ident()->Clone(allocator, nullptr)->AsAnnotatedExpression();
    auto *const initializer =
        Initializer() != nullptr ? Initializer()->Clone(allocator, nullptr)->AsExpression() : nullptr;

    auto *const clone = Initializer() != nullptr
                            ? allocator->New<ETSParameterExpression>(identOrSpread, initializer, allocator)
                            : allocator->New<ETSParameterExpression>(identOrSpread, isOptional_, allocator);
    identOrSpread->SetParent(clone);

    if (initializer != nullptr) {
        initializer->SetParent(clone);
    }

    if (parent != nullptr) {
        clone->SetParent(parent);
    }

    clone->SetRequiredParams(GetRequiredParams());

    if (!Annotations().empty()) {
        ArenaVector<AnnotationUsage *> annotationUsages {allocator->Adapter()};
        for (auto *annotationUsage : Annotations()) {
            annotationUsages.push_back(annotationUsage->Clone(allocator, clone)->AsAnnotationUsage());
        }
        clone->SetAnnotations(std::move(annotationUsages));
    }

    return clone;
}

ETSParameterExpression *ETSParameterExpression::Construct(ArenaAllocator *allocator)
{
    return allocator->New<ETSParameterExpression>(nullptr, false, allocator);
}

void ETSParameterExpression::CopyTo(AstNode *other) const
{
    auto otherImpl = other->AsETSParameterExpression();

    otherImpl->ident_ = ident_;
    otherImpl->initializer_ = initializer_;
    otherImpl->spread_ = spread_;
    otherImpl->savedLexer_ = savedLexer_;
    otherImpl->extraValue_ = extraValue_;
    otherImpl->isOptional_ = isOptional_;

    AnnotationAllowed<Expression>::CopyTo(other);
};

}  // namespace ark::es2panda::ir
