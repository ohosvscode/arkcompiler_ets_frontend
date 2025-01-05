/**
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "internal_api.h"
#include "public/public.h"

namespace ark::es2panda::lsp {

ir::AstNode *GetTouchingToken(es2panda_Context *context, size_t pos, bool flagFindFirstMatch)
{
    auto ctx = reinterpret_cast<public_lib::Context *>(context);
    auto ast = reinterpret_cast<ir::AstNode *>(ctx->parserProgram->Ast());
    auto checkFunc = [&pos](ir::AstNode *node) { return pos >= node->Start().index && pos < node->End().index; };
    auto found = ast->FindChild(checkFunc);
    while (found != nullptr && !flagFindFirstMatch) {
        auto *nestedFound = found->FindChild(checkFunc);
        if (nestedFound == nullptr) {
            break;
        }
        found = nestedFound;
    }
    return found;
}

bool isIncludedToken(const ir::AstNode *node)
{
    auto type = node->Type();
    static const std::unordered_set<ir::AstNodeType> includedTokenTypes = {
        ir::AstNodeType::IDENTIFIER,
        ir::AstNodeType::METHOD_DEFINITION,
        ir::AstNodeType::ETS_NEW_CLASS_INSTANCE_EXPRESSION,
        ir::AstNodeType::CLASS_DECLARATION,
        ir::AstNodeType::ETS_TUPLE,
        ir::AstNodeType::STRING_LITERAL,
        ir::AstNodeType::NUMBER_LITERAL,
        ir::AstNodeType::TEMPLATE_LITERAL,
        ir::AstNodeType::TEMPLATE_ELEMENT,
    };

    if (includedTokenTypes.find(type) != includedTokenTypes.end()) {
        return true;
    }

    return false;
}

ir::AstNode *getTokenForQuickInfo(es2panda_Context *context, size_t position)
{
    auto node = GetTouchingToken(context, position, false);

    if (node == nullptr) {
        return nullptr;
    }

    if (!isIncludedToken(node)) {
        return nullptr;
    }

    return node;
}

bool isObjectLiteralElement(ir::AstNode *node)
{
    auto type = node->Type();
    static const std::unordered_set<ir::AstNodeType> includedObjectLiteralElementTypes = {
        ir::AstNodeType::PROPERTY,
    };
    if (includedObjectLiteralElementTypes.find(type) != includedObjectLiteralElementTypes.end()) {
        return true;
    }
    return false;
}

ir::AstNode *getContainingObjectLiteralNode(ir::AstNode *node)
{
    auto type = node->Type();

    if (type == ir::AstNodeType::STRING_LITERAL || type == ir::AstNodeType::NUMBER_LITERAL ||
        type == ir::AstNodeType::TEMPLATE_LITERAL || type == ir::AstNodeType::IDENTIFIER) {
        if (isObjectLiteralElement(node->Parent())) {
            return node->Parent();
        }
    } else if (type == ir::AstNodeType::TEMPLATE_ELEMENT) {
        if (isObjectLiteralElement(node->Parent()->Parent())) {
            return node->Parent()->Parent();
        }
    }
    return nullptr;
}

ir::AstNode *getContextualTypeNode(ir::AstNode *node)
{
    if (node->Type() == ir::AstNodeType::OBJECT_EXPRESSION) {
        if (node->Parent()->Type() == ir::AstNodeType::CLASS_PROPERTY) {
            auto propertyObj = node->Parent()->AsClassElement();
            auto type = propertyObj->TsType();
            auto contextualTypeNode = type->Variable()->Declaration()->Node();
            return contextualTypeNode;
        }
        if (node->Parent()->Type() == ir::AstNodeType::ASSIGNMENT_EXPRESSION) {
            auto propertyObj = node->Parent()->AsAssignmentExpression();
            auto type = propertyObj->TsType();
            auto contextualTypeNode = type->Variable()->Declaration()->Node();
            return contextualTypeNode;
        }
    }
    return nullptr;
}

ir::AstNode *getPropertyNodeFromContextualType(ir::AstNode *node, ir::AstNode *contextualTypeNode)
{
    auto type = contextualTypeNode->Type();
    auto property = node->AsProperty()->Key();
    ark::es2panda::util::StringView propertyName;
    if (property->Type() == ir::AstNodeType::STRING_LITERAL) {
        propertyName = property->AsStringLiteral()->Str();
    } else if (property->Type() == ir::AstNodeType::IDENTIFIER) {
        propertyName = property->AsIdentifier()->Name();
    }
    if (type == ir::AstNodeType::CLASS_DEFINITION) {
        auto def = contextualTypeNode->AsClassDefinition();
        auto bodies = def->Body();
        for (auto it : bodies) {
            auto methodDef = it->AsMethodDefinition();
            auto name = methodDef->Key()->AsIdentifier()->Name();
            if (name == propertyName) {
                return it;
            }
        }
    }
    if (type == ir::AstNodeType::TS_INTERFACE_DECLARATION) {
        auto def = contextualTypeNode->AsTSInterfaceDeclaration();
        auto bodies = def->Body()->Body();
        for (auto it : bodies) {
            auto methodDef = it->AsMethodDefinition();
            auto name = methodDef->Key()->AsIdentifier()->Name();
            if (name == propertyName) {
                return it;
            }
        }
    }
    return node;
}
}  // namespace ark::es2panda::lsp
