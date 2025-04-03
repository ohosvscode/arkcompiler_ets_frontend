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
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or g_implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <algorithm>
#include <cstddef>
#include <cstring>
#include <iostream>
#include <ostream>
#include <string>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/**
 * Covered C API List:
 *   AstNodeDumpEtsSrcConst
 *   AstNodeForEach
 *   AstNodeIterateConst
 *   AstNodeParent
 *   AstNodeScopeConst
 *   AstNodeSetParent
 *   BlockStatementSetStatements
 *   CreateBlockStatement
 *   CreateConfig
 *   CreateContextFromString
 *   CreateFunctionDeclaration
 *   CreateFunctionSignature
 *   CreateIdentifier1
 *   CreateScriptFunction
 *   DestroyConfig
 *   FunctionDeclarationFunction
 *   FunctionSignatureClone
 *   FunctionSignatureParamsConst
 *   FunctionSignatureParams
 *   FunctionSignatureTypeParams
 *   FunctionSignatureTypeParamsConst
 *   FunctionSignatureTransformChildren
 *   FunctionSignatureReturnType
 *   FunctionSignatureSetReturnType
 *   FunctionSignatureReturnTypeConst
 *   FunctionSignatureIterateConst
 *   FunctionSignatureHasReceiverConst
 *   IdentifierName
 *   IsFunctionDeclaration
 *   IsScriptFunction
 *   IsVariableDeclaration
 *   ScriptFunctionAddFlag
 *   ScriptFunctionAddModifier
 *   ScriptFunctionAddReturnStatement
 *   ScriptFunctionAnnotations
 *   ScriptFunctionAnnotationsConst
 *   ScriptFunctionBody
 *   ScriptFunctionBodyConst
 *   ScriptFunctionFlagsConst
 *   ScriptFunctionFormalParamsLengthConst
 *   ScriptFunctionHasBodyConst
 *   ScriptFunctionHasReceiverConst
 *   ScriptFunctionHasReturnStatementConst
 *   ScriptFunctionHasThrowStatementConst
 *   ScriptFunctionId
 *   ScriptFunctionIdConst
 *   ScriptFunctionIsArrowConst
 *   ScriptFunctionIsAsyncFuncConst
 *   ScriptFunctionIsAsyncg_implFuncConst
 *   ScriptFunctionIsConstructorConst
 *   ScriptFunctionIsDynamicConst
 *   ScriptFunctionIsEntryPointConst
 *   ScriptFunctionIsEnumConst
 *   ScriptFunctionIsExtensionAccessorConst
 *   ScriptFunctionIsExtensionMethodConst
 *   ScriptFunctionIsExternalConst
 *   ScriptFunctionIsExternalOverloadConst
 *   ScriptFunctionIsGeneratorConst
 *   ScriptFunctionIsGetterConst
 *   ScriptFunctionIsHiddenConst
 *   ScriptFunctionIsg_implicitSuperCallNeededConst
 *   ScriptFunctionIsMethodConst
 *   ScriptFunctionIsOverloadConst
 *   ScriptFunctionIsProxyConst
 *   ScriptFunctionIsRethrowingConst
 *   ScriptFunctionIsSetterConst
 *   ScriptFunctionIsStaticBlockConst
 *   ScriptFunctionIsThrowingConst
 *   ScriptFunctionParams
 *   ScriptFunctionParamsConst
 *   ScriptFunctionReturnStatements
 *   ScriptFunctionReturnStatementsConst
 *   ScriptFunctionReturnTypeAnnotation
 *   ScriptFunctionReturnTypeAnnotationConst
 *   ScriptFunctionSetAnnotations
 *   ScriptFunctionSetBody
 *   ScriptFunctionSetIdent
 *   ScriptFunctionSetReturnTypeAnnotation
 *   ScriptFunctionSetScope
 *   ScriptFunctionSetSignature
 *   ScriptFunctionSignature
 *   ScriptFunctionSignatureConst
 *   ScriptFunctionTypeParams
 *   ScriptFunctionTypeParamsConst
 *   UpdateScriptFunction
 */

static es2panda_Impl *g_impl = nullptr;
static auto source = std::string("function main() { \nlet a = 5;\n }");
static es2panda_AstNode *scriptFunc = nullptr;
static es2panda_AstNode *mainScriptFunc = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *parNode = nullptr;
static es2panda_Context *newCtx = nullptr;

static void FindMainDef(es2panda_AstNode *ast)
{
    if (!g_impl->IsFunctionDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindMainDef);
        return;
    }
    auto scriptFun = g_impl->FunctionDeclarationFunction(g_ctx, ast);
    if (scriptFun == nullptr ||
        std::string("main") != g_impl->IdentifierName(g_ctx, g_impl->ScriptFunctionId(g_ctx, scriptFun))) {
        return;
    }
    mainScriptFunc = scriptFun;
}
static void FindScriptFunction(es2panda_AstNode *ast)
{
    if (g_impl->IsScriptFunction(ast)) {
        scriptFunc = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindScriptFunction);
}

static void changeParent(es2panda_AstNode *child)
{
    g_impl->AstNodeSetParent(newCtx, child, parNode);
}

static void SetRightParent(es2panda_AstNode *node, void *arg)
{
    es2panda_Context *context = static_cast<es2panda_Context *>(arg);
    newCtx = context;
    parNode = node;
    g_impl->AstNodeIterateConst(context, node, changeParent);
}

/*
 *    Test FunctionSignature API
 */
static bool TestFunctionSignatureApi(es2panda_Context *context, es2panda_FunctionSignature *signature,
                                     size_t *returnTypeLen)
{
    es2panda_AstNode **paramsConst = g_impl->FunctionSignatureParamsConst(context, signature, returnTypeLen);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, paramsConst[0]), "a") == 0)) {
        return false;
    }

    es2panda_AstNode **params = g_impl->FunctionSignatureParams(context, signature, returnTypeLen);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, params[0]), "a") == 0)) {
        return false;
    }

    es2panda_AstNode *typeParams = g_impl->FunctionSignatureTypeParams(context, signature);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, typeParams), "Function") == 0)) {
        return false;
    }
    const es2panda_AstNode *typeParamsConst = g_impl->FunctionSignatureTypeParamsConst(context, signature);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(typeParamsConst)),
                 "Function") == 0)) {
        return false;
    }

    es2panda_AstNode *returnType = g_impl->FunctionSignatureReturnType(context, signature);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, returnType), "ReturnFunction") == 0)) {
        return false;
    }

    const es2panda_AstNode *returnTypeConst = g_impl->FunctionSignatureReturnTypeConst(context, signature);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(returnTypeConst)),
                 "ReturnFunction") == 0)) {
        return false;
    }
    g_impl->FunctionSignatureIterateConst(context, signature, FindMainDef);

    if (g_impl->FunctionSignatureHasReceiverConst(context, signature)) {
        return false;
    }
    return true;
}

/*
 *    Test ScriptFunction API
 */
static bool TestScriptFunctionApi(es2panda_Context *context, es2panda_AstNode *classInstance)
{
    const es2panda_AstNode *idConst = g_impl->ScriptFunctionIdConst(context, classInstance);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(idConst)),
                 "Createmain") == 0)) {
        return false;
    }

    es2panda_AstNode *id = g_impl->ScriptFunctionId(context, classInstance);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, id), "Createmain") == 0)) {
        return false;
    }
    size_t formalParamsLength = g_impl->ScriptFunctionFormalParamsLengthConst(context, classInstance);
    es2panda_AstNode **paramsConst = g_impl->ScriptFunctionParamsConst(context, classInstance, &formalParamsLength);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, paramsConst[0]), "a") == 0)) {
        return false;
    }

    es2panda_AstNode **paramsc = g_impl->ScriptFunctionParams(context, classInstance, &formalParamsLength);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, paramsc[0]), "a") == 0)) {
        return false;
    }

    es2panda_AstNode **returnStatementsConst =
        g_impl->ScriptFunctionReturnStatementsConst(context, classInstance, &formalParamsLength);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, returnStatementsConst[0]), "newReturnType") == 0)) {
        return false;
    }
    es2panda_AstNode **returnStatements =
        g_impl->ScriptFunctionReturnStatements(context, classInstance, &formalParamsLength);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, returnStatements[0]), "newReturnType") == 0)) {
        return false;
    }
    if (g_impl->ScriptFunctionIsEntryPointConst(context, classInstance)) {
        return false;
    }
    if (g_impl->ScriptFunctionIsExternalConst(context, classInstance)) {
        return false;
    }

    const es2panda_AstNode *bodyConst = g_impl->ScriptFunctionBodyConst(context, classInstance);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(bodyConst)), 
                 "let a = 5;") == 0)) {
        return false;
    }
    Es2pandaScriptFunctionFlags flags = g_impl->ScriptFunctionFlagsConst(context, classInstance);
    if ((flags & SCRIPT_FUNCTION_FLAGS_SETTER) == 0) {
        return false;
    }
    return true;
}

/*
 *    Test New ScriptFunction API
 */
static bool TestNewScriptFunctionApi(es2panda_Context *context, es2panda_AstNode *classInstance)
{
    if (g_impl->ScriptFunctionIsEnumConst(context, classInstance)) {
        return false;
    }

    if (g_impl->ScriptFunctionIsHiddenConst(context, classInstance)) {
        return false;
    }
    es2panda_AstNode *param1 = g_impl->CreateIdentifier1(context, const_cast<char *>("test"));
    es2panda_AstNode *param2 = g_impl->CreateIdentifier1(context, const_cast<char *>("world"));
    es2panda_AstNode *params[] = {param1, param2};
    size_t paramsLen = sizeof(params) / sizeof(params[0]);
    g_impl->ScriptFunctionSetAnnotations(context, classInstance, params, paramsLen);
    if (g_impl->ScriptFunctionIsExtensionAccessorConst(context, classInstance)) {
        return false;
    }
    if (g_impl->ScriptFunctionHasReceiverConst(context, classInstance)) {
        return false;
    }

    if (g_impl->ScriptFunctionIsProxyConst(context, classInstance)) {
        return false;
    }
    if (g_impl->ScriptFunctionIsStaticBlockConst(context, classInstance)) {
        return false;
    }

    if (g_impl->ScriptFunctionIsImplicitSuperCallNeededConst(context, classInstance)) {
        return false;
    }
    if (!g_impl->ScriptFunctionHasBodyConst(context, classInstance)) {
        return false;
    }

    if (g_impl->ScriptFunctionHasReturnStatementConst(context, classInstance)) {
        return false;
    }

    if (g_impl->ScriptFunctionHasThrowStatementConst(context, classInstance)) {
        return false;
    }
    if (g_impl->ScriptFunctionIsThrowingConst(context, classInstance)) {
        return false;
    }
    if (g_impl->ScriptFunctionIsExtensionMethodConst(context, classInstance)) {
        return false;
    }

    return true;
}

/*
 *    Test ScriptFunction Bool API
 */
static bool TestScriptFunctionBoolApi(es2panda_Context *context, es2panda_AstNode *classInstance)
{
    if (!g_impl->ScriptFunctionIsGeneratorConst(context, classInstance)) {
        return false;
    }

    if (g_impl->ScriptFunctionIsAsyncFuncConst(context, classInstance)) {
        return false;
    }

    if (g_impl->ScriptFunctionIsAsyncImplFuncConst(context, classInstance)) {
        return false;
    }

    if (g_impl->ScriptFunctionIsArrowConst(context, classInstance)) {
        return false;
    }

    if (g_impl->ScriptFunctionIsOverloadConst(context, classInstance)) {
        return false;
    }

    if (g_impl->ScriptFunctionIsExternalOverloadConst(context, classInstance)) {
        return false;
    }
    if (g_impl->ScriptFunctionIsConstructorConst(context, classInstance)) {
        return false;
    }

    if (g_impl->ScriptFunctionIsGetterConst(context, classInstance)) {
        return false;
    }

    if (!g_impl->ScriptFunctionIsSetterConst(context, classInstance)) {
        return false;
    }

    if (g_impl->ScriptFunctionIsMethodConst(context, classInstance)) {
        return false;
    }

    if (g_impl->ScriptFunctionIsRethrowingConst(context, classInstance)) {
        return false;
    }

    if (g_impl->ScriptFunctionIsDynamicConst(context, classInstance)) {
        return false;
    }

    return true;
}

/*
 *    Test Set ScriptFunction
 */
static bool TestSetScriptFunction(es2panda_Context *context, es2panda_AstNode *ast,
                                  es2panda_FunctionSignature *signature)
{
    const es2panda_AstNode *typeParamsConst = g_impl->ScriptFunctionTypeParamsConst(context, ast);
    if (typeParamsConst == nullptr) {
        return false;
    }

    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(typeParamsConst)),
                 "Function") == 0)) {
        return false;
    }

    es2panda_AstNode *typeParams1 = g_impl->ScriptFunctionTypeParams(context, ast);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, typeParams1), "Function") == 0)) {
        return false;
    }

    es2panda_AstNode *setReturnTypeAnnotation = g_impl->CreateIdentifier1(context, const_cast<char *>("newReturnType"));
    g_impl->FunctionSignatureSetReturnType(context, signature, setReturnTypeAnnotation);
    g_impl->ScriptFunctionAddReturnStatement(context, ast, setReturnTypeAnnotation);
    const es2panda_AstNode *returnTypeAnnotationConst = g_impl->ScriptFunctionReturnTypeAnnotationConst(context, ast);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(returnTypeAnnotationConst)),
                 "ReturnFunction") == 0)) {
        return false;
    }

    es2panda_AstNode *returnTypeAnnotation1 = g_impl->ScriptFunctionReturnTypeAnnotation(context, ast);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, returnTypeAnnotation1), "ReturnFunction") == 0)) {
        return false;
    }

    es2panda_AstNode *newReturnTypeAnnotation = g_impl->CreateIdentifier1(context, const_cast<char *>("ReturnAnntion"));
    g_impl->ScriptFunctionSetReturnTypeAnnotation(context, ast, newReturnTypeAnnotation);
    g_impl->ScriptFunctionAddFlag(context, ast, SCRIPT_FUNCTION_FLAGS_SETTER);
    g_impl->ScriptFunctionAddModifier(context, ast, MODIFIER_FLAGS_SYNCHRONIZED);
    es2panda_Scope *scope = g_impl->AstNodeScopeConst(context, ast);
    g_impl->ScriptFunctionSetScope(context, ast, scope);
    es2panda_Signature *signature1 = reinterpret_cast<es2panda_Signature *>(signature);

    g_impl->ScriptFunctionSetSignature(g_ctx, ast, signature1);
    const es2panda_Signature *signatureConst = g_impl->ScriptFunctionSignatureConst(context, ast);
    if (signatureConst != signature1) {
        return false;
    }
    es2panda_Signature *signature2 = g_impl->ScriptFunctionSignature(context, ast);
    if (signature2 != signature1) {
        return false;
    }
    return true;
}

es2panda_AstNode *TransformUpdateETSNewClassInstanceExpression1(es2panda_AstNode *ast)
{
    if (g_impl->IsETSNewClassInstanceExpression(ast)) {
        es2panda_AstNode *new_value = g_impl->CreateNumberLiteral(g_ctx, 4);
        es2panda_AstNode **new_args =
            static_cast<es2panda_AstNode **>(g_impl->AllocMemory(g_ctx, 1, sizeof(es2panda_AstNode *)));
        new_args[0] = new_value;

        es2panda_AstNode *new_type_id = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("A"));
        es2panda_AstNode *new_type_part = g_impl->CreateETSTypeReferencePart(g_ctx, new_type_id, nullptr, nullptr);
        es2panda_AstNode *new_type_ref = g_impl->CreateETSTypeReference(g_ctx, new_type_part);

        es2panda_AstNode *other_instance =
            g_impl->CreateETSNewClassInstanceExpression(g_ctx, new_type_ref, new_args, 1);

        g_impl->AstNodeSetParent(g_ctx, new_type_id, new_type_part);
        g_impl->AstNodeSetParent(g_ctx, new_type_part, new_type_ref);
        g_impl->AstNodeSetParent(g_ctx, new_value, other_instance);
        g_impl->AstNodeSetParent(g_ctx, new_type_ref, other_instance);

        es2panda_AstNode *updated_instance = g_impl->UpdateETSNewClassInstanceExpression1(g_ctx, ast, other_instance);

        return updated_instance;
    }
    return ast;
}

/*
 *   "function main() { \nlet a = 5;\n }"
 *   is changed to
 *   "function Newmain() { \nlet a = 5;\n }"
 */
static bool UpdataScriptFunction(es2panda_Context *context, es2panda_AstNode *ast)
{
    es2panda_AstNode *bod = g_impl->AstNodeParent(context, g_impl->AstNodeParent(context, mainScriptFunc));
    es2panda_AstNode *oldBody = g_impl->ScriptFunctionBody(context, mainScriptFunc);
    if (oldBody == nullptr) {
        return false;
    }
    es2panda_AstNode *typeParams = g_impl->CreateIdentifier1(context, const_cast<char *>("Function"));
    es2panda_AstNode *param1 = g_impl->CreateIdentifier1(context, const_cast<char *>("a"));
    es2panda_AstNode *param2 = g_impl->CreateIdentifier1(context, const_cast<char *>("b"));
    es2panda_AstNode *param3 = g_impl->CreateIdentifier1(context, const_cast<char *>("c"));
    es2panda_AstNode *params[] = {param1, param2, param3};
    size_t paramsLen = sizeof(params) / sizeof(params[0]);
    es2panda_AstNode *returnTypeAnnotation = g_impl->CreateIdentifier1(context, const_cast<char *>("ReturnFunction"));
    es2panda_FunctionSignature *signature1 =
        g_impl->CreateFunctionSignature(context, typeParams, params, paramsLen, returnTypeAnnotation, false);
    if (!TestFunctionSignatureApi(context, signature1, &paramsLen)) {
        return false;
    }
    es2panda_AstNode *createScrFunction = g_impl->CreateScriptFunction(context, oldBody, signature1, 1, 1);
    es2panda_AstNode *newId1 = g_impl->CreateIdentifier1(context, const_cast<char *>("Createmain"));
    g_impl->ScriptFunctionSetIdent(context, createScrFunction, newId1);
    es2panda_AstNode *newBodyNode = g_impl->CreateBlockStatement(context, params, paramsLen);
    g_impl->ScriptFunctionSetBody(context, scriptFunc, newBodyNode);
    es2panda_AstNode *functionclar = g_impl->CreateFunctionDeclaration(context, createScrFunction, nullptr, 0, true);
    es2panda_AstNode *newMainStatements1[1] = {functionclar};
    g_impl->BlockStatementSetStatements(context, bod, newMainStatements1, 1U);
    g_impl->AstNodeForEach(ast, SetRightParent, context);
    g_impl->AstNodeIterateConst(context, ast, FindScriptFunction);
    if (!TestSetScriptFunction(context, scriptFunc, signature1)) {
        return false;
    }
    es2panda_FunctionSignature *signature =
        g_impl->CreateFunctionSignature(context, nullptr, nullptr, 0, nullptr, false);
    es2panda_AstNode *upScrFunction = g_impl->UpdateScriptFunction(context, mainScriptFunc, oldBody, signature, 1, 1);
    if (upScrFunction == nullptr) {
        return false;
    }
    es2panda_AstNode *newId = g_impl->CreateIdentifier1(context, const_cast<char *>("Newmain"));
    g_impl->ScriptFunctionSetIdent(context, upScrFunction, newId);
    es2panda_AstNode *functionclar1 = g_impl->CreateFunctionDeclaration(context, upScrFunction, nullptr, 0, true);
    es2panda_AstNode *newMainStatements[1] = {functionclar1};
    g_impl->BlockStatementSetStatements(context, bod, newMainStatements, 1U);
    g_impl->AstNodeForEach(ast, SetRightParent, context);
    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("Newmain()") == std::string::npos) {
        return false;
    }
    return true;
}

static bool PropertyHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindScriptFunction);
    g_impl->AstNodeIterateConst(context, ast, FindMainDef);
    if (mainScriptFunc == nullptr || scriptFunc == nullptr) {
        return false;
    }

    if (!UpdataScriptFunction(context, ast)) {
        return false;
    }

    if (!TestScriptFunctionBoolApi(context, scriptFunc)) {
        return false;
    }

    if (!TestNewScriptFunctionApi(context, scriptFunc)) {
        return false;
    }

    if (!TestScriptFunctionApi(context, scriptFunc)) {
        return false;
    }
    es2panda_FunctionSignature *signature =
        g_impl->CreateFunctionSignature(context, nullptr, nullptr, 0, nullptr, false);
    g_impl->FunctionSignatureTransformChildren(context, signature, TransformUpdateETSNewClassInstanceExpression1,
                                               const_cast<char *>("TransformUpdateETSNewClassInstanceExpression1"));
    es2panda_FunctionSignature *signature1 = g_impl->FunctionSignatureClone(context, signature);
    if (signature1 == nullptr) {
        return false;
    }

    size_t returnTypeLen = 0;
    es2panda_AstNode **functionAnnotations = g_impl->ScriptFunctionAnnotations(context, scriptFunc, &returnTypeLen);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(functionAnnotations[0])),
                 "test") == 0)) {
        return false;
    }

    es2panda_AstNode **functionAnnotationsConst =
        g_impl->ScriptFunctionAnnotationsConst(context, scriptFunc, &returnTypeLen);
    if (!(strcmp(g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(functionAnnotationsConst[0])),
                 "test") == 0)) {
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

    g_impl = GetImpl();

    const char **args = const_cast<const char **>(&(argv[1]));
    auto config = g_impl->CreateConfig(argc - 1, args);

    g_ctx = g_impl->CreateContextFromString(config, source.data(), argv[argc - 1]);
    if (g_ctx == nullptr) {
        std::cerr << "Fail to create context." << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, PropertyHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND