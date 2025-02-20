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

#include "resolveIdentifierPhase.h"
#include "util/options.h"

namespace ark::es2panda::compiler {

bool ResolveIdentifierPhase::Perform(public_lib::Context *ctx, parser::Program *program)
{
    if (ctx->config->options->IsGenStdlib()) {
        return true;
    }

    for (auto &[_, ext_programs] : program->ExternalSources()) {
        (void)_;
        for (auto *extProg : ext_programs) {
            Perform(ctx, extProg);
        }
    }

    scope_ = program->VarBinder()->TopScope();  // NOTE(pantos) Checker::Initialize-ben inicializal igy

    program->Ast()->Accept(this);

    return true;
}

void ResolveIdentifierPhase::VisitAnnotationDeclaration(ir::AnnotationDeclaration *annotationDeclaration)
{
    if (annotationDeclaration == nullptr) {
        return;
    }

    annotationDeclaration->Expr()->Accept(this);
    ScopeHandler scopeHandler(this, annotationDeclaration->Scope());
    for (auto *it : annotationDeclaration->Properties()) {
        it->Accept(this);
    }
}

void ResolveIdentifierPhase::VisitAnnotationUsage(ir::AnnotationUsage *annotationUsage)
{
    if (annotationUsage == nullptr) {
        return;
    }

    annotationUsage->Expr()->Accept(this);
    if (annotationUsage->GetBaseName()->Variable() != nullptr) {  // NOTE(pantos) enelkul NPE
        annotationUsage->GetBaseName()->Variable()->Declaration()->Node()->Accept(
            this);  // ??????? It is visited by the checker
    }
    ScopeHandler scopeHandler(this, annotationUsage->Scope());
    for (auto *it : annotationUsage->Properties()) {
        it->Accept(this);
    }
}

void ResolveIdentifierPhase::VisitScriptFunction(ir::ScriptFunction *scriptFunction)
{
    if (scriptFunction == nullptr) {
        return;
    }

    ScopeHandler scopeHandler(this, scriptFunction->Scope());
    DefaultBehaviourAstVisitor::VisitScriptFunction(scriptFunction);
}

void ResolveIdentifierPhase::VisitBlockStatement(ir::BlockStatement *blockStatement)
{
    if (blockStatement == nullptr) {
        return;
    }

    ScopeHandler scopeHandler(this, blockStatement->Scope());
    DefaultBehaviourAstVisitor::VisitBlockStatement(blockStatement);
}

void ResolveIdentifierPhase::VisitBlockExpression(ir::BlockExpression *blockExpression)
{
    if (blockExpression == nullptr) {
        return;
    }

    ScopeHandler scopeHandler(this, blockExpression->Scope());
    DefaultBehaviourAstVisitor::VisitBlockExpression(blockExpression);
}

void ResolveIdentifierPhase::VisitDoWhileStatement(ir::DoWhileStatement *doWhileStatement)
{
    if (doWhileStatement == nullptr) {
        return;
    }

    ScopeHandler scopeHandler(this, doWhileStatement->Scope());
    DefaultBehaviourAstVisitor::VisitDoWhileStatement(doWhileStatement);
}

void ResolveIdentifierPhase::VisitWhileStatement(ir::WhileStatement *whileStatement)
{
    if (whileStatement == nullptr) {
        return;
    }

    ScopeHandler scopeHandler(this, whileStatement->Scope());
    DefaultBehaviourAstVisitor::VisitWhileStatement(whileStatement);
}

void ResolveIdentifierPhase::VisitForOfStatement(ir::ForOfStatement *forOfStatement)
{
    if (forOfStatement == nullptr) {
        return;
    }

    ScopeHandler scopeHandler(this, forOfStatement->Scope());
    DefaultBehaviourAstVisitor::VisitForOfStatement(forOfStatement);
}

void ResolveIdentifierPhase::VisitForUpdateStatement(ir::ForUpdateStatement *forUpdateStatement)
{
    if (forUpdateStatement == nullptr) {
        return;
    }

    ScopeHandler scopeHandler(this, forUpdateStatement->Scope());
    DefaultBehaviourAstVisitor::VisitForUpdateStatement(forUpdateStatement);
}

void ResolveIdentifierPhase::VisitSwitchStatement(ir::SwitchStatement *switchStatement)
{
    if (switchStatement == nullptr) {
        return;
    }

    ScopeHandler scopeHandler(this, switchStatement->Scope());
    DefaultBehaviourAstVisitor::VisitSwitchStatement(switchStatement);
}

void ResolveIdentifierPhase::VisitClassStaticBlock(ir::ClassStaticBlock *classStaticBlock)
{
    if (classStaticBlock == nullptr) {
        return;
    }

    ScopeHandler scopeHandler(this, classStaticBlock->Function()->Scope());
    DefaultBehaviourAstVisitor::VisitClassStaticBlock(classStaticBlock);
}

void ResolveIdentifierPhase::VisitArrowFunctionExpression(ir::ArrowFunctionExpression *arrowFunctionExpression)
{
    if (arrowFunctionExpression == nullptr) {
        return;
    }

    ScopeHandler scopeHandler(this, arrowFunctionExpression->Function()->Scope());
    DefaultBehaviourAstVisitor::VisitArrowFunctionExpression(arrowFunctionExpression);
}

void ResolveIdentifierPhase::VisitIdentifier(ir::Identifier *identifierExpression)
{
    if (identifierExpression->Variable() != nullptr) {
        return;
    }

    auto options = identifierExpression->Parent()->IsTSTypeAliasDeclaration()
                       ? varbinder::ResolveBindingOptions::TYPE_ALIASES
                       : varbinder::ResolveBindingOptions::ALL_NON_TYPE;

    ASSERT(scope_ != nullptr);
    auto *resolved = scope_->FindInFunctionScope(identifierExpression->Name(), options).variable;
    if (resolved == nullptr) {
        // If the reference is not found already in the current class, then it is not bound to the class, so we have to
        // find the reference in the global class first, then in the global scope
        resolved = scope_->FindInGlobal(identifierExpression->Name(), options).variable;
    }

    if (resolved == nullptr) {
        // NOTE(pantos): It is still an incomplete version of ETSChecker::ResolveIdentifier()...
    }

    identifierExpression->SetVariable(resolved);
    DefaultBehaviourAstVisitor::VisitIdentifier(identifierExpression);
}

}  // namespace ark::es2panda::compiler
