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

#include "signature.h"

#include "checker/ETSchecker.h"
#include "ets/etsObjectType.h"
#include "compiler/lowering/util.h"
#include "ets/etsTypeParameter.h"
#include "ets/etsUnionType.h"

namespace ark::es2panda::checker {

util::StringView Signature::InternalName() const
{
    return internalName_.Empty() && func_ != nullptr ? func_->Scope()->InternalName() : internalName_;
}

Signature *Signature::Substitute(TypeRelation *relation, const Substitution *substitution)
{
    if (substitution == nullptr || substitution->empty()) {
        return this;
    }
    auto *checker = relation->GetChecker()->AsETSChecker();
    auto *allocator = checker->ProgramAllocator();
    bool anyChange = false;
    SignatureInfo *newSigInfo = allocator->New<SignatureInfo>(allocator);

    if (!signatureInfo_->typeParams.empty()) {
        for (auto *tparam : signatureInfo_->typeParams) {
            auto *newTparam = tparam->Substitute(relation, substitution);
            newSigInfo->typeParams.push_back(newTparam);
            anyChange |= (newTparam != tparam);
        }
    }
    newSigInfo->minArgCount = signatureInfo_->minArgCount;

    for (auto *param : signatureInfo_->params) {
        auto *newParam = param;
        auto *newParamType = param->TsType()->Substitute(relation, substitution);
        if (newParamType != param->TsType()) {
            anyChange = true;
            newParam = param->Copy(allocator, param->Declaration());
            newParam->SetTsType(newParamType);
        }
        newSigInfo->params.push_back(newParam);
    }

    if (signatureInfo_->restVar != nullptr) {
        auto *newRestVar = signatureInfo_->restVar;
        auto *newRestType = signatureInfo_->restVar->TsType()->Substitute(relation, substitution);
        if (newRestType != signatureInfo_->restVar->TsType()) {
            anyChange = true;
            newRestVar = signatureInfo_->restVar->Copy(allocator, signatureInfo_->restVar->Declaration());
            newRestVar->SetTsType(newRestType);
        }
        newSigInfo->restVar = newRestVar;
    }

    if (!anyChange) {
        newSigInfo = signatureInfo_;
    }

    auto *newReturnType = returnType_->Substitute(relation, substitution);
    if (newReturnType == returnType_ && !anyChange) {
        return this;
    }

    return CreateSignatureForSubstitute(allocator, newSigInfo, newReturnType);
}

Signature *Signature::CreateSignatureForSubstitute(ArenaAllocator *allocator, SignatureInfo *sigInfo, Type *returnType)
{
    auto *result = allocator->New<Signature>(sigInfo, returnType, func_);
    result->flags_ = flags_;
    result->internalName_ = internalName_;
    result->ownerObj_ = ownerObj_;
    result->ownerVar_ = ownerVar_;
    return result;
}

void Signature::ToAssemblerType(std::stringstream &ss) const
{
    ss << compiler::Signatures::MANGLE_BEGIN;

    for (const auto *param : signatureInfo_->params) {
        param->TsType()->ToAssemblerTypeWithRank(ss);
        ss << compiler::Signatures::MANGLE_SEPARATOR;
    }

    if (signatureInfo_->restVar != nullptr) {
        signatureInfo_->restVar->TsType()->ToAssemblerTypeWithRank(ss);
        ss << compiler::Signatures::MANGLE_SEPARATOR;
    }

    returnType_->ToAssemblerTypeWithRank(ss);
    ss << compiler::Signatures::MANGLE_SEPARATOR;
}

Signature *Signature::Copy(ArenaAllocator *allocator, TypeRelation *relation, GlobalTypesHolder *globalTypes)
{
    SignatureInfo *copiedInfo = allocator->New<SignatureInfo>(signatureInfo_, allocator);

    for (size_t idx = 0U; idx < signatureInfo_->params.size(); ++idx) {
        auto *const paramType = signatureInfo_->params[idx]->TsType();
        if (paramType->HasTypeFlag(TypeFlag::GENERIC) && paramType->IsETSObjectType()) {
            copiedInfo->params[idx]->SetTsType(paramType->Instantiate(allocator, relation, globalTypes));
            auto originalTypeArgs = paramType->AsETSObjectType()->GetOriginalBaseType()->TypeArguments();
            copiedInfo->params[idx]->TsType()->AsETSObjectType()->SetTypeArguments(std::move(originalTypeArgs));
        } else {
            copiedInfo->params[idx]->SetTsType(
                ETSChecker::TryToInstantiate(paramType, allocator, relation, globalTypes));
        }
    }

    auto *const copiedSignature = allocator->New<Signature>(copiedInfo, returnType_, func_);
    copiedSignature->flags_ = flags_;
    copiedSignature->internalName_ = internalName_;
    copiedSignature->ownerObj_ = ownerObj_;
    copiedSignature->ownerVar_ = ownerVar_;

    return copiedSignature;
}

void Signature::ToString(std::stringstream &ss, const varbinder::Variable *variable, bool printAsMethod,
                         bool precise) const
{
    if (!signatureInfo_->typeParams.empty()) {
        ss << "<";
        for (auto it = signatureInfo_->typeParams.begin(); it != signatureInfo_->typeParams.end(); ++it) {
            (*it)->ToString(ss, precise);
            if (std::next(it) != signatureInfo_->typeParams.end()) {
                ss << ", ";
            }
        }
        ss << ">";
    }

    ss << "(";

    for (auto it = signatureInfo_->params.begin(); it != signatureInfo_->params.end(); it++) {
        ss << (!(*it)->Name().StartsWith(compiler::GENSYM_CORE) ? (*it)->Name().Utf8() : compiler::DUMMY_ID);

        if ((*it)->HasFlag(varbinder::VariableFlags::OPTIONAL)) {
            ss << "?";
        }

        ss << ": ";

        (*it)->TsType()->ToString(ss, precise);

        if (std::next(it) != signatureInfo_->params.end()) {
            ss << ", ";
        }
    }

    if (signatureInfo_->restVar != nullptr) {
        if (!signatureInfo_->params.empty()) {
            ss << ", ";
        }

        ss << "...";
        ss << (!signatureInfo_->restVar->Name().StartsWith(compiler::GENSYM_CORE)
                   ? signatureInfo_->restVar->Name().Utf8()
                   : compiler::DUMMY_ID);
        ss << ": ";
        signatureInfo_->restVar->TsType()->ToString(ss, precise);
    }

    ss << ")";

    if (printAsMethod || (variable != nullptr && variable->HasFlag(varbinder::VariableFlags::METHOD))) {
        ss << ": ";
    } else {
        ss << " => ";
    }

    returnType_->ToString(ss, precise);

    if (HasSignatureFlag(SignatureFlags::THROWS)) {
        ss << " throws";
    } else if (HasSignatureFlag(SignatureFlags::RETHROWS)) {
        ss << " rethrows";
    }
}

std::string Signature::ToString() const
{
    std::stringstream ss;
    ToString(ss, nullptr);
    return ss.str();
}

bool Signature::HasSameTypeParam(TypeRelation *relation, ETSTypeParameter const *typeParam, Type const *type)
{
    auto checkType = [relation, typeParam](Type const *paramType) {
        if (paramType->IsETSTypeParameter()) {
            return relation->IsIdenticalTo(typeParam, paramType);
        }
        if (Signature::HasSameTypeParam(relation, typeParam, paramType)) {
            return true;
        }
        if (relation->IsSupertypeOf(typeParam->GetConstraintType(), paramType)) {
            return true;
        }
        return false;
    };

    if (type->IsETSObjectType() && type->AsETSObjectType()->IsGeneric()) {
        for (auto argument : type->AsETSObjectType()->TypeArguments()) {
            return checkType(argument);
        }
    }
    if (type->IsETSArrayType()) {
        auto elementType = type->AsETSArrayType()->ElementType();
        return checkType(elementType);
    }
    return false;
}

static bool CompatibleTypeParamConstraints(TypeRelation *relation, ETSTypeParameter const *typeParam,
                                           Type const *otherParam)
{
    auto *constraint1 = typeParam->GetConstraintType();
    if (otherParam->IsETSTypeParameter()) {
        auto *constraint2 = otherParam->AsETSTypeParameter()->GetConstraintType();
        if (relation->IsSupertypeOf(constraint1, constraint2) || relation->IsSupertypeOf(constraint2, constraint1)) {
            return true;
        }
    }
    if (Signature::HasSameTypeParam(relation, typeParam->AsETSTypeParameter(), otherParam)) {
        return false;
    }
    if (otherParam->IsETSUnionType()) {
        for (auto constituent : otherParam->AsETSUnionType()->ConstituentTypes()) {
            if (CompatibleTypeParamConstraints(relation, typeParam, constituent)) {
                return true;
            }
        }
    }

    return relation->IsSupertypeOf(constraint1, otherParam);
}

static bool ContainsGenericWithTypeParam(Type const *type)
{
    if (type->IsETSObjectType() && type->AsETSObjectType()->IsGeneric()) {
        for (auto argument : type->AsETSObjectType()->TypeArguments()) {
            if (argument->IsETSTypeParameter()) {
                return true;
            }
            if (argument->IsETSObjectType()) {
                return ContainsGenericWithTypeParam(argument);
            }
        }
    }
    return false;
}

static bool ContainsArrayWithTypeParam(Type const *type)
{
    if (type->IsETSArrayType()) {
        auto elementType = type->AsETSArrayType()->ElementType();
        if (elementType->IsETSTypeParameter()) {
            return true;
        }
        if (elementType->IsETSObjectType()) {
            return ContainsGenericWithTypeParam(type->AsETSArrayType()->ElementType());
        }
        if (elementType->IsETSArrayType()) {
            return ContainsArrayWithTypeParam(type->AsETSArrayType()->ElementType());
        }
    }
    return false;
}

static bool HasSameBasedGenericParam(TypeRelation *relation, ETSObjectType const *genericParam, Type const *otherParam)
{
    if (otherParam->IsETSUnionType()) {
        for (auto constituent : otherParam->AsETSUnionType()->ConstituentTypes()) {
            if (HasSameBasedGenericParam(relation, genericParam, constituent)) {
                return true;
            }
        }
    }
    if (genericParam->IsSameBasedGeneric(relation, otherParam)) {
        for (size_t idx = 0; idx < genericParam->TypeArguments().size(); idx++) {
            auto argument1 = genericParam->TypeArguments()[idx];
            auto argument2 = otherParam->AsETSObjectType()->TypeArguments()[idx];
            if (!Signature::OverloadEquivalentForParameter(relation, argument1, argument2)) {
                return false;
            }
        }
        return true;
    }
    return false;
}

static bool HasSameArrayParam(TypeRelation *relation, ETSArrayType const *arrayParam, Type const *otherParam)
{
    if (otherParam->IsETSUnionType()) {
        for (auto constituent : otherParam->AsETSUnionType()->ConstituentTypes()) {
            if (HasSameArrayParam(relation, arrayParam, constituent)) {
                return true;
            }
        }
    }
    if (otherParam->IsETSArrayType()) {
        auto element1 = arrayParam->ElementType();
        auto element2 = otherParam->AsETSArrayType()->ElementType();
        return Signature::OverloadEquivalentForParameter(relation, element1, element2);
    }
    return false;
}

bool Signature::OverloadEquivalentForParameter(TypeRelation *relation, Type const *p1, Type const *p2)
{
    if (relation->IsIdenticalTo(p1, p2)) {
        return true;
    }
    if (p1->IsETSTypeParameter() || p2->IsETSTypeParameter()) {
        auto typeParam = p1->IsETSTypeParameter() ? p1 : p2;
        auto otherParam = typeParam == p1 ? p2 : p1;
        if (CompatibleTypeParamConstraints(relation, typeParam->AsETSTypeParameter(), otherParam)) {
            return true;
        }
    } else if (ContainsGenericWithTypeParam(p1) || ContainsGenericWithTypeParam(p2)) {
        auto genericParam = p1;
        auto otherParam = p2;
        if (!ContainsGenericWithTypeParam(p1)) {
            genericParam = p2;
            otherParam = p1;
        }
        return HasSameBasedGenericParam(relation, genericParam->AsETSObjectType(), otherParam);
    } else if (ContainsArrayWithTypeParam(p1) || ContainsArrayWithTypeParam(p2)) {
        auto arrayParam = p1;
        auto otherParam = p2;
        if (!ContainsArrayWithTypeParam(p1)) {
            arrayParam = p2;
            otherParam = p1;
        }
        return HasSameArrayParam(relation, arrayParam->AsETSArrayType(), otherParam);
    }
    if (p1->IsETSUnionType() && p2->IsETSUnionType()) {
        for (auto constituent : p1->AsETSUnionType()->ConstituentTypes()) {
            if (OverloadEquivalentForParameter(relation, constituent, p2)) {
                return true;
            }
        }

        for (auto constituent : p2->AsETSUnionType()->ConstituentTypes()) {
            if (OverloadEquivalentForParameter(relation, constituent, p1)) {
                return true;
            }
        }
    }
    return false;
}

// this function intentionally ignores relation->Result
static bool MethodSignaturesAreCompatible(TypeRelation *relation, bool checkIdentical, Signature *const super,
                                          Signature *const sub)
{
    ES2PANDA_ASSERT(!sub->HasRestParameter() || (sub->ArgCount() == sub->MinArgCount()));
    ES2PANDA_ASSERT(!super->HasRestParameter() || (super->ArgCount() == super->MinArgCount()));

    if (sub->ArgCount() != super->ArgCount()) {
        return false;
    }

    if (sub->HasRestParameter() != super->HasRestParameter()) {
        return false;
    }

    auto const areCompatible = [relation, checkIdentical](Type *superT, Type *subT) {
        return checkIdentical ? Signature::OverloadEquivalentForParameter(relation, superT, subT)
                              : relation->IsSupertypeOf(superT, subT);
    };
    if (!relation->NoReturnTypeCheck() && !areCompatible(super->ReturnType(), sub->ReturnType())) {
        return false;
    }
    for (size_t idx = 0; idx < sub->ArgCount(); ++idx) {
        if (!areCompatible(sub->Params()[idx]->TsType(), super->Params()[idx]->TsType())) {
            return false;
        }
    }
    return !sub->HasRestParameter() || areCompatible(sub->RestVar()->TsType(), super->RestVar()->TsType());
}

void Signature::IsSubtypeOf(TypeRelation *relation, Signature *super)
{
    auto sub = this;
    if (sub->HasSignatureFlag(SignatureFlags::GETTER_OR_SETTER) !=
        super->HasSignatureFlag(SignatureFlags::GETTER_OR_SETTER)) {
        relation->Result(false);
        return;
    }

    if (!relation->GetChecker()->IsETSChecker() && sub->MinArgCount() != super->MinArgCount() &&
        sub->RestVar() == nullptr && super->RestVar() == nullptr) {
        relation->Result(false);
        return;
    }

    relation->Result(MethodSignaturesAreCompatible(relation, !relation->IsOverridingCheck(), super, sub));
}

// This function is not used by ets extension
void Signature::AssignmentTarget([[maybe_unused]] TypeRelation *relation, [[maybe_unused]] Signature *source)
{
    if (signatureInfo_->restVar == nullptr && source->MinArgCount() > signatureInfo_->params.size()) {
        relation->Result(false);
        return;
    }

    for (size_t i = 0; i < source->Params().size(); i++) {
        if (signatureInfo_->restVar == nullptr && i >= Params().size()) {
            break;
        }

        if (signatureInfo_->restVar != nullptr) {
            relation->IsAssignableTo(source->Params()[i]->TsType(), signatureInfo_->restVar->TsType());

            if (!relation->IsTrue()) {
                return;
            }

            continue;
        }

        relation->IsAssignableTo(source->Params()[i]->TsType(), Params()[i]->TsType());

        if (!relation->IsTrue()) {
            return;
        }
    }

    relation->IsAssignableTo(source->ReturnType(), returnType_);

    if (relation->IsTrue() && signatureInfo_->restVar != nullptr && source->RestVar() != nullptr) {
        relation->IsAssignableTo(source->RestVar()->TsType(), signatureInfo_->restVar->TsType());
    }
}

Signature *Signature::ToArrowSignature(ETSChecker *checker)
{
    auto *allocator = checker->ProgramAllocator();
    auto *sigInfo = allocator->New<SignatureInfo>(signatureInfo_, allocator);
    for (auto param : sigInfo->params) {
        param->SetTsType(checker->MaybeBoxType(param->TsType()));
    }
    auto *retType = checker->MaybeBoxType(returnType_);

    auto *resultSig = allocator->New<Signature>(sigInfo, retType);
    resultSig->flags_ = flags_;
    resultSig->SetOwner(Owner());
    resultSig->SetOwnerVar(OwnerVar());
    ES2PANDA_ASSERT(!resultSig->HasFunction());
    return resultSig;
}

}  // namespace ark::es2panda::checker
