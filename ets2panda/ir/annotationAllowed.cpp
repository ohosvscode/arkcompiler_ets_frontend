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

#include "annotationAllowed.h"
#include "base/classElement.h"
#include "ir/statements/blockStatement.h"
#include "ir/typed.h"

namespace ark::es2panda::ir {

template <>
AstNode *AnnotationAllowed<ClassElement>::CloneBase(ArenaAllocator *allocator, AstNode *clone,
                                                    [[maybe_unused]] CloneFlags options)
{
    auto cloneImpl = static_cast<AnnotationAllowed<ClassElement> *>(clone);

    for (auto annotation : annotations_) {
        cloneImpl->annotations_.push_back(annotation->DeepClone(allocator, cloneImpl, options)->AsAnnotationUsage());
    }

    return ClassElement::CloneBase(allocator, clone, options);
}

template <>
AstNode *AnnotationAllowed<TypedStatement>::CloneBase(ArenaAllocator *allocator, AstNode *clone,
                                                      [[maybe_unused]] CloneFlags options)
{
    auto cloneImpl = static_cast<AnnotationAllowed<TypedStatement> *>(clone);

    for (auto annotation : annotations_) {
        cloneImpl->annotations_.push_back(annotation->DeepClone(allocator, cloneImpl, options)->AsAnnotationUsage());
    }

    return TypedStatement::CloneBase(allocator, clone, options);
}

template <>
AstNode *AnnotationAllowed<BlockStatement>::CloneBase(ArenaAllocator *allocator, AstNode *clone,
                                                      [[maybe_unused]] CloneFlags options)
{
    auto cloneImpl = static_cast<AnnotationAllowed<BlockStatement> *>(clone);

    for (auto annotation : annotations_) {
        cloneImpl->annotations_.push_back(annotation->DeepClone(allocator, cloneImpl, options)->AsAnnotationUsage());
    }

    return BlockStatement::CloneBase(allocator, clone, options);
}

template <>
AstNode *AnnotationAllowed<TypedAstNode>::CloneBase(ArenaAllocator *allocator, AstNode *clone,
                                                    [[maybe_unused]] CloneFlags options)
{
    auto cloneImpl = static_cast<AnnotationAllowed<TypedAstNode> *>(clone);

    for (auto annotation : annotations_) {
        cloneImpl->annotations_.push_back(annotation->DeepClone(allocator, cloneImpl, options)->AsAnnotationUsage());
    }

    return TypedAstNode::CloneBase(allocator, clone, options);
}

template <>
AstNode *AnnotationAllowed<AstNode>::CloneBase(ArenaAllocator *allocator, AstNode *clone,
                                               [[maybe_unused]] CloneFlags options)
{
    auto cloneImpl = static_cast<AnnotationAllowed<AstNode> *>(clone);

    for (auto annotation : annotations_) {
        cloneImpl->annotations_.push_back(annotation->DeepClone(allocator, cloneImpl, options)->AsAnnotationUsage());
    }

    return AstNode::CloneBase(allocator, clone, options);
}

template <>
AstNode *AnnotationAllowed<Statement>::CloneBase(ArenaAllocator *allocator, AstNode *clone,
                                                 [[maybe_unused]] CloneFlags options)
{
    auto cloneImpl = static_cast<AnnotationAllowed<Statement> *>(clone);

    for (auto annotation : annotations_) {
        cloneImpl->annotations_.push_back(annotation->DeepClone(allocator, cloneImpl, options)->AsAnnotationUsage());
    }

    return Statement::CloneBase(allocator, clone, options);
}

template <>
AstNode *AnnotationAllowed<Expression>::CloneBase(ArenaAllocator *allocator, AstNode *clone,
                                                  [[maybe_unused]] CloneFlags options)
{
    auto cloneImpl = static_cast<AnnotationAllowed<Expression> *>(clone);

    for (auto annotation : annotations_) {
        cloneImpl->annotations_.push_back(annotation->DeepClone(allocator, cloneImpl, options)->AsAnnotationUsage());
    }

    return Expression::CloneBase(allocator, clone, options);
}
}  // namespace ark::es2panda::ir
