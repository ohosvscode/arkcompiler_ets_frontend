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

ETSArrowType::ETSArrowType(ETSChecker *checker, Signature *signature)
    : Type(TypeFlag::ARROW),
      assemblerName_(checker->GlobalBuiltinFunctionType(signature->MinArgCount(), signature->HasRestParameter())
                         ->AsETSObjectType()
                         ->AssemblerName()),
      signature_(signature->ToArrowSignature(checker))
{
}

// #22951: proper this type implementation
static void HackThisParameterInExtensionFunctionInvoke(ETSObjectType *interface, size_t arity)
{
    auto invokeName = FunctionalInterfaceInvokeName(arity, false);
    auto &callSigsOfInvoke0 = interface->AsETSObjectType()
                                  ->GetOwnProperty<checker::PropertyType::INSTANCE_METHOD>(util::StringView(invokeName))
                                  ->TsType()
                                  ->AsETSMethodType()
                                  ->CallSignatures();
    for (auto sig : callSigsOfInvoke0) {
        sig->AddSignatureFlag(SignatureFlags::THIS_RETURN_TYPE);
    }
}

static ETSObjectType *FunctionTypeToFunctionalInterfaceType(ETSChecker *checker, Signature *signature, size_t arity)
{
    // #22951: remove flags that affect ETSObjectType::Substitute
    bool isExtensionHack = signature->HasSignatureFlag(SignatureFlags::EXTENSION_FUNCTION);

    if (signature->RestVar() != nullptr) {
        auto *functionN = checker->GlobalBuiltinFunctionType(arity, true)->AsETSObjectType();
        auto *substitution = checker->NewSubstitution();
        auto *elementType = checker->GetElementTypeOfArray(signature->RestVar()->TsType());
        substitution->emplace(functionN->TypeArguments()[0]->AsETSTypeParameter(), checker->MaybeBoxType(elementType));
        return functionN->Substitute(checker->Relation(), substitution, true, isExtensionHack);
    }

    ES2PANDA_ASSERT(arity >= signature->MinArgCount() && arity <= signature->ArgCount());

    // Note: FunctionN is not supported yet
    if (arity >= checker->GetGlobalTypesHolder()->VariadicFunctionTypeThreshold()) {
        return nullptr;
    }

    auto *funcIface = checker->GlobalBuiltinFunctionType(arity, false)->AsETSObjectType();
    auto *substitution = checker->NewSubstitution();

    for (size_t i = 0; i < arity; i++) {
        substitution->emplace(funcIface->TypeArguments()[i]->AsETSTypeParameter(),
                              checker->MaybeBoxType(signature->Params()[i]->TsType()));
    }
    substitution->emplace(funcIface->TypeArguments()[arity]->AsETSTypeParameter(),
                          checker->MaybeBoxType(signature->ReturnType()));
    auto result = funcIface->Substitute(checker->Relation(), substitution, true, isExtensionHack);

    if (signature->HasSignatureFlag(SignatureFlags::THIS_RETURN_TYPE)) {
        HackThisParameterInExtensionFunctionInvoke(result, arity);
    }
    return result;
}

ETSObjectType *ETSArrowType::ArrowToFunctionalInterface(ETSChecker *checker)
{
    auto &cached = arrowToFuncInterface_;
    if (LIKELY(cached != nullptr)) {
        return cached;
    }
    return cached = FunctionTypeToFunctionalInterfaceType(checker, ArrowSignature(), ArrowSignature()->MinArgCount());
}

ETSObjectType *ETSArrowType::ArrowToFunctionalInterfaceDesiredArity(ETSChecker *checker, size_t arity)
{
    if (LIKELY(arity == ArrowSignature()->MinArgCount())) {
        return ArrowToFunctionalInterface(checker);
    }
    return FunctionTypeToFunctionalInterfaceType(checker, ArrowSignature(), arity);
}

void ETSArrowType::ToString(std::stringstream &ss, bool precise) const
{
    signature_->ToString(ss, nullptr, false, precise);
}

// Method types do not participate in most type relations
static inline void AssertNoMethodsInFunctionRelation([[maybe_unused]] Type *left, [[maybe_unused]] Type *right)
{
    ES2PANDA_ASSERT(!left->IsETSMethodType());
    ES2PANDA_ASSERT(!right->IsETSMethodType());
}

static Signature *EnhanceSignatureSubstitution(TypeRelation *relation, Signature *super, Signature *sub)
{
    auto checker = relation->GetChecker()->AsETSChecker();
    auto *substitution = checker->NewSubstitution();

    auto const enhance = [checker, sub, substitution](Type *param, Type *arg) {
        return checker->EnhanceSubstitutionForType(sub->GetSignatureInfo()->typeParams, param, arg, substitution);
    };
    for (size_t ix = 0; ix < super->MinArgCount(); ix++) {
        if (!enhance(sub->GetSignatureInfo()->params[ix]->TsType(), super->GetSignatureInfo()->params[ix]->TsType())) {
            return nullptr;
        }
    }
    if (super->RestVar() != nullptr) {
        if (!enhance(sub->RestVar()->TsType(), super->RestVar()->TsType())) {
            return nullptr;
        }
    }
    return sub->Substitute(relation, substitution);
}

static uint8_t SignatureThrowKindToOrder(Signature *sig)
{
    return sig->HasSignatureFlag(SignatureFlags::THROWS)     ? 0U
           : sig->HasSignatureFlag(SignatureFlags::RETHROWS) ? 1U
                                                             : 2U;
}

static bool SignatureIsSupertypeOf(TypeRelation *relation, Signature *super, Signature *sub)
{
    if (super->MinArgCount() < sub->MinArgCount()) {
        return false;
    }
    if ((super->RestVar() != nullptr && sub->RestVar() == nullptr) ||
        (super->RestVar() == nullptr && sub->RestVar() != nullptr)) {
        return false;
    }
    if (!sub->GetSignatureInfo()->typeParams.empty()) {
        sub = EnhanceSignatureSubstitution(relation, super, sub);
        if (sub == nullptr) {
            return false;
        }
    }
    for (size_t idx = 0; idx != sub->MinArgCount(); idx++) {
        if (!relation->IsSupertypeOf(sub->Params()[idx]->TsType(), super->Params()[idx]->TsType())) {
            return false;
        }
    }
    if (super->RestVar() != nullptr && !relation->IsSupertypeOf(sub->RestVar()->TsType(), super->RestVar()->TsType())) {
        return false;
    }
    if (!relation->IsSupertypeOf(super->ReturnType(), sub->ReturnType())) {
        return false;
    }
    return SignatureThrowKindToOrder(super) <= SignatureThrowKindToOrder(sub);
}

static ETSArrowType *TryCoerceToArrowType(TypeRelation *relation, Type *type)
{
    if (type->IsETSArrowType()) {
        return type->AsETSArrowType();
    }
    if (type->IsETSObjectType() && type->AsETSObjectType()->HasObjectFlag(ETSObjectFlags::FUNCTIONAL)) {
        auto checker = relation->GetChecker()->AsETSChecker();
        return type->AsETSObjectType()->GetFunctionalInterfaceInvokeType()->MethodToArrow(checker);
    }
    return nullptr;
}

void ETSArrowType::Identical(TypeRelation *relation, Type *other)
{
    AssertNoMethodsInFunctionRelation(this, other);

    ETSArrowType *const otherFnType = TryCoerceToArrowType(relation, other);
    if (otherFnType == nullptr) {
        relation->Result(false);
        return;
    }

    relation->Result(SignatureIsSupertypeOf(relation, this->ArrowSignature(), otherFnType->ArrowSignature()) &&
                     SignatureIsSupertypeOf(relation, otherFnType->ArrowSignature(), this->ArrowSignature()));
}

bool ETSArrowType::AssignmentSource(TypeRelation *relation, Type *target)
{
    AssertNoMethodsInFunctionRelation(this, target);

    // this should be defined by the dynamic type itself
    if (target->IsETSDynamicType()) {
        ES2PANDA_ASSERT(relation->GetNode() != nullptr);
        if (relation->GetNode()->IsArrowFunctionExpression()) {
            ES2PANDA_ASSERT(ArrowSignature()->HasSignatureFlag(SignatureFlags::CALL));
            return relation->Result(true);
        }
        return relation->Result(false);
    }

    return relation->IsSupertypeOf(target, this);
}

void ETSArrowType::IsSupertypeOf(TypeRelation *relation, Type *source)
{
    AssertNoMethodsInFunctionRelation(this, source);

    ETSArrowType *const sourceFnType = TryCoerceToArrowType(relation, source);
    if (sourceFnType == nullptr) {
        relation->Result(false);
        return;
    }

    relation->Result(SignatureIsSupertypeOf(relation, this->ArrowSignature(), sourceFnType->ArrowSignature()));
}

void ETSArrowType::AssignmentTarget(TypeRelation *relation, Type *source)
{
    AssertNoMethodsInFunctionRelation(this, source);

    relation->IsSupertypeOf(this, source);
}

ETSArrowType *ETSArrowType::Instantiate(ArenaAllocator *allocator, TypeRelation *relation,
                                        [[maybe_unused]] GlobalTypesHolder *globalTypes)
{
    auto checker = relation->GetChecker()->AsETSChecker();
    return allocator->New<ETSArrowType>(checker, ArrowSignature());
}

ETSArrowType *ETSArrowType::Substitute(TypeRelation *relation, const Substitution *substitution)
{
    if (substitution != nullptr && !substitution->empty()) {
        auto *newSignature = ArrowSignature()->Substitute(relation, substitution);
        if (newSignature != ArrowSignature()) {
            auto *const checker = relation->GetChecker()->AsETSChecker();
            return checker->Allocator()->New<ETSArrowType>(relation->GetChecker()->AsETSChecker(), newSignature);
        }
    }
    return this;
}

void ETSArrowType::Cast(TypeRelation *relation, Type *target)
{
    AssertNoMethodsInFunctionRelation(this, target);

    if (target->IsETSObjectType() && target->AsETSObjectType()->IsGlobalETSObjectType()) {
        relation->Result(true);
        return;
    }
}

void ETSArrowType::CastTarget(TypeRelation *relation, Type *source)
{
    AssertNoMethodsInFunctionRelation(this, source);

    if (relation->IsSupertypeOf(this, source)) {
        relation->RemoveFlags(TypeRelationFlag::UNCHECKED_CAST);
        return;
    }

    relation->Result(relation->InCastingContext());
}

void ETSArrowType::IsSubtypeOf(TypeRelation *relation, Type *target)
{
    AssertNoMethodsInFunctionRelation(this, target);

    ETSChecker *checker = relation->GetChecker()->AsETSChecker();

    // fastpath
    if (relation->IsSupertypeOf(target, checker->GlobalBuiltinFunctionType())) {
        relation->Result(true);
        return;
    }

    // fastpath, as `IsSupertypeOf` will fail in this case
    if (target->IsETSArrowType()) {
        return;
    }

    relation->IsSupertypeOf(target, ArrowToFunctionalInterface(checker));
}

void ETSArrowType::ToAssemblerType([[maybe_unused]] std::stringstream &ss) const
{
    ss << assemblerName_;
}

// #22952: some function types are still in AST
static std::string FunctionAssemblyTypeFromArity(uint32_t arity)
{
    return "std.core.Function" + std::to_string(arity);
}

void ETSArrowType::ToDebugInfoType([[maybe_unused]] std::stringstream &ss) const
{
    ss << FunctionAssemblyTypeFromArity(ArrowSignature()->MinArgCount());
}

void CheckSignatureVariance(Signature *sig, TypeRelation *relation, VarianceFlag varianceFlag);

void ETSArrowType::CheckVarianceRecursively(TypeRelation *relation, VarianceFlag varianceFlag)
{
    CheckSignatureVariance(ArrowSignature(), relation, varianceFlag);
}

}  // namespace ark::es2panda::checker
