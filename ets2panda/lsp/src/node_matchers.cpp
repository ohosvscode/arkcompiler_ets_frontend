/*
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

#include "node_matchers.h"
#include <string>
#include "public/es2panda_lib.h"
#include "public/public.h"
#include "ir/ets/etsReExportDeclaration.h"
#include "ir/statements/annotationDeclaration.h"
#include "ir/statements/annotationUsage.h"

namespace ark::es2panda::lsp {

bool MatchClassDefinition(ir::AstNode *childNode, const NodeInfo *info)
{
    return childNode->IsClassDefinition() && std::string(childNode->AsClassDefinition()->Ident()->Name()) == info->name;
}

bool MatchIdentifier(ir::AstNode *childNode, const NodeInfo *info)
{
    return childNode->IsIdentifier() && std::string(childNode->AsIdentifier()->Name()) == info->name;
}

bool MatchClassProperty(ir::AstNode *childNode, const NodeInfo *info)
{
    return childNode->IsClassProperty() && std::string(childNode->AsClassProperty()->Id()->Name()) == info->name;
}

bool MatchProperty(ir::AstNode *childNode, const NodeInfo *info)
{
    return childNode->IsProperty() && std::string(childNode->AsProperty()->Key()->AsIdentifier()->Name()) == info->name;
}

bool MatchMethodDefinition(ir::AstNode *childNode, const NodeInfo *info)
{
    return childNode->IsMethodDefinition() &&
           std::string(childNode->AsMethodDefinition()->Function()->Id()->Name()) == info->name;
}

bool MatchTSEnumDeclaration(ir::AstNode *childNode, const NodeInfo *info)
{
    return childNode->IsTSEnumDeclaration() &&
           std::string(childNode->AsTSEnumDeclaration()->Key()->Name()) == info->name;
}

bool MatchTSEnumMember(ir::AstNode *childNode, const NodeInfo *info)
{
    return childNode->IsTSEnumMember() && std::string(childNode->AsTSEnumMember()->Name()) == info->name;
}

bool MatchTSInterfaceDeclaration(ir::AstNode *childNode, const NodeInfo *info)
{
    return childNode->IsTSInterfaceDeclaration() &&
           std::string(childNode->AsTSInterfaceDeclaration()->Id()->Name()) == info->name;
}

bool MatchTSTypeAliasDeclaration(ir::AstNode *childNode, const NodeInfo *info)
{
    return childNode->IsTSTypeAliasDeclaration() &&
           std::string(childNode->AsTSTypeAliasDeclaration()->Id()->Name()) == info->name;
}

bool MatchExportSpecifier(ir::AstNode *childNode, const NodeInfo *info)
{
    if (!childNode->IsETSReExportDeclaration()) {
        return false;
    }
    auto specifiers = childNode->AsETSReExportDeclaration()->GetETSImportDeclarations()->Specifiers();
    if (specifiers.empty()) {
        return false;
    }
    for (auto *importSpecifier : specifiers) {
        if (importSpecifier->IsImportSpecifier() &&
            importSpecifier->AsImportSpecifier()->Local()->Name().Mutf8() == info->name) {
            return true;
        }
    }
    return false;
}

bool MatchMemberExpression(ir::AstNode *childNode, const NodeInfo *info)
{
    return childNode->IsMemberExpression() && childNode->AsMemberExpression()->Property()->ToString() == info->name;
}

bool MatchTSClassImplements(ir::AstNode *childNode, const NodeInfo *info)
{
    if (!childNode->IsTSClassImplements()) {
        return false;
    }
    auto dd = childNode->AsTSClassImplements()->Expr()->AsETSTypeReference()->Part();
    return std::string(dd->GetIdent()->Name()) == info->name;
}

bool MatchVariableDeclarator(ir::AstNode *childNode, const NodeInfo *info)
{
    return childNode->IsVariableDeclarator() &&
           std::string(childNode->AsVariableDeclarator()->Id()->AsIdentifier()->Name()) == info->name;
}

bool MatchVariableDeclaration(ir::AstNode *childNode, const NodeInfo *info)
{
    return childNode->IsVariableDeclaration() &&
           std::string(childNode->AsVariableDeclaration()->Declarators()[0]->Id()->AsIdentifier()->Name()) ==
               info->name;
}

bool MatchClassStaticBlock(ir::AstNode *childNode, const NodeInfo *info)
{
    if (!childNode->IsClassStaticBlock()) {
        return false;
    }
    auto parent = childNode->AsClassStaticBlock()->Parent();
    return parent->IsClassDefinition() && std::string(parent->AsClassDefinition()->Ident()->Name()) == info->name;
}

bool MatchClassDeclaration(ir::AstNode *childNode, const NodeInfo *info)
{
    return childNode->IsClassDeclaration() &&
           std::string(childNode->AsClassDeclaration()->Definition()->Ident()->Name()) == info->name;
}

bool MatchAnnotationDeclaration(ir::AstNode *childNode, const NodeInfo *info)
{
    return childNode->IsAnnotationDeclaration() &&
           std::string(childNode->AsAnnotationDeclaration()->GetBaseName()->Name()) == info->name;
}

bool MatchAnnotationUsage(ir::AstNode *childNode, const NodeInfo *info)
{
    return childNode->IsAnnotationUsage() &&
           std::string(childNode->AsAnnotationUsage()->GetBaseName()->Name()) == info->name;
}

bool MatchAwaitExpression(ir::AstNode *childNode, const NodeInfo *info)
{
    if (!childNode->IsAwaitExpression()) {
        return false;
    }
    auto awaitExpr = childNode->AsAwaitExpression();
    if (awaitExpr && awaitExpr->Argument() && awaitExpr->Argument()->IsIdentifier()) {
        auto identifier = awaitExpr->Argument()->AsIdentifier();
        return identifier && std::string(identifier->Name()) == info->name;
    }
    return false;
}

bool MatchBigIntLiteral(ir::AstNode *childNode, const NodeInfo *info)
{
    if (!childNode->IsBigIntLiteral()) {
        return false;
    }
    std::string bigIntLiteral = std::string(childNode->AsBigIntLiteral()->Str());
    if (childNode->Parent()->IsUnaryExpression()) {
        bigIntLiteral.insert(0, lexer::TokenToString(childNode->Parent()->AsUnaryExpression()->OperatorType()));
        return bigIntLiteral == info->name;
    }
    return bigIntLiteral == info->name;
}

ir::AstNode *ExtractExportSpecifierIdentifier(ir::AstNode *node, const NodeInfo *info)
{
    if (!node->IsETSReExportDeclaration()) {
        return node;
    }

    auto specifiers = node->AsETSReExportDeclaration()->GetETSImportDeclarations()->Specifiers();
    if (specifiers.empty()) {
        return node;
    }

    for (auto *importSpecifier : specifiers) {
        if (!importSpecifier->IsImportSpecifier()) {
            continue;
        }

        if (importSpecifier->AsImportSpecifier()->Local()->Name().Mutf8() == info->name) {
            return importSpecifier->AsImportSpecifier()->Local();
        }
    }

    return node;
}

ir::AstNode *ExtractTSClassImplementsIdentifier(ir::AstNode *node, const NodeInfo *info)
{
    if (!node->IsTSClassImplements()) {
        return node;
    }

    auto expr = node->AsTSClassImplements()->Expr();
    if (!expr || !expr->IsETSTypeReference()) {
        return node;
    }

    auto part = expr->AsETSTypeReference()->Part();
    if (!part || !part->GetIdent()) {
        return node;
    }

    if (std::string(part->GetIdent()->Name()) == info->name) {
        return part->GetIdent();
    }

    return node;
}

ir::AstNode *ExtractClassStaticBlockIdentifier(ir::AstNode *node, const NodeInfo *info)
{
    if (!node->IsClassStaticBlock()) {
        return node;
    }

    auto parent = node->AsClassStaticBlock()->Parent();
    if (parent == nullptr) {
        return node;
    }

    if (parent->IsClassDefinition() && std::string(parent->AsClassDefinition()->Ident()->Name()) == info->name) {
        return node->AsClassStaticBlock()->Id();
    }

    return node;
}

ir::AstNode *ExtractAwaitExpressionIdentifier(ir::AstNode *node, const NodeInfo *)
{
    if (!node->IsAwaitExpression()) {
        return node;
    }

    if (node->AsAwaitExpression()->Argument() && node->AsAwaitExpression()->Argument()->IsIdentifier()) {
        return const_cast<ir::Identifier *>(node->AsAwaitExpression()->Argument()->AsIdentifier());
    }
    return node;
}

const std::unordered_map<ir::AstNodeType, NodeExtractor> nodeExtractors = {
    {ir::AstNodeType::CLASS_DEFINITION,
     [](ir::AstNode *node, const NodeInfo *) {
         return node->IsClassDefinition() ? node->AsClassDefinition()->Ident() : node;
     }},
    {ir::AstNodeType::IDENTIFIER,
     [](ir::AstNode *node, const NodeInfo *) { return node->IsIdentifier() ? node->AsIdentifier() : node; }},
    {ir::AstNodeType::CLASS_PROPERTY,
     [](ir::AstNode *node, const NodeInfo *) {
         return node->IsClassProperty() ? node->AsClassProperty()->Id() : node;
     }},
    {ir::AstNodeType::PROPERTY,
     [](ir::AstNode *node, const NodeInfo *) {
         return node->IsProperty() ? node->AsProperty()->Key()->AsIdentifier() : node;
     }},
    {ir::AstNodeType::METHOD_DEFINITION,
     [](ir::AstNode *node, const NodeInfo *) {
         return node->IsMethodDefinition() ? node->AsMethodDefinition()->Function()->Id() : node;
     }},
    {ir::AstNodeType::TS_ENUM_DECLARATION,
     [](ir::AstNode *node, const NodeInfo *) {
         return node->IsTSEnumDeclaration() ? node->AsTSEnumDeclaration()->Key() : node;
     }},
    {ir::AstNodeType::TS_ENUM_MEMBER,
     [](ir::AstNode *node, const NodeInfo *) { return node->IsTSEnumMember() ? node->AsTSEnumMember()->Key() : node; }},
    {ir::AstNodeType::TS_INTERFACE_DECLARATION,
     [](ir::AstNode *node, const NodeInfo *) {
         return node->IsTSInterfaceDeclaration() ? node->AsTSInterfaceDeclaration()->Id() : node;
     }},
    {ir::AstNodeType::TS_TYPE_ALIAS_DECLARATION,
     [](ir::AstNode *node, const NodeInfo *) {
         return node->IsTSTypeAliasDeclaration() ? node->AsTSTypeAliasDeclaration()->Id() : node;
     }},
    {ir::AstNodeType::EXPORT_SPECIFIER,
     [](ir::AstNode *node, const NodeInfo *info) { return ExtractExportSpecifierIdentifier(node, info); }},
    {ir::AstNodeType::MEMBER_EXPRESSION,
     [](ir::AstNode *node, const NodeInfo *) {
         return node->IsMemberExpression() ? node->AsMemberExpression()->Property()->AsIdentifier() : node;
     }},
    {ir::AstNodeType::VARIABLE_DECLARATOR,
     [](ir::AstNode *node, const NodeInfo *) {
         return node->IsVariableDeclarator() ? node->AsVariableDeclarator()->Id()->AsIdentifier() : node;
     }},
    {ir::AstNodeType::TS_CLASS_IMPLEMENTS,
     [](ir::AstNode *node, const NodeInfo *info) { return ExtractTSClassImplementsIdentifier(node, info); }},
    {ir::AstNodeType::VARIABLE_DECLARATION,
     [](ir::AstNode *node, const NodeInfo *) {
         return node->IsVariableDeclaration() ? node->AsVariableDeclaration()->Declarators()[0]->Id()->AsIdentifier()
                                              : node;
     }},
    {ir::AstNodeType::CLASS_DECLARATION,
     [](ir::AstNode *node, const NodeInfo *) {
         return node->IsClassDeclaration() ? node->AsClassDeclaration()->Definition()->Ident() : node;
     }},
    {ir::AstNodeType::CLASS_STATIC_BLOCK,
     [](ir::AstNode *node, const NodeInfo *info) { return ExtractClassStaticBlockIdentifier(node, info); }},
    {ir::AstNodeType::ANNOTATION_DECLARATION,
     [](ir::AstNode *node, const NodeInfo *) {
         return node->IsAnnotationDeclaration() ? node->AsAnnotationDeclaration()->GetBaseName() : node;
     }},
    {ir::AstNodeType::ANNOTATION_USAGE,
     [](ir::AstNode *node, const NodeInfo *) {
         return node->IsAnnotationUsage() ? node->AsAnnotationUsage()->GetBaseName() : node;
     }},
    {ir::AstNodeType::AWAIT_EXPRESSION,
     [](ir::AstNode *node, const NodeInfo *info) { return ExtractAwaitExpressionIdentifier(node, info); }},
    {ir::AstNodeType::BIGINT_LITERAL,
     [](ir::AstNode *node, const NodeInfo *) { return node->IsBigIntLiteral() ? node->AsBigIntLiteral() : node; }}};
ir::AstNode *ExtractIdentifierFromNode(ir::AstNode *node, const NodeInfo *info)
{
    if (!node)
        return node;

    auto it = nodeExtractors.find(info->kind);
    if (it != nodeExtractors.end()) {
        return it->second(node, info);
    }
    return node;
}

const std::unordered_map<ir::AstNodeType, NodeMatcher> nodeMatchers = {
    {ir::AstNodeType::CLASS_DEFINITION, MatchClassDefinition},
    {ir::AstNodeType::IDENTIFIER, MatchIdentifier},
    {ir::AstNodeType::CLASS_PROPERTY, MatchClassProperty},
    {ir::AstNodeType::PROPERTY, MatchProperty},
    {ir::AstNodeType::METHOD_DEFINITION, MatchMethodDefinition},
    {ir::AstNodeType::TS_ENUM_DECLARATION, MatchTSEnumDeclaration},
    {ir::AstNodeType::TS_ENUM_MEMBER, MatchTSEnumMember},
    {ir::AstNodeType::TS_INTERFACE_DECLARATION, MatchTSInterfaceDeclaration},
    {ir::AstNodeType::TS_TYPE_ALIAS_DECLARATION, MatchTSTypeAliasDeclaration},
    {ir::AstNodeType::EXPORT_SPECIFIER, MatchExportSpecifier},
    {ir::AstNodeType::MEMBER_EXPRESSION, MatchMemberExpression},
    {ir::AstNodeType::TS_CLASS_IMPLEMENTS, MatchTSClassImplements},
    {ir::AstNodeType::VARIABLE_DECLARATOR, MatchVariableDeclarator},
    {ir::AstNodeType::VARIABLE_DECLARATION, MatchVariableDeclaration},
    {ir::AstNodeType::CLASS_DECLARATION, MatchClassDeclaration},
    {ir::AstNodeType::CLASS_STATIC_BLOCK, MatchClassStaticBlock},
    {ir::AstNodeType::ANNOTATION_DECLARATION, MatchAnnotationDeclaration},
    {ir::AstNodeType::ANNOTATION_USAGE, MatchAnnotationUsage},
    {ir::AstNodeType::AWAIT_EXPRESSION, MatchAwaitExpression},
    {ir::AstNodeType::BIGINT_LITERAL, MatchBigIntLiteral}};
}  // namespace ark::es2panda::lsp