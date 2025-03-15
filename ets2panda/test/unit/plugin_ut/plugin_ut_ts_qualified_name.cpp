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
 *   es2panda_AstNode *(*CreateTSQualifiedName)(es2panda_Context *context, es2panda_AstNode *left,
 *                                              es2panda_AstNode *right);
 *   es2panda_AstNode *(*UpdateTSQualifiedName)(es2panda_Context *context, es2panda_AstNode *original,
 *                                              es2panda_AstNode *left, es2panda_AstNode *right);
 *   const es2panda_AstNode *(*TSQualifiedNameLeftConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*TSQualifiedNameLeft)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*TSQualifiedNameRightConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*TSQualifiedNameRight)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   char *(*TSQualifiedNameNameConst)(es2panda_Context *context, es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*TSQualifiedNameResolveLeftMostQualifiedName)(es2panda_Context *context,
 *                                                                    es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*TSQualifiedNameResolveLeftMostQualifiedNameConst)(es2panda_Context *context,
 *                                                                               es2panda_AstNode *classInstance);
 *
 */
static es2panda_Impl *impl = nullptr;
static auto source = std::string("function main() { let someValue: any = 'hello'; }");
static es2panda_AstNode *findStatement = nullptr;
static es2panda_Context *ctx = nullptr;
es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static void FindTSQualifiedName(es2panda_AstNode *ast)
{
    if (!impl->IsTSQualifiedName(ast)) {
        impl->AstNodeIterateConst(ctx, ast, FindTSQualifiedName);
        return;
    }
    findStatement = ast;
}

/*
 *  Test TSQualified name
 */
static bool TestTSQualifiedName(es2panda_Context *context)
{
    const es2panda_AstNode *nameLeftConst = impl->TSQualifiedNameLeftConst(context, findStatement);
    PointerIsNullReturnFalse(nameLeftConst);

    es2panda_AstNode *nameLeft = impl->TSQualifiedNameLeft(context, findStatement);
    PointerIsNullReturnFalse(nameLeft);

    const es2panda_AstNode *nameRightConst = impl->TSQualifiedNameRightConst(context, findStatement);
    PointerIsNullReturnFalse(nameRightConst);

    es2panda_AstNode *nameRight = impl->TSQualifiedNameRight(context, findStatement);
    PointerIsNullReturnFalse(nameRight);

    char *nameString = impl->TSQualifiedNameNameConst(context, findStatement);
    PointerIsNullReturnFalse(nameString);

    es2panda_AstNode *nameResolve = impl->TSQualifiedNameResolveLeftMostQualifiedName(context, findStatement);
    PointerIsNullReturnFalse(nameResolve);

    const es2panda_AstNode *nameResolveConst =
        impl->TSQualifiedNameResolveLeftMostQualifiedNameConst(context, findStatement);
    PointerIsNullReturnFalse(nameResolveConst);

    es2panda_AstNode *newLeft = impl->CreateIdentifier1(context, const_cast<char *>("newQualifiedLeft"));
    es2panda_AstNode *newRight = impl->CreateIdentifier1(context, const_cast<char *>("newQualifiedRight"));
    es2panda_AstNode *newQualifiedName = impl->CreateTSQualifiedName(context, newLeft, newRight);
    PointerIsNullReturnFalse(newQualifiedName);

    es2panda_AstNode *newUpdateId =
        impl->UpdateIdentifier1(context, newLeft, const_cast<char *>("newUpdateQualifiedLeft"));
    es2panda_AstNode *nameUpdate = impl->UpdateTSQualifiedName(context, findStatement, newUpdateId, nameRight);
    PointerIsNullReturnFalse(nameUpdate);

    es2panda_AstNode *newNameResolve = impl->TSQualifiedNameResolveLeftMostQualifiedName(context, nameUpdate);
    PointerIsNullReturnFalse(newNameResolve);

    return true;
}

/*
 *  Various testing entrances
 */
static bool APIHandle(es2panda_Context *context)
{
    auto Ast = impl->ProgramAst(context, impl->ContextProgram(context));
    std::cout << impl->AstNodeDumpJSONConst(context, Ast) << std::endl;
    ctx = context;

    impl->AstNodeIterateConst(context, Ast, FindTSQualifiedName);
    if (findStatement == nullptr) {
        return false;
    }
    if (!TestTSQualifiedName(context)) {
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
    std::cout << args << std::endl;
    auto config = impl->CreateConfig(argc - 1, args);
    auto context = impl->CreateContextFromFile(config, argv[argc - 1]);
    if (context == nullptr) {
        std::cerr << "Fail to create context." << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);

    impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
    CheckForErrors("BOUND", context);

    if (!APIHandle(context)) {
        std::cerr << "Fail to execute on AfterBind phase." << std::endl;
        return TEST_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_CHECKED);
    CheckForErrors("CHECKED", context);

    impl->ProceedToState(context, ES2PANDA_STATE_LOWERED);
    CheckForErrors("LOWERED", context);

    impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
