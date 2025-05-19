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
#include <cstring>
#include <iostream>
#include <ostream>
#include <string>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/*
 * Covered C API List:
 *   AllocMemory
 *   AstNodeDumpEtsSrcConst
 *   AstNodeForEach
 *   AstNodeIterateConst
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   BlockStatementSetStatements
 *   CreateConfig
 *   CreateContextFromString
 *   CreateETSTuple
 *   CreateETSTuple1
 *   CreateETSTuple2
 *   CreateETSTypeReference
 *   CreateETSTypeReferencePart1
 *   CreateIdentifier1
 *   CreateTSTypeAliasDeclaration
 *   DestroyConfig
 *   ETSTupleGetTupleSizeConst
 *   ETSTupleGetTupleTypeAnnotationsListConst
 *   ETSTupleSetTypeAnnotationsList
 *   IsETSTuple
 *   UpdateETSTuple
 *   UpdateETSTuple1
 *   UpdateETSTuple2
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *etsTuple = nullptr;

es2panda_AstNode *parNode = nullptr;
es2panda_Context *newCtx = nullptr;

static auto source = std::string(R"(
type TNumberStringPair = [int, string];
type TTupleUnion = TNumberStringPair|undefined;

function main(): void {
   let x: TNumberStringPair = [12, "Hello World"];
   let y: TTupleUnion = undefined;

   assertEQ(x[0], 12.0);
}
)");

static void FindETSTupleLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsETSTuple(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindETSTupleLet);
        return;
    }
    etsTuple = ast;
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
 *  Test the CreateETSTuple scene contents
 */
static bool CreateETSTupleHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindETSTupleLet);
    es2panda_AstNode *tuple = g_impl->CreateETSTuple(context);
    es2panda_AstNode *ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("newNumber"));
    es2panda_AstNode *aliasDecl = g_impl->CreateTSTypeAliasDeclaration(g_ctx, ident, nullptr, tuple);

    es2panda_AstNode *newMainStatements[1] = {aliasDecl};
    g_impl->BlockStatementSetStatements(context, ast, newMainStatements, 1U);
    g_impl->AstNodeForEach(ast, SetRightParent, context);

    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("type newNumber = [];") == std::string::npos) {
        std::cout << "Fail to find create function declaration value." << std::endl;
        return false;
    }
    return true;
}

/*
 *  Test the CreateETSTuple1 scene contents
 */
static bool CreateETSTuple1Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindETSTupleLet);
    es2panda_AstNode *tuple = g_impl->CreateETSTuple1(context, 2);
    es2panda_AstNode *ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("newString"));
    es2panda_AstNode *aliasDecl = g_impl->CreateTSTypeAliasDeclaration(g_ctx, ident, nullptr, tuple);

    es2panda_AstNode *newMainStatements[1] = {aliasDecl};
    g_impl->BlockStatementSetStatements(context, ast, newMainStatements, 1U);
    g_impl->AstNodeForEach(ast, SetRightParent, context);

    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("type newString = [];") == std::string::npos) {
        std::cout << "Fail to find create function declaration value." << std::endl;
        return false;
    }
    return true;
}

/*
 *  Test the CreateETSTuple2 scene contents
 */
es2panda_AstNode *CreateETSTuple2Handle(es2panda_AstNode *ast)
{
    if (g_impl->IsETSTuple(ast)) {
        es2panda_AstNode *ident1 = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("number"));
        es2panda_AstNode *part1 = g_impl->CreateETSTypeReferencePart1(g_ctx, ident1);
        es2panda_AstNode *referencePart1 = g_impl->CreateETSTypeReference(g_ctx, part1);

        es2panda_AstNode *ident2 = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("string"));
        es2panda_AstNode *part2 = g_impl->CreateETSTypeReferencePart1(g_ctx, ident2);
        es2panda_AstNode *referencePart2 = g_impl->CreateETSTypeReference(g_ctx, part2);

        es2panda_AstNode **properties =
            static_cast<es2panda_AstNode **>(g_impl->AllocMemory(g_ctx, 2, sizeof(es2panda_AstNode *)));
        properties[0] = referencePart1;
        properties[1] = referencePart2;
        es2panda_AstNode *tuple = g_impl->CreateETSTuple2(g_ctx, properties, 2);

        g_impl->AstNodeSetParent(g_ctx, ident1, part1);
        g_impl->AstNodeSetParent(g_ctx, part1, referencePart1);

        g_impl->AstNodeSetParent(g_ctx, ident2, part2);
        g_impl->AstNodeSetParent(g_ctx, part2, referencePart2);

        g_impl->AstNodeSetParent(g_ctx, referencePart1, tuple);
        g_impl->AstNodeSetParent(g_ctx, referencePart2, tuple);
        return tuple;
    }
    return ast;
}

/*
 *  Test the UpdateETSTuple scene contents
 */
static bool UpdateETSTupleHandle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindETSTupleLet);
    es2panda_AstNode *tuple = g_impl->UpdateETSTuple(context, ast);
    es2panda_AstNode *ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("updateNumber"));
    es2panda_AstNode *aliasDecl = g_impl->CreateTSTypeAliasDeclaration(g_ctx, ident, nullptr, tuple);

    es2panda_AstNode *newMainStatements[1] = {aliasDecl};
    g_impl->BlockStatementSetStatements(context, ast, newMainStatements, 1U);
    g_impl->AstNodeForEach(ast, SetRightParent, context);

    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("type updateNumber = [];") == std::string::npos) {
        std::cout << "Fail to find create function declaration value." << std::endl;
        return false;
    }
    return true;
}

/*
 *  Test the UpdateETSTuple1 scene contents
 */
static bool UpdateETSTuple1Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindETSTupleLet);
    es2panda_AstNode *tuple = g_impl->UpdateETSTuple1(context, ast, 2);
    es2panda_AstNode *ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("updateString"));
    es2panda_AstNode *aliasDecl = g_impl->CreateTSTypeAliasDeclaration(g_ctx, ident, nullptr, tuple);

    es2panda_AstNode *newMainStatements[1] = {aliasDecl};
    g_impl->BlockStatementSetStatements(context, ast, newMainStatements, 1U);
    g_impl->AstNodeForEach(ast, SetRightParent, context);

    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (str.find("type updateString = [];") == std::string::npos) {
        std::cout << "Fail to find create function declaration value." << std::endl;
        return false;
    }
    return true;
}

/*
 *  Test the UpdateETSTuple2 scene contents
 */
es2panda_AstNode *UpdateETSTuple2Handle(es2panda_AstNode *ast)
{
    if (g_impl->IsETSTuple(ast)) {
        es2panda_AstNode *ident1 = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("int32_t"));
        es2panda_AstNode *part1 = g_impl->CreateETSTypeReferencePart1(g_ctx, ident1);
        es2panda_AstNode *referencePart1 = g_impl->CreateETSTypeReference(g_ctx, part1);

        es2panda_AstNode *ident2 = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("string"));
        es2panda_AstNode *part2 = g_impl->CreateETSTypeReferencePart1(g_ctx, ident2);
        es2panda_AstNode *referencePart2 = g_impl->CreateETSTypeReference(g_ctx, part2);

        es2panda_AstNode **properties =
            static_cast<es2panda_AstNode **>(g_impl->AllocMemory(g_ctx, 2, sizeof(es2panda_AstNode *)));
        properties[0] = referencePart1;
        properties[1] = referencePart2;
        es2panda_AstNode *tuple = g_impl->UpdateETSTuple2(g_ctx, ast, properties, 2);

        g_impl->AstNodeSetParent(g_ctx, ident1, part1);
        g_impl->AstNodeSetParent(g_ctx, part1, referencePart1);

        g_impl->AstNodeSetParent(g_ctx, ident2, part2);
        g_impl->AstNodeSetParent(g_ctx, part2, referencePart2);

        g_impl->AstNodeSetParent(g_ctx, referencePart1, tuple);
        g_impl->AstNodeSetParent(g_ctx, referencePart2, tuple);
        return tuple;
    }
    return ast;
}

/*
 *  Test the content of the ETSTuple scene property
 */
static bool StatsETSTuple(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    size_t len = 2;
    size_t tupleSize = g_impl->ETSTupleGetTupleSizeConst(context, etsTuple);
    if (tupleSize != len) {
        return false;
    }

    size_t list = 1;
    es2panda_AstNode *ident = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("string"));
    g_impl->ETSTupleSetTypeAnnotationsList(context, etsTuple, &ident, list);
    es2panda_AstNode **tupleTypeAnnotations =
        g_impl->ETSTupleGetTupleTypeAnnotationsListConst(context, etsTuple, &list);
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, *tupleTypeAnnotations), "string") != 0) {
        return false;
    }

    return true;
}

static bool Handle(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    g_impl->AstNodeTransformChildrenRecursively(context, ast, CreateETSTuple2Handle,
                                                const_cast<char *>("CreateETSTuple2Handle"));
    g_impl->AstNodeIterateConst(context, ast, FindETSTupleLet);

    std::string createStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (createStr.find("type TNumberStringPair = [number, string];") == std::string::npos) {
        std::cout << "Fail to find create function declaration value." << std::endl;
        return false;
    }

    g_impl->AstNodeTransformChildrenRecursively(context, ast, UpdateETSTuple2Handle,
                                                const_cast<char *>("UpdateETSTuple2Handle"));
    g_impl->AstNodeIterateConst(g_ctx, ast, FindETSTupleLet);
    std::string updateStr(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (updateStr.find("type TNumberStringPair = [int32_t, string];") == std::string::npos) {
        std::cout << "Fail to find update expression value." << std::endl;
        return false;
    }

    if (!StatsETSTuple(context, ast)) {
        return false;
    }

    if (!CreateETSTupleHandle(context, ast)) {
        return false;
    }

    if (!CreateETSTuple1Handle(context, ast)) {
        return false;
    }

    if (!UpdateETSTupleHandle(context, ast)) {
        return false;
    }

    if (!UpdateETSTuple1Handle(context, ast)) {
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, Handle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND