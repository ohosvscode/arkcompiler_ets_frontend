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
#include <cstring>
#include <iostream>
#include <string>
#include "../plugin/util.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

/*
 * Covered C API List:
 * ASTVerifierDumpMessagesConst
 * ASTVerifierIntroduceNewInvariants
 * ASTVerifierSuppress
 * ASTVerifierVerify
 * AnnotationUsageIrAddProperty
 * AstNodeDumpEtsSrcConst
 * AstNodeIterateConst
 * BigintLiteralTypeNegativeConst
 * ClassDefinitionInternalNameConst
 * ClassPropertyTypeAnnotationConst
 * ContextProgram
 * CreateASTVerifier
 * CreateAnnotationUsageIr
 * CreateAssignmentExpression
 * CreateBigintLiteralType
 * CreateClassProperty
 * CreateConfig
 * CreateContextFromString
 * CreateETSTypeReference
 * CreateETSTypeReferencePart1
 * CreateIdentifier1
 * CreateStringLiteral1
 * DestroyConfig
 * IsClassDefinition
 * IsClassProperty
 */


static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *classProperty = nullptr;
static es2panda_AstNode *classDefinition = nullptr;
static std::string source = R"(
    class MyClass {
    public x: number;
    constructor() {
        this.x = 0;
    }
}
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

static void FindClassProperty(es2panda_AstNode *ast)
{
    if (g_impl->IsClassProperty(ast)) {
        classProperty = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindClassProperty);
}

static void FindClassDefinition(es2panda_AstNode *ast)
{
    if (g_impl->IsClassDefinition(ast)) {
        classDefinition = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindClassDefinition);
}

/*
 * Test AnnotationUsageIr API
 */
static bool AnnotationUsageIr(es2panda_Context *context, es2panda_AstNode *ast)
{
    if (!ast) {
        return false;
    }
    es2panda_AstNode *annotationUsage = g_impl->CreateAnnotationUsageIr(context, ast);
    if (annotationUsage == nullptr) {
        std::cerr << "Fail to create AnnotationUsage." << std::endl;
        return false;
    }
    es2panda_AstNode *key = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("authorName"));
    es2panda_AstNode *value = g_impl->CreateStringLiteral1(g_ctx, const_cast<char *>("Jack"));
    es2panda_AstNode *partname = g_impl->CreateIdentifier1(g_ctx, const_cast<char *>("string"));
    es2panda_AstNode *part = g_impl->CreateETSTypeReferencePart1(g_ctx, partname);
    es2panda_AstNode *reference = g_impl->CreateETSTypeReference(g_ctx, part);
    es2panda_AstNode *property =
        g_impl->CreateClassProperty(g_ctx, key, value, reference, Es2pandaModifierFlags::MODIFIER_FLAGS_PUBLIC, false);
    if (property == nullptr) {
        std::cerr << "Fail to create ClassProperty." << std::endl;
        return false;
    }
    g_impl->AnnotationUsageIrAddProperty(context, annotationUsage, property);
    std::string str(g_impl->AstNodeDumpEtsSrcConst(context, annotationUsage));
    if (str.find("Jack") == std::string::npos) {
        return false;
    }
    return true;
}

/*
 * Test AssignmentExpression API
 */
static bool AssignmentExpression(es2panda_Context *context, es2panda_AstNode *ast)
{
    es2panda_AstNode *left = g_impl->CreateIdentifier1(context, const_cast<char *>("a"));
    es2panda_AstNode *assignment = g_impl->CreateAssignmentExpression(context, left, ast, TOKEN_TYPE_EOS);
    if (assignment == nullptr) {
        std::cerr << "Fail to create AssignmentExpression." << std::endl;
        return false;
    }
    return true;
}

/*
 * Test BigintLiteralType API
 */
static bool ASTVerifierHandle(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindClassProperty);
    g_impl->AstNodeIterateConst(context, ast, FindClassDefinition);

    es2panda_AstNode *typeAnnotationConst = g_impl->ClassPropertyTypeAnnotationConst(context, classProperty);

    if (!AnnotationUsageIr(context, typeAnnotationConst)) {
        return false;
    }
    if (!AssignmentExpression(context, typeAnnotationConst)) {
        std::cerr << "Fail to test AssignmentExpression." << std::endl;
        return false;
    }
    es2panda_Program *program = g_impl->ContextProgram(g_ctx);
    es2panda_AstVerifier *fier = g_impl->CreateASTVerifier(context, program);
    if (fier == nullptr) {
        std::cerr << "Fail to create AstVerifier." << std::endl;
        return false;
    }
    g_impl->ASTVerifierDumpMessagesConst(context, fier);
    const char *privateId = g_impl->ClassDefinitionInternalNameConst(context, classDefinition);
    char *occurredPhaseName = const_cast<char *>(privateId);
    g_impl->ASTVerifierIntroduceNewInvariants(context, fier, occurredPhaseName);
    g_impl->ASTVerifierSuppress(context, fier);
    g_impl->ASTVerifierVerify(context, fier, occurredPhaseName);
    char *value = const_cast<char *>(privateId);
    bool negative = false;
    es2panda_Type *type = g_impl->CreateBigintLiteralType(g_ctx, value, negative);
    if (type == nullptr) {
        std::cerr << "Fail to create BigintLiteralType." << std::endl;
        return false;
    }

    if (g_impl->BigintLiteralTypeNegativeConst(g_ctx, type)) {
        std::cerr << "Fail to test BigintLiteralTypeNegativeConst." << std::endl;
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, ASTVerifierHandle);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND