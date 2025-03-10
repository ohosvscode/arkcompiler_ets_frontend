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

 #include <iostream>
 #include <string>
 #include "os/library_loader.h"
 #include "public/es2panda_lib.h"
 #include "util.h"
 
 // NOLINTBEGIN
 
 static es2panda_Impl *impl = nullptr;
 static es2panda_Context *ctx = nullptr;
 
 static std::string source = R"(
 class Animal {
     private name: string;
     protected age: number;
     public type: string;
 
     constructor(name: string, age: number) {
         this.name = name;
         this.age = age;
         this.type = "animal";
     }
 
     static create(name: string): Animal {
         return new Animal(name, 0);
     }
 
     getName(): string {
         return this.name;
     }
 
     protected getAge(): number {
         return this.age;
     }
 }
 
 class Dog extends Animal {
     public static readonly species: string = "dog";
 
     constructor(name: string, age: number) {
         super(name, age);
         this.type = "dog";
     }
 
     private final secret(): string {
         return "secret";
     }
 }
 )";
 
 static std::string ProcessModifiers(uint32_t modifiers, bool &hasModifier)
 {
     std::string result;
 
     if (modifiers & 0x4000) {
         result += "constructor";
         hasModifier = true;
     } else if (modifiers & 0x4) {
         result += "public ";
         hasModifier = true;
     } else if (modifiers & 0x10) {
         result += "private ";
         hasModifier = true;
     } else if (modifiers & 0x8) {
         result += "protected ";
         hasModifier = true;
     }
 
     const std::pair<uint32_t, const char*> modifierFlags[] = {
         {0x1, "static "}, {0x200, "abstract "}, 
         {0x800, "final "}, {0x1000, "async "}
     };
 
     for (const auto &flag : modifierFlags) {
         if (modifiers & flag.first) {
             result += flag.second;
             hasModifier = true;
         }
     }
 
     return result;
 }
 
 static void AnalyzeMethodModifiers(es2panda_AstNode *method)
 {
     if (!impl->IsMethodDefinition(method)) {
         return;
     }
 
     auto *expr = impl->AstNodeAsExpression(ctx, method);
     if (expr == nullptr) {
         return;
     }
 
     const char *methodName = impl->AstNodeDumpEtsSrcConst(ctx, expr);
     std::cout << "  ├─ Method: " << methodName << std::endl;
 
     auto modifiers = impl->AstNodeModifiers(ctx, method);
     std::cout << "  │  Modifiers: ";
 
     bool hasModifier = false;
     std::cout << ProcessModifiers(modifiers, hasModifier);
 
     if (!hasModifier) {
         std::cout << "none";
     }
     std::cout << std::endl << "  │" << std::endl;
 }
 
 static void AnalyzeClassDefinition(es2panda_AstNode *ast)
 {
     if (!impl->IsClassDefinition(ast)) {
         return;
     }
 
     auto *expr = impl->AstNodeAsExpression(ctx, ast);
     if (expr == nullptr) {
         return;
     }
 
     const char *className = impl->AstNodeDumpEtsSrcConst(ctx, expr);
     // Split class
     std::cout << "\n  ┌─ Class: " << className << std::endl;
 
     impl->AstNodeTransformChildrenRecursively(
         ctx, ast,
         [](es2panda_AstNode *node) {
             AnalyzeMethodModifiers(node);
             return node;
         },
         const_cast<char *>("MethodModifierAnalysis"));
     std::cout << "  └────────────────────────────────────────\n" << std::endl;
 }
 
 static bool ValidateCounters(int actual, int expected, const char* type) 
 {
     if (actual != expected) {
         std::cerr << type << " validation failed (expected/actual): " 
                  << expected << "/" << actual << "\n";
         return false;
     }
     return true;
 }
 
 static void ProcessValidation(es2panda_AstNode* node, int& classCount, int& ctorCount)
 {
     if (impl->IsClassDefinition(node)) {
         classCount++;
     } else if (impl->IsMethodDefinition(node)) {
         auto modifiers = impl->AstNodeModifiers(ctx, node);
         if (modifiers & 0x4000) {
             ctorCount++;
         }
     }
 }
 
 static bool TestMethodModifierAnalyze(es2panda_Context *context)
 {
     if (!context || !impl) return false;
 
     auto program = impl->ContextProgram(context);
     auto ast = program ? impl->ProgramAst(context, program) : nullptr;
     if (!ast) return false;
 
     ctx = context;
     
     // Print source code
     std::cout << "\n----------------------- Source Code -----------------------\n"
               << impl->AstNodeDumpEtsSrcConst(context, ast) << "\n";
     
     // Print analysis results
     std::cout << "\n----------------------- Analysis Results -----------------------\n";
     impl->AstNodeTransformChildrenRecursively(ctx, ast,
         [](es2panda_AstNode *node) {
             AnalyzeClassDefinition(node);
             return node;
         }, const_cast<char*>("ClassAnalysis"));
 
     constexpr int EXPECTED_CLASS = 3, EXPECTED_CTOR = 2;
     static int classCount = 0;
     static int ctorCount = 0;
 
     classCount = 0;
     ctorCount = 0;
 
     impl->AstNodeTransformChildrenRecursively(ctx, ast, 
         [](es2panda_AstNode *node) {
             ProcessValidation(node, classCount, ctorCount);
             return node;
         }, const_cast<char*>("Validation"));
 
     return ValidateCounters(classCount, EXPECTED_CLASS, "Class") && 
            ValidateCounters(ctorCount, EXPECTED_CTOR, "Constructor");
 }
 
 int main(int argc, char **argv)
 {
     if (argc < MIN_ARGC) {
         return INVALID_ARGC_ERROR_CODE;
     }
 
     impl = GetImpl();
     if (impl == nullptr) {
         return NULLPTR_IMPL_ERROR_CODE;
     }
 
     const char **args = const_cast<const char **>(&(argv[1]));
     auto config = impl->CreateConfig(argc - 1, args);
     auto context = impl->CreateContextFromString(config, source.data(), argv[argc - 1]);
 
     impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
     CheckForErrors("PARSE", context);
 
     impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
     CheckForErrors("BOUND", context);
 
     impl->ProceedToState(context, ES2PANDA_STATE_CHECKED);
     CheckForErrors("CHECKED", context);
 
     if (!TestMethodModifierAnalyze(context)) {
         return 1;
     }
 
     impl->ProceedToState(context, ES2PANDA_STATE_LOWERED);
     CheckForErrors("LOWERED", context);
 
     impl->ProceedToState(context, ES2PANDA_STATE_ASM_GENERATED);
     CheckForErrors("ASM", context);
 
     impl->ProceedToState(context, ES2PANDA_STATE_BIN_GENERATED);
     CheckForErrors("BIN", context);
 
     impl->DestroyContext(context);
     impl->DestroyConfig(config);
 
     return 0;
 }
 
 // NOLINTEND
 