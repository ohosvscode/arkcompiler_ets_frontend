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

#include "narrowingChecker.h"

namespace ark::es2panda::checker {

// Narrowing rules lookup table: target -> allowed sources
struct NarrowRule {
    TypeFlag target;
    TypeFlag allowedSources;
};

constexpr std::array<NarrowRule, 4> NARROW_RULES = {
    {{TypeFlag::INT, TypeFlag::LONG},
     {TypeFlag::CHAR, TypeFlag::SHORT | TypeFlag::INT | TypeFlag::LONG},
     {TypeFlag::SHORT, TypeFlag::INT | TypeFlag::LONG},
     {TypeFlag::BYTE, TypeFlag::CHAR | TypeFlag::SHORT | TypeFlag::INT | TypeFlag::LONG}}};

ir::NumberLiteral *NarrowingChecker::TryGetIntegerLiteral(ir::Expression *expr)
{
    if (expr == nullptr) {
        return nullptr;
    }
    // Attempt to get integer literal from expression
    if (expr->Type() == ir::AstNodeType::NUMBER_LITERAL) {
        auto *lit = expr->AsNumberLiteral();
        return lit->Number().IsInteger() ? lit : nullptr;
    }
    return nullptr;
}

bool NarrowingChecker::CanNarrowTo(ETSChecker *checker, Type *source, Type *target)
{
    // Handle null pointer safety
    if (checker == nullptr || source == nullptr || target == nullptr) {
        return false;
    }

    // Get type flags for source and target types
    TypeFlag sourceFlag = checker->ETSType(source);
    TypeFlag targetFlag;

    // Handle ETS object type unboxing (e.g., Integer -> int)
    if (target->HasTypeFlag(TypeFlag::ETS_OBJECT)) {
        auto *objType = target->AsETSObjectType();
        if (objType->HasObjectFlag(ETSObjectFlags::BUILTIN_NUMERIC) ||
            objType->HasObjectFlag(ETSObjectFlags::BUILTIN_CHAR)) {
            Type *unboxType = checker->MaybeUnboxInRelation(target);
            targetFlag = unboxType != nullptr ? checker->ETSType(unboxType) : TypeFlag::NONE;
        } else {
            // Non-numeric/char objects cannot be narrowed
            return false;
        }
    } else {
        targetFlag = checker->ETSType(target);
    }

    // Validate type flags
    if (sourceFlag == TypeFlag::NONE || targetFlag == TypeFlag::NONE) {
        return false;
    }

    // Find applicable narrowing rules
    for (const auto &rule : NARROW_RULES) {
        // Check if source type is in allowed set
        if (rule.target == targetFlag) {
            return (sourceFlag & rule.allowedSources) != 0;
        }
    }

    return false;
}

constexpr Type *CreateFactory(ArenaAllocator *alloc, TypeFlag flag, int64_t val)
{
    switch (flag) {
        case TypeFlag::BYTE:
            return alloc->template New<ByteType>(val);
        case TypeFlag::CHAR:
            return alloc->template New<CharType>(val);
        case TypeFlag::SHORT:
            return alloc->template New<ShortType>(val);
        case TypeFlag::INT:
            return alloc->template New<IntType>(val);
        case TypeFlag::LONG:
            return alloc->template New<LongType>(val);
        default:
            return nullptr;
    }
}

bool NarrowingChecker::CreateConcreteNumericType(int64_t value, ETSChecker *checker, Type *&source, Type *target)
{
    if (checker == nullptr || checker->Allocator() == nullptr || target == nullptr) {
        return false;
    }
    TypeFlag targetFlag;
    // Handle ETS wrapper types
    if (target->HasTypeFlag(TypeFlag::ETS_OBJECT)) {
        auto *objType = target->AsETSObjectType();
        if (objType->HasObjectFlag(ETSObjectFlags::BUILTIN_NUMERIC) ||
            objType->HasObjectFlag(ETSObjectFlags::BUILTIN_CHAR)) {
            Type *unboxType = checker->MaybeUnboxInRelation(target);
            targetFlag = unboxType != nullptr ? checker->ETSType(unboxType) : TypeFlag::NONE;
        } else {
            // Skip non-numeric types
            return false;
        }
    } else {
        targetFlag = checker->ETSType(target);
    }

    if (CanNarrowTo(checker, source, target) && CheckRange(value, targetFlag)) {
        // Create concrete type instance
        source = CreateFactory(checker->Allocator(), targetFlag, value);
        return source != nullptr;
    }
    return false;
}

bool NarrowingChecker::CheckRange(int64_t value, TypeFlag flag)
{
    // Validate value range for target type
    switch (flag) {
        case TypeFlag::BYTE:
            return value >= INT8_MIN && value <= INT8_MAX;
        case TypeFlag::CHAR:
            return value >= 0 && value <= UINT16_MAX;  // Char is unsigned
        case TypeFlag::SHORT:
            return value >= INT16_MIN && value <= INT16_MAX;
        case TypeFlag::INT:
            return value >= INT32_MIN && value <= INT32_MAX;
        case TypeFlag::LONG:
            return true;  // No range check needed for long
        default:
            return false;
    }
}

void NarrowingChecker::CheckConstNarrowingFlag(ir::Expression *node, TypeRelationFlag &flags)
{
    if (node == nullptr || !node->IsIdentifier()) {
        return;
    }

    auto *const identifier = node->AsIdentifier();
    auto *const variable = identifier->Variable();
    if (variable == nullptr) {
        return;
    }

    if (auto *decl = variable->Declaration(); decl != nullptr && (decl->IsConstDecl() || decl->IsReadonlyDecl())) {
        flags |= TypeRelationFlag::NARROWING;
    }
}

bool NarrowingChecker::ProcessTsAsExpression(ir::Expression *node, ETSChecker *checker, Type *&source, Type *target)
{
    if (node == nullptr || node->Type() != ir::AstNodeType::TS_AS_EXPRESSION || checker == nullptr) {
        return false;
    }

    auto *asExpr = static_cast<ir::TSAsExpression *>(node);
    auto *expr = asExpr->Expr();

    if (auto *lit = TryGetIntegerLiteral(expr); lit != nullptr) {
        const int64_t value = lit->Number().GetLong();
        return CreateConcreteNumericType(value, checker, source, target);
    }

    return false;
}

bool NarrowingChecker::ApplyNarrowingRules(ir::Expression *node, ETSChecker *checker, Type *&source, Type *target,
                                           TypeRelationFlag &flags)
{
    bool modified = false;

    // Process TypeScript-style type assertion expressions (value as T)
    if (node != nullptr && node->Type() == ir::AstNodeType::TS_AS_EXPRESSION) {
        // Narrowing through explicit type assertion
        modified |= ProcessTsAsExpression(node, checker, source, target);
    }

    // Handle const/readonly declaration narrowing
    if (node != nullptr && node->IsIdentifier()) {
        // Check for immutable declarations that require narrowing
        CheckConstNarrowingFlag(node, flags);
        // Update modification status based on flag changes
        modified |= (flags & TypeRelationFlag::NARROWING) != 0;
    }

    return modified;
}

bool IsBuiltinNumericOrChar(Type *type)
{
    if (!type->HasTypeFlag(TypeFlag::ETS_OBJECT)) {
        return false;
    }
    auto objType = type->AsETSObjectType();
    return objType->HasObjectFlag(ETSObjectFlags::BUILTIN_NUMERIC) ||
           objType->HasObjectFlag(ETSObjectFlags::BUILTIN_CHAR);
}

bool NarrowingChecker::IsValidNarrowingCondition(Type *source, Type *target, ETSChecker *checker)
{
    return source->HasTypeFlag(TypeFlag::CONSTANT) &&
           (target->HasTypeFlag(TypeFlag::ETS_INTEGRAL) ||
            (target->HasTypeFlag(TypeFlag::ETS_OBJECT) && IsBuiltinNumericOrChar(target))) &&
           NarrowingChecker::CanNarrowTo(checker, source, target);
}

bool NarrowingChecker::ApplyInvocationNarrowingRules(ir::Expression *node, ETSChecker *checker, Type *&source,
                                                     Type *target, TypeRelationFlag &flags)
{
    if (node == nullptr || checker == nullptr || source == nullptr || target == nullptr) {
        return false;
    }

    bool modified = false;

    switch (node->Type()) {
        case ir::AstNodeType::TS_AS_EXPRESSION:
            modified = ProcessTsAsExpression(node, checker, source, target);
            break;
        case ir::AstNodeType::IDENTIFIER:
            modified = ProcessIdentifier(node, checker, source, target);
            break;
        case ir::AstNodeType::CHAR_LITERAL:
        case ir::AstNodeType::NUMBER_LITERAL:
            modified = ProcessLiteral(node, checker, source, target);
            break;
        default:
            break;
    }

    if (modified && IsValidNarrowingCondition(source, target, checker)) {
        flags |= TypeRelationFlag::NARROWING;
        return true;
    }
    return false;
}

bool NarrowingChecker::ProcessIdentifier(ir::Expression *node, ETSChecker *checker, Type *&source, Type *target)
{
    if (node == nullptr) {
        return false;
    }

    auto *var = node->Variable();
    if (var == nullptr) {
        return false;
    }

    auto *decl = var->Declaration();
    if (decl == nullptr) {
        return false;
    }

    const bool isValidDecl = decl->IsConstDecl() || decl->IsReadonlyDecl();
    if (!isValidDecl) {
        return false;
    }

    auto *declNode = decl->Node();
    if (declNode == nullptr || !declNode->IsClassProperty()) {
        return false;
    }

    auto *classProp = declNode->AsClassProperty();
    if (classProp == nullptr) {
        return false;
    }

    return ProcessClassProperty(classProp, checker, source, target);
}

bool NarrowingChecker::ProcessClassProperty(ir::ClassProperty *classProp, ETSChecker *checker, Type *&source,
                                            Type *target)
{
    if (classProp == nullptr || classProp->Value() == nullptr) {
        return false;
    }

    // Handle TSAs expression property
    if (classProp->Value()->IsTSAsExpression()) {
        return ProcessTsAsExpression(classProp->Value(), checker, source, target);
    }

    // Handle direct literal property
    if (classProp->Value()->IsLiteral()) {
        return ProcessLiteralValue(classProp->Value());
    }

    return false;
}

// Literal value processing function
bool NarrowingChecker::ProcessLiteralValue(ir::Expression *node)
{
    // Strictly maintain the original three-layer conditional structure
    if (node == nullptr || !node->IsLiteral()) {
        return false;
    }

    // Maintain original flag assignment logic
    return node->Type() == ir::AstNodeType::CHAR_LITERAL || node->Type() == ir::AstNodeType::NUMBER_LITERAL;
}

bool NarrowingChecker::ProcessLiteral(ir::Expression *node, ETSChecker *checker, Type *source, Type *target)
{
    if (node == nullptr || checker == nullptr || source == nullptr || target == nullptr) {
        return false;
    }
    return ProcessLiteralValue(node);
}
}  // namespace ark::es2panda::checker