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

#ifndef ES2PANDA_UTIL_ES2PANDA_MACROS_H
#define ES2PANDA_UTIL_ES2PANDA_MACROS_H

#include "macros.h"
#include "lexer/token/sourceLocation.h"

inline constexpr std::string_view const SET_CHILD_RECURSIVE = "SetChildRecursive";
// #define CHANGEABLE_SET_CHILD(NodeName)
//     if (NodeName != this) {
//         auto thisNode = this;
//         auto parent = this->GetOrCreateHistoryNodeParent();
//         if (parent != nullptr) {
//             parent->TransformChildren(
//                 [&](AstNode *node) -> AstNode * {
//                     if (node == thisNode) {
//                         NodeName->SetParent(parent);
//                         return NodeName;
//                     }
//                     return node;
//                 },
//                 SET_CHILD_RECURSIVE);
//         }
//     }

// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define CHANGEABLE_SET_CHILD(NodeName) ;

// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define SETTER_FOR_CHILD_BODY(TypeName, Source, TargetElementName)         \
    auto newNode = reinterpret_cast<TypeName *>(GetOrCreateHistoryNode()); \
    CHANGEABLE_SET_CHILD(newNode);                                         \
    newNode->TargetElementName = Source

// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define SETTER_FOR_CHILD(TypeName, SourceElementName, TargetElementName, ElementType) \
    void TypeName::Set##SourceElementName(ElementType source)                         \
    {                                                                                 \
        SETTER_FOR_CHILD_BODY(TypeName, source, TargetElementName);                   \
    }

// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define SETTER_FOR_FIELD(TypeName, SourceElementName, TargetElementName, ElementType)       \
    void TypeName::Set##SourceElementName(ElementType source)                               \
    {                                                                                       \
        reinterpret_cast<TypeName *>(GetOrCreateHistoryNode())->TargetElementName = source; \
    }

// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define SETTER_FOR_CHILD_REF(TypeName, SourceElementName, TargetElementName, ElementType) \
    [[nodiscard]] ElementType &TypeName::SourceElementName()                              \
    {                                                                                     \
        auto newNode = reinterpret_cast<TypeName *>(this->GetOrCreateHistoryNode());      \
        CHANGEABLE_SET_CHILD(newNode);                                                    \
        return newNode->TargetElementName;                                                \
    }

// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define RETURN_GET(TypeName, Property) return reinterpret_cast<const TypeName *>(GetHistoryNode())->Property;

// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define SETTER_FOR_ARENAVECTOR_CHILD(TypeName, SourceElementName, TargetElementName, VectorElementType) \
    void TypeName::Emplace##SourceElementName(VectorElementType source)                                 \
    {                                                                                                   \
        auto newNode = reinterpret_cast<TypeName *>(this->GetOrCreateHistoryNode());                    \
        CHANGEABLE_SET_CHILD(newNode);                                                                  \
        newNode->TargetElementName.emplace_back(source);                                                \
    }                                                                                                   \
    void TypeName::Clear##SourceElementName()                                                           \
    {                                                                                                   \
        auto newNode = reinterpret_cast<TypeName *>(this->GetOrCreateHistoryNode());                    \
        CHANGEABLE_SET_CHILD(newNode);                                                                  \
        newNode->TargetElementName.clear();                                                             \
    }                                                                                                   \
    void TypeName::SetValue##SourceElementName(VectorElementType source, size_t index)                  \
    {                                                                                                   \
        auto newNode = reinterpret_cast<TypeName *>(this->GetOrCreateHistoryNode());                    \
        CHANGEABLE_SET_CHILD(newNode);                                                                  \
        auto &arenaVector = newNode->TargetElementName;                                                 \
        ES2PANDA_ASSERT(arenaVector.size() > index);                                                    \
        arenaVector[index] = source;                                                                    \
    }                                                                                                   \
    SETTER_FOR_CHILD_REF(TypeName, SourceElementName, TargetElementName, ArenaVector<VectorElementType>)

// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define SETTER_FOR_ARENASET_FIELD(TypeName, SourceElementName, TargetElementName, VectorElementType) \
    bool TypeName::Insert##SourceElementName(VectorElementType source)                               \
    {                                                                                                \
        auto newNode = reinterpret_cast<TypeName *>(this->GetOrCreateHistoryNode());                 \
        return newNode->TargetElementName.insert(source).second;                                     \
    }

// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define SETTER_FOR_ARENASET_CHILD(TypeName, SourceElementName, TargetElementName, VectorElementType) \
    bool TypeName::Insert##SourceElementName(VectorElementType source)                               \
    {                                                                                                \
        auto newNode = reinterpret_cast<TypeName *>(this->GetOrCreateHistoryNode());                 \
        CHANGEABLE_SET_CHILD(newNode);                                                               \
        return newNode->TargetElementName.insert(source).second;                                     \
    }

// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define SETTER_FOR_ARENAVECTOR_FIELD(TypeName, SourceElementName, TargetElementName, VectorElementType) \
    void TypeName::Emplace##SourceElementName(VectorElementType source)                                 \
    {                                                                                                   \
        auto newNode = reinterpret_cast<TypeName *>(this->GetOrCreateHistoryNode());                    \
        newNode->TargetElementName.emplace_back(source);                                                \
    }                                                                                                   \
    void TypeName::Clear##SourceElementName()                                                           \
    {                                                                                                   \
        auto newNode = reinterpret_cast<TypeName *>(this->GetOrCreateHistoryNode());                    \
        newNode->TargetElementName.clear();                                                             \
    }                                                                                                   \
    void TypeName::SetValue##SourceElementName(VectorElementType source, size_t index)                  \
    {                                                                                                   \
        auto newNode = reinterpret_cast<TypeName *>(this->GetOrCreateHistoryNode());                    \
        auto &arenaVector = newNode->TargetElementName;                                                 \
        ES2PANDA_ASSERT(arenaVector.size() > index);                                                    \
        arenaVector[index] = source;                                                                    \
    }                                                                                                   \
    [[nodiscard]] ArenaVector<VectorElementType> &TypeName::SourceElementName()                         \
    {                                                                                                   \
        auto newNode = reinterpret_cast<TypeName *>(this->GetOrCreateHistoryNode());                    \
        CHANGEABLE_SET_CHILD(newNode);                                                                  \
        return newNode->TargetElementName;                                                              \
    }

// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define SETTER_FOR_ARENASET_FIELD(TypeName, SourceElementName, TargetElementName, VectorElementType) \
    bool TypeName::Insert##SourceElementName(VectorElementType source)                               \
    {                                                                                                \
        auto newNode = reinterpret_cast<TypeName *>(this->GetOrCreateHistoryNode());                 \
        return newNode->TargetElementName.insert(source).second;                                     \
    }

// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define SETTER_FOR_ARENASET_CHILD(TypeName, SourceElementName, TargetElementName, VectorElementType) \
    bool TypeName::Insert##SourceElementName(VectorElementType source)                               \
    {                                                                                                \
        auto newNode = reinterpret_cast<TypeName *>(this->GetOrCreateHistoryNode());                 \
        CHANGEABLE_SET_CHILD(newNode);                                                               \
        return newNode->TargetElementName.insert(source).second;                                     \
    }

namespace ark::es2panda::parser {
class Program;
}  // namespace ark::es2panda::parser

namespace ark::es2panda {
lexer::SourcePosition GetPositionForDiagnostic();
void CompilerBugAction(const lexer::SourcePosition &pos);
}  // namespace ark::es2panda

#ifndef NDEBUG
// CC-OFFNXT(G.PRE.06) solid logic
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define ES2PANDA_ASSERT_POS(cond, position)         \
    if (UNLIKELY(!(cond))) {                        \
        ark::es2panda::CompilerBugAction(position); \
        ASSERT_FAIL(#cond);                         \
    }

// CC-OFFNXT(G.PRE.06) solid logic
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define ES2PANDA_ASSERT(cond) ES2PANDA_ASSERT_POS(cond, GetPositionForDiagnostic())

// CC-OFFNXT(G.PRE.06) solid logic
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define ES2PANDA_UNREACHABLE_POS(position)      \
    ark::es2panda::CompilerBugAction(position); \
    UNREACHABLE()

// CC-OFFNXT(G.PRE.06, G.PRE.09) solid logic
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define ES2PANDA_UNREACHABLE() ES2PANDA_UNREACHABLE_POS(GetPositionForDiagnostic())

#else  // NDEBUG
// CC-OFFNXT(G.PRE.06) solid logic
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define ES2PANDA_ASSERT_POS(cond, position) static_cast<void>(0)
// CC-OFFNXT(G.PRE.06) solid logic
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define ES2PANDA_ASSERT(cond) static_cast<void>(0)
// CC-OFFNXT(G.PRE.06) solid logic
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define ES2PANDA_UNREACHABLE_POS(position) __builtin_unreachable()
// CC-OFFNXT(G.PRE.06) solid logic
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define ES2PANDA_UNREACHABLE() __builtin_unreachable()
#endif

#endif  // ES2PANDA_UTIL_ES2PANDA_MACROS_H
