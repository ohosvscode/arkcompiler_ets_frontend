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

#ifndef ES2PANDA_IR_STATEMENT_FUNCTION_DECLARATION_H
#define ES2PANDA_IR_STATEMENT_FUNCTION_DECLARATION_H

#include "ir/annotationAllowed.h"
#include "ir/jsDocAllowed.h"
#include "ir/statement.h"
#include "ir/statements/annotationUsage.h"
#include "ir/base/scriptFunction.h"

namespace ark::es2panda::ir {
class ScriptFunction;
class AnnotationUsage;

class FunctionDeclaration : public JsDocAllowed<AnnotationAllowed<Statement>> {
public:
    explicit FunctionDeclaration(ArenaAllocator *allocator, ScriptFunction *func,
                                 ArenaVector<AnnotationUsage *> &&annotations, bool isAnonymous = false)
        : JsDocAllowed<AnnotationAllowed<Statement>>(allocator, AstNodeType::FUNCTION_DECLARATION,
                                                     std::move(annotations)),
          decorators_(allocator->Adapter()),
          func_(func),
          isAnonymous_(isAnonymous)
    {
        if (func != nullptr) {
            flags_ = func->Modifiers();
        }
        EnableHistory();
    }

    explicit FunctionDeclaration(ArenaAllocator *allocator, ScriptFunction *func, bool isAnonymous = false)
        : JsDocAllowed<AnnotationAllowed<Statement>>(AstNodeType::FUNCTION_DECLARATION, allocator),
          decorators_(allocator->Adapter()),
          func_(func),
          isAnonymous_(isAnonymous)
    {
        if (func != nullptr) {
            flags_ = func->Modifiers();
        }
        EnableHistory();
    }

    explicit FunctionDeclaration(ArenaAllocator *allocator, ScriptFunction *func, bool isAnonymous,
                                 AstNodeHistory *history)
        : JsDocAllowed<AnnotationAllowed<Statement>>(AstNodeType::FUNCTION_DECLARATION, allocator),
          decorators_(allocator->Adapter()),
          func_(func),
          isAnonymous_(isAnonymous)
    {
        if (func != nullptr) {
            flags_ = func->Modifiers();
        }
        if (history != nullptr) {
            history_ = history;
        } else {
            EnableHistory();
        }
    }

    ScriptFunction *Function()
    {
        return HISTORY_GET(func_);
    }

    bool IsAnonymous() const
    {
        return HISTORY_GET(isAnonymous_);
    }

    const ScriptFunction *Function() const
    {
        return HISTORY_GET(func_);
    }

    void AddDecorators([[maybe_unused]] ArenaVector<ir::Decorator *> &&decorators) override
    {
        HISTORY_GET_OR_CREATE(decorators_) = std::move(decorators);
    }

    bool CanHaveDecorator([[maybe_unused]] bool inTs) const override
    {
        return !inTs;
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

    FunctionDeclaration *Construct(ArenaAllocator *allocator) override;
    void CopyTo(AstNode *other) const override;

private:
    friend class SizeOfNodeTest;
    void SetFunction(ScriptFunction *func)
    {
        HISTORY_SET(func_, func);
    }

    [[nodiscard]] const ArenaVector<Decorator *> &Decorators() const
    {
        return HISTORY_GET(decorators_);
    }

    [[nodiscard]] ArenaVector<Decorator *> &DecoratorsMutable()
    {
        return HISTORY_GET_OR_CREATE(decorators_);
    }

    ArenaVector<Decorator *> decorators_;
    ScriptFunction *func_;
    bool isAnonymous_;
};
}  // namespace ark::es2panda::ir

#endif
