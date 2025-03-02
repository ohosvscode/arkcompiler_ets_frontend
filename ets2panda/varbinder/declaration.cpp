/*
 * Copyright (c) 2021-2024 Huawei Device Co., Ltd.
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

#include "declaration.h"

#include "ir/astNode.h"
#include "es2panda.h"

namespace ark::es2panda::varbinder {

Decl *Decl::DeepClone(ArenaAllocator *allocator, ir::CloneFlags options)
{
    bool allowAllocatorMismatch = options & ir::CloneFlags::ALLOW_ALLOCATOR_MISMATCH;

    if ((options & ir::CloneFlags::SKIP_DECLS) != 0) {
        return (cloneAllocator_ == allocator || allowAllocatorMismatch) ? clone_ : nullptr;
    }

    if (clone_ != nullptr && (cloneAllocator_ == allocator || allowAllocatorMismatch)) {
        return clone_;
    }

    return CloneImpl(allocator, options);
}

Decl *EnumLiteralDecl::CloneImpl(ArenaAllocator *allocator, [[maybe_unused]] ir::CloneFlags options)
{
    auto name = util::UString {name_, allocator}.View();

    if (clone_ = allocator->New<EnumLiteralDecl>(name, nullptr, isConst_); clone_ != nullptr) {
        cloneAllocator_ = allocator;
        auto cloneImpl = clone_->AsEnumLiteralDecl();
        if ((options & ir::CloneFlags::SKIP_DECL_NODES) == 0) {
            cloneImpl->node_ = node_ == nullptr ? nullptr : node_->DeepClone(allocator, nullptr, options);
        }
        return cloneImpl;
    }

    throw util::ThrowableDiagnostic(util::DiagnosticType::FATAL, CLONE_ALLOCATION_ERROR);
}

#define DEFINE_CLONE_ALLOC_NAME_NODE(T)                                                                        \
    Decl *T::CloneImpl(ArenaAllocator *allocator, [[maybe_unused]] ir::CloneFlags options)                     \
    {                                                                                                          \
        auto name = util::UString {name_, allocator}.View();                                                   \
        if (clone_ = allocator->New<T>(allocator, name, nullptr); clone_ != nullptr) {                         \
            cloneAllocator_ = allocator;                                                                       \
            auto cloneImpl = clone_->As##T();                                                                  \
            if ((options & ir::CloneFlags::SKIP_DECL_NODES) == 0) {                                            \
                cloneImpl->node_ = node_ == nullptr ? nullptr : node_->DeepClone(allocator, nullptr, options); \
            }                                                                                                  \
            return cloneImpl;                                                                                  \
        }                                                                                                      \
        throw util::ThrowableDiagnostic(util::DiagnosticType::FATAL, CLONE_ALLOCATION_ERROR);                                             \
    }

#define DEFINE_CLONE_NAME_NODE(T)                                                                              \
    Decl *T::CloneImpl(ArenaAllocator *allocator, [[maybe_unused]] ir::CloneFlags options)                     \
    {                                                                                                          \
        auto name = util::UString {name_, allocator}.View();                                                   \
        if (clone_ = allocator->New<T>(name, nullptr); clone_ != nullptr) {                                    \
            auto cloneImpl = clone_->As##T();                                                                  \
            if ((options & ir::CloneFlags::SKIP_DECL_NODES) == 0) {                                            \
                cloneImpl->node_ = node_ == nullptr ? nullptr : node_->DeepClone(allocator, nullptr, options); \
            }                                                                                                  \
            return cloneImpl;                                                                                  \
        }                                                                                                      \
        throw util::ThrowableDiagnostic(util::DiagnosticType::FATAL, CLONE_ALLOCATION_ERROR);                                             \
    }

#define DEFINE_CLONE_NAME(T)                                                                                   \
    Decl *T::CloneImpl(ArenaAllocator *allocator, [[maybe_unused]] ir::CloneFlags options)                     \
    {                                                                                                          \
        auto name = util::UString {name_, allocator}.View();                                                   \
        if (clone_ = allocator->New<T>(name); clone_ != nullptr) {                                             \
            cloneAllocator_ = allocator;                                                                       \
            auto cloneImpl = clone_->As##T();                                                                  \
            if ((options & ir::CloneFlags::SKIP_DECL_NODES) == 0) {                                            \
                cloneImpl->node_ = node_ == nullptr ? nullptr : node_->DeepClone(allocator, nullptr, options); \
            }                                                                                                  \
            return cloneImpl;                                                                                  \
        }                                                                                                      \
        throw util::ThrowableDiagnostic(util::DiagnosticType::FATAL, CLONE_ALLOCATION_ERROR);                                             \
    }

DEFINE_CLONE_ALLOC_NAME_NODE(InterfaceDecl)
DEFINE_CLONE_NAME_NODE(ClassDecl)
DEFINE_CLONE_ALLOC_NAME_NODE(FunctionDecl)
DEFINE_CLONE_NAME(TypeParameterDecl)
DEFINE_CLONE_NAME(PropertyDecl)
DEFINE_CLONE_NAME(MethodDecl)
DEFINE_CLONE_NAME(EnumDecl)
DEFINE_CLONE_NAME_NODE(TypeAliasDecl)
DEFINE_CLONE_NAME(NameSpaceDecl)
DEFINE_CLONE_NAME(VarDecl)
DEFINE_CLONE_NAME_NODE(LetDecl)
DEFINE_CLONE_NAME_NODE(ConstDecl)
DEFINE_CLONE_NAME_NODE(LabelDecl)
DEFINE_CLONE_NAME_NODE(ReadonlyDecl)
DEFINE_CLONE_NAME(ParameterDecl)
DEFINE_CLONE_NAME_NODE(AnnotationDecl)
DEFINE_CLONE_NAME_NODE(AnnotationUsage)

Decl *ImportDecl::CloneImpl(ArenaAllocator *allocator, [[maybe_unused]] ir::CloneFlags options)
{
    auto importName = util::UString {importName_, allocator}.View();
    auto localName = util::UString {name_, allocator}.View();

    if (clone_ = allocator->New<ImportDecl>(importName, localName, nullptr); clone_ != nullptr) {
        cloneAllocator_ = allocator;
        auto cloneImpl = clone_->AsImportDecl();
        if ((options & ir::CloneFlags::SKIP_DECL_NODES) == 0) {
            cloneImpl->node_ = node_ == nullptr ? nullptr : node_->DeepClone(allocator, nullptr, options);
        }
        return cloneImpl;
    }

    throw util::ThrowableDiagnostic(util::DiagnosticType::FATAL, CLONE_ALLOCATION_ERROR);
}

Decl *ExportDecl::CloneImpl(ArenaAllocator *allocator, [[maybe_unused]] ir::CloneFlags options)
{
    auto exportName = util::UString {exportName_, allocator}.View();
    auto localName = util::UString {name_, allocator}.View();
    if (clone_ = allocator->New<ExportDecl>(exportName, localName, nullptr); clone_ != nullptr) {
        cloneAllocator_ = allocator;
        auto cloneImpl = clone_->AsExportDecl();
        if ((options & ir::CloneFlags::SKIP_DECL_NODES) == 0) {
            cloneImpl->node_ = node_ == nullptr ? nullptr : node_->DeepClone(allocator, nullptr, options);
        }
        return cloneImpl;
    }

    throw util::ThrowableDiagnostic(util::DiagnosticType::FATAL, CLONE_ALLOCATION_ERROR);
}

}  // namespace ark::es2panda::varbinder
