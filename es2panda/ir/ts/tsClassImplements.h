/**
 * Copyright (c) 2021 Huawei Device Co., Ltd.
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

#ifndef ES2PANDA_IR_TS_CLASS_IMPLEMENTS_H
#define ES2PANDA_IR_TS_CLASS_IMPLEMENTS_H

#include <ir/expression.h>
#include <ir/ts/tsQualifiedName.h>
#include <ir/expressions/identifier.h>

namespace panda::es2panda::compiler {
class PandaGen;
}  // namespace panda::es2panda::compiler

namespace panda::es2panda::checker {
class Checker;
class Type;
}  // namespace panda::es2panda::checker

namespace panda::es2panda::ir {

class TSTypeParameterInstantiation;

class TSClassImplements : public Expression {
public:
    explicit TSClassImplements(Expression *expression, TSTypeParameterInstantiation *typeParameters,
                               std::string etsImplementMessage = "", bool isEtsImplement = false)
        : Expression(AstNodeType::TS_CLASS_IMPLEMENTS),
          expression_(expression),
          typeParameters_(typeParameters),
          etsImplementMessage_ {etsImplementMessage},
          etsImplementMessageView_ {etsImplementMessage_},
          isEtsImplement_(isEtsImplement)
    {
    }

    const Expression *Expr() const
    {
        return expression_;
    }

    const util::StringView EtsImplementMessage() const
    {
        return etsImplementMessageView_;
    }

    const TSTypeParameterInstantiation *TypeParameters() const
    {
        return typeParameters_;
    }

    bool IsEtsImplements() const
    {
        return isEtsImplement_;
    }

    void Iterate(const NodeTraverser &cb) const override;
    void Dump(ir::AstDumper *dumper) const override;
    void Compile([[maybe_unused]] compiler::PandaGen *pg) const override;
    checker::Type *Check([[maybe_unused]] checker::Checker *checker) const override;
    void UpdateSelf(const NodeUpdater &cb, [[maybe_unused]] binder::Binder *binder) override;

    static constexpr char etsImplementsPrefix[] = "__$$ETS_INTERFACE_";
    static constexpr char etsImplementsSuffix[] = "$$__";

private:
    Expression *expression_;
    TSTypeParameterInstantiation *typeParameters_;
    std::string etsImplementMessage_ {""};
    util::StringView etsImplementMessageView_;
    bool isEtsImplement_ {false};
};
}  // namespace panda::es2panda::ir

#endif
