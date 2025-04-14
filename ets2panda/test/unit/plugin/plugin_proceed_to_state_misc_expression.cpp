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
#include <iostream>
#include <ostream>
#include <string>
#include <cstring>

#include "os/library_loader.h"

#include "public/es2panda_lib.h"
#include "util.h"

/*
 * Covered C API List:
 *   AllocMemory
 *   AstNodeDumpEtsSrcConst
 *   AstNodeSetParent
 *   ContextProgram
 *   CreateAssignmentExpression
 *   CreateBinaryExpression
 *   CreateCallExpression
 *   CreateConfig
 *   CreateContextFromFile
 *   CreateContextFromString
 *   CreateExpressionStatement
 *   CreateNumberLiteral
 *   CreateUnaryExpression
 *   DestroyConfig
 *   IsAssignmentExpression
 *   IsExpressionStatement
 *   ProceedToState
 *   ProgramAst
 */

// NOLINTBEGIN
static std::string source = R"(
function add(a: number, b: number) {
    return a + b;
}
let x = 1;
)";

static es2panda_Impl *impl = nullptr;
static es2panda_Context *context = nullptr;

static void CheckFuncCall(es2panda_AstNode *programNode)
{
    es2panda_AstNode *callee = ark::es2panda::testing::CreateIdentifierFromString(context, "add");
    es2panda_AstNode *arg1 = impl->CreateNumberLiteral(context, 1);
    es2panda_AstNode *arg2 = impl->CreateNumberLiteral(context, 2);
    es2panda_AstNode **callArgs =
        static_cast<es2panda_AstNode **>(impl->AllocMemory(context, 2, sizeof(es2panda_AstNode *)));
    callArgs[0] = arg1;
    callArgs[1] = arg2;
    es2panda_AstNode *callExpr = impl->CreateCallExpression(context, callee, callArgs, 2, nullptr, false, false);
    es2panda_AstNode *callStat = impl->CreateExpressionStatement(context, callExpr);
    impl->AstNodeSetParent(context, callee, callExpr);
    impl->AstNodeSetParent(context, arg1, callExpr);
    impl->AstNodeSetParent(context, arg2, callExpr);
    impl->AstNodeSetParent(context, callExpr, callStat);

    ark::es2panda::testing::AppendStatementToProgram(context, programNode, callStat);
}

static int CheckAssignmentExpression(es2panda_AstNode *programNode)
{
    es2panda_AstNode *identifier = ark::es2panda::testing::CreateIdentifierFromString(context, "x");
    es2panda_AstNode *numberLiteral = impl->CreateNumberLiteral(context, 2);

    es2panda_AstNode *assignmentExpr =
        impl->CreateAssignmentExpression(context, identifier, numberLiteral, TOKEN_TYPE_PUNCTUATOR_SUBSTITUTION);
    if (!impl->IsAssignmentExpression(assignmentExpr)) {
        return TEST_ERROR_CODE;
    }
    es2panda_AstNode *assignmentStat = impl->CreateExpressionStatement(context, assignmentExpr);

    impl->AstNodeSetParent(context, identifier, assignmentExpr);
    impl->AstNodeSetParent(context, numberLiteral, assignmentExpr);
    impl->AstNodeSetParent(context, assignmentExpr, assignmentStat);

    ark::es2panda::testing::AppendStatementToProgram(context, programNode, assignmentStat);
    return 0;
}

static int CheckCreateBinaryExpression(es2panda_AstNode *programNode)
{
    es2panda_AstNode *identifier = ark::es2panda::testing::CreateIdentifierFromString(context, "x");
    es2panda_AstNode *numberLiteral = impl->CreateNumberLiteral(context, 10);

    es2panda_AstNode *assignmentExpr =
        impl->CreateBinaryExpression(context, identifier, numberLiteral, TOKEN_TYPE_PUNCTUATOR_PLUS);
    es2panda_AstNode *assignmentStat = impl->CreateExpressionStatement(context, assignmentExpr);
    if (!impl->IsExpressionStatement(assignmentStat)) {
        return TEST_ERROR_CODE;
    }
    impl->AstNodeSetParent(context, identifier, assignmentExpr);
    impl->AstNodeSetParent(context, numberLiteral, assignmentExpr);
    impl->AstNodeSetParent(context, assignmentExpr, assignmentStat);

    ark::es2panda::testing::AppendStatementToProgram(context, programNode, assignmentStat);
    return 0;
}

static void CheckCreateUnaryExpression(es2panda_AstNode *programNode)
{
    es2panda_AstNode *identifier = ark::es2panda::testing::CreateIdentifierFromString(context, "x");
    es2panda_AstNode *unaryExpr = impl->CreateUnaryExpression(context, identifier, TOKEN_TYPE_PUNCTUATOR_MINUS);
    es2panda_AstNode *unaryStat = impl->CreateExpressionStatement(context, unaryExpr);

    impl->AstNodeSetParent(context, identifier, unaryExpr);
    impl->AstNodeSetParent(context, unaryExpr, unaryStat);

    ark::es2panda::testing::AppendStatementToProgram(context, programNode, unaryStat);
}

int main(int argc, char **argv)
{
    if (argc < MIN_ARGC) {
        return INVALID_ARGC_ERROR_CODE;
    }

    if (ark::es2panda::testing::GetImpl() == nullptr) {
        return NULLPTR_IMPL_ERROR_CODE;
    }
    impl = ark::es2panda::testing::GetImpl();
    std::cout << "LOAD SUCCESS" << std::endl;

    const char **args = const_cast<const char **>(&(argv[1]));
    auto config = impl->CreateConfig(argc - 1, args);
    context = impl->CreateContextFromString(config, source.data(), argv[argc - 1]);
    if (context == nullptr) {
        std::cerr << "FAILED TO CREATE CONTEXT" << std::endl;
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    ark::es2panda::testing::CheckForErrors("PARSE", context);

    es2panda_AstNode *programNode = impl->ProgramAst(context, impl->ContextProgram(context));

    int code = 0;
    CheckFuncCall(programNode);
    code = CheckAssignmentExpression(programNode);
    if (code != 0) {
        std::cerr << "FAILED TO CHECK ASSIGNMENT EXPRESSION" << std::endl;
        return code;
    }
    code = CheckCreateBinaryExpression(programNode);
    if (code != 0) {
        std::cerr << "FAILED TO CHECK CREATE BINARY EXPRESSION" << std::endl;
        return code;
    }
    CheckCreateUnaryExpression(programNode);
    std::cout << "PROGRAM NODE: \n" << impl->AstNodeDumpEtsSrcConst(context, programNode) << std::endl;

    impl->ProceedToState(context, ES2PANDA_STATE_BOUND);
    ark::es2panda::testing::CheckForErrors("BOUND", context);

    impl->ProceedToState(context, ES2PANDA_STATE_CHECKED);
    ark::es2panda::testing::CheckForErrors("CHECKED", context);

    impl->AstNodeRecheck(context, programNode);

    impl->ProceedToState(context, ES2PANDA_STATE_LOWERED);
    ark::es2panda::testing::CheckForErrors("LOWERED", context);

    impl->ProceedToState(context, ES2PANDA_STATE_ASM_GENERATED);
    ark::es2panda::testing::CheckForErrors("ASM", context);

    impl->ProceedToState(context, ES2PANDA_STATE_BIN_GENERATED);
    ark::es2panda::testing::CheckForErrors("BIN", context);
    impl->DestroyConfig(config);

    return 0;
}

// NOLINTEND
