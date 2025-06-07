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

#ifndef ES2PANDA_IR_OVERLOAD_DEFINITION_H
#define ES2PANDA_IR_OVERLOAD_DEFINITION_H

#include "ir/typeNode.h"
#include "methodDefinition.h"

namespace ark::es2panda::ir {
class OverloadDefinition : public ClassElement {
public:
    OverloadDefinition() = delete;
    ~OverloadDefinition() override = default;

    NO_COPY_SEMANTIC(OverloadDefinition);
    NO_MOVE_SEMANTIC(OverloadDefinition);

    explicit OverloadDefinition(Expression *const key, ModifierFlags const modifiers, ArenaAllocator *const allocator)
        : ClassElement(AstNodeType::OVERLOAD_DEFINITION, key, nullptr, modifiers, allocator, false),
          // overloads_(allocator->Adapter()),
          overloadIdentifiers_(allocator->Adapter())
    {
    }

    [[nodiscard]] ArenaVector<ir::Identifier *> &OverloadIdentifiers() noexcept
    {
        return overloadIdentifiers_;
    }

    // TODO please don't use it first, consider deleting `overloads_` later.
    // [[nodiscard]] ArenaVector<MethodDefinition *> &GetOverloads() noexcept
    // {
    //     return overloads_;
    // }

    void PushFront(Identifier *overloadIdentifier)
    {
        overloadIdentifiers_.insert(overloadIdentifiers_.begin(), overloadIdentifier);
    }

    void SetOverloadIdentifiers(ArenaVector<Identifier *> overloadIdentifiers)
    {
        overloadIdentifiers_ = std::move(overloadIdentifiers);
    }

    [[nodiscard]] bool IsConstructorOverloadDefinition(){
        return (flags_ & ModifierFlags::CONSTRUCTOR) != 0;
    }

    // TODO please don't use it first, consider deleting `overloads_` later.
    // void SetOverloads(ArenaVector<MethodDefinition *> overloads)
    // {
    //     ES2PANDA_UNREACHABLE(); // please don't use it first
    //     // overloads_ = std::move(overloads);
    // }

    // TODO please don't use it first, consider deleting `overloads_` later.
    // void AddOverloads(MethodDefinition *overload)
    // {
    //     overloads_.push_back(overload);
    // }

    void ResolveReferences(const NodeTraverser &cb) const;

    PrivateFieldKind ToPrivateFieldKind(bool isStatic) const override;
    void TransformChildren(const NodeTransformer &cb, std::string_view transformationName) override;
    void Iterate(const NodeTraverser &cb) const override;
    void Dump(ir::AstDumper *dumper) const override;
    void Dump(ir::SrcDumper *dumper) const override;
    void Compile([[maybe_unused]] compiler::PandaGen *pg) const override;
    checker::Type *Check([[maybe_unused]] checker::TSChecker *checker) override;
    checker::VerifiedType Check([[maybe_unused]] checker::ETSChecker *checker) override;
    void Accept(ASTVisitorT *v) override
    {
        v->Accept(this);
    }

private:
    // TODO please don't use `overloads_` first, consider deleting `overloads_` later.
    // ArenaVector<MethodDefinition *> overloads_;
    ArenaVector<Identifier *> overloadIdentifiers_;
};
}  // namespace ark::es2panda::ir

#endif
