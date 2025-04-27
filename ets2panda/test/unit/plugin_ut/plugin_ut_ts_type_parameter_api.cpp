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
/* *
 * IsTSTypeParameterDeclaration
 * AstNodeIterateConst
 * TSTypeParameterDeclarationParamsConst
 * TSTypeParameterNameConst
 * TSTypeParameterName
 * TSTypeParameterConstraintConst
 * TSTypeParameterConstraint
 * TSTypeParameterDefaultTypeConst
 * TSTypeParameterDeclarationRequiredParamsConst
 * CreateTSTypeParameter
 * CreateTSTypeParameterDeclaration
 * CreateTSTypeParameter1
 * TSTypeParameterDeclarationSetScope
 * AstNodeSetParent
 * UpdateTSTypeParameter
 * UpdateTSTypeParameterDeclaration
 * UpdateTSTypeParameter1
 * TSTypeParameterSetConstraint
 * TSTypeParameterSetDefaultType
 * ProgramAst
 * ContextProgram
 * AstNodeTransformChildrenRecursively
 * AstNodeDumpEtsSrcConst
 * GetImpl
 * CreateConfig
 * CreateContextFromString
 * DestroyConfig
 * ETSTypeReferencePart
 * ETSTypeReferencePartName
 * IdentifierSetName
 * VariableDeclarationDeclaratorsConst
 * CreateNumberLiteral2
 * VariableDeclaratorSetInit
 * VariableDeclaratorFlag
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *g_typeParameterDeclaration = nullptr;
static es2panda_AstNode *g_letStatement = nullptr;

static std::string g_source = R"(
    let a = 10;
    type Simple<T extends number> = T;
)";
enum ENUM_OPERATOR { OPERATOR_NONE = 0, OPERATOR_CREATE, OPERATOR_UPDATE, OPERATOR_CREATE1, OPERATOR_UPDATE1 };

static ENUM_OPERATOR g_label = OPERATOR_NONE;

static void FindTSTypeParameterDeclaration(es2panda_AstNode *ast)
{
    if (g_impl->IsTSTypeParameterDeclaration(ast)) {
        g_typeParameterDeclaration = ast;
        return;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindTSTypeParameterDeclaration);
}

static void FindLet(es2panda_AstNode *ast)
{
    if (!g_impl->IsVariableDeclaration(ast)) {
        g_impl->AstNodeIterateConst(g_ctx, ast, FindLet);
        return;
    }

    g_letStatement = ast;
}

/*
 * Test variable declarator CAPIS besides create and update
 */
static bool CheckEx(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(context, ast, FindLet);
    if (!g_letStatement) {
        std::cerr << "Fail to find let statement." << std::endl;
        return false;
    }
    size_t returnLen = 0;
    es2panda_AstNode **declarators = g_impl->VariableDeclarationDeclaratorsConst(context, g_letStatement, &returnLen);
    es2panda_AstNode *declarator = declarators[0];
    double newNum = 20;
    es2panda_AstNode *newInit = g_impl->CreateNumberLiteral2(context, newNum);
    g_impl->VariableDeclaratorSetInit(context, declarator, newInit);
    std::string res(g_impl->AstNodeDumpEtsSrcConst(context, ast));
    if (res.find("let a = 20") == std::string::npos) {
        std::cerr << "Fail to update variable declarator." << std::endl;
        return false;
    }

    Es2pandaVariableDeclaratorFlag flag = g_impl->VariableDeclaratorFlag(context, declarator);
    if (flag != Es2pandaVariableDeclaratorFlag::VARIABLE_DECLARATOR_FLAG_LET) {
        std::cerr << "Fail to get variable declarator flag." << std::endl;
        return false;
    }

    return true;
}

/*
 * Test TSTypeParameter CAPIs besides create and update
 */
static bool Check(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    if (!CheckEx(context, ast)) {
        std::cerr << "CheckEx failed!" << std::endl;
        return false;
    }
    if (g_typeParameterDeclaration == nullptr) {
        std::cerr << "g_typeParameterDeclaration not found!" << std::endl;
        return false;
    }
    size_t paramsLen;
    es2panda_AstNode **paramsConst =
        g_impl->TSTypeParameterDeclarationParamsConst(context, g_typeParameterDeclaration, &paramsLen);
    if (paramsConst == nullptr) {
        std::cerr << "TSTypeParameterDeclarationParamsConst returned nullptr!" << std::endl;
        return false;
    }
    if (paramsLen == 0) {
        std::cerr << "No parameters found in TSTypeParameterDeclaration!" << std::endl;
        return false;
    }
    es2panda_AstNode *param = paramsConst[0];
    const es2panda_AstNode *nameConst = g_impl->TSTypeParameterNameConst(context, param);
    es2panda_AstNode *name = g_impl->TSTypeParameterName(context, param);
    if (nameConst != name) {
        std::cerr << "TSTypeParameterNameConst and TSTypeParameterName not equal!" << std::endl;
        return false;
    }
    const es2panda_AstNode *constraintConst = g_impl->TSTypeParameterConstraintConst(context, param);
    es2panda_AstNode *constraint = g_impl->TSTypeParameterConstraint(context, param);
    if (constraintConst != constraint) {
        std::cerr << "TSTypeParameterConstraintConst and TSTypeParameterConstraint not equal!" << std::endl;
        return false;
    }
    es2panda_AstNode *defaultType = g_impl->TSTypeParameterDefaultTypeConst(context, param);
    if (defaultType != nullptr) {
        std::cerr << "TSTypeParameterDefaultTypeConst should return nullptr!" << std::endl;
        return false;
    }
    size_t requiredParams = g_impl->TSTypeParameterDeclarationRequiredParamsConst(context, g_typeParameterDeclaration);
    if (requiredParams != 1) {
        std::cerr << "TSTypeParameterDeclarationRequiredParamsConst returned unexpected value!" << std::endl;
        return false;
    }
    return true;
}

static es2panda_AstNode *TransformCreate(es2panda_AstNode *ast)
{
    size_t returnTypeLen = 0;
    es2panda_AstNode **oldParams = g_impl->TSTypeParameterDeclarationParamsConst(g_ctx, ast, &returnTypeLen);
    if (!oldParams) {
        std::cerr << "TSTypeParameterDeclarationParamsConst returned nullptr!" << std::endl;
        return ast;
    }
    es2panda_AstNode *newNameT = g_impl->TSTypeParameterName(g_ctx, oldParams[0]);
    es2panda_AstNode *constraint = g_impl->TSTypeParameterConstraint(g_ctx, oldParams[0]);
    es2panda_AstNode *part = g_impl->ETSTypeReferencePart(g_ctx, constraint);
    es2panda_AstNode *partName = g_impl->ETSTypeReferencePartName(g_ctx, part);
    es2panda_AstNode *defaultType = nullptr;
    g_impl->IdentifierSetName(g_ctx, partName, const_cast<char *>("string"));

    es2panda_AstNode *newTypeParameterU = nullptr;
    if (g_label == OPERATOR_CREATE) {
        newTypeParameterU = g_impl->CreateTSTypeParameter(g_ctx, newNameT, constraint, defaultType);
    } else {
        newTypeParameterU =
            g_impl->CreateTSTypeParameter1(g_ctx, newNameT, constraint, defaultType, MODIFIER_FLAGS_NONE);
    }
    es2panda_AstNode *params[] = { newTypeParameterU };
    size_t paramsLen = 1;
    es2panda_AstNode *newTypeParameterDeclaration =
        g_impl->CreateTSTypeParameterDeclaration(g_ctx, params, paramsLen, paramsLen);
    g_impl->TSTypeParameterDeclarationSetScope(g_ctx, newTypeParameterDeclaration, nullptr);

    g_impl->AstNodeSetParent(g_ctx, newNameT, newTypeParameterU);
    g_impl->AstNodeSetParent(g_ctx, newTypeParameterU, newTypeParameterDeclaration);
    return ast;
}

static es2panda_AstNode *TransformUpdate(es2panda_AstNode *ast)
{
    size_t returnTypeLen = 0;
    es2panda_AstNode **oldParams = g_impl->TSTypeParameterDeclarationParamsConst(g_ctx, ast, &returnTypeLen);
    if (!oldParams) {
        std::cerr << "TSTypeParameterDeclarationParamsConst returned nullptr!" << std::endl;
        return ast;
    }
    es2panda_AstNode *newNameT = g_impl->TSTypeParameterName(g_ctx, oldParams[0]);
    es2panda_AstNode *constraint = g_impl->TSTypeParameterConstraint(g_ctx, oldParams[0]);
    es2panda_AstNode *part = g_impl->ETSTypeReferencePart(g_ctx, constraint);
    es2panda_AstNode *partName = g_impl->ETSTypeReferencePartName(g_ctx, part);
    g_impl->IdentifierSetName(g_ctx, partName, const_cast<char *>("number"));
    es2panda_AstNode *newTypeParameterV = nullptr;
    if (g_label == OPERATOR_UPDATE) {
        newTypeParameterV = g_impl->UpdateTSTypeParameter(g_ctx, ast, newNameT, constraint, nullptr);
    } else {
        newTypeParameterV =
            g_impl->UpdateTSTypeParameter1(g_ctx, ast, newNameT, constraint, nullptr, MODIFIER_FLAGS_NONE);
    }
    es2panda_AstNode *params[] = { newTypeParameterV };
    size_t paramsLen = 1;
    es2panda_AstNode *newTypeParameterDeclaration =
        g_impl->UpdateTSTypeParameterDeclaration(g_ctx, ast, params, paramsLen, paramsLen);
    g_impl->TSTypeParameterDeclarationSetScope(g_ctx, newTypeParameterDeclaration, nullptr);

    g_impl->TSTypeParameterSetConstraint(g_ctx, newTypeParameterV, constraint);
    es2panda_AstNode *defaultTypeTrue = nullptr;
    g_impl->TSTypeParameterSetDefaultType(g_ctx, newTypeParameterV, defaultTypeTrue);

    g_impl->AstNodeSetParent(g_ctx, newNameT, newTypeParameterV);
    g_impl->AstNodeSetParent(g_ctx, newTypeParameterV, newTypeParameterDeclaration);
    return ast;
}


es2panda_AstNode *Transform(es2panda_AstNode *ast)
{
    if (g_impl->IsTSTypeParameterDeclaration(ast)) {
        if (g_label == OPERATOR_CREATE || g_label == OPERATOR_CREATE1) {
            return TransformCreate(ast);
        } else if (g_label == OPERATOR_UPDATE || g_label == OPERATOR_UPDATE1) {
            return TransformUpdate(ast);
        }
    }

    return ast;
}

/*
 * test create TSTypeParameter
 * "type Simple<T extends number> = T;"
 * is changed to "type Simple<T extends string> = T;"
 */
static bool CreateTSTypeParameterHandle(es2panda_AstNode *ast)
{
    g_label = OPERATOR_CREATE;
    auto program = g_impl->ProgramAst(g_ctx, g_impl->ContextProgram(g_ctx));
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, program, Transform, const_cast<char *>("transform"));
    std::string expectedStr("type Simple<T extends string>");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(g_ctx, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cout << "Fail to create TSTypeParameter." << std::endl;
        return false;
    }
    return true;
}

/*
 * update TSTypeParameter
 * "type Simple<T extends string> = T;"
 * is changed to "type Simple<V extends number> = V;"
 */
static bool UpdateTSTypeParameterHandle(es2panda_AstNode *ast)
{
    if (!g_typeParameterDeclaration) {
        std::cerr << "g_typeParameterDeclaration not found!" << std::endl;
        return false;
    }
    g_label = OPERATOR_UPDATE;
    auto program = g_impl->ProgramAst(g_ctx, g_impl->ContextProgram(g_ctx));
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, program, Transform, const_cast<char *>("transform"));
    std::string expectedStr("type Simple<T extends number>");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(g_ctx, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cout << "Fail to update TSTypeParameter." << std::endl;
        return false;
    }
    g_label = OPERATOR_NONE;
    return true;
}

static bool CreateTSTypeParameterHandle1(es2panda_AstNode *ast)
{
    g_label = OPERATOR_CREATE1;
    auto program = g_impl->ProgramAst(g_ctx, g_impl->ContextProgram(g_ctx));
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, program, Transform, const_cast<char *>("transform"));
    std::string expectedStr("type Simple<T extends string>");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(g_ctx, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cout << "Fail to create TSTypeParameter." << std::endl;
        return false;
    }
    return true;
}

/*
 * update TSTypeParameter
 * "type Simple<T extends string> = T;"
 * is changed to "type Simple<V extends number> = V;"
 */
static bool UpdateTSTypeParameterHandle1(es2panda_AstNode *ast)
{
    if (!g_typeParameterDeclaration) {
        std::cerr << "g_typeParameterDeclaration not found!" << std::endl;
        return false;
    }
    g_label = OPERATOR_UPDATE1;
    auto program = g_impl->ProgramAst(g_ctx, g_impl->ContextProgram(g_ctx));
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, program, Transform, const_cast<char *>("transform"));
    std::string expectedStr("type Simple<T extends number>");
    std::string res(g_impl->AstNodeDumpEtsSrcConst(g_ctx, ast));
    if (res.find(expectedStr) == std::string::npos) {
        std::cout << "Fail to update TSTypeParameter." << std::endl;
        return false;
    }
    g_label = OPERATOR_NONE;
    return true;
}

static bool TSTypeParameterHandler(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(g_ctx, ast, FindTSTypeParameterDeclaration);
    if (!g_typeParameterDeclaration) {
        std::cerr << "g_typeParameterDeclaration not found!" << std::endl;
        return false;
    }
    if (!Check(context, ast)) {
        return false;
    }
    if (!CreateTSTypeParameterHandle(ast)) {
        return false;
    }
    if (!UpdateTSTypeParameterHandle(ast)) {
        return false;
    }
    if (!CreateTSTypeParameterHandle1(ast)) {
        return false;
    }
    if (!UpdateTSTypeParameterHandle1(ast)) {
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, TSTypeParameterHandler);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND
