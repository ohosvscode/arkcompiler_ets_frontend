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

#include "completions_details.h"
#include "internal_api.h"
#include "compiler/lowering/util.h"
#include "ir/astNode.h"
#include "public/public.h"
#include <algorithm>
#include <cstddef>
#include <string>
#include "generated/tokenType.h"
#include <cstdio>
#include "public/es2panda_lib.h"
#include "lexer/token/letters.h"
#include "api.h"
#include "quick_info.h"

namespace ark::es2panda::lsp::details {

SymbolDisplayPart CreatePunctuation(std::string punc)
{
    return SymbolDisplayPart(std::move(punc), "punctuation");
}

SymbolDisplayPart CreateKeyword(std::string keyword)
{
    return SymbolDisplayPart(std::move(keyword), "keyword");
}

SymbolDisplayPart CreateSpace()
{
    return SymbolDisplayPart(" ", "space");
}

SymbolDisplayPart CreateNamespace(std::string name)
{
    return SymbolDisplayPart(std::move(name), "namespace");
}

std::vector<SymbolDisplayPart> CreateDisplayForImportDeclaration(ir::AstNode *node)
{
    std::vector<SymbolDisplayPart> displayParts;
    if (node->Type() != ir::AstNodeType::IMPORT_DECLARATION) {
        return displayParts;
    }
    displayParts.emplace_back(CreateKeyword("namespace"));
    displayParts.emplace_back(CreateSpace());
    auto specifiers = node->AsImportDeclaration()->Specifiers();
    bool first = true;
    for (auto spec : specifiers) {
        if (!first) {
            displayParts.emplace_back(CreatePunctuation(","));
            displayParts.emplace_back(CreateSpace());
        }
        if (spec->Type() == ir::AstNodeType::IMPORT_DEFAULT_SPECIFIER ||
            spec->Type() == ir::AstNodeType::IMPORT_NAMESPACE_SPECIFIER ||
            spec->Type() == ir::AstNodeType::IMPORT_SPECIFIER) {
            displayParts.emplace_back(CreateNamespace(std::string(spec->AsImportDefaultSpecifier()->Local()->Name())));
        }
        first = false;
    }

    return displayParts;
}

ir::AstNode *GetEnumMemberByName(ir::AstNode *node, const util::StringView &name)
{
    if (node->Type() != ir::AstNodeType::TS_ENUM_DECLARATION) {
        return nullptr;
    }
    auto enumDecl = node->AsTSEnumDeclaration();
    auto enumMember = enumDecl->FindChild([&name](ir::AstNode *child) {
        return child->IsTSEnumMember() && child->AsTSEnumMember()->Key()->AsIdentifier()->Name() == name;
    });
    return enumMember == nullptr ? nullptr : enumMember;
}

std::string ModifiersToString(ir::ModifierFlags flags)
{
    std::ostringstream oss;
    bool first = true;
    auto addModifier = [flags, &oss, &first](ir::ModifierFlags flag, const std::string &name) {
        if ((static_cast<uint32_t>(flags) & static_cast<uint32_t>(flag)) != 0) {
            if (!first) {
                oss << " ";
            }
            oss << name;
            first = false;
        }
    };
    addModifier(ir::ModifierFlags::STATIC, "static");
    addModifier(ir::ModifierFlags::ASYNC, "async");
    addModifier(ir::ModifierFlags::PUBLIC, "public");
    addModifier(ir::ModifierFlags::PROTECTED, "protected");
    addModifier(ir::ModifierFlags::PRIVATE, "private");
    addModifier(ir::ModifierFlags::DECLARE, "declare");
    addModifier(ir::ModifierFlags::READONLY, "readonly");
    addModifier(ir::ModifierFlags::OPTIONAL, "optional");
    addModifier(ir::ModifierFlags::DEFINITE, "definite");
    addModifier(ir::ModifierFlags::ABSTRACT, "abstract");
    addModifier(ir::ModifierFlags::CONST, "const");
    addModifier(ir::ModifierFlags::FINAL, "final");
    addModifier(ir::ModifierFlags::NATIVE, "native");
    addModifier(ir::ModifierFlags::OVERRIDE, "override");
    addModifier(ir::ModifierFlags::CONSTRUCTOR, "constructor");
    addModifier(ir::ModifierFlags::SYNCHRONIZED, "synchronized");
    addModifier(ir::ModifierFlags::FUNCTIONAL, "functional");
    addModifier(ir::ModifierFlags::IN, "in");
    addModifier(ir::ModifierFlags::OUT, "out");
    addModifier(ir::ModifierFlags::INTERNAL, "internal");
    addModifier(ir::ModifierFlags::EXPORT, "export");
    addModifier(ir::ModifierFlags::GETTER, "getter");
    addModifier(ir::ModifierFlags::SETTER, "setter");
    addModifier(ir::ModifierFlags::DEFAULT_EXPORT, "default_export");
    addModifier(ir::ModifierFlags::EXPORT_TYPE, "export_type");
    addModifier(ir::ModifierFlags::SUPER_OWNER, "super_owner");
    addModifier(ir::ModifierFlags::ANNOTATION_DECLARATION, "annotation_declaration");
    addModifier(ir::ModifierFlags::ANNOTATION_USAGE, "annotation_usage");
    addModifier(ir::ModifierFlags::READONLY_PARAMETER, "readonly_parameter");
    return oss.str();
}

std::string GetKindModifiers(ir::AstNode *node)
{
    auto flags = node->Modifiers();
    return ModifiersToString(flags);
}

bool IsClass(ir::AstNode *node)
{
    return node->Type() == ir::AstNodeType::STRUCT_DECLARATION || node->Type() == ir::AstNodeType::CLASS_DECLARATION ||
           node->Type() == ir::AstNodeType::CLASS_EXPRESSION || node->Type() == ir::AstNodeType::CLASS_DEFINITION;
}

CompletionEntryDetails GetCompletionEntryDetails(ir::AstNode *node, const std::string &entryName,
                                                 const std::string &fileName)
{
    if (node == nullptr) {
        return CompletionEntryDetails();
    }
    auto kindModifiers = GetKindModifiers(node);
    std::vector<SymbolDisplayPart> displayParts;

    std::string kind;
    std::vector<SymbolDisplayPart> document;
    std::vector<SymbolDisplayPart> source;
    std::vector<SymbolDisplayPart> sourceDisplay;

    if (IsClass(node)) {
        displayParts = ark::es2panda::lsp::CreateDisplayForClass(node);
        kind = "class";
    } else if (node->Type() == ir::AstNodeType::ETS_PARAMETER_EXPRESSION) {
        displayParts = ark::es2panda::lsp::CreateDisplayForETSParameterExpression(node);
    } else if (node->Type() == ir::AstNodeType::CLASS_PROPERTY) {
        // After enum refactoring, enum declaration is transformed to a class declaration
        if (compiler::ClassDefinitionIsEnumTransformed(node->Parent())) {
            auto enumDecl = node->Parent()->AsClassDefinition()->OrigEnumDecl()->AsTSEnumDeclaration();
            auto enumMember = GetEnumMemberByName(enumDecl, node->AsClassProperty()->Key()->AsIdentifier()->Name());
            displayParts = ark::es2panda::lsp::CreateDisplayForEnumMember(enumMember);
        } else {
            displayParts = ark::es2panda::lsp::CreateDisplayForClassProperty(node, kindModifiers);
            kind = "property";
        }
    } else if (node->Type() == ir::AstNodeType::TS_INTERFACE_DECLARATION) {
        displayParts = ark::es2panda::lsp::CreateDisplayForInterface(node);
        kind = "interface";
    } else if (node->Type() == ir::AstNodeType::TS_TYPE_ALIAS_DECLARATION) {
        displayParts = ark::es2panda::lsp::CreateDisplayForTypeAlias(node);
    } else if (node->Type() == ir::AstNodeType::TS_ENUM_DECLARATION) {
        displayParts = ark::es2panda::lsp::CreateDisplayForEnum(node);
    } else if (node->Type() == ir::AstNodeType::IMPORT_DECLARATION) {
        displayParts = CreateDisplayForImportDeclaration(node);
    } else if (node->Type() == ir::AstNodeType::TS_TYPE_PARAMETER) {
        displayParts = ark::es2panda::lsp::CreateDisplayForTypeParameter(node);
    } else if (node->Type() == ir::AstNodeType::METHOD_DEFINITION) {
        displayParts = ark::es2panda::lsp::CreateDisplayForMethodDefinition(node, kindModifiers);
        kind = "function";
        if (node->Parent() != nullptr && node->Parent()->Type() == ir::AstNodeType::TS_INTERFACE_BODY) {
            kind = "property";
        }
    }
    return CompletionEntryDetails(entryName, kind, kindModifiers, displayParts, document, source, sourceDisplay,
                                  fileName);
}

CompletionEntryDetails GetCompletionEntryDetailsImpl(es2panda_Context *context, size_t position,
                                                     const char *fileName, const char *entryName)
{
    if (context == nullptr) {
        return CompletionEntryDetails();
    }
    auto touchingToken = GetTouchingToken(context, position, false);
    if (touchingToken == nullptr || touchingToken->IsProgram()) {
        return CompletionEntryDetails();
    }
    auto ctx = reinterpret_cast<public_lib::Context *>(context);
    auto ast = ctx->parserProgram->Ast();
    auto NodeEntryName = std::move(entryName);
    auto leIdentifier = ast->FindChild([NodeEntryName](ir::AstNode *node) {
        return node->IsIdentifier() && node->AsIdentifier()->Name() == NodeEntryName;
    });
    auto targetNode = compiler::DeclarationFromIdentifier(leIdentifier->AsIdentifier());
    return GetCompletionEntryDetails(targetNode, entryName, fileName);
}

}  // namespace ark::es2panda::lsp::details