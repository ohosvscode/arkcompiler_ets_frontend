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

#ifndef ES2PANDA_IR_EXPRESSION_ETS_PARAMETER_EXPRESSION_H
#define ES2PANDA_IR_EXPRESSION_ETS_PARAMETER_EXPRESSION_H

#include "ir/annotationAllowed.h"
#include "ir/expression.h"
#include "ir/expressions/identifier.h"
#include "ir/statements/annotationUsage.h"

namespace ark::es2panda::checker {
class ETSAnalyzer;
}  // namespace ark::es2panda::checker

namespace ark::es2panda::ir {

class ETSParameterExpression final : public AnnotationAllowed<Expression> {
public:
    ETSParameterExpression() = delete;
    ~ETSParameterExpression() override = default;

    NO_COPY_SEMANTIC(ETSParameterExpression);
    NO_MOVE_SEMANTIC(ETSParameterExpression);

    explicit ETSParameterExpression(AnnotatedExpression *identOrSpread, bool isOptional,
                                    ArenaAllocator *const allocator);

    explicit ETSParameterExpression(AnnotatedExpression *identOrSpread, ir::Expression *initializer,
                                    ArenaAllocator *const allocator);

    [[nodiscard]] const util::StringView &Name() const ;

    [[nodiscard]] const Identifier *Ident() const ;
    [[nodiscard]] Identifier *Ident() ;

    void SetIdent(Identifier *ident) 
    {
        ident_ = ident;
        ident_->SetParent(this);
    }

    [[nodiscard]] const SpreadElement *RestParameter() const ;
    [[nodiscard]] SpreadElement *RestParameter() ;

    [[nodiscard]] const Expression *Initializer() const ;
    [[nodiscard]] Expression *Initializer() ;

    void SetLexerSaved(util::StringView s) ;
    [[nodiscard]] util::StringView LexerSaved() const ;

    [[nodiscard]] varbinder::Variable *Variable() const ;
    void SetVariable(varbinder::Variable *variable) ;

    [[nodiscard]] TypeNode const *TypeAnnotation() const ;
    [[nodiscard]] TypeNode *TypeAnnotation() ;

    void SetTypeAnnotation(TypeNode *typeNode) ;

    [[nodiscard]] bool IsOptional() const 
    {
        return isOptional_;
    }

    void SetOptional(bool value) 
    {
        isOptional_ = value;
        ES2PANDA_ASSERT(isOptional_ || initializer_ == nullptr);
    }

    void SetInitializer(Expression *initExpr) 
    {
        initializer_ = initExpr;
        ES2PANDA_ASSERT(isOptional_ || initializer_ == nullptr);
    }

    [[nodiscard]] bool IsRestParameter() const 
    {
        return spread_ != nullptr;
    }

    [[nodiscard]] std::size_t GetRequiredParams() const 
    {
        return extraValue_;
    }

    void SetRequiredParams(std::size_t const value) 
    {
        extraValue_ = value;
    }

    [[nodiscard]] ETSParameterExpression *Clone(ArenaAllocator *allocator, AstNode *parent) override;

    void Iterate(const NodeTraverser &cb) const override;
    void TransformChildren(const NodeTransformer &cb, std::string_view transformationName) override;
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

private:
    Identifier *ident_;
    Expression *initializer_ = nullptr;
    SpreadElement *spread_ = nullptr;
    util::StringView savedLexer_ = "";
    std::size_t extraValue_ = 0U;
    bool isOptional_ = false;
};
}  // namespace ark::es2panda::ir

#endif
