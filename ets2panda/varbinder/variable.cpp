/**
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "variable.h"

#include "checker/types/type.h"
#include "varbinder/scope.h"

#include <utility>

namespace ark::es2panda::varbinder {

LocalVariable::LocalVariable(Decl *decl, VariableFlags flags) : Variable(decl, flags)
{
    if (decl != nullptr && (decl->IsConstDecl() || decl->IsReadonlyDecl())) {
        flags_ |= VariableFlags::READONLY;
    }
}

LocalVariable::LocalVariable(VariableFlags flags) : Variable(flags) {}

const util::StringView &Variable::Name() const
{
    return decl_->Name();
}

LocalVariable *LocalVariable::Copy(ArenaAllocator *allocator, Decl *decl) const
{
    auto *var = allocator->New<LocalVariable>(decl, flags_);
    var->vreg_ = vreg_;
    return var;
}

void LocalVariable::SetLexical(Scope *scope)
{
    if (LexicalBound()) {
        return;
    }

    VariableScope *varScope = scope->EnclosingVariableScope();

    BindLexEnvSlot(varScope->NextSlot());
}

void GlobalVariable::SetLexical([[maybe_unused]] Scope *scope) {}
void ModuleVariable::SetLexical([[maybe_unused]] Scope *scope) {}
void EnumVariable::SetLexical([[maybe_unused]] Scope *scope) {}

void EnumVariable::ResetDecl(Decl *decl)
{
    decl_ = decl;
}

Variable *Variable::DeepClone(ArenaAllocator *allocator, ir::CloneFlags options)
{
    bool allowAllocatorMismatch = options & ir::CloneFlags::ALLOW_ALLOCATOR_MISMATCH;

    if ((options & ir::CloneFlags::SKIP_VARIABLES) != 0) {
        return nullptr;
    }

    if (clone_ != nullptr && (cloneAllocator_ == allocator || allowAllocatorMismatch)) {
        return clone_;
    }

    return CloneBase(allocator, CloneImpl(allocator, options), options);
}

Variable *Variable::CloneBase(ArenaAllocator *allocator, Variable *clone, [[maybe_unused]] ir::CloneFlags options)
{
    clone->flags_ = flags_;

    if ((options & ir::CloneFlags::SKIP_VARIABLE_SCOPES) == 0) {
        clone->scope_ = scope_ == nullptr ? nullptr : scope_->DeepClone(allocator, options);
    }

    if ((options & ir::CloneFlags::SKIP_VARIABLE_DECLS) == 0) {
        clone->decl_ = decl_ == nullptr ? nullptr : decl_->DeepClone(allocator, options);
    }

    if ((options & ir::CloneFlags::SKIP_VARIABLE_TYPES) == 0) {
        clone->tsType_ = tsType_ == nullptr ? nullptr : tsType_->DeepClone(allocator, options);
    }

    return clone;
}

Variable *LocalVariable::CloneImpl(ArenaAllocator *allocator, [[maybe_unused]] ir::CloneFlags options)
{
    if (clone_ = allocator->New<LocalVariable>(nullptr, flags_); clone_ != nullptr) {
        cloneAllocator_ = allocator;
        auto cloneImpl = clone_->AsLocalVariable();
        cloneImpl->vreg_ = vreg_;
        return cloneImpl;
    }

    throw util::ThrowableDiagnostic(util::DiagnosticType::FATAL, CLONE_ALLOCATION_ERROR);
}

Variable *GlobalVariable::CloneImpl(ArenaAllocator *allocator, [[maybe_unused]] ir::CloneFlags options)
{
    if (clone_ = allocator->New<GlobalVariable>(nullptr, flags_); clone_ != nullptr) {
        cloneAllocator_ = allocator;
        auto cloneImpl = clone_->AsGlobalVariable();
        return cloneImpl;
    }

    throw util::ThrowableDiagnostic(util::DiagnosticType::FATAL, CLONE_ALLOCATION_ERROR);
}

Variable *ModuleVariable::CloneImpl(ArenaAllocator *allocator, [[maybe_unused]] ir::CloneFlags options)
{
    if (clone_ = allocator->New<ModuleVariable>(nullptr, flags_); clone_ != nullptr) {
        cloneAllocator_ = allocator;
        auto cloneImpl = clone_->AsModuleVariable();
        cloneImpl->moduleReg_ = moduleReg_;
        if (!exoticName_.Empty()) {
            cloneImpl->exoticName_ = util::UString {exoticName_, allocator}.View();
        }
        return cloneImpl;
    }

    throw util::ThrowableDiagnostic(util::DiagnosticType::FATAL, CLONE_ALLOCATION_ERROR);
}

Variable *EnumVariable::CloneImpl(ArenaAllocator *allocator, [[maybe_unused]] ir::CloneFlags options)
{
    if (clone_ = allocator->New<EnumVariable>(nullptr, backReference_); clone_ != nullptr) {
        cloneAllocator_ = allocator;
        auto cloneImpl = clone_->AsEnumVariable();
        /// NOTE(mivanov): value_ may hold StringView, which is not cloned here
        cloneImpl->value_ = value_;
        return cloneImpl;
    }

    throw util::ThrowableDiagnostic(util::DiagnosticType::FATAL, CLONE_ALLOCATION_ERROR);
}

}  // namespace ark::es2panda::varbinder
