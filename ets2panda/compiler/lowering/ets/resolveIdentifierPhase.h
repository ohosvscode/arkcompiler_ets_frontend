/*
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

#ifndef ES2PANDA_COMPILER_LOWERING_RESOLVE_IDENTIFIER_PHASE_H
#define ES2PANDA_COMPILER_LOWERING_RESOLVE_IDENTIFIER_PHASE_H

#include "compiler/lowering/phase.h"
#include "ir/visitor/IterateAstVisitor.h"
namespace ark::es2panda::compiler {

class ResolveIdentifierPhase : public Phase, public ark::es2panda::ir::visitor::IterateAstVisitor {
public:
    std::string_view Name() const override
    {
        return "ResolveIdentifierPhase";
    }

    bool Perform(public_lib::Context *ctx, parser::Program *program) override;

private:
    void VisitAnnotationDeclaration(ir::AnnotationDeclaration *AnnotationDeclaration) override;
    void VisitAnnotationUsage(ir::AnnotationUsage *annotationUsage) override;
    void VisitScriptFunction(ir::ScriptFunction *scriptFunction) override;
    void VisitBlockStatement(ir::BlockStatement *blockStatement) override;
    void VisitBlockExpression(ir::BlockExpression *blockExpression) override;
    void VisitDoWhileStatement(ir::DoWhileStatement *doWhileStatement) override;
    void VisitWhileStatement(ir::WhileStatement *whileStatement) override;
    void VisitForOfStatement(ir::ForOfStatement *forOfStatement) override;
    void VisitForUpdateStatement(ir::ForUpdateStatement *forUpdateStatement) override;
    void VisitSwitchStatement(ir::SwitchStatement *switchStatement) override;
    void VisitClassStaticBlock(ir::ClassStaticBlock *classStaticBlock) override;
    void VisitArrowFunctionExpression(ir::ArrowFunctionExpression *arrowFunctionExpression) override;
    void VisitIdentifier(ir::Identifier *identifier) override;

private:
    class ScopeHandler {
    public:
        ScopeHandler(ResolveIdentifierPhase *resolveIdentifierPhase, ark::es2panda::varbinder::Scope *newScope)
            : resolveIdentifierPhase_(resolveIdentifierPhase), savedScope_(resolveIdentifierPhase->scope_)
        {
            resolveIdentifierPhase_->scope_ = newScope;
        }
        ~ScopeHandler()
        {
            resolveIdentifierPhase_->scope_ = savedScope_;
        }
        NO_COPY_SEMANTIC(ScopeHandler);
        NO_MOVE_SEMANTIC(ScopeHandler);

    private:
        ResolveIdentifierPhase *resolveIdentifierPhase_;
        ark::es2panda::varbinder::Scope *savedScope_;
    };
    ark::es2panda::varbinder::Scope *scope_ {nullptr};
};

}  // namespace ark::es2panda::compiler

#endif
