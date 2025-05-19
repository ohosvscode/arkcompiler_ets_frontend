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
#include <iostream>
#include <ir/astNode.h>
#include <ostream>
#include <string>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/*
 * Covered C API List:
 * AstNodeAddModifier
 * AstNodeAsExpression
 * AstNodeAsStatement
 * AstNodeClearModifier
 * AstNodeClone
 * AstNodeDumpJSONConst
 * AstNodeGetTopStatement
 * AstNodeGetTopStatementConst
 * AstNodeIsExpressionConst
 * AstNodeIsOverrideConst
 * AstNodeIsReadonlyTypeConst
 * AstNodeIterateConst
 * AstNodeModifiersConst
 * AstNodeOriginalNodeConst
 * AstNodeSetOriginalNode
 * AstNodeSetOverride
 * ClassDefinitionBody
 * ContextProgram
 * CreateConfig
 * CreateContextFromString
 * DestroyConfig
 * IsClassDefinition
 * IsStatement
 * IsVariableDeclaration
 * ProgramAst
 * VariableDeclarationDeclaratorsConst
 * VariableDeclaratorInit
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_AstNode *g_letStatement = nullptr;
static es2panda_AstNode *g_classDefinition = nullptr;
static es2panda_Context *g_ctx = nullptr;

static std::string source = R"(
let num2 = 1 + 2;
class A {
    readonly readonlyValue ?: number[] = [1, 2, 3];
}
)";

static void FindLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsVariableDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindLet);
        return;
    }
    g_letStatement = ast;
}

static void FindClassDefinition(es2panda_AstNode *ast)
{
    if (g_impl->IsClassDefinition(ast)) {
        g_classDefinition = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindClassDefinition);
}

static bool Handle2(es2panda_Context *context, es2panda_AstNode *ast)
{
    size_t declaratorsLen = 0;
    es2panda_AstNode **declarators =
        g_impl->VariableDeclarationDeclaratorsConst(context, g_letStatement, &declaratorsLen);
    es2panda_AstNode *init = g_impl->VariableDeclaratorInit(context, declarators[0]);
    if (!g_impl->AstNodeIsExpressionConst(context, init)) {
        std::cerr << "error : g_letStatement isn't expression" << std::endl;
        return false;
    }
    es2panda_AstNode *exPressionNode = g_impl->AstNodeAsExpression(context, init);
    if (exPressionNode == nullptr) {
        std::cerr << "error : exPressionNode is nullptr" << std::endl;
        return false;
    }
    const es2panda_AstNode *const_exPressionNode = g_impl->AstNodeAsExpression(context, init);
    if (const_exPressionNode == nullptr) {
        std::cerr << "error : const_exPressionNode is nullptr" << std::endl;
        return false;
    }
    es2panda_AstNode *topStatement = g_impl->AstNodeGetTopStatement(context, init);
    if (topStatement != ast) {
        std::cerr << "error : topStatement != ast" << std::endl;
        return false;
    }
    if (!g_impl->IsStatement(topStatement)) {
        std::cerr << "error : topStatement is not statement" << std::endl;
        return false;
    }
    const es2panda_AstNode *constTopStatement = g_impl->AstNodeGetTopStatementConst(context, init);
    if (constTopStatement != ast) {
        std::cerr << "error : constTopStatement != ast" << std::endl;
        return false;
    }
    es2panda_AstNode *stateMent = g_impl->AstNodeAsStatement(context, g_letStatement);
    if (stateMent != g_letStatement) {
        std::cerr << "error : stateMent != g_letStatement" << std::endl;
        return false;
    }
    const es2panda_AstNode *constStateMent = g_impl->AstNodeAsStatement(context, g_letStatement);
    if (constStateMent != g_letStatement) {
        std::cerr << "error : constStateMent != g_letStatement" << std::endl;
        return false;
    }
    g_impl->AstNodeSetOverride(context, g_letStatement);
    if (!g_impl->AstNodeIsOverrideConst(context, g_letStatement)) {
        std::cerr << "error : g_letStatement is not override" << std::endl;
        return false;
    }
    return true;
}

static bool Handle3(es2panda_Context *context)
{
    size_t declaratorsLen = 0;
    es2panda_AstNode **body = g_impl->ClassDefinitionBody(context, g_classDefinition, &declaratorsLen);
    g_impl->AstNodeAddModifier(context, body[0], Es2pandaModifierFlags::MODIFIER_FLAGS_READONLY_PARAMETER);
    if (!g_impl->AstNodeIsReadonlyTypeConst(context, body[0])) {
        std::cerr << "error : body[0] is not readonly type" << std::endl;
        return false;
    }

    Es2pandaModifierFlags modifierFlags = g_impl->AstNodeModifiersConst(context, body[0]);
    if (!(modifierFlags & Es2pandaModifierFlags::MODIFIER_FLAGS_READONLY_PARAMETER)) {
        std::cerr << "error : body[0] modifiers is not readonly parameter" << std::endl;
        return false;
    }
    g_impl->AstNodeClearModifier(context, body[0], Es2pandaModifierFlags::MODIFIER_FLAGS_READONLY_PARAMETER);
    const Es2pandaModifierFlags constModifierFlags = g_impl->AstNodeModifiersConst(context, body[0]);
    if ((constModifierFlags & Es2pandaModifierFlags::MODIFIER_FLAGS_READONLY_PARAMETER)) {
        std::cerr << "error : clear modifier fail" << std::endl;
        return false;
    }
    return true;
}

static bool Handle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_ctx = context;
    g_impl->AstNodeIterateConst(context, ast, FindLet);
    g_impl->AstNodeIterateConst(context, ast, FindClassDefinition);
    if (g_letStatement == nullptr) {
        std::cerr << "error : g_letStatement is nullptr" << std::endl;
        return false;
    }
    auto node = g_impl->ProgramAst(context, g_impl->ContextProgram(context));
    es2panda_AstNode *cloneNode = g_impl->AstNodeClone(context, g_letStatement, node);
    if (cloneNode == nullptr) {
        std::cerr << "error : cloneNode is nullptr" << std::endl;
        return false;
    }
    std::string strClone = g_impl->AstNodeDumpJSONConst(context, cloneNode);
    std::string strOri = g_impl->AstNodeDumpJSONConst(context, g_letStatement);
    if (strClone != strOri) {
        std::cerr << "error : clone fail" << std::endl;
        return false;
    }
    es2panda_AstNode *originalNode = g_impl->AstNodeOriginalNodeConst(context, g_letStatement);
    if (originalNode != nullptr) {
        std::cerr << "error : originalNode is not nullptr" << std::endl;
        return false;
    }
    g_impl->AstNodeSetOriginalNode(context, g_letStatement, cloneNode);
    originalNode = g_impl->AstNodeOriginalNodeConst(context, g_letStatement);
    if (originalNode == nullptr) {
        std::cerr << "error : originalNode is nullptr" << std::endl;
        return false;
    }
    if (!Handle2(context, ast)) {
        return false;
    }

    if (!Handle3(context)) {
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
