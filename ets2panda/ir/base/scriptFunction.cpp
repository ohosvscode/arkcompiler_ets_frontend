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

#include "scriptFunction.h"

#include "checker/TSchecker.h"
#include "compiler/core/ETSGen.h"
#include "compiler/core/pandagen.h"
#include "ir/astDump.h"
#include "ir/srcDump.h"

namespace ark::es2panda::ir {

ScriptFunction::ScriptFunction(ArenaAllocator *allocator, ScriptFunctionData &&data)
    : AnnotationAllowed<AstNode>(AstNodeType::SCRIPT_FUNCTION, data.flags, allocator),
      irSignature_(std::move(data.signature)),
      body_(data.body),
      funcFlags_(data.funcFlags),
      lang_(data.lang),
      returnStatements_(allocator->Adapter())
{
    for (auto *param : irSignature_.Params()) {
        param->SetParent(this);
    }

    if (auto *returnType = irSignature_.ReturnType(); returnType != nullptr) {
        returnType->SetParent(this);
    }

    if (auto *typeParams = irSignature_.TypeParams(); typeParams != nullptr) {
        typeParams->SetParent(this);
    }
}

std::size_t ScriptFunction::FormalParamsLength() const noexcept
{
    std::size_t length = 0U;

    for (const auto *param : irSignature_.Params()) {
        if (param->IsRestElement() || param->IsAssignmentPattern()) {
            break;
        }

        ++length;
    }

    return length;
}

void ScriptFunction::SetIdent(Identifier *id) noexcept
{
    id_ = id;
    id_->SetParent(this);
}

ScriptFunction *ScriptFunction::Clone(ArenaAllocator *allocator, AstNode *parent)
{
    ArenaVector<ir::Expression *> params {allocator->Adapter()};
    ArenaVector<AnnotationUsage *> annotationUsages {allocator->Adapter()};
    for (auto *param : Params()) {
        params.push_back(param->Clone(allocator, nullptr)->AsExpression());
    }
    for (auto *annotationUsage : Annotations()) {
        annotationUsages.push_back(annotationUsage->Clone(allocator, nullptr)->AsAnnotationUsage());
    }
    auto *res = util::NodeAllocator::ForceSetParent<ScriptFunction>(
        allocator, allocator,
        ScriptFunctionData {
            body_ != nullptr ? body_->Clone(allocator, nullptr) : nullptr,
            FunctionSignature {
                TypeParams() != nullptr ? TypeParams()->Clone(allocator, nullptr)->AsTSTypeParameterDeclaration()
                                        : nullptr,
                std::move(params),
                ReturnTypeAnnotation() != nullptr ? ReturnTypeAnnotation()->Clone(allocator, nullptr)->AsTypeNode()
                                                  : nullptr},
            funcFlags_, flags_, lang_});
    res->SetParent(parent);
    res->SetAnnotations(std::move(annotationUsages));
    return res;
}

AstNode *ScriptFunction::CloneImpl(ArenaAllocator *allocator, AstNode *parent, [[maybe_unused]] CloneFlags options)
{
    ArenaVector<ir::Expression *> params {allocator->Adapter()};
    FunctionSignature signature {nullptr, std::move(params), nullptr};
    ScriptFunctionData data {nullptr, std::move(signature), funcFlags_, flags_, lang_};

    if (clone_ = allocator->New<ScriptFunction>(allocator, std::move(data)); clone_ != nullptr) {
        if (parent != nullptr) {
            clone_->SetParent(parent);
        }

        cloneAllocatorId_ = allocator->Id();
        auto cloneImpl = clone_->AsScriptFunction();
        cloneImpl->irSignature_ = irSignature_.DeepClone(allocator, options);
        cloneImpl->signature_ = signature_ == nullptr ? nullptr : signature_->DeepClone(allocator, options);
        cloneImpl->id_ = id_ == nullptr ? nullptr : id_->DeepClone(allocator, cloneImpl, options)->AsIdentifier();
        cloneImpl->scope_ =
            scope_ == nullptr ? nullptr : scope_->DeepClone<varbinder::FunctionScope>(allocator, options);

        if ((options & ir::CloneFlags::SKIP_FUNCTION_BODIES) != 0 ||
            ((options & ir::CloneFlags::SKIP_FUNCTION_BODIES_WITH_EXPLICIT_RETURN_TYPE) != 0 &&
             irSignature_.ReturnType() != nullptr)) {
            ArenaVector<Statement *> statements {allocator->Adapter()};
            cloneImpl->body_ =
                body_ == nullptr ? nullptr : allocator->New<BlockStatement>(allocator, std::move(statements));
        } else {
            cloneImpl->body_ = body_ == nullptr ? nullptr : body_->DeepClone(allocator, cloneImpl, options);
        }

        for (auto returnStatement : returnStatements_) {
            cloneImpl->returnStatements_.push_back(
                returnStatement->DeepClone(allocator, cloneImpl, options)->AsReturnStatement());
        }

        if (cloneImpl->TypeParams() != nullptr) {
            cloneImpl->TypeParams()->SetParent(cloneImpl);
        }

        if (cloneImpl->ReturnTypeAnnotation() != nullptr) {
            cloneImpl->ReturnTypeAnnotation()->SetParent(cloneImpl);
        }

        for (auto param : cloneImpl->Params()) {
            param->SetParent(cloneImpl);
        }

        /// NOTE(mivanov): Delete lines below
#if 0
        for (auto param : cloneImpl->signature_->TypeParams()) {
            param->Variable()->Declaration()->Node()->SetParent(cloneImpl);
        }

        if (cloneImpl->signature_->ReturnType() != nullptr) {
            cloneImpl->signature_->ReturnType()->Variable()->Declaration()->Node()->SetParent(cloneImpl);
        }

        for (auto param : cloneImpl->signature_->Params()) {
            param->Declaration()->Node()->SetParent(cloneImpl);
        }
#endif

        return cloneImpl;
    }

    UNREACHABLE();
}

void ScriptFunction::TransformChildren(const NodeTransformer &cb, std::string_view const transformationName)
{
    if (id_ != nullptr) {
        if (auto *transformedNode = cb(id_); id_ != transformedNode) {
            id_->SetTransformedNode(transformationName, transformedNode);
            id_ = transformedNode->AsIdentifier();
        }
    }

    irSignature_.TransformChildren(cb, transformationName);

    if (body_ != nullptr) {
        if (auto *transformedNode = cb(body_); body_ != transformedNode) {
            body_->SetTransformedNode(transformationName, transformedNode);
            body_ = transformedNode;
        }
    }

    for (auto *&it : VectorIterationGuard(Annotations())) {
        if (auto *transformedNode = cb(it); it != transformedNode) {
            it->SetTransformedNode(transformationName, transformedNode);
            it = transformedNode->AsAnnotationUsage();
        }
    }
}

void ScriptFunction::Iterate(const NodeTraverser &cb) const
{
    if (id_ != nullptr) {
        cb(id_);
    }
    irSignature_.Iterate(cb);
    if (body_ != nullptr) {
        cb(body_);
    }
    for (auto *it : VectorIterationGuard(Annotations())) {
        cb(it);
    }
}

void ScriptFunction::SetReturnTypeAnnotation(TypeNode *node) noexcept
{
    irSignature_.SetReturnType(node);
    if (node != nullptr) {
        node->SetParent(this);
    }
}

void ScriptFunction::Dump(ir::AstDumper *dumper) const
{
    const char *throwMarker = nullptr;
    if (IsThrowing()) {
        throwMarker = "throws";
    } else if (IsRethrowing()) {
        throwMarker = "rethrows";
    }
    dumper->Add({{"type", "ScriptFunction"},
                 {"id", AstDumper::Nullish(id_)},
                 {"generator", IsGenerator()},
                 {"async", IsAsyncFunc()},
                 {"expression", ((funcFlags_ & ir::ScriptFunctionFlags::EXPRESSION) != 0)},
                 {"params", irSignature_.Params()},
                 {"returnType", AstDumper::Optional(irSignature_.ReturnType())},
                 {"typeParameters", AstDumper::Optional(irSignature_.TypeParams())},
                 {"declare", AstDumper::Optional(IsDeclare())},
                 {"body", AstDumper::Optional(body_)},
                 {"annotations", AstDumper::Optional(Annotations())},
                 {"throwMarker", AstDumper::Optional(throwMarker)}});
}

void ScriptFunction::Dump(ir::SrcDumper *dumper) const
{
    if (TypeParams() != nullptr) {
        dumper->Add("<");
        TypeParams()->Dump(dumper);
        dumper->Add(">");
    }
    dumper->Add("(");
    for (auto param : Params()) {
        param->Dump(dumper);
        if (param != Params().back()) {
            dumper->Add(", ");
        }
    }
    dumper->Add(")");
    if (ReturnTypeAnnotation() != nullptr) {
        dumper->Add(": ");
        ReturnTypeAnnotation()->Dump(dumper);
    }

    if (IsThrowing()) {
        dumper->Add(" throws");
    } else if (IsRethrowing()) {
        dumper->Add(" rethrows");
    }

    if (HasBody()) {
        if (IsArrow()) {
            dumper->Add(" =>");
        }
        if (body_->IsBlockStatement()) {
            dumper->Add(" {");
            if (!body_->AsBlockStatement()->Statements().empty()) {
                dumper->IncrIndent();
                dumper->Endl();
                body_->Dump(dumper);
                dumper->DecrIndent();
                dumper->Endl();
            }
            dumper->Add("}");
        } else {
            dumper->Add(" ");
            body_->Dump(dumper);
        }
    }
    if (!IsArrow()) {
        dumper->Endl();
    }
}

void ScriptFunction::Compile(compiler::PandaGen *pg) const
{
    pg->GetAstCompiler()->Compile(this);
}
void ScriptFunction::Compile(compiler::ETSGen *etsg) const
{
    etsg->GetAstCompiler()->Compile(this);
}

checker::Type *ScriptFunction::Check(checker::TSChecker *checker)
{
    return checker->GetAnalyzer()->Check(this);
}

checker::VerifiedType ScriptFunction::Check(checker::ETSChecker *checker)
{
    return {this, checker->GetAnalyzer()->Check(this)};
}
}  // namespace ark::es2panda::ir
