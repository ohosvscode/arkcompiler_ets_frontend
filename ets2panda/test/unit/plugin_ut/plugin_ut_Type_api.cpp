/**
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

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <ostream>
#include <string>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/**
 * Covered C API List:
 *
 *   es2panda_Type *(*CreateByteType)(es2panda_Context *context);
 *   es2panda_Type *(*CreateByteType1)(es2panda_Context *context, int8_t value);
 *   int8_t (*ByteTypeGetValueConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   es2panda_Type *(*CreateCharType)(es2panda_Context *context);
 *   es2panda_Type *(*CreateCharType1)(es2panda_Context *context, char16_t value);
 *   char16_t (*CharTypeGetValueConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   es2panda_Type *(*CreateETSBooleanType)(es2panda_Context *context);
 *   es2panda_Type *(*CreateETSBooleanType1)(es2panda_Context *context, bool value);
 *   bool (*ETSBooleanTypeGetValueConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   es2panda_Type *(*CreateETSNullTypeChecker)(es2panda_Context *context);
 *   es2panda_Type *(*CreateETSUndefinedTypeChecker)(es2panda_Context *context);
 *   es2panda_Type *(*CreateFloatType)(es2panda_Context *context);
 *   es2panda_Type *(*CreateFloatType1)(es2panda_Context *context, float value);
 *   float (*FloatTypeGetValueConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   es2panda_Type *(*CreateShortType)(es2panda_Context *context);
 *   es2panda_Type *(*CreateShortType1)(es2panda_Context *context, int16_t value);
 *   int16_t (*ShortTypeGetValueConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   es2panda_Type *(*CreateWildcardType)(es2panda_Context *context);
 *   es2panda_Type *(*CreateArrayType)(es2panda_Context *context, es2panda_Type *elementType);
 *   es2panda_Type *(*ArrayTypeElementType)(es2panda_Context *context, es2panda_Type *classInstance);
 *   const es2panda_Type *(*ArrayTypeElementTypeConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   es2panda_Type *(*CreateBooleanLiteralType)(es2panda_Context *context, bool value);
 *   bool (*BooleanLiteralTypeValueConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   es2panda_Type *(*CreateEnumLiteralType)(es2panda_Context *context, char *name, es2panda_Scope *scope,
 *                                           Es2pandaEnumLiteralTypeKind kind);
 *   es2panda_Scope *(*EnumLiteralTypeScope)(es2panda_Context *context, es2panda_Type *classInstance);
 *   const es2panda_Scope *(*EnumLiteralTypeScopeConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   Es2pandaEnumLiteralTypeKind (*EnumLiteralTypeKindConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   es2panda_Type *(*CreateEnumType)(es2panda_Context *context, es2panda_Variable *enumLiteralVar,
 *                                    es2panda_Variable *enumVar);
 *   const es2panda_Variable *(*EnumTypeEnumLiteralVarConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   const es2panda_Variable *(*EnumTypeEnumVarConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   void (*ETSObjectTypeSetTypeArguments)(es2panda_Context *context, es2panda_Type *classInstance,
 *                                         es2panda_Type **typeArgs, size_t typeArgsLen);
 *   void (*ETSObjectTypeSetEnclosingType)(es2panda_Context *context, es2panda_Type *classInstance,
 *                                         es2panda_Type *enclosingType);
 *   void (*ETSObjectTypeSetRelation)(es2panda_Context *context, es2panda_Type *classInstance,
 *                                    es2panda_TypeRelation *relation);
 *   es2panda_TypeRelation *(*ETSObjectTypeGetRelationConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   es2panda_Type **(*ETSObjectTypeTypeArgumentsConst)(es2panda_Context *context, es2panda_Type *classInstance,
 *                                                      size_t *returnTypeLen);
 *   es2panda_Signature **(*ETSObjectTypeConstructSignaturesConst)(es2panda_Context *context,
 *                                                                 es2panda_Type *classInstance, size_t *returnTypeLen);
 *   es2panda_Signature **(*ETSObjectTypeConstructSignatures)(es2panda_Context *context,
 *                                                            es2panda_Type *classInstance, size_t *returnTypeLen);
 *   es2panda_Type **(*ETSObjectTypeInterfacesConst)(es2panda_Context *context, es2panda_Type *classInstance,
 *                                                   size_t *returnTypeLen);
 *   es2panda_Type **(*ETSObjectTypeInterfaces)(es2panda_Context *context, es2panda_Type *classInstance,
 *                                              size_t *returnTypeLen);
 *   es2panda_AstNode *(*ETSObjectTypeGetDeclNodeConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   const es2panda_Type *(*ETSObjectTypeSuperTypeConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   es2panda_Type *(*ETSObjectTypeSuperType)(es2panda_Context *context, es2panda_Type *classInstance);
 *   const es2panda_Type *(*ETSObjectTypeEnclosingTypeConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   es2panda_Type *(*ETSObjectTypeEnclosingType)(es2panda_Context *context, es2panda_Type *classInstance);
 *   es2panda_Type *(*CreateETSObjectType)(es2panda_Context *context, char *name, char *internalName,
 *                                         es2panda_AstNode *declNode, Es2pandaETSObjectFlags flags);
 *   es2panda_Type *(*ETSObjectTypeOutermostClass)(es2panda_Context *context, es2panda_Type *classInstance);
 *   void (*ETSObjectTypeSetBaseType)(es2panda_Context *context, es2panda_Type *classInstance, es2panda_Type *baseType);
 *   es2panda_Type *(*ETSObjectTypeGetBaseType)(es2panda_Context *context, es2panda_Type *classInstance);
 *   const es2panda_Type *(*ETSObjectTypeGetBaseTypeConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   es2panda_Type *(*ETSObjectTypeGetOriginalBaseTypeConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   bool (*ETSObjectTypeIsGlobalETSObjectTypeConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   bool (*ETSObjectTypeIsSignatureInherited)(es2panda_Context *context, es2panda_Type *classInstance,
 *                                             es2panda_Signature *signature);
 *   bool (*ETSObjectTypeIsDescendantOfConst)(es2panda_Context *context, es2panda_Type *classInstance,
 *                                            es2panda_Type *ascendant);
 *   Es2pandaETSObjectFlags (*ETSObjectTypeObjectFlagsConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   void (*ETSObjectTypeAddObjectFlag)(es2panda_Context *context, es2panda_Type *classInstance,
 *                                      Es2pandaETSObjectFlags flag);
 *   void (*ETSObjectTypeRemoveObjectFlag)(es2panda_Context *context, es2panda_Type *classInstance,
 *                                         Es2pandaETSObjectFlags flag);
 *   bool (*ETSObjectTypeHasObjectFlagConst)(es2panda_Context *context, es2panda_Type *classInstance,
 *                                           Es2pandaETSObjectFlags flag);
 *   Es2pandaETSObjectFlags (*ETSObjectTypeBuiltInKindConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   es2panda_Type *(*ETSObjectTypeGetUnboxedEnumTypeConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   es2panda_Scope *(*ETSObjectTypeGetTypeArgumentScopeConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   bool (*ETSObjectTypeIsGenericConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   bool (*ETSObjectTypeIsPartialConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   void (*ETSObjectTypeAddConstructSignature)(es2panda_Context *context, es2panda_Type *classInstance,
 *                                              es2panda_Signature *signature);
 *   void (*ETSObjectTypeAddReExports)(es2panda_Context *context, es2panda_Type *classInstance,
 *                                     es2panda_Type *reExport);
 *   void (*ETSObjectTypeAddReExportAlias)(es2panda_Context *context, es2panda_Type *classInstance,
 *                                         char *value, char *key);
 *   char *(*ETSObjectTypeGetReExportAliasValueConst)(es2panda_Context *context, es2panda_Type *classInstance,
 *                                                    char *key);
 *   bool (*ETSObjectTypeIsReExportHaveAliasValueConst)(es2panda_Context *context, es2panda_Type *classInstance,
 *                                                      char *key);
 *   es2panda_Type **(*ETSObjectTypeReExportsConst)(es2panda_Context *context, es2panda_Type *classInstance,
 *                                                  size_t *returnTypeLen);
 *   uint32_t (*ETSObjectTypeGetPrecedence)(es2panda_Context *context, es2panda_Type *classInstance,
 *                                          es2panda_Type *type);
 *   bool (*ETSObjectTypeIsPropertiesInstantiatedConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   void (*ETSObjectTypeAddConstructSignatureConst)(es2panda_Context *context, es2panda_Type *classInstance,
 *                                                   es2panda_Signature **signatures, size_t signaturesLen);
 *   void (*ETSObjectTypeAddInterface)(es2panda_Context *context, es2panda_Type *classInstance,
 *                                     es2panda_Type *interface);
 *   void (*ETSObjectTypeSetSuperType)(es2panda_Context *context, es2panda_Type *classInstance, es2panda_Type *super);
 *   void (*ETSTupleTypeSetSpreadType)(es2panda_Context *context, es2panda_Type *classInstance,
 *                                     es2panda_Type *newSpreadType);
 *   es2panda_Type *(*CreateETSTupleType)(es2panda_Context *context, es2panda_Type *elementType,\
 *                                        es2panda_Type *spreadType);
 *   es2panda_Type *(*CreateETSTupleType1)(es2panda_Context *context, int32_t size, es2panda_Type *elementType,
 *                                         es2panda_Type *spreadType);
 *   es2panda_Type *(*CreateETSTupleType2)(es2panda_Context *context, es2panda_Type **typeList, size_t typeListLen,
 *                                         es2panda_Type *elementType, es2panda_Type *spreadType);
 *   int32_t (*ETSTupleTypeGetMinTupleSizeConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   es2panda_Type **(*ETSTupleTypeGetTupleTypesListConst)(es2panda_Context *context, es2panda_Type *classInstance,
 *                                                         size_t *returnTypeLen);
 *   bool (*ETSTupleTypeHasSpreadTypeConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   es2panda_Type *(*ETSTupleTypeGetSpreadTypeConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   void (*ETSTypeParameterSetConstraintType)(es2panda_Context *context, es2panda_Type *classInstance,
 *                                             es2panda_Type *type);
 *   es2panda_Type *(*ETSTypeParameterGetConstraintTypeConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   es2panda_Type *(*CreateETSTypeParameter)(es2panda_Context *context);
 *   es2panda_Type *(*CreateETSTypeParameter1)(es2panda_Context *context, es2panda_Type *defaultType,
 *                                             es2panda_Type *constraintType);
 *   void (*ETSTypeParameterSetDeclNode)(es2panda_Context *context, es2panda_Type *classInstance,
 *                                       es2panda_AstNode *decl);
 *   es2panda_AstNode *(*ETSTypeParameterGetDeclNodeConst)(es2panda_Context *context, es2panda_Type *classInstance);
 *   void (*ETSTypeParameterSetDefaultType)(es2panda_Context *context, es2panda_Type *classInstance,
 *                                          es2panda_Type *type);
 *   es2panda_Type *(*ETSTypeParameterGetDefaultTypeConst)(es2panda_Context *context, es2panda_Type *classInstance);
 */
static es2panda_Impl *impl = nullptr;
 
static auto source = std::string("function main() { \nlet a = 5;\n }");

static es2panda_AstNode *letStatement = nullptr;
static es2panda_AstNode *mainScriptFunc = nullptr;
static es2panda_Context *ctx = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static void FindLet(es2panda_AstNode *ast)
{
    if (!impl->IsVariableDeclaration(ast)) {
        impl->AstNodeIterateConst(ctx, ast, FindLet);
        return;
    }
    letStatement = ast;
}

static void FindMainDef(es2panda_AstNode *ast)
{
    if (!impl->IsMethodDefinition(ast)) {
        impl->AstNodeIterateConst(ctx, ast, FindMainDef);
        return;
    }
    auto scriptFunc = impl->MethodDefinitionFunction(ctx, ast);
    if (scriptFunc == nullptr ||
        std::string("main") != impl->IdentifierName(ctx, impl->ScriptFunctionId(ctx, scriptFunc))) {
        return;
    }
    mainScriptFunc = scriptFunc;
}

static bool CharTypeHandle(es2panda_Context *context)
{
    impl->CreateCharType(context);
    char16_t charValue = 1;
    es2panda_Type *charType = impl->CreateCharType1(context, charValue);
    auto charTmp = impl->CharTypeGetValueConst(context, charType);
    if (charTmp != charValue) {
        return false;
    }
    return true;
}

static bool ByteTypeHandle(es2panda_Context *context)
{
    impl->CreateByteType(context);
    int8_t byteValue = 1;
    es2panda_Type *byteType = impl->CreateByteType1(context, byteValue);
    auto byteTmp = impl->ByteTypeGetValueConst(context, byteType);
    if (byteTmp != byteValue) {
        return false;
    }
    return true;
}

static bool ETSBooleanTypeHandle(es2panda_Context *context)
{
    es2panda_Type *booleanType = impl->CreateETSBooleanType(context);
    if (booleanType == nullptr) {
        return false;
    }

    bool value = true;
    es2panda_Type *booleanType1 = impl->CreateETSBooleanType1(context, value);
    bool booleanValue = impl->ETSBooleanTypeGetValueConst(context, booleanType1);
    if (booleanValue != value) {
        return false;
    }
    return true;
}

static bool ETSNullTypeHandle(es2panda_Context *context)
{
    es2panda_Type *nullType = impl->CreateETSNullTypeChecker(context);
    if (nullType == nullptr) {
        return false;
    }
    return true;
}

static bool ETSUndefinedTypeHandle(es2panda_Context *context)
{
    es2panda_Type *undefinedType = impl->CreateETSUndefinedTypeChecker(context);
    if (undefinedType == nullptr) {
        return false;
    }
    return true;
}

static bool FloatTypeHandle(es2panda_Context *context)
{
    es2panda_Type *floatType = impl->CreateFloatType(context);
    if (floatType == nullptr) {
        return false;
    }

    float value = 0.1;
    es2panda_Type *floatType1 = impl->CreateFloatType1(context, value);
    float floatValue = impl->FloatTypeGetValueConst(context, floatType1);
    if (floatValue != value) {
        return false;
    }
    return true;
}

static bool ShortTypeHandle(es2panda_Context *context)
{
    es2panda_Type *shortType = impl->CreateShortType(context);
    if (shortType == nullptr) {
        return false;
    }

    int16_t typeValue = 1;
    es2panda_Type *shortType1 = impl->CreateShortType1(context, typeValue);
    int16_t shortValue = impl->ShortTypeGetValueConst(context, shortType1);
    if (shortValue != typeValue) {
        return false;
    }
    return true;
}

static bool DifferentType1Handle(es2panda_Context *context)
{
    float value = 0.1;
    es2panda_Type *floatType1 = impl->CreateFloatType1(context, value);
    es2panda_Type *wildcardType = impl->CreateWildcardType(context);
    if (wildcardType == nullptr) {
        return false;
    }

    es2panda_Type *arrayType = impl->CreateArrayType(context, floatType1);
    if (arrayType == nullptr) {
        return false;
    }

    impl->ArrayTypeElementTypeConst(context, floatType1);
    es2panda_Type *elementType = impl->ArrayTypeElementType(context, floatType1);
    if (elementType == nullptr) {
        return false;
    }

    bool literalValue = true;
    impl->BooleanLiteralTypeValueConst(context, floatType1);
    es2panda_Type *literalType = impl->CreateBooleanLiteralType(context, literalValue);
    if (literalType == nullptr) {
        return false;
    }
    return true;
}

static bool DifferentType2Handle(es2panda_Context *context)
{
    float value = 0.1;
    es2panda_Type *floatType = impl->CreateFloatType(context);
    es2panda_Type *floatType1 = impl->CreateFloatType1(context, value);
    std::string checkerPhaseName = std::string("CheckerPhase");
    auto *memForCheckerPhaseName = static_cast<char *>(impl->AllocMemory(context, checkerPhaseName.size() + 1, 1));
    std::copy_n(checkerPhaseName.c_str(), checkerPhaseName.size() + 1, memForCheckerPhaseName);
    
    impl->EnumLiteralTypeScopeConst(context, floatType1);
    es2panda_Scope *scope = impl->EnumLiteralTypeScope(context, floatType);
    es2panda_Type *enumLiteralType = impl->CreateEnumLiteralType(context, memForCheckerPhaseName, scope,
                                                                 impl->EnumLiteralTypeKindConst(context, floatType1));
    if (enumLiteralType == nullptr) {
        return false;
    }
    es2panda_Variable *enumLiteralVar = impl->AstNodeVariableConst(context, mainScriptFunc);
    es2panda_Variable *enumVar = impl->AstNodeVariableConst(context, letStatement);
    impl->EnumTypeEnumLiteralVarConst(context, floatType1);
    impl->EnumTypeEnumVarConst(context, floatType1);
    es2panda_Type *enumType = impl->CreateEnumType(context, enumLiteralVar, enumVar);
    if (enumType == nullptr) {
        return false;
    }
    return true;
}

static bool DifferentType3Handle(es2panda_Context *context)
{
    es2panda_TypeRelation *relation = impl->CreateTypeRelation(context);
    auto funcNameStr1 = std::string("typeName");
    char *typeName = static_cast<char *>(impl->AllocMemory(ctx, funcNameStr1.length() + 1, sizeof(char)));
    std::copy_n(funcNameStr1.c_str(), funcNameStr1.length() + 1, typeName);

    auto funcNameStr2 = std::string("internalName");
    char *internalName = static_cast<char *>(impl->AllocMemory(ctx, funcNameStr2.length() + 1, sizeof(char)));
    std::copy_n(funcNameStr2.c_str(), funcNameStr2.length() + 1, internalName);

    es2panda_Type *type = impl->CreateETSObjectType(
        context, typeName, internalName, mainScriptFunc, Es2pandaETSObjectFlags::ETS_OBJECT_FLAGS_NO_OPTS);
    if (!impl->ETSObjectTypeIsGlobalETSObjectTypeConst(context, type)) {
        return false;
    }
    
    es2panda_Type *builtInType = impl->CreateETSObjectType(
        context, typeName, internalName, mainScriptFunc, Es2pandaETSObjectFlags::ETS_OBJECT_FLAGS_BUILTIN_BIGINT);
    if (!impl->ETSObjectTypeBuiltInKindConst(context, builtInType)) {
        return false;
    }

    impl->ETSObjectTypeSetEnclosingType(context, type, builtInType);
    es2panda_Type *enclosingType = impl->ETSObjectTypeEnclosingType(context, type);
    if (enclosingType == nullptr) {
        return false;
    }

    const es2panda_Type *enclosingTypeConst = impl->ETSObjectTypeEnclosingTypeConst(context, type);
    if (enclosingTypeConst == nullptr) {
        return false;
    }

    es2panda_Type *outermostClass = impl->ETSObjectTypeOutermostClass(context, type);
    if (outermostClass == nullptr) {
        return false;
    }

    impl->ETSObjectTypeSetRelation(context, type, relation);
    es2panda_TypeRelation *getRelation = impl->ETSObjectTypeGetRelationConst(context, type);
    if (getRelation == nullptr) {
        return false;
    }
    return true;
}

static bool DifferentType4Handle(es2panda_Context *context)
{
    auto funcNameStr1 = std::string("typeName");
    char *typeName = static_cast<char *>(impl->AllocMemory(ctx, funcNameStr1.length() + 1, sizeof(char)));
    std::copy_n(funcNameStr1.c_str(), funcNameStr1.length() + 1, typeName);
    auto funcNameStr2 = std::string("internalName");
    char *internalName = static_cast<char *>(impl->AllocMemory(ctx, funcNameStr2.length() + 1, sizeof(char)));
    std::copy_n(funcNameStr2.c_str(), funcNameStr2.length() + 1, internalName);
    es2panda_Type *type = impl->CreateETSObjectType(
        context, typeName, internalName, mainScriptFunc, Es2pandaETSObjectFlags::ETS_OBJECT_FLAGS_NO_OPTS);
    es2panda_Type *createSuperType = impl->CreateETSObjectType(
        context, typeName, internalName, mainScriptFunc, Es2pandaETSObjectFlags::ETS_OBJECT_FLAGS_NO_OPTS);
    impl->ETSObjectTypeSetSuperType(context, type, createSuperType);
    if (!impl->ETSObjectTypeIsDescendantOfConst(context, type, createSuperType)) {
        return false;
    }
    const es2panda_Type *superTypeConst = impl->ETSObjectTypeSuperTypeConst(context, type);
    if (superTypeConst == nullptr) {
        return false;
    }
    es2panda_Type *superType = impl->ETSObjectTypeSuperType(context, type);
    if (superType == nullptr) {
        return false;
    }
    size_t InterfacesTypeLen = 0;
    impl->ETSObjectTypeAddInterface(context, type, createSuperType);
    impl->ETSObjectTypeInterfacesConst(context, type, &InterfacesTypeLen);
    es2panda_Type **interfaces = impl->ETSObjectTypeInterfaces(context, type, &InterfacesTypeLen);
    if (interfaces == nullptr) {
        return false;
    }
    impl->ETSObjectTypeSetBaseType(context, type, createSuperType);
    es2panda_Type *baseType = impl->ETSObjectTypeGetBaseType(context, type);
    if (baseType == nullptr) {
        return false;
    }
    const es2panda_Type *baseTypeConst = impl->ETSObjectTypeGetBaseTypeConst(context, type);
    if (baseTypeConst== nullptr) {
        return false;
    }
    es2panda_Type *originalBaseType = impl->ETSObjectTypeGetOriginalBaseTypeConst(context, type);
    if (originalBaseType == nullptr) {
        return false;
    }
    return true;
}

static bool DifferentType5Handle(es2panda_Context *context)
{
    auto funcNameStr1 = std::string("typeName");
    char *typeName = static_cast<char *>(impl->AllocMemory(ctx, funcNameStr1.length() + 1, sizeof(char)));
    std::copy_n(funcNameStr1.c_str(), funcNameStr1.length() + 1, typeName);

    auto funcNameStr2 = std::string("internalName");
    char *internalName = static_cast<char *>(impl->AllocMemory(ctx, funcNameStr2.length() + 1, sizeof(char)));
    std::copy_n(funcNameStr2.c_str(), funcNameStr2.length() + 1, internalName);
    es2panda_Type *type = impl->CreateETSObjectType(
        context, typeName, internalName, mainScriptFunc, Es2pandaETSObjectFlags::ETS_OBJECT_FLAGS_NO_OPTS);
    es2panda_Type *builtInType = impl->CreateETSObjectType(
        context, typeName, internalName, mainScriptFunc, Es2pandaETSObjectFlags::ETS_OBJECT_FLAGS_BUILTIN_BIGINT);
    size_t signaturesLen = 0;
    es2panda_SignatureInfo *signatureInfo = nullptr;
    es2panda_Signature *createSignature = impl->CreateSignature(context, signatureInfo, type, letStatement);
    impl->ETSObjectTypeAddConstructSignature(context, type, createSignature);
    impl->ETSObjectTypeAddConstructSignatureConst(context, type, &createSignature, signaturesLen);
    es2panda_Signature **constructSignatures = impl->ETSObjectTypeConstructSignatures(context, type, &signaturesLen);
    impl->ETSObjectTypeConstructSignaturesConst(context, type, &signaturesLen);
    for (size_t i = 0; i < signaturesLen; ++i) {
        es2panda_Signature *signature = constructSignatures[i];
        if (!impl->ETSObjectTypeIsSignatureInherited(context, type, signature)) {
            return false;
        }
    }
    es2panda_Type *classObject = impl->CreateETSObjectType(
        context, typeName, internalName, mainScriptFunc, Es2pandaETSObjectFlags::ETS_OBJECT_FLAGS_CLASS);
    impl->ETSObjectTypeAddObjectFlag(context, type, impl->ETSObjectTypeObjectFlagsConst(context, classObject));
    impl->ETSObjectTypeRemoveObjectFlag(context, type, Es2pandaETSObjectFlags::ETS_OBJECT_FLAGS_NO_OPTS);
    if (!impl->ETSObjectTypeHasObjectFlagConst(context, type, Es2pandaETSObjectFlags::ETS_OBJECT_FLAGS_CLASS)) {
        return false;
    }
    impl->ETSObjectTypeAddReExports(context, type, builtInType);
    size_t returnTypeLen = 1;
    es2panda_Type **typeArguments = impl->ETSObjectTypeTypeArgumentsConst(context, type, &returnTypeLen);
    impl->ETSObjectTypeSetTypeArguments(context, type, typeArguments, 0);
    if (typeArguments == nullptr) {
        return false;
    }
    return true;
}

static bool DifferentType6Handle(es2panda_Context *context)
{
    auto funcNameStr1 = std::string("typeName");
    char *typeName = static_cast<char *>(impl->AllocMemory(ctx, funcNameStr1.length() + 1, sizeof(char)));
    std::copy_n(funcNameStr1.c_str(), funcNameStr1.length() + 1, typeName);

    auto funcNameStr2 = std::string("internalName");
    char *internalName = static_cast<char *>(impl->AllocMemory(ctx, funcNameStr2.length() + 1, sizeof(char)));
    std::copy_n(funcNameStr2.c_str(), funcNameStr2.length() + 1, internalName);

    es2panda_Type *type = impl->CreateETSObjectType(
        context, typeName, internalName, mainScriptFunc, Es2pandaETSObjectFlags::ETS_OBJECT_FLAGS_NO_OPTS);
    es2panda_Type *builtInType = impl->CreateETSObjectType(
        context, typeName, internalName, mainScriptFunc, Es2pandaETSObjectFlags::ETS_OBJECT_FLAGS_BUILTIN_BIGINT);
    impl->ETSObjectTypeAddReExportAlias(context, type, typeName, internalName);
    char *exportAlias = impl->ETSObjectTypeGetReExportAliasValueConst(context, type, internalName);
    if (exportAlias == nullptr) {
        return false;
    }

    es2panda_AstNode *declNode = impl->ETSObjectTypeGetDeclNodeConst(context, type);
    std::cout << impl->AstNodeDumpJSONConst(context, declNode) << std::endl;

    bool aliasValue = true;
    bool aliasValueConst = impl->ETSObjectTypeIsReExportHaveAliasValueConst(context, type, internalName);
    if (aliasValueConst != aliasValue) {
        return false;
    }

    size_t returnTypeLen = 1;
    es2panda_Type **reExportsConst = impl->ETSObjectTypeReExportsConst(context, type, &returnTypeLen);
    if (reExportsConst == nullptr) {
        return false;
    }
    
    impl->ETSObjectTypeGetPrecedence(context, type, builtInType);
    bool isPropertiesInstantiated = true;
    bool result = impl->ETSObjectTypeIsPropertiesInstantiatedConst(context, type);
    if (isPropertiesInstantiated != result) {
        return false;
    }
    return true;
}

static bool DifferentType7Handle(es2panda_Context *context)
{
    std::string checkerPhaseName1 = std::string("ETS_OBJECT_FLAGS_NO_OPTS");
    auto typeName = static_cast<char *>(impl->AllocMemory(context, checkerPhaseName1.size() + 1, 1));
    std::copy_n(checkerPhaseName1.c_str(), checkerPhaseName1.size() + 1, typeName);

    std::string checkerPhaseName2 = std::string("ETS_OBJECT_FLAGS_NO_OPTS");
    auto typeAssemblerName = static_cast<char *>(impl->AllocMemory(context, checkerPhaseName2.size() + 1, 1));
    std::copy_n(checkerPhaseName2.c_str(), checkerPhaseName2.size() + 1, typeAssemblerName);

    es2panda_Type *type = impl->CreateETSObjectType(
        context, typeName, typeAssemblerName, mainScriptFunc, Es2pandaETSObjectFlags::ETS_OBJECT_FLAGS_NO_OPTS);
    impl->ETSObjectTypeNameConst(context, type);
    impl->ETSObjectTypeAssemblerNameConst(context, type);

    es2panda_TypeRelation *relation = impl->CreateTypeRelation(context);
    es2panda_Type **substitutionKeyArray = nullptr;
    es2panda_Type **substitutionValueArray = nullptr;
    size_t substitutionLen = 0;
    bool cache = true;
    bool isExtensionFunctionType = true;
    es2panda_Type *substitute = impl->ETSObjectTypeSubstitute(
        context, type, relation, substitutionKeyArray, substitutionValueArray, substitutionLen, cache,
        isExtensionFunctionType);
    if (substitute == nullptr) {
        return false;
    }

    es2panda_Type **arguments = nullptr;
    es2panda_Type *substituteArguments = impl->ETSObjectTypeSubstituteArguments(
        context, type, relation, arguments, substitutionLen);
    if (substituteArguments == nullptr) {
        return false;
    }
    return true;
}

static bool DifferentType8Handle(es2panda_Context *context)
{
    es2panda_Type *elementType = nullptr;
    es2panda_Type *spreadType = nullptr;
    es2panda_Type *eTSTupleType = impl->CreateETSTupleType(context, elementType, spreadType);
    if (eTSTupleType == nullptr) {
        return false;
    }

    int32_t size = 1;
    es2panda_Type *eTSTupleType1 = impl->CreateETSTupleType1(context, size, elementType, spreadType);
    if (eTSTupleType1 == nullptr) {
        return false;
    }

    size_t typeListLen = 0;
    es2panda_Type **tupleTypesList = impl->ETSTupleTypeGetTupleTypesListConst(context, eTSTupleType, &typeListLen);
    es2panda_Type *eTSTupleType2 = impl->CreateETSTupleType2(
        context, tupleTypesList, typeListLen, elementType, spreadType);
    if (eTSTupleType2 == nullptr) {
        return false;
    }

    es2panda_Type *typeParameter = impl->CreateETSTypeParameter(context);
    impl->ETSTypeParameterSetDefaultType(context, typeParameter, typeParameter);
    es2panda_Type *defaultType = impl->ETSTypeParameterGetDefaultTypeConst(context, typeParameter);
    if (defaultType == nullptr) {
        return false;
    }

    impl->ETSTypeParameterSetConstraintType(context, typeParameter, typeParameter);
    es2panda_Type *constraintType = impl->ETSTypeParameterGetConstraintTypeConst(context, typeParameter);
    if (constraintType == nullptr) {
        return false;
    }

    es2panda_Type *typeParameter1 = impl->CreateETSTypeParameter1(context, defaultType, constraintType);
    if (typeParameter1 == nullptr) {
        return false;
    }

    impl->ETSTypeParameterSetDeclNode(context, typeParameter, mainScriptFunc);
    es2panda_AstNode *declNode = impl->ETSTypeParameterGetDeclNodeConst(context, typeParameter);
    std::cout << impl->AstNodeDumpJSONConst(context, declNode) << std::endl;
    return true;
}


static bool TypeHandle(es2panda_Context *context)
{
    auto Ast = impl->ProgramAst(context, impl->ContextProgram(context));
    std::cout << impl->AstNodeDumpJSONConst(context, Ast) << std::endl;
    ctx = context;

    impl->AstNodeIterateConst(context, Ast, FindLet);
    impl->AstNodeIterateConst(context, Ast, FindMainDef);
    if (mainScriptFunc == nullptr || letStatement == nullptr) {
        return false;
    }
    CharTypeHandle(context);
    ByteTypeHandle(context);
    ETSBooleanTypeHandle(context);
    ETSNullTypeHandle(context);
    ETSUndefinedTypeHandle(context);
    FloatTypeHandle(context);
    ShortTypeHandle(context);
    DifferentType1Handle(context);
    DifferentType2Handle(context);
    DifferentType3Handle(context);
    DifferentType4Handle(context);
    DifferentType5Handle(context);
    DifferentType6Handle(context);
    DifferentType7Handle(context);
    DifferentType8Handle(context);
    return true;
}

int main(int argc, char **argv)
{
    if (argc < MIN_ARGC) {
        return INVALID_ARGC_ERROR_CODE;
    }

    if (GetImpl() == nullptr) {
        return NULLPTR_IMPL_ERROR_CODE;
    }
    impl = GetImpl();
    std::cout << "LOAD SUCCESS" << std::endl;
    const char **args = const_cast<const char **>(&(argv[1]));
    std::cout << args << std::endl;
    auto config = impl->CreateConfig(argc - 1, args);
    auto context = impl->CreateContextFromString(config, source.data(), argv[argc - 1]);
    if (context == nullptr) {
        std::cerr << "FAILED TO CREATE CONTEXT" << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);

    impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
    CheckForErrors("BOUND", context);

    if (!TypeHandle(context)) {
        std::cerr << "FAILED TO execute on AfterBind phase" << std::endl;
        return TEST_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_CHECKED);
    CheckForErrors("CHECKED", context);

    if (!TypeHandle(context)) {
        std::cerr << "FAILED TO execute on AfterCheck phase" << std::endl;
        return TEST_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_LOWERED);
    CheckForErrors("LOWERED", context);

    if (!TypeHandle(context)) {
        std::cerr << "FAILED TO execute on AfterLowering phase" << std::endl;
        return TEST_ERROR_CODE;
    }

    impl->DestroyConfig(config);
    return 0;
}
// NOLINTEND
