/**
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

#ifndef ES2PANDA_IR_STATEMENT_CLASS_DECLARATION_H
#define ES2PANDA_IR_STATEMENT_CLASS_DECLARATION_H

#include "ir/statement.h"

namespace ark::es2panda::ir {
class ClassDeclaration : public Statement {
public:
    explicit ClassDeclaration(ClassDefinition *def, ArenaAllocator *allocator)
        : Statement(AstNodeType::CLASS_DECLARATION), def_(def), decorators_(allocator->Adapter())
    {
        EnableHistory();
    }

    explicit ClassDeclaration(ClassDefinition *def, ArenaAllocator *allocator,AstNodeHistory* history)
        : Statement(AstNodeType::CLASS_DECLARATION), def_(def), decorators_(allocator->Adapter())
    {
        if (history != nullptr) {
            history_ = history;
        } else {
            EnableHistory();
        }
    }

    ClassDefinition *Definition()
    {
        auto newNode = GetOrCreateHistoryNode()->AsClassDeclaration();
        CHANGEABLE_SET_CHILD(newNode);
        return newNode->def_;
    }

    const ClassDefinition *Definition() const
    {
        RETURN_GET(ClassDeclaration, def_);
    }

    const ArenaVector<Decorator *> &Decorators() const
    {
        RETURN_GET(ClassDeclaration, decorators_);
    }

    const ArenaVector<Decorator *> *DecoratorsPtr() const override
    {
        return &GetHistoryNode()->AsClassDeclaration()->Decorators();
    }

    void AddDecorators(ArenaVector<Decorator *> &&decorators) override
    {
        auto newNode = this->GetOrCreateHistoryNode()->AsClassDeclaration();
        CHANGEABLE_SET_CHILD(newNode);
        newNode->decorators_ = std::move(decorators);
    }

    bool CanHaveDecorator([[maybe_unused]] bool inTs) const override
    {
        return true;
    }

    void TransformChildren(const NodeTransformer &cb, std::string_view transformationName) override;
    void Iterate(const NodeTraverser &cb) const override;
    void Dump(ir::AstDumper *dumper) const override;
    void Dump(ir::SrcDumper *dumper) const override;
    void Compile(compiler::PandaGen *pg) const override;
    void Compile(compiler::ETSGen *etsg) const override;

    checker::Type *Check(checker::TSChecker *checker) override;
    checker::VerifiedType Check(checker::ETSChecker *checker) override;

    void Accept(ASTVisitorT *v) override
    {
        v->Accept(this);
    }


    void EmplaceDecorators(Decorator *source);
    void ClearDecorators();
    void SetValueDecorators(Decorator *source, size_t index);
    ArenaVector<Decorator *> &Decorators();

    void SetDefinition(ClassDefinition *source);

protected:
    explicit ClassDeclaration(AstNodeType type, ClassDefinition *const def, ArenaAllocator *const allocator)
        : Statement(type), def_(def), decorators_(allocator->Adapter())
    {
        EnableHistory();
    }

    ClassDeclaration *Construct(ArenaAllocator *allocator) override;

    void CopyTo(AstNode *other) const override;

private:

    ClassDefinition *def_;
    ArenaVector<Decorator *> decorators_;
};
}  // namespace ark::es2panda::ir

#endif
