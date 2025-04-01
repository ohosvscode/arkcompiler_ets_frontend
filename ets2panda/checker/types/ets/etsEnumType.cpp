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

#include "etsEnumType.h"

#include "checker/ets/conversion.h"
#include "checker/types/ets/etsUnionType.h"
#include "checker/types/ets/types.h"
#include "ir/expressions/literals/numberLiteral.h"
#include "ir/expressions/literals/stringLiteral.h"
#include "ir/ts/tsEnumMember.h"

namespace ark::es2panda::checker {

bool ETSStringEnumType::AssignmentSource(TypeRelation *relation, Type *target)
{
    bool result = false;
    if (target->IsETSObjectType() && target->AsETSObjectType()->IsGlobalETSObjectType()) {
        result = true;
    } else if (target->IsETSStringType()) {
        result = true;
        relation->GetNode()->AddAstNodeFlags(ir::AstNodeFlags::GENERATE_VALUE_OF);
    } else if (target->IsETSUnionType()) {
        auto &unionConstituentTypes = target->AsETSUnionType()->ConstituentTypes();
        for (auto *constituentType : unionConstituentTypes) {
            if (relation->IsIdenticalTo(this, constituentType)) {
                result = true;
                break;
            }
        }
    }
    relation->Result(result);
    return relation->IsTrue();
}

void ETSStringEnumType::AssignmentTarget(TypeRelation *relation, Type *source)
{
    // Supporting Constant to enumeration conversion
    if (source->IsStringType()) {
        relation->GetNode()->AddBoxingUnboxingFlags(ir::BoxingUnboxingFlags::BOX_TO_ENUM);
        // For later lowering purpose.
        auto variable = relation->GetNode()->Variable();
        if (variable) {
            variable->SetTsType(this->Variable()->TsType());
        } else {
            variable = this->Variable();
        }
        relation->GetNode()->SetVariable(variable);
        relation->Result(true);
        return;
    }
    relation->IsIdenticalTo(this, source) ? relation->Result(true) : relation->Result(false);
}

void ETSStringEnumType::Cast(TypeRelation *const relation, Type *const target)
{
    if (relation->IsIdenticalTo(this, target)) {
        relation->Result(true);
        return;
    }
    if (target->IsETSStringType()) {
        relation->Result(true);
        return;
    }
    conversion::Forbidden(relation);
}

void ETSStringEnumType::CastTarget(TypeRelation *relation, Type *source)
{
    if (source->IsETSStringType()) {
        relation->Result(true);
        return;
    }
    conversion::Forbidden(relation);
}

ir::TSEnumMember *ETSStringEnumType::LookupConstant(Type *type)
{
    if (!type->IsETSStringType()) {
        return nullptr;
    }
    const auto &members = EnumDecl()->Members();
    auto memberIt = std::find_if(members.begin(), members.end(), [type](const ir::AstNode *const node) {
        return node->AsTSEnumMember()->Init()->AsStringLiteral()->Str() == type->AsETSStringType()->GetValue();
    });
    if (memberIt != members.end()) {
        return (*memberIt)->AsTSEnumMember();
    }
    return nullptr;
}

bool ETSIntEnumType::AssignmentSource(TypeRelation *relation, Type *target)
{
    bool result = false;
    if (target->IsETSObjectType()) {
        if (target->AsETSObjectType()->IsGlobalETSObjectType()) {
            result = true;
        } else if (target->AsETSObjectType()->HasObjectFlag(ETSObjectFlags::BUILTIN_NUMERIC)) {
            result = true;
            relation->GetNode()->AddAstNodeFlags(ir::AstNodeFlags::GENERATE_VALUE_OF);
        }
    } else if (target->HasTypeFlag(TypeFlag::ETS_NUMERIC)) {
        result = true;
        relation->GetNode()->AddAstNodeFlags(ir::AstNodeFlags::GENERATE_VALUE_OF);
    } else if (target->IsETSUnionType()) {
        auto &unionConstituentTypes = target->AsETSUnionType()->ConstituentTypes();
        for (auto *constituentType : unionConstituentTypes) {
            if (relation->IsIdenticalTo(this, constituentType)) {
                result = true;
                break;
            }
        }
    }
    relation->Result(result);
    return relation->IsTrue();
}

void ETSIntEnumType::AssignmentTarget(TypeRelation *relation, Type *source)
{
    // Supporting Constant to enumeration conversion
    if (source->IsIntType()) {
        relation->GetNode()->AddBoxingUnboxingFlags(ir::BoxingUnboxingFlags::BOX_TO_ENUM);
        // For later lowering purpose.
        auto variable = relation->GetNode()->Variable();
        if (variable) {
            variable->SetTsType(this->Variable()->TsType());
        } else {
            variable = this->Variable();
        }
        relation->GetNode()->SetVariable(variable);
        relation->Result(true);
        return;
    }
    relation->IsIdenticalTo(this, source) ? relation->Result(true) : relation->Result(false);
}

void ETSIntEnumType::Cast(TypeRelation *const relation, Type *const target)
{
    if (relation->IsIdenticalTo(this, target)) {
        relation->Result(true);
        return;
    }
    if (target->HasTypeFlag(TypeFlag::ETS_NUMERIC) ||
        (target->IsETSObjectType() && target->AsETSObjectType()->HasObjectFlag(ETSObjectFlags::BUILTIN_NUMERIC))) {
        relation->Result(true);
        return;
    }
    conversion::Forbidden(relation);
}

void ETSIntEnumType::CastTarget(TypeRelation *relation, Type *source)
{
    if (source->IsIntType()) {
        relation->Result(true);
        return;
    }
    if (source->IsETSObjectType() && source->AsETSObjectType()->HasObjectFlag(ETSObjectFlags::BUILTIN_NUMERIC)) {
        relation->Result(true);
        return;
    }
    conversion::Forbidden(relation);
}

ir::TSEnumMember *ETSIntEnumType::LookupConstant(Type *type)
{
    if (!type->IsIntType() && !type->IsLongType()) {
        return nullptr;
    }
    const auto &members = EnumDecl()->Members();
    auto memberIt = std::find_if(members.begin(), members.end(), [type](const ir::AstNode *const node) {
        if (type->IsIntType()) {
            return node->AsTSEnumMember()->Init()->AsNumberLiteral()->Number().GetInt() ==
                   type->AsIntType()->GetValue();
        }
        return node->AsTSEnumMember()->Init()->AsNumberLiteral()->Number().GetLong() == type->AsLongType()->GetValue();
    });
    if (memberIt != members.end()) {
        return (*memberIt)->AsTSEnumMember();
    }
    return nullptr;
}

}  // namespace ark::es2panda::checker