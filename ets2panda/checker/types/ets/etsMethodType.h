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

#ifndef ES2PANDA_COMPILER_CHECKER_TYPES_ETS_METHOD_TYPE_H
#define ES2PANDA_COMPILER_CHECKER_TYPES_ETS_METHOD_TYPE_H

#include "checker/types/type.h"
#include "checker/types/signature.h"
#include "ir/base/scriptFunction.h"

namespace ark::es2panda::checker {

class ETSMethodType : public Type {
public:
    ETSMethodType(util::StringView name, ArenaVector<Signature *> &&signatures);

    [[nodiscard]] util::StringView Name() const
    {
        return name_;
    }

    void AddCallSignature(Signature *signature);

    auto &CallSignatures()
    {
        return signatures_;
    }

    const auto &CallSignatures() const
    {
        return signatures_;
    }

    ArenaVector<Signature *> &GetExtensionFunctionSigs()
    {
        return extensionFunctionSigs_;
    }

    ArenaVector<Signature *> &GetExtensionAccessorSigs()
    {
        return extensionAccessorSigs_;
    }

    void SetHelperSignature(Signature *signature) noexcept
    {
        helperSignature_ = signature;
    }

    Signature *GetHelperSignature() const
    {
        return helperSignature_;
    }

    bool HasHelperSignature()
    {
        return helperSignature_ != nullptr;
    }

    template <class UnaryPredicate>
    Signature *FindSpecificSignature(UnaryPredicate predicate) const noexcept
    {
        auto const it = std::find_if(signatures_.cbegin(), signatures_.cend(), predicate);
        return it != signatures_.cend() ? *it : nullptr;
    }

    [[nodiscard]] Signature *FindSignature(const ir::ScriptFunction *func) const noexcept
    {
        return FindSpecificSignature([func](auto const *const sig) -> bool { return sig->Function() == func; });
    }

    [[nodiscard]] Signature *FindGetter() const noexcept
    {
        return FindSpecificSignature([](auto const *const sig) -> bool { return sig->Function()->IsGetter(); });
    }

    [[nodiscard]] Signature *FindSetter() const noexcept
    {
        return FindSpecificSignature([](auto const *const sig) -> bool { return sig->Function()->IsSetter(); });
    }

    [[nodiscard]] Signature *FirstAbstractSignature() const noexcept
    {
        return FindSpecificSignature(
            [](auto const *const sig) -> bool { return sig->HasSignatureFlag(SignatureFlags::ABSTRACT); });
    }

    [[nodiscard]] bool IsExtensionFunctionType() const
    {
        return !extensionFunctionSigs_.empty() || !extensionAccessorSigs_.empty();
    }

    [[nodiscard]] bool IsExtensionAccessorType() const
    {
        return !extensionAccessorSigs_.empty();
    }

    void AssignmentTarget([[maybe_unused]] TypeRelation *relation, [[maybe_unused]] Type *source) override
    {
        ES2PANDA_UNREACHABLE();
    }

    ETSArrowType *MethodToArrow(ETSChecker *checker);

    void CheckVarianceRecursively(TypeRelation *relation, VarianceFlag varianceFlag) override;

    ETSMethodType *Substitute(TypeRelation *relation, const Substitution *substitution) override;
    ETSMethodType *Instantiate(ArenaAllocator *allocator, TypeRelation *relation,
                               GlobalTypesHolder *globalTypes) override;

    void ToString(std::stringstream &ss, bool precise) const override;

    std::tuple<bool, bool> ResolveConditionExpr() const override
    {
        return {true, true};
    }

private:
    template <bool SHOULD_UPDATE_EXTENSION_SIGS>
    void AlignWithSignature(Signature *signature);

private:
    util::StringView const name_;
    ETSArrowType *invokeToArrowSignature_ {};
    Signature *helperSignature_ {};
    ArenaVector<Signature *> signatures_;
    ArenaVector<Signature *> extensionFunctionSigs_;
    ArenaVector<Signature *> extensionAccessorSigs_;
};

}  // namespace ark::es2panda::checker

#endif /* ES2PANDA_COMPILER_CHECKER_TYPES_ETS_METHOD_TYPE_H */
