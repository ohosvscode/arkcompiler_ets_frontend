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
#include <string>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/**
 * Covered C API List:
 *   es2panda_ImportSource *(*CreateImportSource)(es2panda_Context *context,es2panda_AstNode *source,
 *                                                es2panda_AstNode *resolvedSource, bool hasDecl);
 *   const es2panda_AstNode *(*ImportSourceSourceConst)(es2panda_Context *context,
 *                                                      es2panda_ImportSource *classInstance);
 *   es2panda_AstNode *(*ImportSourceSource)(es2panda_Context *context,
 *                                           es2panda_ImportSource *classInstance);
 *   const es2panda_AstNode *(*ImportSourceResolvedSourceConst)(es2panda_Context *context,
 *                                                              es2panda_ImportSource *classInstance);
 *   es2panda_AstNode *(*ImportSourceResolvedSource)(es2panda_Context *context,
 *                                                   es2panda_ImportSource *classInstance);
 *   bool (*ImportSourceHasDeclConst)(es2panda_Context *context,
 *                                    es2panda_ImportSource *classInstance);
 *   es2panda_AstNode *(*CreateETSImportDeclaration)(es2panda_Context *context,es2panda_ImportSource *source,
 *                                                   es2panda_AstNode **specifiers,size_t specifiersLen,
 *                                                   Es2pandaImportKinds importKind);
 *   es2panda_AstNode *(*UpdateETSImportDeclaration)(es2panda_Context *context,
 *                                                   es2panda_AstNode *original,es2panda_ImportSource *source,
 *                                                   es2panda_AstNode **specifiers,size_t specifiersLen,
 *                                                   Es2pandaImportKinds importKind);
 *   bool (*ETSImportDeclarationHasDeclConst)(es2panda_Context *context,es2panda_AstNode *classInstance);
 *   bool (*ETSImportDeclarationIsPureDynamicConst)(es2panda_Context *context,es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*ETSImportDeclarationSourceConst)(es2panda_Context *context,es2panda_AstNode *classInstance);
 *   es2panda_AstNode *(*ETSImportDeclarationResolvedSource)(es2panda_Context *context,es2panda_AstNode *classInstance);
 *   const es2panda_AstNode *(*ETSImportDeclarationResolvedSourceConst)(es2panda_Context *context,
 *                                                                      es2panda_AstNode *classInstance);
 *
 **/

static es2panda_Impl *impl = nullptr;

/*
 *    Test the validity of the ETSImportDeclarationAPI.
 */
static bool TestETSImportDeclarationAPI(es2panda_Context *context, es2panda_AstNode *importDeclaration)
{
    if (!impl->IsETSImportDeclaration(importDeclaration)) {
        return false;
    }

    bool hasDecl = impl->ETSImportDeclarationHasDeclConst(context, importDeclaration);
    if (!hasDecl) {
        return false;
    }

    if (impl->ETSImportDeclarationIsPureDynamicConst(context, importDeclaration)) {
        return false;
    }

    es2panda_AstNode *sourceConst = impl->ETSImportDeclarationSourceConst(context, importDeclaration);
    PointerIsNullReturnFalse(sourceConst);

    es2panda_AstNode *resolvedSource = impl->ETSImportDeclarationResolvedSource(context, importDeclaration);
    PointerIsNullReturnFalse(resolvedSource);

    const es2panda_AstNode *resolvedSourceConst =
        impl->ETSImportDeclarationResolvedSourceConst(context, importDeclaration);
    PointerIsNullReturnFalse(resolvedSourceConst);

    return true;
}

/*
 *    Verify the validity of the ETSImportSourceAPI.
 */
static bool TestETSImportSourceAPI(es2panda_Context *context, es2panda_ImportSource *importSource)
{
    const es2panda_AstNode *source = impl->ImportSourceSourceConst(context, importSource);
    PointerIsNullReturnFalse(source);

    es2panda_AstNode *sourceNonConst = impl->ImportSourceSource(context, importSource);
    PointerIsNullReturnFalse(sourceNonConst);

    const es2panda_AstNode *resolvedSourceConst = impl->ImportSourceResolvedSourceConst(context, importSource);
    PointerIsNullReturnFalse(resolvedSourceConst);

    es2panda_AstNode *resolvedSource = impl->ImportSourceResolvedSource(context, importSource);
    PointerIsNullReturnFalse(resolvedSource);

    if (!impl->ImportSourceHasDeclConst(context, importSource)) {
        return false;
    }

    return true;
}

/*
 *    Test the creation and update APIs in ETSImportDeclaration
 */
static bool CreateAndUpdateETSImportDeclaration(es2panda_Context *context)
{
    es2panda_AstNode *sourceNode = impl->CreateStringLiteral(context);
    es2panda_AstNode *resolvedSourceNode = impl->CreateStringLiteral(context);
    es2panda_ImportSource *source = impl->CreateImportSource(context, sourceNode, resolvedSourceNode, true);
    PointerIsNullReturnFalse(source);
    if (!TestETSImportSourceAPI(context, source)) {
        return false;
    }

    es2panda_AstNode *imported1 = impl->CreateIdentifier1(context, const_cast<char *>("specifier1"));
    es2panda_AstNode *local1 = impl->CreateIdentifier1(context, const_cast<char *>("localSpecifier1"));
    es2panda_AstNode *specifier1 = impl->CreateImportSpecifier(context, imported1, local1);
    es2panda_AstNode *imported2 = impl->CreateIdentifier1(context, const_cast<char *>("specifier2"));
    es2panda_AstNode *local2 = impl->CreateIdentifier1(context, const_cast<char *>("localSpecifier2"));
    es2panda_AstNode *specifier2 = impl->CreateImportSpecifier(context, imported2, local2);
    es2panda_AstNode *specifiers[] = {specifier1, specifier2};
    size_t specifiersLen = 2;
    es2panda_AstNode *importDeclaration =
        impl->CreateETSImportDeclaration(context, source, specifiers, specifiersLen, IMPORT_KINDS_VALUE);
    PointerIsNullReturnFalse(importDeclaration);

    es2panda_ImportSource *newSource = impl->CreateImportSource(context, sourceNode, resolvedSourceNode, true);
    size_t specifiersLen1 = 0;
    PointerIsNullReturnFalse(newSource);
    es2panda_AstNode *updatedImportDeclaration = impl->UpdateETSImportDeclaration(
        context, importDeclaration, newSource, nullptr, specifiersLen1, IMPORT_KINDS_VALUE);
    PointerIsNullReturnFalse(updatedImportDeclaration);

    if (!TestETSImportDeclarationAPI(context, updatedImportDeclaration)) {
        return false;
    }

    return true;
}

int main(int argc, char **argv)
{
    if (argc < MIN_ARGC)
        return INVALID_ARGC_ERROR_CODE;
    if (GetImpl() == nullptr)
        return NULLPTR_IMPL_ERROR_CODE;
    impl = GetImpl();
    const char **args = const_cast<const char **>(&(argv[1]));
    auto config = impl->CreateConfig(argc - 1, args);
    auto context = impl->CreateContextFromFile(config, argv[argc - 1]);
    if (context == nullptr) {
        return NULLPTR_CONTEXT_ERROR_CODE;
    }
    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);

    impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
    CheckForErrors("BOUND", context);
    if (!CreateAndUpdateETSImportDeclaration(context)) {
        return TEST_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_CHECKED);
    CheckForErrors("CHECKED", context);

    impl->ProceedToState(context, ES2PANDA_STATE_LOWERED);
    CheckForErrors("LOWERED", context);

    impl->ProceedToState(context, ES2PANDA_STATE_ASM_GENERATED);
    CheckForErrors("ASM", context);

    impl->ProceedToState(context, ES2PANDA_STATE_BIN_GENERATED);
    CheckForErrors("BIN", context);
    if (impl->ContextState(context) == ES2PANDA_STATE_ERROR) {
        return TEST_ERROR_CODE;
    }

    impl->DestroyContext(context);
    impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND