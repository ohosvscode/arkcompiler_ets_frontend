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

#include "checker/ETSchecker.h"
#include "checker/ets/conversion.h"
#include "checker/types/ets/etsUnionType.h"

namespace ark::es2panda::checker {

Type *ETSEnumType::GetBaseEnumElementType(ETSChecker *checker)
{
    return checker->MaybeUnboxType(SuperType()->TypeArguments()[0]);
}

static void SetGenerateValueOfFlag(TypeRelation *relation)
{
    if (!relation->GetNode()->TsType()->IsETSUnionType()) {
        relation->GetNode()->AddAstNodeFlags(ir::AstNodeFlags::GENERATE_VALUE_OF);
        return;
    }

    if (relation->GetNode()->IsConditionalExpression()) {
        auto consequent = relation->GetNode()->AsConditionalExpression()->Consequent();
        auto alternate = relation->GetNode()->AsConditionalExpression()->Alternate();
        if (consequent->TsType()->IsETSEnumType()) {
            consequent->AddAstNodeFlags(ir::AstNodeFlags::GENERATE_VALUE_OF);
        }
        if (alternate->TsType()->IsETSEnumType()) {
            alternate->AddAstNodeFlags(ir::AstNodeFlags::GENERATE_VALUE_OF);
        }
        return;
    }

    ES2PANDA_UNREACHABLE();
}

bool ETSStringEnumType::AssignmentSource(TypeRelation *relation, Type *target)
{
    bool result = false;
    if (target->IsETSObjectType() && target->AsETSObjectType()->IsGlobalETSObjectType()) {
        result = true;
    } else if (target->IsETSStringType()) {
        result = true;
        if (relation->GetNode() != nullptr) {
            SetGenerateValueOfFlag(relation);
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
    relation->IsIdenticalTo(this, source) ? relation->Result(true) : relation->Result(false);
}

bool ETSIntEnumType::AssignmentSource(TypeRelation *relation, Type *target)
{
    bool result = false;
    if (target->IsETSObjectType()) {
        if (target->AsETSObjectType()->IsGlobalETSObjectType() ||
            target->AsETSObjectType()->Name() == compiler::Signatures::NUMERIC) {
            result = true;
        } else if (target->IsBuiltinNumeric()) {
            result = true;
            SetGenerateValueOfFlag(relation);
        }
    } else if (target->HasTypeFlag(TypeFlag::ETS_NUMERIC)) {
        result = true;
        SetGenerateValueOfFlag(relation);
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
    relation->IsIdenticalTo(this, source) ? relation->Result(true) : relation->Result(false);
}

}  // namespace ark::es2panda::checker
