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

#ifndef ES2PANDA_COMPILER_CHECKER_ETS_FUNCTION_HELPERS_H
#define ES2PANDA_COMPILER_CHECKER_ETS_FUNCTION_HELPERS_H

#include "checker/ETSchecker.h"
#include "checker/ets/typeRelationContext.h"
#include "checker/types/ets/etsObjectType.h"
#include "checker/types/type.h"
#include "ir/base/catchClause.h"
#include "ir/base/classDefinition.h"
#include "ir/base/classProperty.h"
#include "ir/base/methodDefinition.h"
#include "ir/base/scriptFunction.h"
#include "ir/base/spreadElement.h"
#include "ir/expressions/arrowFunctionExpression.h"
#include "ir/expressions/callExpression.h"
#include "ir/expressions/functionExpression.h"
#include "ir/expressions/memberExpression.h"
#include "ir/statements/blockStatement.h"
#include "ir/statements/doWhileStatement.h"
#include "ir/statements/expressionStatement.h"
#include "ir/statements/forInStatement.h"
#include "ir/statements/forOfStatement.h"
#include "ir/statements/forUpdateStatement.h"
#include "ir/statements/switchStatement.h"
#include "ir/statements/whileStatement.h"
#include "ir/ts/tsTypeParameterInstantiation.h"
#include "parser/program/program.h"
#include "utils/arena_containers.h"
#include "util/helpers.h"
#include "util/language.h"
#include "varbinder/declaration.h"
#include "varbinder/ETSBinder.h"
#include "varbinder/scope.h"
#include "varbinder/varbinder.h"
#include "varbinder/variable.h"
#include "varbinder/variableFlags.h"
#include "vector"

namespace ark::es2panda::checker {

static Type *MaybeBoxedType(ETSChecker *checker, Type *type, ir::Expression *expr)
{
    if (!type->IsETSPrimitiveType()) {
        return type;
    }
    auto *relation = checker->Relation();
    auto *oldNode = relation->GetNode();
    relation->SetNode(expr);
    auto *res = checker->MaybeBoxInRelation(type);
    relation->SetNode(oldNode);
    return res;
}

static void InferUntilFail(Signature const *const signature, const ArenaVector<ir::Expression *> &arguments,
                           ETSChecker *checker, Substitution *substitution)
{
    auto *sigInfo = signature->GetSignatureInfo();
    auto &sigParams = signature->GetSignatureInfo()->typeParams;
    ArenaVector<bool> inferStatus(checker->Allocator()->Adapter());
    inferStatus.assign(arguments.size(), false);
    bool anyChange = true;
    size_t lastSubsititutionSize = 0;

    checker->AddStatus(checker::CheckerStatus::IN_TYPE_INFER);
    // some ets lib files require type infer from arg index 0,1,... , not fit to build graph
    while (anyChange && substitution->size() < sigParams.size()) {
        anyChange = false;
        for (size_t ix = 0; ix < arguments.size(); ++ix) {
            if (inferStatus[ix]) {
                continue;
            }

            auto *arg = arguments[ix];
            if (arg->IsObjectExpression()) {
                continue;
            }

            auto *const argType = arg->IsSpreadElement()
                                      ? MaybeBoxedType(checker, arg->AsSpreadElement()->Argument()->Check(checker),
                                                       arg->AsSpreadElement()->Argument())
                                      : MaybeBoxedType(checker, arg->Check(checker), arg);
            auto *const paramType = (ix < signature->ArgCount())  ? sigInfo->params[ix]->TsType()
                                    : sigInfo->restVar != nullptr ? sigInfo->restVar->TsType()
                                                                  : nullptr;

            if (paramType == nullptr) {
                continue;
            }
            if (arg->IsArrowFunctionExpression()) {
                checker->Relation()->SetNode(arg);
            }

            if (checker->EnhanceSubstitutionForType(sigInfo->typeParams, paramType, argType, substitution)) {
                inferStatus[ix] = true;
            }
            if (lastSubsititutionSize != substitution->size()) {
                lastSubsititutionSize = substitution->size();
                anyChange = true;
            }
        }
    }
    checker->RemoveStatus(checker::CheckerStatus::IN_TYPE_INFER);
}

static const Substitution *BuildImplicitSubstitutionForArguments(ETSChecker *checker, Signature *signature,
                                                                 const ArenaVector<ir::Expression *> &arguments)
{
    Substitution *substitution = checker->NewSubstitution();
    auto *sigInfo = signature->GetSignatureInfo();
    auto &sigParams = signature->GetSignatureInfo()->typeParams;

    InferUntilFail(signature, arguments, checker, substitution);

    if (substitution->size() != sigParams.size()) {
        for (const auto typeParam : sigParams) {
            auto newTypeParam = typeParam->AsETSTypeParameter();
            if (auto it = substitution->find(newTypeParam); it != substitution->cend()) {
                continue;
            }
            if (newTypeParam->GetDefaultType() == nullptr) {
                checker->EmplaceSubstituted(substitution, newTypeParam, checker->GlobalETSNeverType());
                continue;
            }
            auto dflt = newTypeParam->GetDefaultType()->Substitute(checker->Relation(), substitution);
            if (!checker->EnhanceSubstitutionForType(sigInfo->typeParams, newTypeParam, dflt, substitution)) {
                return nullptr;
            }
        }
    }
    if (substitution->size() != sigParams.size() &&
        (signature->Function()->ReturnTypeAnnotation() == nullptr ||
         !checker->EnhanceSubstitutionForType(sigInfo->typeParams,
                                              signature->Function()->ReturnTypeAnnotation()->TsType(),
                                              signature->ReturnType(), substitution))) {
        return nullptr;
    }

    return substitution;
}

static const Substitution *BuildExplicitSubstitutionForArguments(ETSChecker *checker, Signature *signature,
                                                                 const ArenaVector<ir::TypeNode *> &params,
                                                                 const lexer::SourcePosition &pos,
                                                                 TypeRelationFlag flags)
{
    auto &sigParams = signature->GetSignatureInfo()->typeParams;
    auto *substitution = checker->NewSubstitution();
    auto *constraintsSubstitution = checker->NewSubstitution();
    ArenaVector<Type *> instArgs {checker->Allocator()->Adapter()};

    for (size_t ix = 0; ix < params.size(); ++ix) {
        instArgs.push_back(MaybeBoxedType(checker, params[ix]->GetType(checker), params[ix]));
        if (ix < sigParams.size()) {
            checker->EmplaceSubstituted(constraintsSubstitution, sigParams[ix]->AsETSTypeParameter(), instArgs[ix]);
        }
    }
    for (size_t ix = instArgs.size(); ix < sigParams.size(); ++ix) {
        auto *dflt = sigParams[ix]->AsETSTypeParameter()->GetDefaultType();
        if (dflt == nullptr) {
            break;
        }

        dflt = dflt->Substitute(checker->Relation(), constraintsSubstitution);
        instArgs.push_back(dflt);
        checker->EmplaceSubstituted(constraintsSubstitution, sigParams[ix]->AsETSTypeParameter(), instArgs[ix]);
    }
    if (sigParams.size() != instArgs.size()) {
        if ((flags & TypeRelationFlag::NO_THROW) == static_cast<std::underlying_type_t<TypeRelationFlag>>(0U)) {
            checker->LogError(diagnostic::RTYPE_PARAM_COUNT_MISMATCH, {sigParams.size(), instArgs.size()}, pos);
        }
        return nullptr;
    }

    for (size_t ix = 0; ix < sigParams.size(); ix++) {
        if (!checker->IsCompatibleTypeArgument(sigParams[ix]->AsETSTypeParameter(), instArgs[ix],
                                               constraintsSubstitution)) {
            return nullptr;
        }
        checker->EmplaceSubstituted(substitution, sigParams[ix]->AsETSTypeParameter(), instArgs[ix]);
    }
    return substitution;
}

static Signature *MaybeSubstituteTypeParameters(ETSChecker *checker, Signature *signature,
                                                const ir::TSTypeParameterInstantiation *typeArguments,
                                                const ArenaVector<ir::Expression *> &arguments,
                                                const lexer::SourcePosition &pos, TypeRelationFlag flags)
{
    if (typeArguments == nullptr && signature->GetSignatureInfo()->typeParams.empty()) {
        return signature;
    }

    const Substitution *substitution =
        (typeArguments != nullptr)
            ? BuildExplicitSubstitutionForArguments(checker, signature, typeArguments->Params(), pos, flags)
            : BuildImplicitSubstitutionForArguments(checker, signature, arguments);

    return (substitution == nullptr) ? nullptr : signature->Substitute(checker->Relation(), substitution);
}

static bool CheckInterfaceOverride(ETSChecker *const checker, ETSObjectType *const interface,
                                   Signature *const signature)
{
    bool isOverriding = checker->CheckOverride(signature, interface);

    for (auto *const superInterface : interface->Interfaces()) {
        isOverriding |= CheckInterfaceOverride(checker, superInterface, signature);
    }

    return isOverriding;
}

static varbinder::Scope *NodeScope(ir::AstNode *ast)
{
    if (ast->IsBlockStatement()) {
        return ast->AsBlockStatement()->Scope();
    }
    if (ast->IsBlockExpression()) {
        return ast->AsBlockExpression()->Scope();
    }
    if (ast->IsDoWhileStatement()) {
        return ast->AsDoWhileStatement()->Scope();
    }
    if (ast->IsForInStatement()) {
        return ast->AsForInStatement()->Scope();
    }
    if (ast->IsForOfStatement()) {
        return ast->AsForOfStatement()->Scope();
    }
    if (ast->IsForUpdateStatement()) {
        return ast->AsForUpdateStatement()->Scope();
    }
    if (ast->IsSwitchStatement()) {
        return ast->AsSwitchStatement()->Scope();
    }
    if (ast->IsWhileStatement()) {
        return ast->AsWhileStatement()->Scope();
    }
    if (ast->IsCatchClause()) {
        return ast->AsCatchClause()->Scope();
    }
    if (ast->IsClassDefinition()) {
        return ast->AsClassDefinition()->Scope();
    }
    if (ast->IsScriptFunction()) {
        return ast->AsScriptFunction()->Scope()->ParamScope();
    }
    return nullptr;
}

static bool IsTypeParameterAndGeneric(const Type *type)
{
    return type->HasTypeFlag(TypeFlag::ETS_TYPE_PARAMETER) && type->HasTypeFlag(TypeFlag::GENERIC);
}

static std::vector<const Type *> GetParamGenericTypes(const Type *paramType)
{
    std::vector<const Type *> types;
    if (IsTypeParameterAndGeneric(paramType)) {
        types.push_back(paramType);
    } else if (paramType->IsETSArrayType()) {
        auto typeArgument = paramType->AsETSArrayType()->ElementType();
        if (IsTypeParameterAndGeneric(typeArgument)) {
            types.push_back(typeArgument);
        }
    } else if (paramType->IsETSObjectType()) {
        for (auto typeArgument : paramType->AsETSObjectType()->TypeArguments()) {
            if (IsTypeParameterAndGeneric(typeArgument)) {
                types.push_back(typeArgument);
            }
        }
    } else if (paramType->IsETSTupleType()) {
        for (auto typeArgument : paramType->AsETSTupleType()->GetWrapperType()->TypeArguments()) {
            if (IsTypeParameterAndGeneric(typeArgument)) {
                types.push_back(typeArgument);
            }
        }
    } else if (paramType->IsETSUnionType()) {
        for (auto typeArgument : paramType->AsETSUnionType()->ConstituentTypes()) {
            if (IsTypeParameterAndGeneric(typeArgument)) {
                types.push_back(typeArgument);
            }
        }
    }

    return types;
}

static bool CheckArgumentForGenericTypeMapping(ir::Expression *argument)
{
    if (argument->IsArrayExpression()) {
        return false;  // Assuming typeless array might fit generic type
    }
    if (argument->IsObjectExpression()) {
        return false;  // Probably checker breaks it.
    }
    if (argument->IsThisExpression()) {
        return false;  // To let stdlib creation successfully
    }
    if (argument->IsArrowFunctionExpression() && argument->AsArrowFunctionExpression()->GetPreferredType() == nullptr) {
        return false;  // Assuming typeless arrow function might fit generic type
    }
    if (argument->IsMemberExpression()) {
        return false;  // Remove after lambda lowering works correctly
    }

    return true;
}

static bool CheckGenericTypeMappingEachSubGenericType(ETSChecker *const checker, TypeMapping &genericTypeMapping,
                                                      const Type *baseParamType, Type *argumentType)
{
    const auto types = GetParamGenericTypes(baseParamType);
    if (types.empty()) {
        return true;
    }

    // Try to check union of generic parameter types with argument type
    bool match = false;
    for (const auto param : types) {
        auto it = genericTypeMapping.find(param);
        if (it == genericTypeMapping.end()) {
            genericTypeMapping[param] = argumentType;
            match = true;
        } else if (checker->Relation()->IsIdenticalTo(it->second, argumentType)) {
            match = true;
        } else {
            continue;
        }
        break;
    }

    return match;
}

static bool IsParamInvocable(ETSChecker *const checker, const Type *paramType, ir::Expression *argument)
{
    Type *argumentType = argument->Check(checker);

    auto const invocationCtx = checker::InvocationContext(
        checker->Relation(), argument, argumentType, const_cast<Type *>(paramType), argument->Start(), std::nullopt,
        TypeRelationFlag::ONLY_CHECK_WIDENING | TypeRelationFlag::NO_THROW);

    return invocationCtx.IsInvocable();
}

static bool CheckGenericTypeMapping(ETSChecker *const checker, TypeMapping &genericTypeMapping,
                                    std::vector<const Type *> &baseParamTypes, ir::Expression *argument)
{
    if (!CheckArgumentForGenericTypeMapping(argument)) {
        return true;
    }

    for (auto baseParamType : baseParamTypes) {
        if (!IsTypeParameterAndGeneric(baseParamType)) {
            if (IsParamInvocable(checker, baseParamType, argument)) {
                return true;
            }
        }

        auto argumentType = *argument->Check(checker);

        if (argumentType->HasTypeFlag(TypeFlag::GENERIC)) {
            return true;
        }

        if (CheckGenericTypeMappingEachSubGenericType(checker, genericTypeMapping, baseParamType, argumentType)) {
            return true;
        }
    }
    return false;
}

static TypeMapping ExtractImplicitExplicitTypeMapping(ETSChecker *const checker, const ArenaVector<Type *> &typeParams,
                                                      const ir::TSTypeParameterInstantiation *typeArguments)
{
    TypeMapping implicitExplicitTypeMapping(checker->Allocator()->Adapter());

    if (typeArguments != nullptr) {  // Map explicit types into implicit generic parameters
        auto typeArgumentParams = typeArguments->Params();
        for (size_t i = 0; i < typeParams.size(); ++i) {
            if (i < typeArgumentParams.size()) {
                auto typeArgumentParamType =
                    MaybeBoxedType(checker, typeArgumentParams[i]->GetType(checker), typeArgumentParams[i]);
                implicitExplicitTypeMapping[typeParams[i]] = typeArgumentParamType;
            } else {
                implicitExplicitTypeMapping[typeParams[i]] = typeParams[i];
            }
        }
    } else {  // Keep implicit generic parameters to mapped themselves
        for (auto typeParam : typeParams) {
            implicitExplicitTypeMapping[typeParam] = typeParam;
        }
    }

    return implicitExplicitTypeMapping;
}

static std::vector<const Type *> ExtractIntermediateParameterTypes(const TypeMapping &implicitExplicitTypeMapping,
                                                                   const Type *baseParamType)
{
    std::vector<const Type *> types;
    if (IsTypeParameterAndGeneric(baseParamType)) {
        types.push_back(implicitExplicitTypeMapping.at(baseParamType));
    } else if (baseParamType->IsETSUnionType()) {
        for (auto constituentType : baseParamType->AsETSUnionType()->ConstituentTypes()) {
            IsTypeParameterAndGeneric(constituentType)
                ? types.push_back(implicitExplicitTypeMapping.at(constituentType))
                : types.push_back(constituentType);
        }
    } else {
        types.push_back(baseParamType);
    }

    return types;
}

}  // namespace ark::es2panda::checker

#endif
