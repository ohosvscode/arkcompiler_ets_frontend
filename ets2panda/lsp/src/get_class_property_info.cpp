/**
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at*
 *
 * http://www.apache.org/licenses/LICENSE-2.0*
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <ctime>
#include <string>
#include <vector>

#include "get_class_property_info.h"
#include "compiler/lowering/util.h"

namespace ark::es2panda::lsp {

ir::AstNode *FindClassDefinitionNode(parser::Program *pprogram, const size_t &pos)
{
    auto ast = pprogram->Ast();
    return ast->FindChild([pos](ir::AstNode *node) {
        if (node == nullptr) {
            return false;
        }
        if (node->Start().index > pos || node->End().index < pos) {
            return false;
        }
        return node->IsClassDeclaration();
    });
}

void GetClassDefinition(ir::AstNode *classNode, std::vector<FieldsInfo> &fields)
{
    FieldsInfo info;
    info.name = GetIdentifierName(classNode);
    size_t start = classNode->Start().index;
    size_t end = classNode->End().index;

    auto nodePredicate = [start, end, &info](ir::AstNode *node) {
        if (node == nullptr) {
            return false;
        }
        if (node->Start().index < start || node->End().index > end) {
            return false;
        }
        if (!node->IsClassProperty()) {
            return false;
        }

        std::optional<std::vector<std::string>> modifierKindsOpt;
        modifierKindsOpt.emplace();
        if (node->IsPublic()) {
            modifierKindsOpt->push_back("public");
        } else if (node->IsPrivate()) {
            modifierKindsOpt->push_back("private");
        } else if (node->IsProtected()) {
            modifierKindsOpt->push_back("protected");
        }
        if (node->IsStatic()) {
            modifierKindsOpt->push_back("static");
        }
        if (node->IsReadonly()) {
            modifierKindsOpt->push_back("readonly");
        }
        FieldListProperty prop(ScriptElementKind::MEMBER_VARIABLE_ELEMENT, std::move(modifierKindsOpt),
                               GetIdentifierName(node), static_cast<int>(node->Start().index),
                               static_cast<int>(node->End().index));
        info.properties.push_back(prop);
        return false;
    };
    classNode->FindChild(nodePredicate);
    fields.push_back(info);
}

ir::AstNode *GetEffectiveBaseTypeNode(parser::Program *program, const ir::AstNode *node)
{
    if (node == nullptr || !node->IsClassDeclaration()) {
        return nullptr;
    }
    auto super = node->AsClassDeclaration()->Definition()->Super();
    if (super == nullptr || !super->IsETSTypeReference()) {
        return nullptr;
    }
    auto typeName = super->AsETSTypeReference()->Part()->Name();
    if (typeName == nullptr || !typeName->IsIdentifier()) {
        return nullptr;
    }
    auto idNode = typeName->AsIdentifier();
    auto declaration = compiler::DeclarationFromIdentifier(idNode);
    if (declaration == nullptr || !declaration->IsClassDefinition()) {
        return nullptr;
    }
    size_t startPos = declaration->Range().start.index + 1;
    return FindClassDefinitionNode(program, startPos);
}

void GetSuperClassDefinition(parser::Program *program, std::vector<FieldsInfo> &fields,
                             ark::es2panda::ir::AstNode *classNode)
{
    while (classNode != nullptr) {
        auto baseNode = GetEffectiveBaseTypeNode(program, classNode);
        if (baseNode != nullptr) {
            GetClassDefinition(baseNode, fields);
        }
        classNode = baseNode;
    }
}

std::vector<FieldsInfo> GetClassPropertyInfo(Initializer &initializer, const SourceFile &file, size_t pos)
{
    auto filePath = std::string {file.filePath};
    auto fileContent = std::string {file.source};

    auto context = initializer.CreateContext(filePath.c_str(), ES2PANDA_STATE_CHECKED, fileContent.c_str());
    auto pctx = reinterpret_cast<public_lib::Context *>(context);
    auto program = pctx->parserProgram;
    std::vector<FieldsInfo> fields;
    if (program == nullptr) {
        initializer.DestroyContext(context);
        return fields;
    }

    auto classNode = FindClassDefinitionNode(program, pos);
    if (classNode == nullptr) {
        initializer.DestroyContext(context);
        return fields;
    }

    GetClassDefinition(classNode, fields);
    GetSuperClassDefinition(program, fields, classNode);

    initializer.DestroyContext(context);
    return fields;
}
}  // namespace ark::es2panda::lsp