/**
 * Copyright (c) 2024-2025 Huawei Device Co., Ltd.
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

#include "ir/typed.h"
#include "checker/ETSchecker.h"
#include "ir/base/classDefinition.h"
#include "ir/statements/classDeclaration.h"
#include "ir/ts/tsInterfaceDeclaration.h"
#include "compiler/lowering/phase.h"
#include "public/public.h"

namespace ark::es2panda::ir {

template <typename T>
checker::Type *Typed<T>::TsType()
{
    auto *typedNode = AstNode::GetHistoryNodeAs<Typed<T>>();
    if (typedNode->tsType_ != nullptr) {
        return typedNode->tsType_;
    }

    if (this->HasAstNodeFlags(ir::AstNodeFlags::CHECKED)) {
        return nullptr;
    }

    if (!compiler::GetPhaseManager()->IsAfterOrEqualCheckerPhase()) {
        return nullptr;
    }

    ir::AstNode *current = static_cast<ir::AstNode*>(this);
    while (current != nullptr) {
        if (current->IsClassDeclaration() || current->IsTSInterfaceDeclaration()) {
            break;
        }
        current = current->Parent();
    }

    ES2PANDA_ASSERT(current != nullptr && (current->IsClassDeclaration() || current->IsTSInterfaceDeclaration()));
    
    auto *etsChecker = compiler::GetPhaseManager()->Context()->GetChecker()->AsETSChecker();
    if (etsChecker == nullptr) {
        return nullptr;
    }

    checker::CheckerStatus status = checker::CheckerStatus::NO_OPTS;

    if (current->IsClassDeclaration()) {
        auto *classDecl = current->AsClassDeclaration();
        status = checker::CheckerStatus::IN_CLASS;
        if (classDecl->Definition()->IsAbstract()) {
            status |= checker::CheckerStatus::IN_ABSTRACT;
        }
        if (classDecl->Definition()->IsInner()) {
            status |= checker::CheckerStatus::INNER_CLASS;
        }
    } else {
        status = checker::CheckerStatus::IN_INTERFACE;
    }
    
    checker::SavedCheckerContext savedContext(etsChecker, status);
    varbinder::Scope *scope = current->IsClassDeclaration() ? current->AsClassDeclaration()->Definition()->Scope()
                                                            : current->AsTSInterfaceDeclaration()->Scope();
    checker::ScopeContext scopeCtx(etsChecker, scope);
    
    (void)current->Check(etsChecker);
    
    current->AddAstNodeFlags(ir::AstNodeFlags::CHECKED);
    current->IterateRecursively(
        [](ir::AstNode *node) -> void { node->AddAstNodeFlags(ir::AstNodeFlags::CHECKED); });
    
    return AstNode::GetHistoryNodeAs<Typed<T>>()->tsType_;
}

template class Typed<AstNode>;
template class Typed<Annotated<AstNode>>;
template class Typed<Statement>;
template class Typed<Annotated<Statement>>;
template class Typed<Expression>;

}  // namespace ark::es2panda::ir 