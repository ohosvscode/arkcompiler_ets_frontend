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

static std::string g_source = R"(/**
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
import { PI as PI } from "std/math"
 /**
 * ==== EXPORT DECLARE CLASS A ====
 * @param1 {} behindStr
 * @param2 preStr { p }
 * @param3 preStr { p } behindStr
 * @param4 preStr {} behindStr
 * @param5 JsDocClass
 * @param6 { number }
 * @param7
 */
export declare class A {}

/**
* ==== JsdocNS ====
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
  * ==== JsdocInterface ====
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
    * ==== interfaceFoo1 ====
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
    * ==== interfaceFoo2 ====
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
    * ==== interfaceProp1 ====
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
    * ==== interfaceProp2 ====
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
  * ==== JsDocClass ====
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
    * ==== classFoo1 ====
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
    * ==== classProp1 ====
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
  * ==== JsdocInnerNS ====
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
 * ==== JsdocInterfaceOutside ====
 *
 * @param1 {} behindStr
 * @param2 preStr { p }
 * @param3 preStr { p } behindStr
 * @param4 preStr {} behindStr
 * @param5 JsdocInterfaceOutsideDeclare
 * @param6 { number }
 * @param7
 */
export declare interface JsdocInterfaceOutside {
    /**
    * ==== interfaceFoo3 ====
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
    * ==== interfaceProp3 ====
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
    * ==== interfaceFoo4 ====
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
    * ==== interfaceProp4 ====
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
* ==== JsDocClassDefault ====
*
* @param1 {} behindStr
* @param2 preStr { p }
* @param3 preStr { p } behindStr
* @param4 preStr {} behindStr
* @param5 JsDocClassDefault
* @param6 { number }
* @param7
*/
export default class JsDocClassDefault {}

/**
* ==== JsDocClassOutside ====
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
    * ==== classFoo2 ====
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
    * ==== classFoo3 ====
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
    * ==== classProp2 ====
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
    * ==== classProp3 ====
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

// Note: namespace declaration will be lowered to class definition before checker.
static std::map<std::string, es2panda_AstNode *> classMap = {
    {"A", nullptr},       {"JsDocClass", nullptr},  {"JsDocClassOutside", nullptr}, {"JsDocClassDefault", nullptr},
    {"JsdocNS", nullptr}, {"JsdocInnerNS", nullptr}};

static std::map<std::string, es2panda_AstNode *> interfaceMap = {{"JsdocInterface", nullptr},
                                                                 {"JsdocInterfaceOutside", nullptr}};

// Note: the interface property will be lowered to "getter" and "setter" after parse, they will be found in methodMap.
static std::map<std::string, es2panda_AstNode *> methodMap = {
    {"interfaceFoo1", nullptr},  {"interfaceFoo2", nullptr},  {"interfaceFoo3", nullptr}, {"interfaceFoo4", nullptr},
    {"classFoo1", nullptr},      {"classFoo2", nullptr},      {"classFoo3", nullptr},     {"interfaceProp1", nullptr},
    {"interfaceProp2", nullptr}, {"interfaceProp3", nullptr}, {"interfaceProp4", nullptr}};

static std::map<std::string, es2panda_AstNode *> propertyMap = {
 {"classProp1", nullptr}, {"classProp2", nullptr}, {"classProp3", nullptr}};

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

static void FindMethodDef(es2panda_AstNode *ast, void *context)
{
    auto ctx = reinterpret_cast<es2panda_Context *>(context);
    if (!impl->IsMethodDefinition(ast)) {
        return;
    }
    auto *function = impl->MethodDefinitionFunction(ctx, ast);
    if (function == nullptr) {
        return;
    }

    auto *ident = impl->ScriptFunctionId(ctx, function);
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

static void FindTargetAst(es2panda_Context *context, es2panda_AstNode *ast)
{
    impl->AstNodeForEach(ast, FindClass, context);
    impl->AstNodeForEach(ast, FindInterface, context);
    impl->AstNodeForEach(ast, FindMethodDef, context);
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
    FindTargetAst(context, entryAst);

    // test for get license string from root node
    std::cout << impl->GetLicenseFromRootNode(context, entryAst) << std::endl;

    // get jsdoc info from class
    for (const auto &[name, targetAst] : classMap) {
        std::cout << impl->JsdocStringFromDeclaration(context, targetAst) << std::endl;
    }

    // get jsdoc info from interface
    for (const auto &[name, targetAst] : interfaceMap) {
        std::cout << impl->JsdocStringFromDeclaration(context, targetAst) << std::endl;
    }

    for (const auto &[name, targetAst] : methodMap) {
        std::cout << impl->JsdocStringFromDeclaration(context, targetAst) << std::endl;
    }

    for (const auto &[name, targetAst] : propertyMap) {
        std::cout << impl->JsdocStringFromDeclaration(context, targetAst) << std::endl;
    }

    for (const auto &[name, targetAst] : variableDeclMap) {
        std::cout << impl->JsdocStringFromDeclaration(context, targetAst) << std::endl;
    }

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
    testFunctions[ES2PANDA_STATE_CHECKED] = {TestJSDoc};
    ProccedToStatePluginTestData data = {newArgc, newArgvRaw, &impl, testFunctions, true, g_source};
    return RunAllStagesWithTestFunction(data);
}

// NOLINTEND