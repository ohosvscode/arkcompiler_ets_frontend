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

#include "etsNonNullishType.h"
#include "checker/ETSchecker.h"

namespace ark::es2panda::ir {
void ETSNonNullishType::TransformChildren([[maybe_unused]] const NodeTransformer &cb,
                                          [[maybe_unused]] std::string_view const transformationName)
{
    if (auto *transformedNode = cb(type_); type_ != transformedNode) {
        type_->SetTransformedNode(transformationName, transformedNode);
        type_ = static_cast<TypeNode *>(transformedNode);
    }
}

void ETSNonNullishType::Iterate([[maybe_unused]] const NodeTraverser &cb) const
{
    cb(type_);
}

void ETSNonNullishType::Dump(ir::AstDumper *dumper) const
{
    dumper->Add({{"type", "ETSNonNullishType"}, {"typeNode", type_}});
}

void ETSNonNullishType::Dump(ir::SrcDumper *dumper) const
{
    for (auto *anno : Annotations()) {
        anno->Dump(dumper);
    }
    type_->Dump(dumper);
    dumper->Add("!");
}

void ETSNonNullishType::Compile([[maybe_unused]] compiler::PandaGen *pg) const
{
    ES2PANDA_UNREACHABLE();
}

checker::Type *ETSNonNullishType::Check([[maybe_unused]] checker::TSChecker *checker)
{
    ES2PANDA_UNREACHABLE();
}

checker::VerifiedType ETSNonNullishType::Check([[maybe_unused]] checker::ETSChecker *checker)
{
    return {this, checker->GetAnalyzer()->Check(this)};
}

checker::Type *ETSNonNullishType::GetType([[maybe_unused]] checker::ETSChecker *checker)
{
    return TsType() != nullptr ? TsType() : Check(checker);
}

ETSNonNullishType *ETSNonNullishType::Clone(ArenaAllocator *allocator, AstNode *parent)
{
    TypeNode *type = type_->Clone(allocator, nullptr);
    ETSNonNullishType *clone = allocator->New<ir::ETSNonNullishType>(type, allocator);
    clone->SetParent(parent);
    clone->type_->SetParent(clone);
    return clone;
}
}  // namespace ark::es2panda::ir
