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

#ifndef ES2PANDA_COMPILER_CHECKER_ETS_TYPE_CONVERTER_H
#define ES2PANDA_COMPILER_CHECKER_ETS_TYPE_CONVERTER_H

#include "checker/types/typeFlag.h"
#include "checker/types/type.h"

namespace ark::es2panda::checker {
class ETSChecker;

class TypeConverter {
public:
    TypeConverter(ETSChecker *checker, TypeRelation *relation, Type *target, Type *source);
    Type *Result() const;
    void SetResult(Type *result);
    Type *Source() const;
    Type *Target() const;
    TypeRelation *Relation() const;
    ETSChecker *Checker() const;

    template <typename SourceType, typename TargetType>
    static TargetType *ConvertConstant(SourceType *source, TargetType *target, ArenaAllocator *allocator)
    {
        ES2PANDA_ASSERT(source->IsETSPrimitiveType() && target->IsETSPrimitiveType() && source->IsConstantType());

        if constexpr (std::is_same_v<std::decay_t<SourceType>, std::decay_t<TargetType>>) {
            return source;
        } else {
            return allocator->New<TargetType>(static_cast<typename TargetType::UType>(source->GetValue()));
        }
    }

    template <typename SourceType>
    static Type *ConvertConstantType(SourceType *source, Type *target, ArenaAllocator *allocator)
    {
        switch (static_cast<TypeFlag>(target->TypeFlags() & TypeFlag::ETS_TYPE)) {
            case TypeFlag::INT:
                return ConvertConstant<SourceType, IntType>(source, target->AsIntType(), allocator);

            case TypeFlag::LONG:
                return ConvertConstant<SourceType, LongType>(source, target->AsLongType(), allocator);

            case TypeFlag::DOUBLE:
                return ConvertConstant<SourceType, DoubleType>(source, target->AsDoubleType(), allocator);

            case TypeFlag::SHORT:
                return ConvertConstant<SourceType, ShortType>(source, target->AsShortType(), allocator);

            case TypeFlag::FLOAT:
                return ConvertConstant<SourceType, FloatType>(source, target->AsFloatType(), allocator);

            case TypeFlag::BYTE:
                return ConvertConstant<SourceType, ByteType>(source, target->AsByteType(), allocator);

            case TypeFlag::CHAR:
                return ConvertConstant<SourceType, CharType>(source, target->AsCharType(), allocator);

            default:
                ES2PANDA_UNREACHABLE();
        }
    }

    static Type *ConvertConstantTypes(Type *source, Type *target, ArenaAllocator *allocator)
    {
        switch (static_cast<TypeFlag>(source->TypeFlags() & TypeFlag::ETS_TYPE)) {
            case TypeFlag::INT:
                return ConvertConstantType<IntType>(source->AsIntType(), target, allocator);

            case TypeFlag::LONG:
                return ConvertConstantType<LongType>(source->AsLongType(), target, allocator);

            case TypeFlag::DOUBLE:
                return ConvertConstantType<DoubleType>(source->AsDoubleType(), target, allocator);

            case TypeFlag::SHORT:
                return ConvertConstantType<ShortType>(source->AsShortType(), target, allocator);

            case TypeFlag::FLOAT:
                return ConvertConstantType<FloatType>(source->AsFloatType(), target, allocator);

            case TypeFlag::BYTE:
                return ConvertConstantType<ByteType>(source->AsByteType(), target, allocator);

            case TypeFlag::CHAR:
                return ConvertConstantType<CharType>(source->AsCharType(), target, allocator);

            default:
                ES2PANDA_UNREACHABLE();
        }
    }

private:
    ETSChecker *checker_;
    TypeRelation *relation_;
    Type *target_;
    Type *source_;
    Type *result_ {};
};
}  // namespace ark::es2panda::checker

#endif
