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

#include "rename.h"
#include "internal_api.h"
#include "checker/types/type.h"
#include "ir/astNode.h"
#include "public/es2panda_lib.h"
#include "parser/program/program.h"
#include "public/public.h"
#include "util/helpers.h"
#include <variant>


namespace ark::es2panda::lsp {
RenameInfo getRenameInfo(es2panda_Context *context, size_t pos)
{
    auto ctx = reinterpret_cast<Context *>(context);
    auto checker = reinterpret_cast<Context *>(context)->checker->AsETSChecker();
    auto program = reinterpret_cast<Context *>(context)->parserProgram;
    auto ast = reinterpret_cast<AstNode *>(ctx->parserProgram->Ast());
    auto val = ast->Check(checker);

    auto node = getAdjustedRenameLocation(getTouchingPropertyName(context, pos, ast));
    if (nodeIsEligibleForRename(node)) {
        const renameInfo = getRenameInfoForNode(node, checker, context, program);
        if (renameInfo) {
            return renameInfo;
        }
    }
    return getRenameInfoError("You cannot rename this element");
}

RenameInfoFailure getRenameInfoError(const std::string &message)
{
    RenameInfoFailure error = {false, message};
    return error;
}

RenameInfoSuccess getRenameInfoSuccess() {} //TODO

AstNode *getTouchingPropertyName(es2panda_Context *context, size_t pos, AstNode *ast)
{
    bool flagFindFirstMatch = ast->IsProperty() || ast->IsIdentifier(); /*|| ast->isKeyword()*/;  // TODO
    return GetTouchingToken(context, pos, flagFindFirstMatch);
}

AstNode *getAdjustedRenameLocation(AstNode *ast) {}
bool nodeIsEligibleForRename(AstNode *ast) {}

RenameInfo getRenameInfoForNode(AstNode *node, ETSChecker *checker, es2panda_Context context, Program *program) // TODO Main method to implement
{
    auto symbol = 0 //TODO no need to implement, will be removed
    if(!symbol){
        if(node->IsStringLiteral()){
            auto type = getContextualTypeFromParentOrAncestorTypeNode(node, checker);
            if(type)
        }
    }
    // for the would rename part, use astnode to get declarations instead of symbol
}

TypeOrNode getContextualTypeFromParentOrAncestorTypeNode(AstNode *node, ETSChecker *checker)
{
    auto contextualType = node->Check(checker);
    if (contextualType)
        return contextualType;
    
    AstNode* ancestorTypeNode = node;
    while (ancestorTypeNode) {
        if (isValidAncestorType(ancestorTypeNode->Type())) {
            return ancestorTypeNode;  // Return the valid ancestor node
        }
        ancestorTypeNode = ancestorTypeNode->Parent();
    }
    return nullptr;
}

// Helper function to check if the type is one of the valid types. It's might be moved to another file
bool isValidAncestorType(AstNodeType type) {
    const std::array<ir::AstNodeType, 10> validTypes = { // TODO number ten might be dynamic
        AstNodeType::TS_ANY_KEYWORD, 
        AstNodeType::TS_UNKNOWN_KEYWORD, 
        AstNodeType::TS_NUMBER_KEYWORD, 
        AstNodeType::TS_BIGINT_KEYWORD, 
        AstNodeType::TS_OBJECT_KEYWORD, 
        AstNodeType::TS_BOOLEAN_KEYWORD, 
        AstNodeType::TS_STRING_KEYWORD,
        AstNodeType::TS_VOID_KEYWORD,
        AstNodeType::TS_UNDEFINED_KEYWORD,
        AstNodeType::TS_NEVER_KEYWORD
    };

    return std::find(validTypes.begin(), validTypes.end(), type) != validTypes.end();
}


}  // namespace ark::es2panda::lsp