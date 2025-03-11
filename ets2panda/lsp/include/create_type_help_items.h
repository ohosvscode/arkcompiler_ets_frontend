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

#ifndef ES2PANDA_LSP_CREATE_TYPE_HELP_ITEMS_H
#define ES2PANDA_LSP_CREATE_TYPE_HELP_ITEMS_H

#include <optional>
#include <string>
#include <vector>
#include "public/es2panda_lib.h"
#include "utils/arena_containers.h"
#include "ir/expression.h"
#include "ir/astNodeFlags.h"
#include "ir/astNode.h"
#include "lexer/token/sourceLocation.h"
#include <checker/checker.h>
#include "api.h"
#include <variant>

template<class... Ts> struct overloaded : Ts... { using Ts::operator()...; };
template<class... Ts> overloaded(Ts...) -> overloaded<Ts...>;

namespace ark::es2panda::lsp {

using Type = checker::Type;


struct TextSpan {
    size_t start{0};
    size_t line{0};

    TextSpan& operator=(const lexer::SourcePosition& pos) {
        start = pos.index;
        line = pos.line;
        return *this;
    }
};

struct SymbolDisplayPart {
    std::string text;
    std::string kind;

    SymbolDisplayPart(const std::string& text, const std::string& kind)
        : text(text), kind(kind) {}
};

struct SignatureHelpParameter {
    std::string name;
    ArenaVector<SymbolDisplayPart> documentation;
    ArenaVector<SymbolDisplayPart> displayParts;
    bool isOptional{false};
    bool isRest{false};

    explicit SignatureHelpParameter(ArenaAllocator* allocator)
        : documentation(allocator->Adapter())
        , displayParts(allocator->Adapter()) {}
};

struct DocTagInfo {
    std::string name;
    std::variant<ArenaVector<SymbolDisplayPart>, std::string> text;
    std::optional<size_t> index;

    explicit DocTagInfo(ArenaAllocator* allocator)
        : text(std::in_place_type<ArenaVector<SymbolDisplayPart>>, allocator->Adapter()) {}
};

struct SignatureHelpItem {
    bool isVariadic{false};
    ArenaVector<SymbolDisplayPart> prefixDisplayParts;
    ArenaVector<SymbolDisplayPart> suffixDisplayParts;
    ArenaVector<SymbolDisplayPart> separatorDisplayParts;
    ArenaVector<SignatureHelpParameter> parameters;
    ArenaVector<SymbolDisplayPart> documentation;
    ArenaVector<DocTagInfo> tags;

    explicit SignatureHelpItem(ArenaAllocator* allocator)
        : prefixDisplayParts(allocator->Adapter())
        , suffixDisplayParts(allocator->Adapter())
        , separatorDisplayParts(allocator->Adapter())
        , parameters(allocator->Adapter())
        , documentation(allocator->Adapter())
        , tags(allocator->Adapter()) {}
};

struct SignatureHelpItems {
    ArenaVector<SignatureHelpItem> items;
    TextSpan applicableSpan;
    size_t selectedItemIndex{0};
    size_t argumentIndex{0};
    size_t argumentCount{0};

    explicit SignatureHelpItems(ArenaAllocator* allocator)
        : items(allocator->Adapter()) {}
};

enum class InvocationKind {
    CALL,
    TYPE_ARGS,
    CONTEXTUAL
};

struct CallInvocation {
    InvocationKind kind = InvocationKind::CALL;
    ir::CallExpression* callExpressionNode;
};

struct TypeArgsInvocation {
    InvocationKind kind = InvocationKind::TYPE_ARGS;
    ir::Identifier* identifierNode;
};

struct ContextualInvocation {
    InvocationKind kind = InvocationKind::CONTEXTUAL;
    checker::Signature* signature;
    ir::AstNode* node;
};

using Invocation = std::variant<CallInvocation, TypeArgsInvocation, ContextualInvocation>;

ArenaVector<Type*> GetLocalTypeParametersOfClassOrInterfaceOrTypeAlias(ir::AstNode* node, ArenaAllocator* allocator);
ArenaVector<Type*> GetEffectiveTypeParameterDeclarations(ir::AstNode* node, ArenaAllocator* allocator, checker::ETSChecker* checker);
ir::AstNode* GetEnclosingDeclarationFromInvocation(ir::Expression* invocation);

SignatureHelpItem GetTypeHelpItem(ArenaVector<Type*>* typeParameters, ir::AstNode* node, ArenaAllocator* allocator);

inline SymbolDisplayPart CreateKeyword(const std::string& text);
inline SymbolDisplayPart CreatePunctuation(const std::string& text);
inline SymbolDisplayPart CreateClassName(const std::string& text);
inline SymbolDisplayPart CreateTypeName(const std::string& text);
inline SymbolDisplayPart CreateSpace();

} // namespace ark::es2panda::lsp

#endif // ES2PANDA_LSP_CREATE_TYPE_HELP_ITEMS_H