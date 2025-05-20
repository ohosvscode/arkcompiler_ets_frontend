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

#include <cstddef>
#include <iostream>
#include <ostream>
#include <string>

#include "os/library_loader.h"

#include "public/es2panda_lib.h"
#include "util.h"

// NOLINTBEGIN

static es2panda_Impl *impl = nullptr;
static bool testResult = true;

static std::string g_source = R"(
import { PI as PI } from "std/math"
/**
 * @param1 {} behindStr
 * @param2 preStr { p }
 * @param3 preStr { p } behindStr
 * @param4 preStr {} behindStr
 * @param5 paramComm
 * @param6 { number }
 * @param7
 */
declare class A {}

/**
* JsDocTest on namespace
*
* @param1 {} behindStr
* @param2 preStr { p }
* @param3 preStr { p } behindStr
* @param4 preStr {} behindStr
* @param5 JsdocNS
* @param6 { number }
* @param7
*/
namespace JsdocNS {
  /**
  * JsDocTest on interface.
  *
  * @param1 {} behindStr
  * @param2 preStr { p }
  * @param3 preStr { p } behindStr
  * @param4 preStr {} behindStr
  * @param5 JsdocInterface
  * @param6 { number }
  * @param7
  */
  export interface JsdocInterface {
    /**
    * JsDocTest on method of interface.
    *
    * @param1 {} behindStr
    * @param2 preStr { p }
    * @param3 preStr { p } behindStr
    * @param4 preStr {} behindStr
    * @param5 interfaceFoo1()
    * @param6 { number }
    * @param7
    */
    interfaceFoo1():void

    /**
    * JsDocTest on method of interface.
    *
    * @param1 {} behindStr
    * @param2 preStr { p }
    * @param3 preStr { p } behindStr
    * @param4 preStr {} behindStr
    * @param5 interfaceFoo2()
    * @param6 { number }
    * @param7
    */
    interfaceFoo2():void

    /**
    * JsDocTest on prop of interface.
    *
    * @param1 {} behindStr
    * @param2 preStr { p }
    * @param3 preStr { p } behindStr
    * @param4 preStr {} behindStr
    * @param5 interfaceProp1:number
    * @param6 { number }
    * @param7
    */
    interfaceProp1:number

    /**
    * JsDocTest on prop of interface.
    *
    * @param1 {} behindStr
    * @param2 preStr { p }
    * @param3 preStr { p } behindStr
    * @param4 preStr {} behindStr
    * @param5 interfaceProp2:number | string[]
    * @param6 { number }
    * @param7
    */
    interfaceProp2:number | string[]
  }

  /**
  * JsDocTest on class.
  *
  * @param1 {} behindStr
  * @param2 preStr { p }
  * @param3 preStr { p } behindStr
  * @param4 preStr {} behindStr
  * @param5 JsDocClass
  * @param6 { number }
  * @param7
  */
  export class JsDocClass {
    /**
    * JsDocTest on method of class.
    *
    * @param1 {} behindStr
    * @param2 preStr { p }
    * @param3 preStr { p } behindStr
    * @param4 preStr {} behindStr
    * @param5 classFoo1()
    * @param6 { number }
    * @param7
    */
    classFoo1():void {}

    /**
    * JsDocTest on prop of class.
    *
    * @param1 {} behindStr
    * @param2 preStr { p }
    * @param3 preStr { p } behindStr
    * @param4 preStr {} behindStr
    * @param5 classProp1:number
    * @param6 { number }
    * @param7
    */
    classProp1:number = 0;
  }

  /**
  * JsDocTest on namespace of namespace
  *
  * @param1 {} behindStr
  * @param2 preStr { p }
  * @param3 preStr { p } behindStr
  * @param4 preStr {} behindStr
  * @param5 JsdocInnerNS
  * @param6 { number }
  * @param7
  */
  namespace JsdocInnerNS {}
}
/**
 * JsDocTest on namespace of namespace
 *
 * @param1 {} behindStr
 * @param2 preStr { p }
 * @param3 preStr { p } behindStr
 * @param4 preStr {} behindStr
 * @param5 JsdocInterfaceOutside
 * @param6 { number }
 * @param7
 */
export interface JsdocInterfaceOutside {
    /**
    * JsDocTest on method of interface.
    *
    * @param1 {} behindStr
    * @param2 preStr { p }
    * @param3 preStr { p } behindStr
    * @param4 preStr {} behindStr
    * @param5 interfaceFoo3()
    * @param6 { number }
    * @param7
    */
    interfaceFoo3():void

    /**
    * JsDocTest on prop of interface.
    *
    * @param1 {} behindStr
    * @param2 preStr { p }
    * @param3 preStr { p } behindStr
    * @param4 preStr {} behindStr
    * @param5 interfaceProp3:number
    * @param6 { number }
    * @param7
    */
    interfaceProp3:number

    /**
    * JsDocTest on method of interface.
    *
    * @param1 {} behindStr
    * @param2 preStr { p }
    * @param3 preStr { p } behindStr
    * @param4 preStr {} behindStr
    * @param5 interfaceFoo4()
    * @param6 { number }
    * @param7
    */
    interfaceFoo4():void

    /**
    * JsDocTest on prop of interface.
    *
    * @param1 {} behindStr
    * @param2 preStr { p }
    * @param3 preStr { p } behindStr
    * @param4 preStr {} behindStr
    * @param5 interfaceProp4:number
    * @param6 { number }
    * @param7
    */
    interfaceProp4:number
}

/**
* JsDocTest on class.
*
* @param1 {} behindStr
* @param2 preStr { p }
* @param3 preStr { p } behindStr
* @param4 preStr {} behindStr
* @param5 JsDocClassOutside
* @param6 { number }
* @param7
*/
export class JsDocClassOutside {
    /**
    * JsDocTest on method of class.
    *
    * @param1 {} behindStr
    * @param2 preStr { p }
    * @param3 preStr { p } behindStr
    * @param4 preStr {} behindStr
    * @param5 classFoo2()
    * @param6 { number }
    * @param7
    */
    classFoo2():void {}

    /**
    * JsDocTest on method of class.
    *
    * @param1 {} behindStr
    * @param2 preStr { p }
    * @param3 preStr { p } behindStr
    * @param4 preStr {} behindStr
    * @param5 classFoo3()
    * @param6 { number }
    * @param7
    */
    classFoo3():void {}

    /**
    * JsDocTest on prop of class.
    *
    * @param1 {} behindStr
    * @param2 preStr { p }
    * @param3 preStr { p } behindStr
    * @param4 preStr {} behindStr
    * @param5 classProp2:number
    * @param6 { number }
    * @param7
    */
    classProp2:number = 0;

    /**
    * JsDocTest on prop of class.
    *
    * @param1 {} behindStr
    * @param2 preStr { p }
    * @param3 preStr { p } behindStr
    * @param4 preStr {} behindStr
    * @param5 classProp3:number
    * @param6 { number }
    * @param7
    */
    classProp3:number = 0;
}

/**
* JsDocTest on function decl.
*
* @param1 {} behindStr
* @param2 preStr { p }
* @param3 preStr { p } behindStr
* @param4 preStr {} behindStr
* @param5 function jsDocFunc
* @param6 { number }
* @param7
*/
function jsDocFunc():void {}

/**
* JsDocTest on function decl.
*
* @param1 {} behindStr
* @param2 preStr { p }
* @param3 preStr { p } behindStr
* @param4 preStr {} behindStr
* @param5 typeAlias
* @param6 { number }
* @param7
*/
type typeAlias =
    /**
    * @invalid {xx} xx
    */
    'somexx'
    /**
    * @invalid {xx} xx
    */
    | 'somexx2'
    /**
    * @invalid {xx} xx
    */
    | 'somexx3'

/**
 * JsDocTest on arrow variable decl.
 * @param1 {} behindStr
 * @param2 preStr { p }
 * @param3 preStr { p } behindStr
 * @param4 preStr {} behindStr
 * @param5 let jsdocVal1:string
 * @param6 { number }
 * @param7
 */
let jsdocVal1:string = "ssss"

/**
 * JsDocTest on arrow variable decl.
 * @param1 {} behindStr
 * @param2 preStr { p }
 * @param3 preStr { p } behindStr
 * @param4 preStr {} behindStr
 * @param5 9
 * @param6 { number }
 * @param7
 */
let jsdocVal2:string = "ssss"
)";

static std::map<std::string, es2panda_AstNode *> classMap = {
    {"A", nullptr}, {"JsDocClass", nullptr}, {"JsDocClassOutside", nullptr}};

static std::map<std::string, es2panda_AstNode *> interfaceMap = {{"JsdocInterface", nullptr},
                                                                 {"JsdocInterfaceOutside", nullptr}};

static std::map<std::string, es2panda_AstNode *> methodMap = {
    {"interfaceFoo1", nullptr}, {"interfaceFoo2", nullptr}, {"interfaceFoo3", nullptr}, {"interfaceFoo4", nullptr},
    {"classFoo1", nullptr},     {"classFoo2", nullptr},     {"classFoo3", nullptr}};

static std::map<std::string, es2panda_AstNode *> propertyMap = {
    {"interfaceProp1", nullptr}, {"interfaceProp2", nullptr}, {"interfaceProp3", nullptr}, {"interfaceProp4", nullptr},
    {"classProp1", nullptr},     {"classProp2", nullptr},     {"classProp3", nullptr}};

static std::map<std::string, es2panda_AstNode *> namespaceMap = {{"JsdocNS", nullptr}, {"JsdocInnerNS", nullptr}};
static std::map<std::string, es2panda_AstNode *> variableDeclMap = {{"jsdocVal1", nullptr}, {"jsdocVal2", nullptr}};
static es2panda_AstNode *jsDocFunc = nullptr;
static es2panda_AstNode *typeAlias = nullptr;

static void FindClass(es2panda_AstNode *ast, void *context)
{
    auto ctx = reinterpret_cast<es2panda_Context *>(context);
    if (!impl->IsClassDefinition(ast)) {
        return;
    }
    auto *ident = impl->ClassDefinitionIdent(ctx, ast);
    if (ident == nullptr) {
        return;
    }
    auto name = std::string(impl->IdentifierName(ctx, ident));
    if (classMap.find(name) != classMap.end()) {
        classMap[name] = ast;
    }
}

static void FindNamespace(es2panda_AstNode *ast, void *context)
{
    auto ctx = reinterpret_cast<es2panda_Context *>(context);
    if (!impl->IsETSModule(ast)) {
        return;
    }
    auto *ident = impl->ETSModuleIdent(ctx, ast);
    if (ident == nullptr) {
        return;
    }
    auto name = std::string(impl->IdentifierName(ctx, ident));
    if (namespaceMap.find(name) != namespaceMap.end()) {
        namespaceMap[name] = ast;
    }
}

static void FindInterface(es2panda_AstNode *ast, void *context)
{
    auto ctx = reinterpret_cast<es2panda_Context *>(context);
    if (!impl->IsTSInterfaceDeclaration(ast)) {
        return;
    }
    auto *ident = impl->TSInterfaceDeclarationId(ctx, ast);
    if (ident == nullptr) {
        return;
    }
    auto name = std::string(impl->IdentifierName(ctx, ident));
    if (interfaceMap.find(name) != interfaceMap.end()) {
        interfaceMap[name] = ast;
    }
}

static void FindScriptFunction(es2panda_AstNode *ast, void *context)
{
    auto ctx = reinterpret_cast<es2panda_Context *>(context);
    if (!impl->IsScriptFunction(ast)) {
        return;
    }
    auto *ident = impl->ScriptFunctionId(ctx, ast);
    if (ident == nullptr) {
        return;
    }
    auto name = std::string(impl->IdentifierName(ctx, ident));
    if (methodMap.find(name) != methodMap.end()) {
        methodMap[name] = ast;
    }
}

static void FindClassElement(es2panda_AstNode *ast, void *context)
{
    auto ctx = reinterpret_cast<es2panda_Context *>(context);
    if (!impl->IsClassProperty(ast)) {
        return;
    }
    auto *ident = impl->ClassElementId(ctx, ast);
    if (ident == nullptr) {
        return;
    }
    auto name = std::string(impl->IdentifierName(ctx, ident));
    if (propertyMap.find(name) != propertyMap.end()) {
        propertyMap[name] = ast;
    }
}

static void FindFunctionDeclaration(es2panda_AstNode *ast, void *context)
{
    auto ctx = reinterpret_cast<es2panda_Context *>(context);
    if (!impl->IsFunctionDeclaration(ast)) {
        return;
    }

    auto scriptFunc = impl->FunctionDeclarationFunction(ctx, ast);
    if (scriptFunc == nullptr) {
        return;
    }

    auto *ident = impl->ScriptFunctionId(ctx, scriptFunc);
    if (ident == nullptr) {
        return;
    }

    auto name = impl->IdentifierName(ctx, ident);
    if (std::string(name) == "jsDocFunc") {
        jsDocFunc = ast;
    }
}

static void FindJsdocVal(es2panda_AstNode *ast, void *context)
{
    auto ctx = reinterpret_cast<es2panda_Context *>(context);
    if (!impl->IsVariableDeclaration(ast)) {
        return;
    }

    if (impl->VariableDeclarationGetDeclaratorByNameConst(ctx, ast, const_cast<char *>("jsdocVal1")) != nullptr) {
        variableDeclMap["jsdocVal1"] = ast;
    }

    if (impl->VariableDeclarationGetDeclaratorByNameConst(ctx, ast, const_cast<char *>("jsdocVal2")) != nullptr) {
        variableDeclMap["jsdocVal2"] = ast;
    }
}

static void FindTypeAliasDecl(es2panda_AstNode *ast, void *context)
{
    auto ctx = reinterpret_cast<es2panda_Context *>(context);
    if (!impl->IsTSTypeAliasDeclaration(ast)) {
        return;
    }
    auto *ident = impl->TSTypeAliasDeclarationId(ctx, ast);
    if (ident == nullptr) {
        return;
    }
    auto name = impl->IdentifierName(ctx, ident);
    if (std::string(name) == "typeAlias") {
        typeAlias = ast;
    }
}

static bool CheckJsDocInfo(es2panda_JsDocInfo **jsDocInfoArray, size_t jsDocInfoArrayLen)
{
    if (jsDocInfoArray == nullptr || jsDocInfoArrayLen == 0) {
        std::cerr << "FAILED TO GET JsDocInfoArray" << std::endl;
        return false;
    }
    for (size_t i = 0; i < jsDocInfoArrayLen; ++i) {
        auto *jsDocInfo = jsDocInfoArray[i];
        if (jsDocInfo == nullptr) {
            std::cerr << "FAILED TO GET JsDocInfo" << std::endl;
            return false;
        }
        for (size_t j = 0; j < jsDocInfo->len; ++j) {
            auto *jsDocRecord = jsDocInfo->jsDocRecords[j];
            std::cout << "  RECORDNAME: " << jsDocRecord->name << std::endl;
            std::cout << "  RECORDPARAM: " << jsDocRecord->param << std::endl;
            std::cout << "  RECORDCOMMENT " << jsDocRecord->comment << std::endl;
            std::cout << std::endl;
        }
    }
    return true;
}

static void FindTargetAst(es2panda_Context *context, es2panda_AstNode *ast)
{
    impl->AstNodeForEach(ast, FindClass, context);
    impl->AstNodeForEach(ast, FindNamespace, context);
    impl->AstNodeForEach(ast, FindInterface, context);
    impl->AstNodeForEach(ast, FindScriptFunction, context);
    impl->AstNodeForEach(ast, FindFunctionDeclaration, context);
    impl->AstNodeForEach(ast, FindClassElement, context);
    impl->AstNodeForEach(ast, FindJsdocVal, context);
    impl->AstNodeForEach(ast, FindTypeAliasDecl, context);
}

static bool TestJSDoc(es2panda_Context *context)
{
    auto *program = impl->ContextProgram(context);
    auto *entryAst = impl->ProgramAst(context, program);
    if (entryAst == nullptr) {
        std::cerr << "FAILED TO GET AST" << std::endl;
        return false;
    }

    size_t jsDocInfoArrayLen;
    es2panda_JsDocInfo **jsDocInfoArray = nullptr;
    FindTargetAst(context, entryAst);

    for (const auto &[name, targetAst] : classMap) {
        std::cout << "JSDOC INFO OF ClassDefinition " << name << ":" << std::endl;
        jsDocInfoArray = impl->ClassDefinitionJsDocInformation(context, targetAst, &jsDocInfoArrayLen);
        testResult &= CheckJsDocInfo(jsDocInfoArray, jsDocInfoArrayLen);
    }

    for (const auto &[name, targetAst] : namespaceMap) {
        std::cout << "JSDOC INFO OF Namespace " << name << ":" << std::endl;
        jsDocInfoArray = impl->ETSModuleJsDocInformation(context, targetAst, &jsDocInfoArrayLen);
        testResult &= CheckJsDocInfo(jsDocInfoArray, jsDocInfoArrayLen);
    }

    for (const auto &[name, targetAst] : interfaceMap) {
        std::cout << "JSDOC INFO OF Interface " << name << ":" << std::endl;
        jsDocInfoArray = impl->TSInterfaceDeclarationJsDocInformation(context, targetAst, &jsDocInfoArrayLen);
        testResult &= CheckJsDocInfo(jsDocInfoArray, jsDocInfoArrayLen);
    }

    for (const auto &[name, targetAst] : methodMap) {
        std::cout << "JSDOC INFO OF ScriptFunction " << name << ":" << std::endl;
        jsDocInfoArray = impl->ScriptFunctionJsDocInformation(context, targetAst, &jsDocInfoArrayLen);
        testResult &= CheckJsDocInfo(jsDocInfoArray, jsDocInfoArrayLen);
    }

    std::cout << "JSDOC INFO OF FunctionDeclaration jsDocFunc: " << std::endl;
    jsDocInfoArray = impl->FunctionDeclarationJsDocInformation(context, jsDocFunc, &jsDocInfoArrayLen);
    testResult &= CheckJsDocInfo(jsDocInfoArray, jsDocInfoArrayLen);

    for (const auto &[name, targetAst] : propertyMap) {
        std::cout << "JSDOC INFO OF InterfaceOrClassProp " << name << ":" << std::endl;
        jsDocInfoArray = impl->ClassPropertyJsDocInformation(context, targetAst, &jsDocInfoArrayLen);
        testResult &= CheckJsDocInfo(jsDocInfoArray, jsDocInfoArrayLen);
    }

    for (const auto &[name, targetAst] : variableDeclMap) {
        std::cout << "JSDOC INFO OF VariableDeclaration " << name << ":" << std::endl;
        jsDocInfoArray = impl->VariableDeclarationJsDocInformation(context, targetAst, &jsDocInfoArrayLen);
        testResult &= CheckJsDocInfo(jsDocInfoArray, jsDocInfoArrayLen);
    }

    std::cout << "JSDOC INFO OF TypeAliasDeclaration typeAlias: " << std::endl;
    jsDocInfoArray = impl->TSTypeAliasDeclarationJsDocInformation(context, typeAlias, &jsDocInfoArrayLen);
    testResult &= CheckJsDocInfo(jsDocInfoArray, jsDocInfoArrayLen);

    return testResult;
}

int main(int argc, char **argv)
{
    std::vector<char *> newArgv(argv, argv + argc);
    const char *enableJsdoc = "--parse-jsdoc";
    newArgv.push_back(const_cast<char *>(enableJsdoc));
    int newArgc = static_cast<int>(newArgv.size());
    char **newArgvRaw = newArgv.data();

    std::map<es2panda_ContextState, std::vector<std::function<bool(es2panda_Context *)>>> testFunctions;
    testFunctions[ES2PANDA_STATE_PARSED] = {TestJSDoc};
    ProccedToStatePluginTestData data = {newArgc, newArgvRaw, &impl, testFunctions, true, g_source};
    return RunAllStagesWithTestFunction(data);
}

// NOLINTEND