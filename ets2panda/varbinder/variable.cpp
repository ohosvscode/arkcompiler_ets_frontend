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

#include "varbinder/variable.h"

#include "checker/ETSchecker.h"
#include "checker/types/type.h"
#include "ir/base/classDefinition.h"
#include "ir/expressions/identifier.h"
#include "ir/statements/blockStatement.h"
#include "ir/statements/classDeclaration.h"
#include "ir/ets/etsModule.h"
#include "ir/ts/tsInterfaceDeclaration.h"
#include "parser/program/program.h"
#include "varbinder/scope.h"
#include "compiler/lowering/phase.h"
#include "public/public.h"

#include <utility>

namespace ark::es2panda::varbinder {

bool Variable::IsExternal([[maybe_unused]] const parser::Program *mainFileProgram) const noexcept
{
    if (decl_ == nullptr) {
        return false;
    }

    if (decl_->IsImportDecl()) {
        return true;
    }

    if (HasFlag(VariableFlags::EXTERNAL)) {
        return true;
    }

    // 使用传入的主文件程序进行比较
    /* if (mainFileProgram != nullptr) {
        auto mainFilePath = mainFileProgram->AbsoluteName();

        // 获取变量声明所在文件路径
        auto *declNode = decl_->Node();
        if (declNode != nullptr) {
            auto *declTopStatement = declNode->GetTopStatement();
            if (declTopStatement != nullptr && declTopStatement->IsETSModule()) {
                auto *declEtsModule = declTopStatement->AsETSModule();
                auto *declProgram = declEtsModule->Program();
                if (declProgram != nullptr) {
                    auto declFilePath = declProgram->AbsoluteName();

                    // 如果变量声明文件与主文件不同，则认为是external
                    if (mainFilePath != declFilePath) {
                        return true;
                    }
                }
            }
        }
    }
 */
    return false;
}

const util::StringView &Variable::Name() const
{
    // Synthetic var has no decl_
    ES2PANDA_ASSERT(decl_ != nullptr);
    return decl_->Name();
}

checker::Type *Variable::TsType() const
{
    if (tsType_ != nullptr) {
        return tsType_;
    }

    ir::AstNode *declNode = decl_->Node();
    if (declNode == nullptr) {
        return nullptr;
    }

    if (declNode->HasAstNodeFlags(ir::AstNodeFlags::CHECKED)) {
        return nullptr;
    }

    if (!compiler::GetPhaseManager()->IsAfterOrEqualCheckerPhase()) {
        return nullptr;
    }

    auto *etsChecker = compiler::GetPhaseManager()->Context()->GetChecker()->AsETSChecker();
    if (etsChecker == nullptr) {
        return nullptr;
    }

    ir::AstNode *current = declNode;
    while (current != nullptr) {
        if (current->IsClassDeclaration() || current->IsTSInterfaceDeclaration()) {
            break;
        }
        current = current->Parent();
    }

    ES2PANDA_ASSERT(current != nullptr && (current->IsClassDeclaration() || current->IsTSInterfaceDeclaration()));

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

    return const_cast<Variable *>(this)->tsType_;
}

LocalVariable::LocalVariable(Decl *decl, VariableFlags flags) : Variable(decl, flags)
{
    if (decl->IsConstDecl() || decl->IsReadonlyDecl()) {
        flags_ |= VariableFlags::READONLY;
    }
}

LocalVariable::LocalVariable(VariableFlags flags) : Variable(flags) {}

LocalVariable *LocalVariable::Copy(ArenaAllocator *allocator, Decl *decl) const
{
    auto *var = allocator->New<LocalVariable>(decl, flags_);
    ES2PANDA_ASSERT(var != nullptr);
    var->vreg_ = vreg_;
    return var;
}

void LocalVariable::SetLexical(Scope *scope)
{
    if (LexicalBound()) {
        return;
    }

    VariableScope *varScope = scope->EnclosingVariableScope();
    ES2PANDA_ASSERT(varScope != nullptr);
    BindLexEnvSlot(varScope->NextSlot());
}

void GlobalVariable::SetLexical([[maybe_unused]] Scope *scope) {}
void ModuleVariable::SetLexical([[maybe_unused]] Scope *scope) {}
void EnumVariable::SetLexical([[maybe_unused]] Scope *scope) {}

void EnumVariable::ResetDecl(Decl *decl)
{
    decl_ = decl;
}

}  // namespace ark::es2panda::varbinder
