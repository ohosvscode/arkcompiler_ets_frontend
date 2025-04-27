/* *
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or g_implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <algorithm>
#include <cstddef>
#include <cstring>
#include <iostream>
#include <string>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/*
 * Covered C API List:
 * AstNodeIterateConst
 * ClassDefinitionInternalNameConst
 * ClassDefinitionSetInternalName
 * CreateConfig
 * CreateContextFromString
 * CreateETSFunctionTypeChecker1
 * CreateFunctionSignature
 * CreateIdentifier1
 * DestroyConfig
 * ETSFunctionTypeCheckerAddCallSignature
 * ETSFunctionTypeCheckerCallSignatures
 * ETSFunctionTypeCheckerCallSignaturesConst
 * ETSFunctionTypeCheckerFindGetterConst
 * ETSFunctionTypeCheckerFindSetterConst
 * ETSFunctionTypeCheckerFindSignatureConst
 * ETSFunctionTypeCheckerNameConst
 * IsClassDefinition
 * IsScriptFunction
 * ScriptFunctionSetSignature
 */


static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_Type *g_classInstance = nullptr;
static es2panda_AstNode *classDefinition = nullptr;
static es2panda_AstNode *scriptFunc = nullptr;
static std::string g_source = R"(
    class MyClass {
    public x: number;
    constructor() {
        this.x = 0;
    }
}
type FOO = () => int;
function main() {let a = 5;}
)";

static void FindScriptFunction(es2panda_AstNode *ast)
{
    if (g_impl->IsScriptFunction(ast)) {
        scriptFunc = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindScriptFunction);
}

static void FindClassDefinition(es2panda_AstNode *ast)
{
    if (g_impl->IsClassDefinition(ast)) {
        classDefinition = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindClassDefinition);
}

/*
 * Test ETSFunctionTypeChecker APIs
 */
static bool TestETSFunctionTypeCheckerApi(es2panda_Context *context)
{
    size_t returnTypeLen = 0;
    es2panda_Signature **callSignatures =
        g_impl->ETSFunctionTypeCheckerCallSignatures(context, g_classInstance, &returnTypeLen);
    if (callSignatures == nullptr) {
        std::cerr << "Fail to get call signatures." << std::endl;
        return false;
    }

    es2panda_Signature **callSignaturesconst =
        g_impl->ETSFunctionTypeCheckerCallSignaturesConst(context, g_classInstance, &returnTypeLen);
    if (callSignaturesconst == nullptr) {
        std::cerr << "Fail to get const call signatures." << std::endl;
        return false;
    }

    const char *typeName = g_impl->ETSFunctionTypeCheckerNameConst(context, g_classInstance);
    if (strcmp(typeName, "namelost") != 0) {
        std::cerr << "Fail to get type name." << std::endl;
        return false;
    }

    es2panda_Signature *getterSig = g_impl->ETSFunctionTypeCheckerFindGetterConst(context, g_classInstance);
    if (getterSig != nullptr) {
        std::cerr << "Fail to find getter signature." << std::endl;
        return false;
    }

    es2panda_Signature *setterSig = g_impl->ETSFunctionTypeCheckerFindSetterConst(context, g_classInstance);
    if (setterSig != nullptr) {
        std::cerr << "Fail to find setter signature." << std::endl;
        return false;
    }

    return true;
}

/*
 * Test ETSFunctionTypeChecker APIs
 */
static bool ETSFunctionTypeHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindClassDefinition);
    es2panda_AstNode *typeParams = g_impl->CreateIdentifier1(context, const_cast<char *>("Function"));
    es2panda_AstNode *param1 = g_impl->CreateIdentifier1(context, const_cast<char *>("a"));
    es2panda_AstNode *param2 = g_impl->CreateIdentifier1(context, const_cast<char *>("b"));
    es2panda_AstNode *param3 = g_impl->CreateIdentifier1(context, const_cast<char *>("c"));
    es2panda_AstNode *params[] = {param1, param2, param3};
    size_t paramsLen = sizeof(params) / sizeof(params[0]);
    es2panda_AstNode *returnTypeAnnotation = g_impl->CreateIdentifier1(context, const_cast<char *>("ReturnFunction"));
    es2panda_FunctionSignature *signature1 =
        g_impl->CreateFunctionSignature(context, typeParams, params, paramsLen, returnTypeAnnotation, false);
    es2panda_Signature *signature = reinterpret_cast<es2panda_Signature *>(signature1);
    char *internalName = const_cast<char *>("namelost");
    g_impl->ClassDefinitionSetInternalName(context, classDefinition, internalName);
    const char *privateId = g_impl->ClassDefinitionInternalNameConst(context, classDefinition);
    char *occurredPhaseName = const_cast<char *>(privateId);
    g_classInstance = g_impl->CreateETSFunctionTypeChecker1(context, occurredPhaseName, &signature, 1);
    if (g_classInstance == nullptr) {
        return false;
    }
    g_impl->AstNodeIterateConst(context, ast, FindScriptFunction);

    g_impl->ETSFunctionTypeCheckerAddCallSignature(context, g_classInstance, signature);
    g_impl->ScriptFunctionSetSignature(g_ctx, scriptFunc, signature);

    if (!TestETSFunctionTypeCheckerApi(context)) {
        return false;
    }
    es2panda_Signature *foundSig =
        g_impl->ETSFunctionTypeCheckerFindSignatureConst(context, g_classInstance, scriptFunc);
    if (foundSig != nullptr) {
        std::cerr << "Fail to find signature." << std::endl;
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

    g_impl = GetImpl();

    const char **args = const_cast<const char **>(&(argv[1]));
    auto config = g_impl->CreateConfig(argc - 1, args);

    g_ctx = g_impl->CreateContextFromString(config, g_source.data(), argv[argc - 1]);
    if (g_ctx == nullptr) {
        std::cerr << "Fail to create context." << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, ETSFunctionTypeHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND