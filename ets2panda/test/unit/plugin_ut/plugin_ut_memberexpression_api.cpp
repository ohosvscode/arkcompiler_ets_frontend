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
 *   AstNodeDumpEtsSrcConst
 *   AstNodeIterateConst
 *   AstNodeSetParent
 *   AstNodeTransformChildrenRecursively
 *   ContextProgram
 *   CreateConfig
 *   CreateContextFromString
 *   CreateExpressionStatement
 *   CreateIdentifier1
 *   CreateMemberExpression
 *   DestroyConfig
 *   ExpressionStatementGetExpression
 *   IdentifierName
 *   IsExpressionStatement
 *   IsMemberExpression
 *   MemberExpressionAddMemberKind
 *   MemberExpressionHasMemberKindConst
 *   MemberExpressionIsComputedConst
 *   MemberExpressionIsIgnoreBoxConst
 *   MemberExpressionIsPrivateReferenceConst
 *   MemberExpressionKindConst
 *   MemberExpressionObjTypeConst
 *   MemberExpressionObject
 *   MemberExpressionObjectConst
 *   MemberExpressionPropVar
 *   MemberExpressionPropVarConst
 *   MemberExpressionProperty
 *   MemberExpressionPropertyConst
 *   MemberExpressionRemoveMemberKind
 *   MemberExpressionSetIgnoreBox
 *   MemberExpressionSetObject
 *   ProgramAst
 *   TSTypeAssertionTypeAnnotationConst
 *   UpdateExpressionStatement
 *   UpdateMemberExpression
 */

static std::string source = R"(
    class Person {
        name : string = "hainan";
        age : int = 18;
        address : string = "russia";
    }
    let a = new Person();
    let b = new Person();
    let c = new Person();
    a.name;
)";

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *g_memberExpr = nullptr;

static void FindMemberExpression(es2panda_AstNode *ast)
{
    if (!g_impl->IsMemberExpression(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindMemberExpression);
        return;
    }
    g_memberExpr = ast;
}

static bool CheckEx(es2panda_Context *context)
{
    if (!g_impl->MemberExpressionHasMemberKindConst(context, g_memberExpr, MEMBER_EXPRESSION_KIND_ELEMENT_ACCESS)) {
        return false;
    }

    g_impl->MemberExpressionRemoveMemberKind(context, g_memberExpr,
                                             Es2pandaMemberExpressionKind::MEMBER_EXPRESSION_KIND_ELEMENT_ACCESS);
    Es2pandaMemberExpressionKind kind2 = g_impl->MemberExpressionKindConst(context, g_memberExpr);
    if (kind2 != Es2pandaMemberExpressionKind::MEMBER_EXPRESSION_KIND_PROPERTY_ACCESS) {
        return false;
    }

    es2panda_Type *objTypeNode = g_impl->MemberExpressionObjTypeConst(context, g_memberExpr);
    if (objTypeNode != 0) {
        std::cerr << "Getting object type is wrong." << std::endl;
        return false;
    }

    bool bRes = g_impl->MemberExpressionIsIgnoreBoxConst(context, g_memberExpr);
    if (bRes) {
        std::cerr << "res should be false." << std::endl;
        return false;
    }

    g_impl->MemberExpressionSetIgnoreBox(context, g_memberExpr);
    if (!g_impl->MemberExpressionIsIgnoreBoxConst(context, g_memberExpr)) {
        std::cerr << "fail to set ignore box." << std::endl;
        return false;
    }

    if (g_impl->MemberExpressionIsPrivateReferenceConst(context, g_memberExpr)) {
        std::cerr << "The member express is notprivate reference." << std::endl;
        return false;
    }

    es2panda_AstNode *transNode = g_impl->TSTypeAssertionTypeAnnotationConst(context, g_memberExpr);
    if (!transNode) {
        std::cerr << "The transNode is nullptr." << std::endl;
        return false;
    }

    if (strcmp(g_impl->IdentifierName(context, transNode), "b") != 0) {
        return false;
    }

    es2panda_AstNode *property = g_impl->MemberExpressionProperty(context, g_memberExpr);
    if (strcmp(g_impl->IdentifierName(context, property), "name") != 0) {
        return false;
    }
    return true;
}

/*
 *  Test member expression CAPIS besides create and update
 */
static bool Check(es2panda_Context *context, es2panda_AstNode *ast)
{
    es2panda_AstNode *objectNode = g_impl->MemberExpressionObject(context, g_memberExpr);
    if (strcmp(g_impl->IdentifierName(context, objectNode), "a") != 0) {
        return false;
    }

    const es2panda_AstNode *objectConstNode = g_impl->MemberExpressionObjectConst(context, g_memberExpr);
    if (strcmp(g_impl->IdentifierName(context, const_cast<es2panda_AstNode *>(objectConstNode)), "a") != 0) {
        return false;
    }

    // a.name is changed to b.name
    es2panda_AstNode *newIdent = g_impl->CreateIdentifier1(context, const_cast<char *>("b"));
    g_impl->MemberExpressionSetObject(context, g_memberExpr, newIdent);
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find("b.name") == std::string::npos) {
        return false;
    }

    const es2panda_AstNode *propertyCost = g_impl->MemberExpressionPropertyConst(context, g_memberExpr);
    if (strcmp(g_impl->IdentifierName(context, const_cast<es2panda_AstNode *>(propertyCost)), "name") != 0) {
        return false;
    }

    es2panda_Variable *var = g_impl->MemberExpressionPropVar(context, g_memberExpr);
    if (var != 0) {
        return false;
    }

    const es2panda_Variable *varConst = g_impl->MemberExpressionPropVarConst(context, g_memberExpr);
    if (varConst != 0) {
        return false;
    }

    if (g_impl->MemberExpressionIsComputedConst(context, g_memberExpr)) {
        return false;
    }

    Es2pandaMemberExpressionKind kind = g_impl->MemberExpressionKindConst(context, g_memberExpr);
    if (kind != Es2pandaMemberExpressionKind::MEMBER_EXPRESSION_KIND_PROPERTY_ACCESS) {
        return false;
    }

    g_impl->MemberExpressionAddMemberKind(context, g_memberExpr,
                                          Es2pandaMemberExpressionKind::MEMBER_EXPRESSION_KIND_ELEMENT_ACCESS);
    Es2pandaMemberExpressionKind newKind = g_impl->MemberExpressionKindConst(context, g_memberExpr);
    if (newKind != (Es2pandaMemberExpressionKind::MEMBER_EXPRESSION_KIND_ELEMENT_ACCESS |
                    Es2pandaMemberExpressionKind::MEMBER_EXPRESSION_KIND_PROPERTY_ACCESS)) {
        return false;
    }

    if (!CheckEx(context)) {
        return false;
    }
    return true;
}

es2panda_AstNode *Transform(es2panda_AstNode *ast)
{
    if (g_impl->IsExpressionStatement(ast)) {
        es2panda_AstNode *expr = g_impl->ExpressionStatementGetExpression(g_ctx, ast);
        es2panda_AstNode *id = g_impl->MemberExpressionObject(g_ctx, expr);
        std::string identName(g_impl->IdentifierName(g_ctx, id));
        if (identName == "b") {
            es2panda_AstNode *object = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("a"));
            es2panda_AstNode *property = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("name"));
            es2panda_AstNode *memberExpr =
                g_impl->CreateMemberExpression(g_ctx, object, property, MEMBER_EXPRESSION_KIND_NONE, false, false);
            g_impl->AstNodeSetParent(g_ctx, object, memberExpr);
            g_impl->AstNodeSetParent(g_ctx, property, memberExpr);
            es2panda_AstNode *newExpr = g_impl->CreateExpressionStatement(g_ctx, memberExpr);
            g_impl->AstNodeSetParent(g_ctx, memberExpr, newExpr);
            return newExpr;
        } else if (identName == "a") {
            es2panda_AstNode *object = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("c"));
            es2panda_AstNode *property = g_impl->MemberExpressionProperty(g_ctx, expr);
            Es2pandaMemberExpressionKind kind = g_impl->MemberExpressionKindConst(g_ctx, ast);
            es2panda_AstNode *memberExpr =
                g_impl->UpdateMemberExpression(g_ctx, ast, object, property, kind, false, false);
            g_impl->AstNodeSetParent(g_ctx, object, memberExpr);
            g_impl->AstNodeSetParent(g_ctx, property, memberExpr);
            es2panda_AstNode *updateExpr = g_impl->UpdateExpressionStatement(g_ctx, ast, memberExpr);
            g_impl->AstNodeSetParent(g_ctx, memberExpr, updateExpr);
            return updateExpr;
        }
    }
    return ast;
}

/*
 *   Test creating memberexpression
 *   c.name is change to a.name
 */
static bool CreateMemberExpression(es2panda_Context *context, es2panda_AstNode *ast)
{
    auto program = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    g_impl->AstNodeTransformChildrenRecursively(context, program, Transform, const_cast<char *>("transform"));

    std::string expectedStr("a.name");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to create new member expression." << std::endl;
        return false;
    }
    return true;
}

/*
 *   Test updating member expression
 *   c.name is change to a.name
 */
static bool UpdateMemberExpression(es2panda_Context *context, es2panda_AstNode *ast)
{
    auto program = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    g_impl->AstNodeTransformChildrenRecursively(context, program, Transform, const_cast<char *>("transform"));

    std::string expectedStr("c.name");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cerr << "Fail to update member expression." << std::endl;
        return false;
    }
    return true;
}

/*
 *  Various testing entrances
 */
static bool Handle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindMemberExpression);
    if (!g_memberExpr) {
        return false;
    }

    if (!Check(context, ast)) {
        return false;
    }

    if (!CreateMemberExpression(context, ast)) {
        return false;
    }

    if (!UpdateMemberExpression(context, ast)) {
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
        std::cerr << "Fail to execute on AfterParse phase" << std::endl;
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
