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

#include <memory>

#include "core.h"
#include "scanner.h"
#include "utilities.h"

#ifndef INLAYHINTS_H
#define INLAYHINTS_H

namespace InlayHint {

    using NodeId = uint64_t;  // Unique ID for the node

    bool isHintableDeclaration(const ir::Expression *node)
    bool isHintableLiteral(ir::AstNode *node);
    bool isUndefined(std::string name);
    bool leadingCommentsContainsParameterName(ir::AstNode *node, std::string name);
    std::regex leadingParameterNameCommentRegexFactory(const std::string& name);
    void visitVariableLikeDeclaration(ir::VariableDeclaration decl);
    void addEnumMemberValueHints(std::string text,int position);
    void visitEnumMember(ir::TSEnumMember member);
    std::string truncation(std::string text,int maxLength);
    void addTypeHints(std::string text,int position);
    void addParameterHints(std::string text,int position,bool isFirstVariadicArgument);
    void visitor(ir::AstNode *node);
    bool shouldShowParameterNameHints(UserPreferences preferences);
    void visitFunctionDeclarationLikeForReturnType(const ir::Expression *decl);
    bool shouldShowLiteralParameterNameHintsOnly(UserPreferences preferences);
    void visitCallOrNewExpression(checker::Type *expr);
    bool identifierOrAccessExpressionPostfixMatchesParameterName(const ir::Expression *expr, std::string parameterName);

}
#endif //INLAYHINTS_H
