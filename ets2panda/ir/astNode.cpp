/*
 * Copyright (c) 2021-2025 Huawei Device Co., Ltd.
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

#include "astNode.h"
#include "expressions/literals/nullLiteral.h"
#include "ir/astDump.h"
#include "ir/srcDump.h"
#include "ir/typeNode.h"
#include "varbinder/variable.h"

namespace ark::es2panda::ir {

AstNode::AstNode(AstNode const &other)
{
    range_ = other.range_;
    type_ = other.type_;
    if (other.variable_ != nullptr) {
        variable_ = other.variable_;
    }
    flags_ = other.flags_;
    astNodeFlags_ = other.astNodeFlags_;
    // boxing_unboxing_flags_ {};  leave default value!
}

[[nodiscard]] bool AstNode::IsExported() const noexcept
{
    if (UNLIKELY(IsClassDefinition())) {
        return parent_->IsExported();
    }

    return (flags_ & ModifierFlags::EXPORT) != 0;
}

[[nodiscard]] bool AstNode::IsDefaultExported() const noexcept
{
    if (UNLIKELY(IsClassDefinition())) {
        return parent_->IsDefaultExported();
    }

    return (flags_ & ModifierFlags::DEFAULT_EXPORT) != 0;
}

[[nodiscard]] bool AstNode::IsExportedType() const noexcept
{
    if (UNLIKELY(IsClassDefinition())) {
        return this->parent_->IsExportedType();
    }

    return (flags_ & ModifierFlags::EXPORT_TYPE) != 0;
}

[[nodiscard]] bool AstNode::HasExportAlias() const noexcept
{
    if (UNLIKELY(IsClassDefinition())) {
        return parent_->HasExportAlias();
    }

    return (astNodeFlags_ & AstNodeFlags::HAS_EXPORT_ALIAS) != 0;
}

bool AstNode::IsScopeBearer() const noexcept
{
    return false;
}

varbinder::Scope *AstNode::Scope() const noexcept
{
    UNREACHABLE();
}

void AstNode::ClearScope() noexcept
{
    UNREACHABLE();
}

ir::ClassElement *AstNode::AsClassElement()
{
    ES2PANDA_ASSERT(IsMethodDefinition() || IsClassProperty() || IsClassStaticBlock());
    return reinterpret_cast<ir::ClassElement *>(this);
}

const ir::ClassElement *AstNode::AsClassElement() const
{
    ES2PANDA_ASSERT(IsMethodDefinition() || IsClassProperty() || IsClassStaticBlock());
    return reinterpret_cast<const ir::ClassElement *>(this);
}

template <typename R, typename T>
static R GetTopStatementImpl(T *self)
{
    auto iter = self;

    while (iter->Parent()) {
        iter = iter->Parent();
    }

    return reinterpret_cast<R>(iter);
}

ir::BlockStatement *AstNode::GetTopStatement()
{
    return GetTopStatementImpl<ir::BlockStatement *>(this);
}

const ir::BlockStatement *AstNode::GetTopStatement() const
{
    return GetTopStatementImpl<const ir::BlockStatement *>(this);
}

AstNode *AstNode::Clone([[maybe_unused]] ArenaAllocator *const allocator, [[maybe_unused]] AstNode *const parent)
{
    UNREACHABLE();
}

AstNode *AstNode::DeepClone(ArenaAllocator *allocator, AstNode *parent, CloneFlags options)
{
    CloneFlags nodeOptions = options;
    if ((options & CloneFlags::SKIP_NODE_INTERNALS) != 0) {
        nodeOptions |= CloneFlags::SKIP_ALL;
    }

    bool allowAllocatorMismatch = options & CloneFlags::ALLOW_ALLOCATOR_MISMATCH;

    if (clone_ != nullptr && (cloneAllocator_ == allocator || allowAllocatorMismatch)) {
        return clone_;
    }

    return CloneBase(allocator, CloneImpl(allocator, parent, nodeOptions), nodeOptions);
}

std::array<size_t, (size_t)AstNodeType::REST_ELEMENT + 1> Types;
std::map<AstNodeType, std::string> TypeNames = {
#define DECLARE_NODE_TYPES(nodeType, className) {AstNodeType::nodeType, #nodeType},
    AST_NODE_MAPPING(DECLARE_NODE_TYPES)
#undef DECLARE_NODE_TYPES
/* CC-OFFNXT(G.PRE.02,G.PRE.09) name part*/
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define DECLARE_NODE_TYPES(nodeType1, nodeType2, baseClass, reinterpretClass) \
    {AstNodeType::nodeType1, #nodeType1}, {AstNodeType::nodeType2, #nodeType2},
        AST_NODE_REINTERPRET_MAPPING(DECLARE_NODE_TYPES)
#undef DECLARE_NODE_TYPES
};

AstNode *AstNode::CloneBase(ArenaAllocator *allocator, AstNode *clone, [[maybe_unused]] CloneFlags options)
{
    bool print = false;
    if (print) {
        for (size_t type = 0; type < Types.size(); ++type) {
            if (Types[type] > 0) {
                std::cout << TypeNames[(AstNodeType)type] << " = " << Types[type] << std::endl;
                Types[type] = 0;
            }
        }
    }
    Types[(size_t)type_]++;

    clone->range_ = range_;
    clone->type_ = type_;
    clone->flags_ = flags_;
    clone->astNodeFlags_ = astNodeFlags_;
    clone->boxingUnboxingFlags_ = boxingUnboxingFlags_;
    clone->variable_ = variable_ == nullptr ? nullptr : variable_->DeepClone(allocator, options);

    clone->Iterate([clone](auto child) { child->SetParent(clone); });

    return clone;
}
void AstNode::DualTransform(ir::AstNode *oldNode, ir::AstNode *newNode, ArenaMap<ir::AstNode *, ir::AstNode *> &nodeMap,
                            std::function<void(ir::AstNode *, ir::AstNode *)> cb)
{
    if (!oldNode) {
        return;
    }

    if (newNode) {
        cb(oldNode, newNode);
    }

    std::vector<ir::AstNode *> newChildren;
    if (newNode) {
        newNode->TransformChildren(
            [&](ir::AstNode *node) {
                newChildren.push_back(node);
                return node;
            },
            "CollectNewChildren");
    }

    size_t idx = 0;
    oldNode->TransformChildren(
        [&](ir::AstNode *oldChild) -> ir::AstNode * {
            ir::AstNode *newChild = nullptr;
            if (idx < newChildren.size()) {
                newChild = newChildren[idx++];
            }
            DualTransform(oldChild, newChild, nodeMap, cb);

            return oldChild;
        },
        "DualTraversal");
}

void AstNode::TransformChildrenRecursively(const NodeTransformer &cb, std::string_view transformationName)
{  // post-order, but use when you don't care about the order
    TransformChildrenRecursivelyPostorder(cb, transformationName);
}

void AstNode::TransformChildrenRecursivelyPreorder(const NodeTransformer &cb, std::string_view transformationName)
{
    TransformChildren(
        [=](AstNode *child) {
            auto *res = cb(child);
            res->TransformChildrenRecursivelyPreorder(cb, transformationName);
            return res;
        },
        transformationName);
}

void AstNode::TransformChildrenRecursivelyPostorder(const NodeTransformer &cb, std::string_view transformationName)
{
    TransformChildren(
        [=](AstNode *child) {
            child->TransformChildrenRecursivelyPostorder(cb, transformationName);
            return cb(child);
        },
        transformationName);
}

void AstNode::IterateRecursively(const NodeTraverser &cb) const
{  // pre-order, use when you don't care
    IterateRecursivelyPreorder(cb);
}

void AstNode::IterateRecursivelyPreorder(const NodeTraverser &cb) const
{
    Iterate([=](AstNode *child) {
        cb(child);
        child->IterateRecursivelyPreorder(cb);
    });
}

void AstNode::IterateRecursivelyPostorder(const NodeTraverser &cb) const
{
    Iterate([=](AstNode *child) {
        child->IterateRecursivelyPostorder(cb);
        cb(child);
    });
}

void AnyChildHelper(bool *found, const NodePredicate &cb, AstNode *ast)
{
    if (*found) {
        return;
    }

    if (cb(ast)) {
        *found = true;
        return;
    }

    ast->Iterate([=](AstNode *child) { AnyChildHelper(found, cb, child); });
}

bool AstNode::IsAnyChild(const NodePredicate &cb) const
{
    bool found = false;
    Iterate([&found, cb](AstNode *child) { AnyChildHelper(&found, cb, child); });
    return found;
}

void FindChildHelper(AstNode *&found, const NodePredicate &cb, AstNode *ast)
{
    if (found != nullptr) {
        return;
    }

    if (cb(ast)) {
        found = ast;
        return;
    }

    ast->Iterate([&found, cb](AstNode *child) { FindChildHelper(found, cb, child); });
}

AstNode *AstNode::FindChild(const NodePredicate &cb) const
{
    AstNode *found = nullptr;
    Iterate([&found, cb](AstNode *child) { FindChildHelper(found, cb, child); });
    return found;
}

varbinder::Scope *AstNode::EnclosingScope(const ir::AstNode *expr)
{
    while (expr != nullptr && !expr->IsScopeBearer()) {
        expr = expr->Parent();
    }
    return expr != nullptr ? expr->Scope() : nullptr;
}

std::string AstNode::DumpJSON() const
{
    ir::AstDumper dumper {this};
    return dumper.Str();
}

std::string AstNode::DumpEtsSrc() const
{
    ir::SrcDumper dumper {this};
    return dumper.Str();
}

void AstNode::SetOriginalNode(AstNode *originalNode) noexcept
{
    originalNode_ = originalNode;
}

AstNode *AstNode::OriginalNode() const noexcept
{
    return originalNode_;
}

void AstNode::SetTransformedNode(std::string_view const transformationName, AstNode *transformedNode)
{
    ES2PANDA_ASSERT(!transformedNode_.has_value());
    transformedNode->SetOriginalNode(this);
    transformedNode_ = std::make_optional(std::make_pair(transformationName, transformedNode));
}

template <>
AstNode *Annotated<AstNode>::CloneBase(ArenaAllocator *allocator, AstNode *clone, [[maybe_unused]] CloneFlags options)
{
    auto cloneImpl = static_cast<Annotated<AstNode> *>(clone);
    cloneImpl->typeAnnotation_ =
        typeAnnotation_ == nullptr
            ? nullptr
            : typeAnnotation_->DeepClone(allocator, cloneImpl, options)->AsExpression()->AsTypeNode();
    return AstNode::CloneBase(allocator, clone, options);
}

template <>
AstNode *Annotated<Expression>::CloneBase(ArenaAllocator *allocator, AstNode *clone,
                                          [[maybe_unused]] CloneFlags options)
{
    auto cloneImpl = clone->AsExpression()->AsAnnotatedExpression();
    cloneImpl->typeAnnotation_ =
        typeAnnotation_ == nullptr
            ? nullptr
            : typeAnnotation_->DeepClone(allocator, cloneImpl, options)->AsExpression()->AsTypeNode();
    return Expression::CloneBase(allocator, clone, options);
}

template <>
AstNode *Annotated<Statement>::CloneBase(ArenaAllocator *allocator, AstNode *clone, [[maybe_unused]] CloneFlags options)
{
    auto cloneImpl = static_cast<Annotated<Statement> *>(clone->AsStatement());
    cloneImpl->typeAnnotation_ =
        typeAnnotation_ == nullptr
            ? nullptr
            : typeAnnotation_->DeepClone(allocator, cloneImpl, options)->AsExpression()->AsTypeNode();
    return Statement::CloneBase(allocator, clone, options);
}
}  // namespace ark::es2panda::ir
