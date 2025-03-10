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
 *    bool (*IsProperty)(es2panda_AstNode *ast);
 *    es2panda_AstNode *(*CreateProperty)(es2panda_Context *context, es2panda_AstNode *key, es2panda_AstNode *value);
 *    es2panda_AstNode *(*UpdateProperty)(es2panda_Context *context, es2panda_AstNode *original, es2panda_AstNode *key,
 *                                        es2panda_AstNode *value);
 *    es2panda_AstNode *(*CreateProperty1)(es2panda_Context *context, Es2pandaPropertyKind kind, es2panda_AstNode *key,
 *                                         es2panda_AstNode *value, bool isMethod,bool isComputed);
 *    es2panda_AstNode *(*UpdateProperty1)(es2panda_Context *context, es2panda_AstNode *original,
 *                                         Es2pandaPropertyKind kind, es2panda_AstNode *key, es2panda_AstNode *value,
 *                                         bool isMethod, bool isComputed);
 *    es2panda_AstNode *(*PropertyKey)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    const es2panda_AstNode *(*PropertyKeyConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    const es2panda_AstNode *(*PropertyValueConst)(es2panda_Context *context,es2panda_AstNode *classInstance);
 *    es2panda_AstNode *(*PropertyValue)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    Es2pandaPropertyKind (*PropertyKindConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    bool (*PropertyIsMethodConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    bool (*PropertyIsShorthandConst)(es2panda_Context *context,es2panda_AstNode *classInstance);
 *    bool (*PropertyIsComputedConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    bool (*PropertyIsAccessorConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    bool (*PropertyIsAccessorKind)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                   Es2pandaPropertyKind kind);
 *    bool (*PropertyConvertibleToPatternProperty)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    es2panda_ValidationInfo *(*PropertyValidateExpression)(es2panda_Context *context,
 *                                                           es2panda_AstNode *classInstance);
 *    es2panda_AstNode *(*CreateMetaProperty)(es2panda_Context *context, Es2pandaMetaPropertyKind kind);
 *    es2panda_AstNode *(*UpdateMetaProperty)(es2panda_Context *context, es2panda_AstNode *original,
 *    Es2pandaMetaPropertyKind (*MetaPropertyKindConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *    es2panda_AstNode *(*CreateClassProperty)(es2panda_Context *context, es2panda_AstNode *key,
 *                                             es2panda_AstNode *value, es2panda_AstNode *typeAnnotation,
 *                                             Es2pandaModifierFlags modifiers, bool isComputed);
 *    es2panda_AstNode *(*UpdateClassProperty)(es2panda_Context *context, es2panda_AstNode *original,
 *                                             es2panda_AstNode *key, es2panda_AstNode *value,
 *                                             es2panda_AstNode *typeAnnotation, Es2pandaModifierFlags modifiers,
 *                                             bool isComputed);
 *     es2panda_AstNode *(*ClassPropertyTypeAnnotationConst)(es2panda_Context *context,
 *                                                           es2panda_AstNode *classInstance);
 *     void (*ClassPropertySetTypeAnnotation)(es2panda_Context *context, es2panda_AstNode *classInstance,
 *                                            es2panda_AstNode *typeAnnotation);
 *     ClassPropertyAnnotations(context: KNativePointer, receiver: KNativePointer): KNativePointer
 *     ClassPropertyAnnotationsConst(context: KNativePointer, receiver: KNativePointer): KNativePointer
 *     ClassPropertySetAnnotations(context: KNativePointer, receiver: KNativePointer, annotations: BigUint64Array,
 *                                 annotationsSequenceLength: KUInt);
 *
 **/
static es2panda_Impl *impl = nullptr;
static es2panda_Context *ctx = nullptr;

static auto source = std::string("class MyClass { myMethod(): void {} }");

static es2panda_AstNode *CreateIdentifier(es2panda_Context *context, const std::string &name)
{
    auto *mem = static_cast<char *>(impl->AllocMemory(context, name.size() + 1, 1));
    std::copy_n(name.c_str(), name.size() + 1, mem);
    return impl->CreateIdentifier1(context, mem);
}

static void PrintAstNode(es2panda_Context *context, const es2panda_AstNode *node)
{
    es2panda_AstNode *nonConstNode = const_cast<es2panda_AstNode *>(node);
    std::cout << impl->AstNodeDumpJSONConst(context, nonConstNode) << std::endl;
}

static bool VerifyProperty(es2panda_Context *context, es2panda_AstNode *propertyNode)
{
    if (!impl->IsProperty(propertyNode)) {
        return false;
    }
    es2panda_AstNode *keyNode = impl->PropertyKey(context, propertyNode);
    if (keyNode == nullptr) {
        return false;
    }
    es2panda_AstNode *valueNode = impl->PropertyValue(context, propertyNode);
    if (valueNode == nullptr) {
        return false;
    }

    return true;
}

/*
 *   "property myPropertyKey: myPropertyValue"
 *   is changed to
 *   "property newPropertyKey: newPropertyValue"
 */
static bool CreateAndVerifyProperty(es2panda_Context *context)
{
    auto ast = impl->ProgramAst(context, impl->ContextProgram(context));
    PrintAstNode(context, ast);
    ctx = context;
    es2panda_AstNode *keyNode = CreateIdentifier(context, "myPropertyKey");
    es2panda_AstNode *valueNode = CreateIdentifier(context, "myPropertyValue");
    es2panda_AstNode *propertyNode = impl->CreateProperty(context, keyNode, valueNode);
    PrintAstNode(context, propertyNode);
    if (!VerifyProperty(context, propertyNode)) {
        return false;
    }
    es2panda_AstNode *newKeyNode = CreateIdentifier(context, "newPropertyKey");
    es2panda_AstNode *newValueNode = CreateIdentifier(context, "newPropertyValue");
    es2panda_AstNode *updatedPropertyNode = impl->UpdateProperty(context, propertyNode, newKeyNode, newValueNode);
    if (updatedPropertyNode == nullptr) {
        return false;
    }
    PrintAstNode(context, updatedPropertyNode);

    return true;
}

/*
 *   "set myPropertyKey: myPropertyValue"
 *   is changed to
 *   "proto newPropertyKey: newPropertyValue"
 */
static bool CreateAndVerifyProperty1(es2panda_Context *context)
{
    auto ast = impl->ProgramAst(context, impl->ContextProgram(context));
    PrintAstNode(context, ast);
    ctx = context;
    es2panda_AstNode *keyNode = CreateIdentifier(context, "myPropertyKey");
    es2panda_AstNode *valueNode = CreateIdentifier(context, "myPropertyValue");
    Es2pandaPropertyKind kind = PROPERTY_KIND_SET;
    bool isMethod = true;
    bool isComputed = true;
    es2panda_AstNode *propertyNode = impl->CreateProperty1(context, kind, keyNode, valueNode, isMethod, isComputed);
    PrintAstNode(context, propertyNode);
    if (!VerifyProperty(context, propertyNode)) {
        return false;
    }

    es2panda_AstNode *newKeyNode = CreateIdentifier(context, "newPropertyKey");
    es2panda_AstNode *newValueNode = CreateIdentifier(context, "newPropertyValue");
    Es2pandaPropertyKind newKind = PROPERTY_KIND_PROTO;
    es2panda_AstNode *updatedPropertyNode = impl->UpdateProperty1(context, propertyNode, newKind, newKeyNode,
                                                                  newValueNode, isMethod, isComputed);
    PrintAstNode(context, updatedPropertyNode);

    return true;
}

/*
 *   "metaProperty: newTarget"
 *   is changed to
 *   "metaProperty: importMeta"
 */
static bool CreateAndVerifyMetaProperty(es2panda_Context *context)
{
    Es2pandaMetaPropertyKind metaKind = META_PROPERTY_KIND_NEW_TARGET;
    es2panda_AstNode *metaPropertyNode = impl->CreateMetaProperty(context, metaKind);
    PrintAstNode(context, metaPropertyNode);
    if (metaPropertyNode == nullptr) {
        return false;
    }
    Es2pandaMetaPropertyKind newMetaKind = META_PROPERTY_KIND_IMPORT_META;
    es2panda_AstNode *updatedMetaPropertyNode = impl->UpdateMetaProperty(context, metaPropertyNode, newMetaKind);
    PrintAstNode(context, updatedMetaPropertyNode);
    if (updatedMetaPropertyNode == nullptr) {
        return false;
    }

    return true;
}

/*
 *    "ClassProperty myClassPropertyKey: myClassPropertyValue = MyTypeAnnotation;"
 *    is changed to
 *    "ClassProperty NewMyClassPropertyKey: NewMyClassPropertyValue = NewMyTypeAnnotation;"
 */
static bool CreateAndVerifyClassProperty(es2panda_Context *context)
{
    auto ast = impl->ProgramAst(context, impl->ContextProgram(context));
    PrintAstNode(context, ast);
    ctx = context;
    es2panda_AstNode *keyNode = CreateIdentifier(context, "myClassPropertyKey");
    es2panda_AstNode *valueNode = CreateIdentifier(context, "myClassPropertyValue");
    es2panda_AstNode *typeAnnotationNode = CreateIdentifier(context, "MyTypeAnnotation");
    Es2pandaModifierFlags modifiers = MODIFIER_FLAGS_PROTECTED;
    bool isComputed = false;
    es2panda_AstNode *classPropertyNode = impl->CreateClassProperty(context, keyNode, valueNode, typeAnnotationNode,
                                                                    modifiers, isComputed);
    PrintAstNode(context, classPropertyNode);
    if (!impl->IsClassProperty(classPropertyNode)) {
        return false;
    }
    size_t returnTypeLen = 0;
    es2panda_AstNode **annotations = impl->ClassPropertyAnnotations(context, classPropertyNode, &returnTypeLen);
    if (annotations != nullptr) {
        for (size_t i = 0; i < returnTypeLen; ++i) {
            PrintAstNode(context, annotations[i]);
        }
    }
    es2panda_AstNode *annotationNode = CreateIdentifier(context, "myAnnotation");
    es2panda_AstNode *newAnnotations[] = {annotationNode};
    size_t annotationsCount = sizeof(newAnnotations) / sizeof(newAnnotations[0]);
    impl->ClassPropertySetAnnotations(context, classPropertyNode, newAnnotations, annotationsCount);
    es2panda_AstNode *newKeyNode = CreateIdentifier(context, "NewMyClassPropertyKey");
    es2panda_AstNode *newValueNode = CreateIdentifier(context, "NewMyClassPropertyValue");
    es2panda_AstNode *newTypeAnnotationNode = CreateIdentifier(context, "NewMyTypeAnnotation");
    Es2pandaModifierFlags newModifiers = MODIFIER_FLAGS_PRIVATE;
    bool newIsComputed = true;
    es2panda_AstNode *updatedPropertyNode = impl->UpdateClassProperty(context, classPropertyNode, newKeyNode,
                                                                      newValueNode, newTypeAnnotationNode, newModifiers,
                                                                      newIsComputed);
    if (updatedPropertyNode == nullptr) {
        return false;
    }
    PrintAstNode(context, updatedPropertyNode);
    es2panda_AstNode *classPropTypeAnnotation = impl->ClassPropertyTypeAnnotationConst(context, updatedPropertyNode);
    if (classPropTypeAnnotation == nullptr) {
        return false;
    }
    es2panda_AstNode *newTypeAnnotation = CreateIdentifier(context, "NewTypeAnnotation");
    impl->ClassPropertySetTypeAnnotation(context, updatedPropertyNode, newTypeAnnotation);
    es2panda_AstNode *setTypeAnnotation = impl->ClassPropertyTypeAnnotationConst(context, updatedPropertyNode);
    if (setTypeAnnotation == nullptr) {
        return false;
    }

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
    const char **args = const_cast<const char **>(&(argv[1]));
    auto config = impl->CreateConfig(argc - 1, args);
    auto context = impl->CreateContextFromString(config, source.data(), argv[argc - 1]);
    if (context == nullptr) {
        return NULLPTR_CONTEXT_ERROR_CODE;
    }
    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);
    if (!CreateAndVerifyClassProperty(context)) {
        return TEST_ERROR_CODE;
    }
    impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
    CheckForErrors("BOUND", context);
    if (!CreateAndVerifyProperty(context)) {
        return TEST_ERROR_CODE;
    }
    impl->ProceedToState(context, ES2PANDA_STATE_CHECKED);
    CheckForErrors("CHECKED", context);
    if (!CreateAndVerifyProperty1(context)) {
        return TEST_ERROR_CODE;
    }
    impl->ProceedToState(context, ES2PANDA_STATE_LOWERED);
    CheckForErrors("LOWERED", context);
    if (!CreateAndVerifyMetaProperty(context)) {
        return TEST_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_ASM_GENERATED);
    CheckForErrors("ASM", context);

    impl->ProceedToState(context, ES2PANDA_STATE_BIN_GENERATED);
    CheckForErrors("BIN", context);
    if (impl->ContextState(context) == ES2PANDA_STATE_ERROR) {
        return PROCEED_ERROR_CODE;
    }

    impl->DestroyContext(context);
    impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND