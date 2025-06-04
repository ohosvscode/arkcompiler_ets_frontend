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
#include "checker/ETSchecker.h"
#include "ir/expressions/literals/numberLiteral.h"
#include "ir/expressions/literals/stringLiteral.h"
#include "ir/ts/tsEnumMember.h"
#include "varbinder/declaration.h"
#include "varbinder/variable.h"
#include "util/helpers.h"

namespace ark::es2panda::checker {

bool ETSStringEnumType::AssignmentSource(TypeRelation *relation, Type *target)
{
    bool result = false;
    if (target->IsETSObjectType() && target->AsETSObjectType()->IsGlobalETSObjectType()) {
        result = true;
    } else if (target->IsETSStringType()) {
        result = true;
        if (relation->GetNode() != nullptr) {
            relation->GetNode()->AddAstNodeFlags(ir::AstNodeFlags::GENERATE_VALUE_OF);
        }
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
        if (target->AsETSObjectType()->IsGlobalETSObjectType() ||
            target->HasTypeFlag(TypeFlag::ETS_NUMERIC)) {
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

        // Lookup the enum member for this integer value
        auto *member = LookupConstant(source);
        if (member != nullptr) {

            // Get the member's type
            auto *memberVar = member->Variable();
            if (memberVar == nullptr) {
                // Create a new variable for the member if it doesn't exist
                auto *newVar = relation->GetChecker()->ProgramAllocator()->New<varbinder::LocalVariable>(
                    relation->GetChecker()->ProgramAllocator()->New<varbinder::LetDecl>(member->Key()->AsIdentifier()->Name()),
                    varbinder::VariableFlags::ENUM_LITERAL);
                newVar->SetTsType(this);
                member->SetVariable(newVar);
                memberVar = newVar;
            }

            // Set the variable type to the member's type
            auto variable = relation->GetNode()->Variable();
            if (variable) {
                variable->SetTsType(this);
                relation->GetNode()->SetVariable(memberVar);
            }

            // Add object flags instead of numeric flags
            this->AddObjectFlag(ETSObjectFlags::ENUM_OBJECT);

            // Set the type of the node to this enum type
            relation->GetNode()->SetTsType(this);

            // Set the type of the member variable to this enum type
            memberVar->SetTsType(this);

            // Set the type of the member's key to this enum type
            if (member->Key() != nullptr) {
                member->Key()->SetTsType(this);
            }
        }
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
    if (!type->IsIntType()) {
        return nullptr;
    }
    const auto &members = EnumDecl()->Members();
    auto memberIt = std::find_if(members.begin(), members.end(), [type](const ir::AstNode *const node) {
        return node->AsTSEnumMember()->Init()->AsNumberLiteral()->Number().GetInt() == type->AsIntType()->GetValue();
    });
    if (memberIt != members.end()) {
        return (*memberIt)->AsTSEnumMember();
    }
    return nullptr;
}

}  // namespace ark::es2panda::checker