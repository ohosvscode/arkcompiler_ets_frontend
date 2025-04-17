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

#include "classProperty.h"

#include "checker/ETSchecker.h"
#include "checker/TSchecker.h"
#include "compiler/core/ETSGen.h"
#include "compiler/core/pandagen.h"
#include "compiler/lowering/util.h"

namespace ark::es2panda::ir {

SETTER_FOR_FIELD(ClassProperty, DefaultAccessModifier, isDefault_, bool);
SETTER_FOR_CHILD(ClassProperty, TypeAnnotation, typeAnnotation_, TypeNode *);

void ClassProperty::TransformChildren(const NodeTransformer &cb, std::string_view const transformationName)
{
    auto * key = Key();
    if (key != nullptr) {
        if (auto *transformedNode = cb(key); key != transformedNode) {
            key->SetTransformedNode(transformationName, transformedNode);
            SetKey(transformedNode->AsExpression());
        }
    }

    auto * value = Value();
    if (value != nullptr) {
        if (auto *transformedNode = cb(value); value != transformedNode) {
            value->SetTransformedNode(transformationName, transformedNode);
            SetValue(transformedNode->AsExpression());
        }
    }

    auto * typeAnnotation = TypeAnnotation();
    if (typeAnnotation != nullptr) {
        if (auto *transformedNode = cb(typeAnnotation); typeAnnotation != transformedNode) {
            typeAnnotation->SetTransformedNode(transformationName, transformedNode);
            SetTypeAnnotation(static_cast<TypeNode *>(transformedNode));
        }
    }

    auto const &decorators = Decorators();
    for (size_t ix = 0; ix < decorators.size(); ix++) {
        if (auto *transformedNode = cb(decorators[ix]); decorators[ix] != transformedNode) {
            decorators[ix]->SetTransformedNode(transformationName, transformedNode);
            SetValueDecorators(transformedNode->AsDecorator(), ix);
        }
    }

    auto const &annotations = Annotations();
    for (size_t ix = 0; ix < annotations.size(); ix++) {
        if (auto *transformedNode = cb(annotations[ix]); annotations[ix] != transformedNode) {
            annotations[ix]->SetTransformedNode(transformationName, transformedNode);
            SetValueAnnotations(transformedNode->AsAnnotationUsage(), ix);
        }
    }
}

void ClassProperty::Iterate(const NodeTraverser &cb) const
{
    auto const key = GetHistoryNode()->AsClassProperty()->key_;
    cb(key);

    auto const value = GetHistoryNode()->AsClassProperty()->value_;
    if (value != nullptr) {
        cb(value);
    }

    if (TypeAnnotation() != nullptr) {
        cb(TypeAnnotation());
    }

    for (auto *it : VectorIterationGuard(Decorators())) {
        cb(it);
    }

    for (auto *it : Annotations()) {
        cb(it);
    }
}

void ClassProperty::Dump(ir::AstDumper *dumper) const
{
    dumper->Add({{"type", "ClassProperty"},
                 {"key", Key()},
                 {"value", AstDumper::Optional(Value())},
                 {"accessibility", AstDumper::Optional(AstDumper::ModifierToString(Modifiers()))},
                 {"static", IsStatic()},
                 {"readonly", IsReadonly()},
                 {"declare", IsDeclare()},
                 {"optional", IsOptionalDeclaration()},
                 {"computed", IsComputed()},
                 {"typeAnnotation", AstDumper::Optional(TypeAnnotation())},
                 {"definite", IsDefinite()},
                 {"decorators", Decorators()},
                 {"annotations", AstDumper::Optional(Annotations())}});
}

void ClassProperty::DumpPrefix(ir::SrcDumper *dumper) const
{
    for (auto *anno : Annotations()) {
        anno->Dump(dumper);
    }

    if (compiler::HasGlobalClassParent(this)) {
        dumper->Add("let ");
        return;
    }

    if (Parent() != nullptr && Parent()->IsClassDefinition() && !Parent()->AsClassDefinition()->IsLocal()) {
        if (IsPrivate()) {
            dumper->Add("private ");
        } else if (IsProtected()) {
            dumper->Add("protected ");
        } else if (IsInternal()) {
            dumper->Add("internal ");
        } else {
            dumper->Add("public ");
        }
    }

    if (IsStatic()) {
        dumper->Add("static ");
    }

    if (IsReadonly()) {
        dumper->Add("readonly ");
    }
}

void ClassProperty::Dump(ir::SrcDumper *dumper) const
{
    DumpPrefix(dumper);

    if (Key() != nullptr) {
        Key()->Dump(dumper);
    }

    if (IsOptionalDeclaration()) {
        dumper->Add("?");
    }

    if (TypeAnnotation() != nullptr) {
        dumper->Add(": ");
        TypeAnnotation()->Dump(dumper);
    }

    if (Value() != nullptr) {
        dumper->Add(" = ");
        Value()->Dump(dumper);
    }

    dumper->Add(";");
    dumper->Endl();
}

void ClassProperty::Compile(compiler::PandaGen *pg) const
{
    pg->GetAstCompiler()->Compile(this);
}

void ClassProperty::Compile(compiler::ETSGen *etsg) const
{
    etsg->GetAstCompiler()->Compile(this);
}

checker::Type *ClassProperty::Check(checker::TSChecker *checker)
{
    return checker->GetAnalyzer()->Check(this);
}

checker::VerifiedType ClassProperty::Check(checker::ETSChecker *checker)
{
    return {this, checker->GetAnalyzer()->Check(this)};
}

ClassProperty *ClassProperty::Clone(ArenaAllocator *const allocator, AstNode *const parent)
{
    auto *const key = Key()->Clone(allocator, nullptr)->AsExpression();
    auto *const value = Value() != nullptr ? Value()->Clone(allocator, nullptr)->AsExpression() : nullptr;
    auto *const typeAnnotation = TypeAnnotation() != nullptr ? TypeAnnotation()->Clone(allocator, nullptr) : nullptr;

    auto *const clone = allocator->New<ClassProperty>(key, value, typeAnnotation, Modifiers(), allocator, IsComputed());

    if (parent != nullptr) {
        clone->SetParent(parent);
    }

    key->SetParent(clone);
    if (value != nullptr) {
        value->SetTsType(Value()->TsType());
        value->SetParent(clone);
    }
    if (typeAnnotation != nullptr) {
        typeAnnotation->SetTsType(typeAnnotation->TsType());
        typeAnnotation->SetParent(clone);
    }

    for (auto *const decorator : Decorators()) {
        clone->AddDecorator(decorator->Clone(allocator, clone));
    }

    if (!Annotations().empty()) {
        ArenaVector<AnnotationUsage *> annotationUsages {allocator->Adapter()};
        for (auto *annotationUsage : Annotations()) {
            annotationUsages.push_back(annotationUsage->Clone(allocator, clone)->AsAnnotationUsage());
        }
        clone->SetAnnotations(std::move(annotationUsages));
    }

    clone->SetRange(Range());

    return clone;
}

ClassProperty *ClassProperty::Construct(ArenaAllocator *allocator)
{
    return allocator->New<ClassProperty>(nullptr, nullptr, nullptr, ModifierFlags::NONE, allocator, false);
}

void ClassProperty::CopyTo(AstNode *other) const
{
    auto otherImpl = other->AsClassProperty();

    otherImpl->typeAnnotation_ = typeAnnotation_;

    AnnotationAllowed<ClassElement>::CopyTo(other);
};

}  // namespace ark::es2panda::ir
