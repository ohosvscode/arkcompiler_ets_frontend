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
#include <ostream>
#include <string>
#include "public/es2panda_lib.h"
#include "util.h"

// NOLINTBEGIN

static std::string source = R"(
class C {
    static prop: int = 14
}

const x = 14

if (false) {
    console.log(1)
} else {
    console.log(2)
}
)";

static es2panda_Impl *impl = nullptr;
static es2panda_Config *config = nullptr;
static es2panda_Context *context = nullptr;

static int countApplied = 0;

void SetIfStatementTest(es2panda_AstNode *node, [[maybe_unused]] void *arg)
{
    if (impl->IsIfStatement(node)) {
        std::string variableName = "x";
        auto *memForVariableName = static_cast<char *>(impl->AllocMemory(context, variableName.size() + 1, 1));
        std::copy_n(variableName.c_str(), variableName.size() + 1, memForVariableName);
        es2panda_AstNode *variableIdent = GetImpl()->CreateIdentifier1(context, memForVariableName);

        std::string className = "C";
        auto *memForClassName = static_cast<char *>(impl->AllocMemory(context, className.size() + 1, 1));
        std::copy_n(className.c_str(), className.size() + 1, memForClassName);
        es2panda_AstNode *classIdent = GetImpl()->CreateIdentifier1(context, memForClassName);

        std::string properyName = "prop";
        auto *memForProperyName = static_cast<char *>(impl->AllocMemory(context, properyName.size() + 1, 1));
        std::copy_n(properyName.c_str(), properyName.size() + 1, memForProperyName);
        es2panda_AstNode *propertyIdent = GetImpl()->CreateIdentifier1(context, memForProperyName);

        es2panda_AstNode *memberExpression = GetImpl()->CreateMemberExpression(
            context, classIdent, propertyIdent, Es2pandaMemberExpressionKind::MEMBER_EXPRESSION_KIND_PROPERTY_ACCESS,
            false, false);
        GetImpl()->AstNodeSetParent(context, classIdent, memberExpression);
        GetImpl()->AstNodeSetParent(context, propertyIdent, memberExpression);

        es2panda_AstNode *testExpression = GetImpl()->CreateBinaryExpression(
            context, variableIdent, memberExpression, Es2pandaTokenType::TOKEN_TYPE_PUNCTUATOR_EQUAL);
        GetImpl()->AstNodeSetParent(context, variableIdent, testExpression);
        GetImpl()->AstNodeSetParent(context, memberExpression, testExpression);

        GetImpl()->IfStatementSetTest(context, node, testExpression);
        countApplied++;
    }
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
    config = impl->CreateConfig(argc - 1, args);
    context = impl->CreateContextFromString(config, source.data(), argv[argc - 1]);
    if (context == nullptr) {
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_CHECKED);
    CheckForErrors("CHECKED", context);
    if (impl->ContextState(context) == ES2PANDA_STATE_ERROR) {
        return PROCEED_ERROR_CODE;
    }

    auto *program = impl->ContextProgram(context);
    es2panda_AstNode *ast = impl->ProgramAst(context, program);

    impl->AstNodeForEach(ast, SetIfStatementTest, nullptr);
    if (countApplied == 0) {
        return TEST_ERROR_CODE;
    }

    impl->AstNodeRecheck(context, ast);
    CheckForErrors("RECHECKED", context);
    if (impl->ContextState(context) == ES2PANDA_STATE_ERROR) {
        return PROCEED_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_BIN_GENERATED);
    CheckForErrors("BIN", context);
    if (impl->ContextState(context) == ES2PANDA_STATE_ERROR) {
        return PROCEED_ERROR_CODE;
    }

    impl->DestroyContext(context);
    impl->DestroyConfig(config);

    return 0;
}

// NOLINTEND