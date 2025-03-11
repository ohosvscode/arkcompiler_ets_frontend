/**
 * Copyright (c) 2021-2023 Huawei Device Co., Ltd.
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

#include "create_type_help_items.h"
#include "utils/arena_containers.h"

namespace {
// Temel kind'lar
SymbolDisplayPart CreatePunctuation(std::string punc) {
    return SymbolDisplayPart(std::move(punc), "punctuation");
}

SymbolDisplayPart CreateKeyword(std::string keyword) {
    return SymbolDisplayPart(std::move(keyword), "keyword");
}

SymbolDisplayPart CreateClassName(std::string name) {
    return SymbolDisplayPart(std::move(name), "className");
}

SymbolDisplayPart CreateStructName(std::string name) {
    return SymbolDisplayPart(std::move(name), "structName");
}

SymbolDisplayPart CreateEnumName(std::string name) {
    return SymbolDisplayPart(std::move(name), "enumName");
}

SymbolDisplayPart CreateAnnotationName(std::string name) {
    return SymbolDisplayPart(std::move(name), "annotationName");
}

SymbolDisplayPart CreateStateName(std::string name) {
    return SymbolDisplayPart(std::move(name), "stateName");
}

SymbolDisplayPart CreateTypeName(std::string type) {
    return SymbolDisplayPart(std::move(type), "type");
}

SymbolDisplayPart CreateText(std::string text) {
    return SymbolDisplayPart(std::move(text), "text");
}

SymbolDisplayPart CreateSpace() {
    return SymbolDisplayPart(" ", "space");
}
}

namespace ark::es2panda::lsp {

using Type = checker::Type;

SignatureHelpItems CreateTypeHelpItems(
    ArenaAllocator* allocator,
    ir::AstNode* node,
    size_t argumentCount,
    lexer::SourcePosition applicableSpan,
    ir::Expression* invocation,
    size_t argumentIndex,
    es2panda_Context *sourceFile[[maybe_unused]],
    checker::ETSChecker* checker[[maybe_unused]])
{
    ArenaVector<Type*> result(allocator->Adapter());
    auto typeParams = GetLocalTypeParametersOfClassOrInterfaceOrTypeAlias(node, allocator);
    if (!typeParams.empty()) {
        for (auto* param : typeParams) {
            result.push_back(param);
        }
    }

    SignatureHelpItems items(allocator);
    items.items.push_back(GetTypeHelpItem(&result, GetEnclosingDeclarationFromInvocation(invocation), allocator));

    items.applicableSpan.start = applicableSpan.index;
    items.applicableSpan.line = applicableSpan.line;
    items.selectedItemIndex = 0;
    items.argumentIndex = argumentIndex;
    items.argumentCount = argumentCount;

    return items;
}

ArenaVector<Type*> GetLocalTypeParametersOfClassOrInterfaceOrTypeAlias(ir::AstNode* node, ArenaAllocator* allocator)
{
    ArenaVector<Type*> result(allocator->Adapter());

    if (node->IsTSInterfaceDeclaration() ||
        node->IsClassDefinition() ||
        node->IsClassExpression() ||
        node->IsTSTypeAliasDeclaration()) {

        auto typeParams = GetEffectiveTypeParameterDeclarations(node, allocator, nullptr);
        for (auto* param : typeParams) {
            result.push_back(param);
        }
    }

    return result;
}

ArenaVector<Type*> GetEffectiveTypeParameterDeclarations(ir::AstNode* node, ArenaAllocator* allocator, checker::ETSChecker* checker[[maybe_unused]])
{
    ArenaVector<Type*> result(allocator->Adapter());

    ir::TSTypeParameterDeclaration *typeParams = nullptr;
    if (auto* classNode = node->AsClassDefinition()) {
        typeParams = classNode->TypeParams();
    } else if (auto* interfaceNode = node->AsTSInterfaceDeclaration()) {
        typeParams = interfaceNode->TypeParams();
    } else if (auto* typeAliasNode = node->AsTSTypeAliasDeclaration()) {
        typeParams = typeAliasNode->TypeParams();
    }

    if (typeParams) {
        for (auto* param : typeParams->Params()) {
            result.push_back(reinterpret_cast<Type*>(param));
        }
    }
    return result;
}

SignatureHelpItem GetTypeHelpItem(
    ArenaVector<Type*>* typeParameters,
    ir::AstNode* node,
    ArenaAllocator* allocator)
{
    SignatureHelpItem result(allocator);

    // Add symbol display parts (class/interface/struct/enum name)
    if (auto* classNode = node->AsClassDeclaration()) {
        result.prefixDisplayParts.push_back(CreateClassName(classNode->AsNamedType()->Name()->ToString()));
    } else if (auto* interfaceNode = node->AsTSInterfaceDeclaration()) {
        result.prefixDisplayParts.push_back(CreateClassName(interfaceNode->Id()->ToString()));
    } else if (auto* structNode = node->AsETSStructDeclaration()) {
        result.prefixDisplayParts.push_back(CreateStructName(structNode->Id()->ToString()));
    } else if (auto* enumNode = node->AsTSEnumDeclaration()) {
        result.prefixDisplayParts.push_back(CreateEnumName(enumNode->Id()->ToString()));
    }

    result.prefixDisplayParts.push_back(CreatePunctuation("<"));

    bool isFirst = true;
    for (auto* typeParam : *typeParameters) {
        if (!isFirst) {
            result.separatorDisplayParts.push_back(CreatePunctuation(", "));
        }

        SignatureHelpParameter signatureHelpParameter(allocator);
        auto* typeParamNode = reinterpret_cast<ir::TSTypeParameter*>(typeParam);

        signatureHelpParameter.name = typeParamNode->Name()->ToString();

        // Add constraint if exists (e.g., "T extends string")
        if (auto* constraint = typeParamNode->Constraint()) {
            signatureHelpParameter.displayParts.push_back(CreateTypeName(signatureHelpParameter.name));
            signatureHelpParameter.displayParts.push_back(CreateKeyword(" extends "));
            signatureHelpParameter.displayParts.push_back(CreateTypeName(constraint->ToString()));
        } else {
            signatureHelpParameter.displayParts.push_back(CreateTypeName(signatureHelpParameter.name));
        }

        // Add documentation if exists
        if (auto* doc = typeParamNode->) {
            signatureHelpParameter.documentation.push_back({doc->ToString(), "text"});
        }

        result.parameters.push_back(signatureHelpParameter);
        isFirst = false;
    }

    // Add suffix ">" for type parameters
    result.suffixDisplayParts.push_back(CreatePunctuation(">"));

    return result;
}


ir::AstNode* GetEnclosingDeclarationFromInvocation(const Invocation& invocation) {
    return std::visit(overloaded {
        [](const CallInvocation& call) -> ir::AstNode* {
            return call.callExpressionNode;
        },
        [](const TypeArgsInvocation& typeArgs) -> ir::AstNode* {
            return typeArgs.identifierNode;
        },
        [](const ContextualInvocation& contextual) -> ir::AstNode* {
            return contextual.node;
        }
    }, invocation);
}

} // namespace ark::es2panda::lsp
