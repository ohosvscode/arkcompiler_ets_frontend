/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include "overloadDefinition.h"
#include "checker/ETSchecker.h"

namespace ark::es2panda::ir {
PrivateFieldKind OverloadDefinition::ToPrivateFieldKind(bool const isStatic) const
{
    return isStatic ? PrivateFieldKind::STATIC_OVERLOAD : PrivateFieldKind::OVERLOAD;
}

void OverloadDefinition::ResolveReferences(const NodeTraverser &cb) const
{
    cb(key_);

    for (auto *it : VectorIterationGuard(overloadIdentifiers_)) {
        cb(it);
    }
}

void OverloadDefinition::TransformChildren(const NodeTransformer &cb, std::string_view const transformationName)
{
    cb(key_);
    for (auto *&it : VectorIterationGuard(overloadIdentifiers_)) {
        if (auto *transformedNode = cb(it); it != transformedNode) {
            it->SetTransformedNode(transformationName, transformedNode);
            it = transformedNode->AsMethodDefinition();
        }
    }
}

void OverloadDefinition::Iterate(const NodeTraverser &cb) const
{
    cb(key_);
    for (auto *it : VectorIterationGuard(overloadIdentifiers_)) {
        cb(it);
    }
}

void OverloadDefinition::Dump(ir::AstDumper *dumper) const
{
    dumper->Add({{"type", "OverloadDefinition"},
                 {"key", key_},
                 {"accessibility", AstDumper::Optional(AstDumper::ModifierToString(flags_))},
                 {"static", IsStatic()},
                 // {"overloads", overloads_},
                 {"overloadidentifiers", overloadIdentifiers_}});
}
// TODO SrcDumper for OverloadDefinition
void OverloadDefinition::Dump(ir::SrcDumper *dumper) const
{
    dumper->Add("overload decl src dump is not implement, overload ");
    key_->Dump(dumper);
    dumper->Add("{");
    for (auto *id : overloadIdentifiers_) {
        id->Dump(dumper);
        dumper->Add(", ");
    }
    dumper->Add("};");
    return;
}

void OverloadDefinition::Compile([[maybe_unused]] compiler::PandaGen *pg) const {}

checker::Type *OverloadDefinition::Check([[maybe_unused]] checker::TSChecker *checker)
{
    return nullptr;
}

checker::VerifiedType OverloadDefinition::Check([[maybe_unused]] checker::ETSChecker *checker)
{
    return {this, checker->GetAnalyzer()->Check(this)};
}
}  // namespace ark::es2panda::ir