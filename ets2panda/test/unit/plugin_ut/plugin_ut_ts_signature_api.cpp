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
 * Covered C API List:
 * TSIndexSignatureReadonlyConst
 * TSMethodSignatureComputedConst
 * TSMethodSignatureOptionalConst
 * TSModuleDeclarationGlobalConst
 * TSPropertySignatureComputedConst
 * TSPropertySignatureOptionalConst
 * TSPropertySignatureReadonlyConst
 * ValidationInfoFailConst
 * AstNodeIterateConst
 * AstNodeTransformChildrenRecursively
 * AstNodeDumpEtsSrcConst
 * CreateConfig
 * CreateContextFromString
 * DestroyConfig
 * TryStatementFinallyBlockConst
 * BlockStatementStatements
 * AstNodeClone
 * AllocMemory
 * CreateBlockStatement
 * BlockStatementSetStatements
 * AstNodeSetParent
 * TryStatementSetFinallyCanCompleteNormally
 * TryStatementBlockConst
 * TryStatementCatchClausesConst
 * CreateTryStatement
 * ProgramAst
 * ContextProgram
 * AstNodeDumpJSONConst
 * AstNodeDumpEtsSrcConst
 */

static es2panda_Impl *g_impl = nullptr;
static es2panda_Context *g_ctx = nullptr;
static es2panda_AstNode *g_tryStatement = nullptr;
static es2panda_AstNode *g_indexSignature = nullptr;
static es2panda_AstNode *g_methodSignature = nullptr;
static es2panda_AstNode *g_moduleDeclaration = nullptr;
static es2panda_AstNode *g_propertySignature = nullptr;
static es2panda_ValidationInfo *g_validationInfo = nullptr;
const static std::string g_source = R"(
 try {
 } catch (e) {
 } finally {
     console.log('Finally block executed');
 }
 interface SimpleInterface {
     index: string;
     method(): void;
 }
 class SimpleClass {
     prop: string = '';
     constructor() {
     }
 }
 )";

const static std::string CreatedPattern = R"(
  console.log("Finally block executed");
  console.log("Finally block executed");
)";

const static std::string UpdatedPattern = R"(
  console.log("Finally block executed");
  console.log("Finally block executed");
  console.log("Finally block executed");
)";

enum ENUM_OPERATOR { OPERATOR_NONE = 0, OPERATOR_CREATE, OPERATOR_UPDATE };

static ENUM_OPERATOR g_label = OPERATOR_NONE;
static void FindNodes(es2panda_AstNode *ast)
{
    if (g_impl->IsTryStatement(ast)) {
        g_tryStatement = ast;
    } else if (g_impl->IsTSIndexSignature(ast)) {
        g_indexSignature = ast;
    } else if (g_impl->IsTSMethodSignature(ast)) {
        g_methodSignature = ast;
    } else if (g_impl->IsTSModuleDeclaration(ast) && g_impl->TSModuleDeclarationGlobalConst(g_ctx, ast)) {
        g_moduleDeclaration = ast;
    } else if (g_impl->IsTSPropertySignature(ast)) {
        g_propertySignature = ast;
    }
    g_impl->AstNodeIterateConst(g_ctx, ast, FindNodes);
}

/*
 * Test the CAPIs besides create and update
 */
static bool Check(es2panda_Context *context, [[maybe_unused]] es2panda_AstNode *ast)
{
    if (g_indexSignature) {
        bool indexSignatureReadonly = g_impl->TSIndexSignatureReadonlyConst(context, g_indexSignature);
        if (!indexSignatureReadonly) {
            std::cerr << "TSIndexSignatureReadonlyConst returned false for a readonly index signature!" << std::endl;
            return false;
        }
    }

    if (g_methodSignature) {
        bool methodSignatureComputed = g_impl->TSMethodSignatureComputedConst(context, g_methodSignature);
        bool methodSignatureOptional = g_impl->TSMethodSignatureOptionalConst(context, g_methodSignature);
        if (!methodSignatureComputed) {
            std::cerr << "TSMethodSignatureComputedConst returned false for a computed method signature!" << std::endl;
            return false;
        }
        if (!methodSignatureOptional) {
            std::cerr << "TSMethodSignatureOptionalConst returned false for an optional method signature!" << std::endl;
            return false;
        }
    }

    if (g_propertySignature) {
        bool propertySignatureComputed = g_impl->TSPropertySignatureComputedConst(context, g_propertySignature);
        bool propertySignatureOptional = g_impl->TSPropertySignatureOptionalConst(context, g_propertySignature);
        bool propertySignatureReadonly = g_impl->TSPropertySignatureReadonlyConst(context, g_propertySignature);
        if (!propertySignatureComputed) {
            std::cerr << "TSPropertySignatureComputedConst returned false for a computed property signature!"
                      << std::endl;
            return false;
        }
        if (!propertySignatureOptional) {
            std::cerr << "TSPropertySignatureOptionalConst returned false for an optional property signature!"
                      << std::endl;
            return false;
        }
        if (!propertySignatureReadonly) {
            std::cerr << "TSPropertySignatureReadonlyConst returned false for a readonly property signature!"
                      << std::endl;
            return false;
        }
    }

    if (g_validationInfo) {
        bool validationInfoFail = g_impl->ValidationInfoFailConst(context, g_validationInfo);
        if (validationInfoFail) {
            std::cerr << "ValidationInfoFailConst returned true!" << std::endl;
            return false;
        }
    }

    return true;
}

es2panda_AstNode *AppendFinallyBlock(es2panda_AstNode *ast)
{
    es2panda_AstNode *finallyBlock = g_impl->TryStatementFinallyBlockConst(g_ctx, ast);
    size_t returnTypeLen = 0;
    es2panda_AstNode **fBlockStmtList = g_impl->BlockStatementStatements(g_ctx, finallyBlock, &returnTypeLen);
    if (!fBlockStmtList) {
        std::cerr << "Failed to get finally block statements!" << std::endl;
        return nullptr;
    }
    es2panda_AstNode *newFBlockStmt = g_impl->AstNodeClone(g_ctx, fBlockStmtList[0], finallyBlock);
    size_t totalBlockSize = returnTypeLen + 1;
    es2panda_AstNode **statementList =
        static_cast<es2panda_AstNode **>(g_impl->AllocMemory(g_ctx, totalBlockSize, sizeof(es2panda_AstNode *)));
    if (!statementList) {
        std::cerr << "Failed to allocate memory!" << std::endl;
        return nullptr;
    }
    for (size_t i = 0; i < returnTypeLen; i++) {
        statementList[i] = fBlockStmtList[i];
    }
    statementList[returnTypeLen] = newFBlockStmt;
    es2panda_AstNode *newFinallyBlock = g_impl->CreateBlockStatement(g_ctx, statementList, totalBlockSize);
    g_impl->BlockStatementSetStatements(g_ctx, newFinallyBlock, statementList, totalBlockSize);
    for (size_t i = 0; i < totalBlockSize; i++) {
        g_impl->AstNodeSetParent(g_ctx, statementList[i], newFinallyBlock);
    }
    g_impl->TryStatementSetFinallyCanCompleteNormally(g_ctx, ast, true);
    return newFinallyBlock;
}

/*
 * Transform function to create or update finally block
 */
es2panda_AstNode *Transform(es2panda_AstNode *ast)
{
    if (g_impl->IsTryStatement(ast)) {
        if (g_label == OPERATOR_CREATE) {
            es2panda_AstNode *newFinallyBlock = AppendFinallyBlock(ast);
            if (!newFinallyBlock) {
                std::cerr << "Failed to create new finally block!" << std::endl;
                return ast;
            }
            es2panda_AstNode *tryBlock = g_impl->TryStatementBlockConst(g_ctx, ast);
            size_t catchClausesLen = 0;
            es2panda_AstNode **catchClauses = g_impl->TryStatementCatchClausesConst(g_ctx, ast, &catchClausesLen);
            es2panda_AstNode *newTryStatement = g_impl->CreateTryStatement(
                g_ctx, tryBlock, catchClauses, catchClausesLen, newFinallyBlock, nullptr, 0, nullptr, 0);
            g_impl->AstNodeSetParent(g_ctx, tryBlock, newTryStatement);
            for (size_t i = 0; i < catchClausesLen; ++i) {
                g_impl->AstNodeSetParent(g_ctx, catchClauses[i], newTryStatement);
            }
            g_impl->AstNodeSetParent(g_ctx, newFinallyBlock, newTryStatement);
            return newTryStatement;
        } else if (g_label == OPERATOR_UPDATE) {
            es2panda_AstNode *newFinallyBlock = AppendFinallyBlock(ast);
            if (!newFinallyBlock) {
                std::cerr << "Failed to update new finally block!" << std::endl;
                return ast;
            }
            es2panda_AstNode *tryBlock = g_impl->TryStatementBlockConst(g_ctx, ast);
            size_t catchClausesLen = 0;
            es2panda_AstNode **catchClauses = g_impl->TryStatementCatchClausesConst(g_ctx, ast, &catchClausesLen);
            es2panda_AstNode *newTryStatement = g_impl->CreateTryStatement(
                g_ctx, tryBlock, catchClauses, catchClausesLen, newFinallyBlock, nullptr, 0, nullptr, 0);
            g_impl->AstNodeSetParent(g_ctx, tryBlock, newTryStatement);
            for (size_t i = 0; i < catchClausesLen; ++i) {
                g_impl->AstNodeSetParent(g_ctx, catchClauses[i], newTryStatement);
            }
            g_impl->AstNodeSetParent(g_ctx, newFinallyBlock, newTryStatement);
            return newTryStatement;
        }
    }
    return ast;
}

/*
 * test create operation
 * add finally block to original statement
 */
static bool CreateHandle(es2panda_AstNode *ast)
{
    g_label = OPERATOR_CREATE;
    auto program = g_impl->ProgramAst(g_ctx, g_impl->ContextProgram(g_ctx));
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, program, Transform, const_cast<char *>("transform"));
    std::string res(g_impl->AstNodeDumpEtsSrcConst(g_ctx, ast));
    std::cout << "Created finally block content: " << res << std::endl;
    if (res.find(CreatedPattern) == std::string::npos) {
        std::cerr << "Fail to create operation." << std::endl;
        return false;
    }
    return true;
}

/*
 * update operation
 * update finally block content
 */

static bool UpdateHandle(es2panda_AstNode *ast)
{
    if (!g_tryStatement) {
        std::cerr << "g_tryStatement not found!" << std::endl;
        return false;
    }
    g_label = OPERATOR_UPDATE;
    auto program = g_impl->ProgramAst(g_ctx, g_impl->ContextProgram(g_ctx));
    g_impl->AstNodeTransformChildrenRecursively(g_ctx, program, Transform, const_cast<char *>("transform"));
    std::string res(g_impl->AstNodeDumpEtsSrcConst(g_ctx, ast));
    std::cout << "Created finally block content: " << res << std::endl;
    if (res.find(UpdatedPattern) == std::string::npos) {
        std::cerr << "Fail to update operation." << std::endl;
        return false;
    }
    g_label = OPERATOR_NONE;
    return true;
}

static bool NodeHandler(es2panda_Context *context, es2panda_AstNode *ast)
{
    g_impl->AstNodeIterateConst(g_ctx, ast, FindNodes);
    if (!g_tryStatement) {
        std::cerr << "g_tryStatement not found!" << std::endl;
        return false;
    }
    if (!Check(context, ast)) {
        return false;
    }
    if (!CreateHandle(ast)) {
        return false;
    }
    if (!UpdateHandle(ast)) {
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

    int retCode = Test(g_ctx, g_impl, ES2PANDA_STATE_PARSED, NodeHandler);
    if (retCode != 0) {
        g_impl->DestroyConfig(config);
        return retCode;
    }

    g_impl->DestroyConfig(config);

    return 0;
}
// NOLINTEND