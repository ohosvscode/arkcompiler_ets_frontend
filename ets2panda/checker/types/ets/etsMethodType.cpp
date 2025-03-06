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

#include "checker/ETSchecker.h"
#include "checker/types/globalTypesHolder.h"

namespace ark::es2panda::checker {

ETSMethodType::ETSMethodType(util::StringView name, ArenaVector<Signature *> &&signatures)
    : Type(TypeFlag::ETS_METHOD),
      name_(name),
      signatures_(std::move(signatures)),
      extensionFunctionSigs_(signatures_.get_allocator()),
      extensionAccessorSigs_(signatures_.get_allocator())
{
    for (auto *sig : signatures_) {
        AlignWithSignature<true>(sig);
    }
}

template <bool SHOULD_UPDATE_EXTENSION_SIGS>
void ETSMethodType::AlignWithSignature(Signature *signature)
{
    if (signature->Function()->IsGetter()) {
        AddTypeFlag(TypeFlag::GETTER);
    } else if (signature->Function()->IsSetter()) {
        AddTypeFlag(TypeFlag::SETTER);
    }
    // NOTE(dkofanov): #22951. Why the behavior should differ when signatures populated via constructor and
    // 'AddCallSignature'?
    if constexpr (SHOULD_UPDATE_EXTENSION_SIGS) {
        if (signature->IsExtensionAccessor()) {
            extensionAccessorSigs_.emplace_back(signature);
        } else if (signature->IsExtensionFunction()) {
            extensionFunctionSigs_.emplace_back(signature);
        }
    }
}

void ETSMethodType::AddCallSignature(Signature *signature)
{
    signatures_.push_back(signature);
    AlignWithSignature<false>(signature);
}

void ETSMethodType::ToString(std::stringstream &ss, bool precise) const
{
    signatures_[0]->ToString(ss, nullptr, false, precise);
}

ETSArrowType *ETSMethodType::MethodToArrow(ETSChecker *checker)
{
    auto &cached = invokeToArrowSignature_;
    if (LIKELY(cached != nullptr)) {
        return cached;
    }

    ES2PANDA_ASSERT(CallSignatures().size() == 1);
    return cached = checker->CreateETSArrowType(CallSignatures()[0]);
}

ETSMethodType *ETSMethodType::Instantiate(ArenaAllocator *allocator, TypeRelation *relation,
                                          GlobalTypesHolder *globalTypes)
{
    auto signatures = ArenaVector<Signature *>(allocator->Adapter());
    for (auto *const signature : signatures_) {
        signatures.emplace_back(signature->Copy(allocator, relation, globalTypes));
    }
    return allocator->New<ETSMethodType>(name_, std::move(signatures));
}

ETSMethodType *ETSMethodType::Substitute(TypeRelation *relation, const Substitution *substitution)
{
    if (substitution != nullptr && !substitution->empty()) {
        auto *const allocator = relation->GetChecker()->Allocator();

        auto signatures = ArenaVector<Signature *>(allocator->Adapter());
        bool anyChange = false;

        for (auto *const signature : signatures_) {
            auto *newSignature = signature->Substitute(relation, substitution);
            anyChange |= newSignature != signature;
            signatures.emplace_back(newSignature);
        }

        if (anyChange) {
            return allocator->New<ETSMethodType>(name_, std::move(signatures));
        }
    }

    return this;
}

void CheckSignatureVariance(Signature *sig, TypeRelation *relation, VarianceFlag varianceFlag);

void ETSMethodType::CheckVarianceRecursively(TypeRelation *relation, VarianceFlag varianceFlag)
{
    for (auto *sig : CallSignatures()) {
        CheckSignatureVariance(sig, relation, varianceFlag);
    }
}

}  // namespace ark::es2panda::checker
