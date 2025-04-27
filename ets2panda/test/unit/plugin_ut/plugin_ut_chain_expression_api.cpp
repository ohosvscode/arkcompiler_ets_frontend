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
#include <string>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/*
 * Covered C API List:
 * CreateChainExpression
 * UpdateChainExpression
 * ChainExpressionGetExpressionConst
 * ChainExpressionGetExpression
 * AstNodeIterateConst
 * AstNodeTransformChildrenRecursively
 * MemberExpressionObject
 * CreateIdentifier1
 * CreateMemberExpression
 * AstNodeSetParent
 * ProgramAst
 * ContextProgram
 * AstNodeDumpEtsSrcConst
 * CreateConfig
 * CreateContextFromString
 * DestroyConfig
 * IsChainExpression
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *g_targetChainExpr = nullptr;

enum ENUM_OPERATOR {
    OPERATOR_NONE = 0,
    OPERATOR_CREATE,
    OPERATOR_UPDATE,
};

static ENUM_OPERATOR g_label = OPERATOR_NONE;

static auto g_source = std::string(R"(
interface BzsType {
    bzs: number;
}

interface BazType {
    bzs: BzsType;
}

interface BarType {
    baz: BazType;
}

interface FooInnerType {
    bar: BarType;
    baz: BazType;
    bzs: BzsType;
}

interface FooType {
    foo: FooInnerType;
}

interface AType {
    foo: FooType;
}

let a: AType = {
    foo: {
        foo: {
            bar: {
                baz: {
                    bzs: {
                        bzs: 5
                    }
                }
            },
            baz: {
                bzs: {
                    bzs: 5
                }
            },
            bzs: {
                bzs: 5
            }
        }
    }
};
let b = a?.foo.foo.bar;
)");

static void FindChainExpression(es2panda_AstNode *ast)
{
    if (g_impl->IsChainExpression(ast)) {
        g_targetChainExpr = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindChainExpression);
}

/*
 * Test chain expression CAPIs besides create and update
 */
static bool Check(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    const es2panda_AstNode *expressConst = g_impl->ChainExpressionGetExpressionConst(context, g_targetChainExpr);
    if (!expressConst) {
        std::cerr << "expressConst not found!" << std::endl;
        return false;
    }
    char *ets = g_impl->AstNodeDumpEtsSrcConst(context, const_cast<es2panda_AstNode *>(expressConst));
    if (!ets || strcmp(ets, "a?.foo.foo.bar") != 0) {
        std::cerr << "failed to get src const." << std::endl;
        return false;
    }

    es2panda_AstNode *express = g_impl->ChainExpressionGetExpression(context, g_targetChainExpr);
    if (!express) {
        std::cerr << "express not found!" << std::endl;
        return false;
    }
    if (strcmp(g_impl->AstNodeDumpEtsSrcConst(context, express), "a?.foo.foo.bar") != 0) {
        std::cerr << "failed to get src." << std::endl;
        return false;
    }

    return true;
}

es2panda_AstNode *Transform(es2panda_AstNode *ast)
{
    if (g_impl->IsChainExpression(ast)) {
        if (g_label == OPERATOR_CREATE) {
            // create and replace
            es2panda_AstNode *memExpr = g_impl->ChainExpressionGetExpression(g_ctx, ast);
            es2panda_AstNode *object = g_impl->MemberExpressionObject(g_ctx, memExpr);
            es2panda_AstNode *identD = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("baz"));
            es2panda_AstNode *newMemExpr = g_impl->CreateMemberExpression(
                g_ctx, object, identD, MEMBER_EXPRESSION_KIND_PROPERTY_ACCESS, false, false);
            es2panda_AstNode *innerChain = g_impl->CreateChainExpression(g_ctx, newMemExpr);
            g_impl->AstNodeSetParent(g_ctx, object, newMemExpr);
            g_impl->AstNodeSetParent(g_ctx, identD, newMemExpr);
            g_impl->AstNodeSetParent(g_ctx, newMemExpr, innerChain);
            return innerChain;
        } else if (g_label == OPERATOR_UPDATE) {
            es2panda_AstNode *oldMember = g_impl->ChainExpressionGetExpression(g_ctx, ast);
            es2panda_AstNode *object = g_impl->MemberExpressionObject(g_ctx, oldMember);
            es2panda_AstNode *newPorperty = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("bzs"));
            es2panda_AstNode *newMember = g_impl->CreateMemberExpression(
                g_ctx, object, newPorperty, MEMBER_EXPRESSION_KIND_PROPERTY_ACCESS, false, false);
            es2panda_AstNode *updatedExpr = g_impl->UpdateChainExpression(g_ctx, ast, newMember);
            g_impl->AstNodeSetParent(g_ctx, object, newMember);
            g_impl->AstNodeSetParent(g_ctx, newPorperty, newMember);
            g_impl->AstNodeSetParent(g_ctx, newMember, updatedExpr);
            return updatedExpr;
        }
    }

    return ast;
}

/*
 * test create chain expression
 * "b = a?.foo.foo.bar;" is changed to "b = a?.foo.foo.baz"
 */
static bool CreateChainExpressionHandle(es2panda_AstNode *ast)
{
    g_label = OPERATOR_CREATE;
    auto program = g_impl->ProgramAst(g_ctx, g_impl->ContextProgram(g_ctx));
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, program, Transform, const_cast<char *>("transform"));
    std::string expectedStr("let b = (a?.foo.foo.baz)");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(g_ctx, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to create chain expression." << std::endl;
        return false;
    }

    return true;
}

/*
 * update chain expression
 * "b = a?.foo.foo.baz" is changed to "b = (a?.foo.foo.bzs)"
 */
static bool UpdateChainExpressionHandle(es2panda_AstNode *ast)
{
    if (!g_targetChainExpr) {
        std::cerr << "g_targetChainExpr not found!" << std::endl;
        return false;
    }
    g_label = OPERATOR_UPDATE;
    auto program = g_impl->ProgramAst(g_ctx, g_impl->ContextProgram(g_ctx));
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, program, Transform, const_cast<char *>("transform"));

    std::string expectedStr("let b = (a?.foo.foo.bzs)");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(g_ctx, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to update chain expression." << std::endl;
        return false;
    }
    g_label = OPERATOR_NONE;

    return true;
}

static bool ChainExpressionHandler(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(g_ctx, ast, FindChainExpression);
    if (!g_targetChainExpr) {
        std::cerr << "g_targetChainExpr not found!" << std::endl;
        return false;
    }
    if (!Check(context, ast)) {
        return false;
    }
    if (!CreateChainExpressionHandle(ast)) {
        return false;
    }
    if (!UpdateChainExpressionHandle(ast)) {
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

    g_ctx = g_impl->CreateContextFromString(config, g_source.data(), argv[argc - 1]);
    if (g_ctx == nullptr) {
        std::cerr << "Fail to create context." << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, ChainExpressionHandler);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
