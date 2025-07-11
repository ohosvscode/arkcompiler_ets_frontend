/**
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

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <ostream>
#include <string>
#include <cstring>
#include "util.h"
#include "util/es2pandaMacros.h"
#include "ir/statements/blockStatement.h"
#include "ir/statements/classDeclaration.h"
#include "ir/base/classElement.h"
#include "ir/base/classDefinition.h"
#include "public/es2panda_lib.h"

// NOLINTBEGIN

static es2panda_Impl *impl = nullptr;
static constexpr size_t FIRST_INDEX = 0;
static constexpr size_t SECOND_INDEX = 1;
static constexpr size_t THIRD_INDEX = 2;
static constexpr size_t FOURTH_INDEX = 3;
static constexpr size_t PUBLIC_SIZE = 6;
static constexpr size_t PROTECTED_SIZE = 9;
static constexpr size_t PRIVATE_SIZE = 7;
static auto source = std::string(
    "class A {\n\
    B: int = 1;\n\
    public C: string = \"hello\";\n\
    protected D: boolean = true;\n\
    private E: number = 42;\n}");

static bool CheckAccessModifierSourcePos(const ark::es2panda::lexer::SourcePosition *accessModifierPos,
                                         ark::es2panda::lexer::SourcePosition classElementPos,
                                         size_t accessModifierSize)
{
    if (accessModifierPos == nullptr) {
        return false;
    }
    constexpr size_t SPACE_SIZE = 1;
    if (accessModifierPos->line != classElementPos.line) {
        return false;
    }
    if (classElementPos.index != accessModifierPos->index + accessModifierSize + SPACE_SIZE) {
        return false;
    }

    return true;
}

static ark::es2panda::lexer::SourcePosition *GetAccessModifierSourcePos(es2panda_Context *context,
                                                                        ark::es2panda::ir::ClassElement *classElement)
{
    es2panda_AstNode *node = reinterpret_cast<es2panda_AstNode *>(classElement);
    const es2panda_SourcePosition *sourcePosConst = impl->ClassElementAccessModifierSourcePosConst(context, node);
    auto *sourcePos = const_cast<es2panda_SourcePosition *>(sourcePosConst);
    return reinterpret_cast<ark::es2panda::lexer::SourcePosition *>(sourcePos);
}

static bool FullCheckAccessModifierSourcePos(es2panda_Context *context, ark::es2panda::ir::BlockStatement *rootAst)
{
    ark::es2panda::ir::ClassDefinition *classDef = nullptr;
    for (auto &node : rootAst->Statements()) {
        if (!node->IsClassDeclaration()) {
            continue;
        }
        classDef = node->AsClassDeclaration()->Definition();
        if (classDef->Ident()->Name() != "A") {
            continue;
        }
    }
    auto &body = classDef->Body();
    if (!body[FIRST_INDEX]->AsClassElement()->IsPublic() ||
        !(GetAccessModifierSourcePos(context, body[FIRST_INDEX]->AsClassElement()) == nullptr)) {
        return false;
    }
    if (!body[SECOND_INDEX]->AsClassElement()->IsPublic() ||
        (GetAccessModifierSourcePos(context, body[SECOND_INDEX]->AsClassElement()) == nullptr)) {
        return false;
    }
    if (!CheckAccessModifierSourcePos(GetAccessModifierSourcePos(context, body[SECOND_INDEX]->AsClassElement()),
                                      body[SECOND_INDEX]->AsClassElement()->Range().start, PUBLIC_SIZE)) {
        return false;
    }
    if (!body[THIRD_INDEX]->AsClassElement()->IsProtected() ||
        (GetAccessModifierSourcePos(context, body[THIRD_INDEX]->AsClassElement()) == nullptr)) {
        return false;
    }
    if (!CheckAccessModifierSourcePos(GetAccessModifierSourcePos(context, body[THIRD_INDEX]->AsClassElement()),
                                      body[THIRD_INDEX]->AsClassElement()->Range().start, PROTECTED_SIZE)) {
        return false;
    }
    if (!body[FOURTH_INDEX]->AsClassElement()->IsPrivate() ||
        (GetAccessModifierSourcePos(context, body[FOURTH_INDEX]->AsClassElement()) == nullptr)) {
        return false;
    }
    if (!CheckAccessModifierSourcePos(GetAccessModifierSourcePos(context, body[FOURTH_INDEX]->AsClassElement()),
                                      body[FOURTH_INDEX]->AsClassElement()->Range().start, PRIVATE_SIZE)) {
        return false;
    }
    return true;
}

int main(int argc, char **argv)
{
    if (argc < MIN_ARGC) {
        return 1;
    }

    if (GetImpl() == nullptr) {
        return NULLPTR_IMPL_ERROR_CODE;
    }
    impl = GetImpl();
    const char **args = const_cast<const char **>(&(argv[1]));
    auto config = impl->CreateConfig(argc - 1, args);
    auto context = impl->CreateContextFromString(config, source.data(), argv[argc - 1]);
    if (context == nullptr) {
        std::cerr << "FAILED TO CREATE CONTEXT" << std::endl;
        impl->DestroyContext(context);
        impl->DestroyConfig(config);
        return NULLPTR_CONTEXT_ERROR_CODE;
    }

    impl->ProceedToState(context, ES2PANDA_STATE_PARSED);
    CheckForErrors("PARSE", context);
    auto *program = impl->ContextProgram(context);
    auto *rootAst = reinterpret_cast<ark::es2panda::ir::BlockStatement *>(impl->ProgramAst(context, program));
    if (!FullCheckAccessModifierSourcePos(context, rootAst)) {
        impl->DestroyContext(context);
        impl->DestroyConfig(config);
        return PROCEED_ERROR_CODE;
    }

    if (impl->ContextState(context) == ES2PANDA_STATE_ERROR) {
        return PROCEED_ERROR_CODE;
    }
    impl->DestroyContext(context);
    impl->DestroyConfig(config);

    return 0;
}

// NOLINTEND