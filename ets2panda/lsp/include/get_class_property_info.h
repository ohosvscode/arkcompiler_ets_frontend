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

#ifndef GET_CLASS_PROPERTY_INFO_H
#define GET_CLASS_PROPERTY_INFO_H

#include <cstddef>
#include <string>
#include <tuple>
#include <vector>

#include "api.h"
#include "cancellation_token.h"
#include "es2panda.h"
#include "internal_api.h"
#include "public/public.h"

namespace ark::es2panda::lsp {
// NOLINTBEGIN(misc-non-private-member-variables-in-classes)
enum class ScriptElementKind {
    unknown,
    warning,
    keyword,
    script,
    module,
    classElement,
    localClassElement,
    structElement,
    interfaceElement,
    typeElement,
    enumElement,
    enumMemberElement,
    variableElement,
    localVariableElement,
    functionElement,
    localFunctionElement,
    memberFunctionElement,
    memberGetAccessorElement,
    memberSetAccessorElement,
    memberVariableElement,
    constructorImplementationElement,
    callsSignatureElement,
    indexSignatureElement,
    constructSignatureElement,
    parameterElement,
    typeParameterElement,
    primitiveType,
    label,
    alias,
    constElement,
    letElement,
    directory,
    externalModuleName,
    jsxAttribute,
    string,
    link,
    linkName,
    linkText
};

typedef struct FieldListProperty {
    ScriptElementKind kind;
    std::optional<std::vector<std::string>> modifierKinds;
    std::string displayName;
    int start;
    int end;
} FieldListProperty;

typedef struct FieldsInfo {
    std::string name;
    std::vector<FieldListProperty> properties;
    bool operator<(const FieldsInfo &other) const
    {
        return name < other.name;
    }
} FieldsInfo;

typedef struct ScriptElementKindWrapper {
public:
    static std::string to_string(ScriptElementKind kind)
    {
        static const char *const names[] {"",  // unknown
                                          "warning",
                                          "keyword",
                                          "script",
                                          "module",
                                          "class",
                                          "local class",
                                          "struct",
                                          "interface",
                                          "type",
                                          "enum",
                                          "enum member",
                                          "var",
                                          "local var",
                                          "function",
                                          "local function",
                                          "method",
                                          "getter",
                                          "setter",
                                          "property",
                                          "constructor",
                                          "call",
                                          "index",
                                          "construct",
                                          "parameter",
                                          "type parameter",
                                          "primitive type",
                                          "label",
                                          "alias",
                                          "const",
                                          "let",
                                          "directory",
                                          "external module name",
                                          "JSX attribute",
                                          "string",
                                          "link",
                                          "link name",
                                          "link text"};
        const size_t size = sizeof(names) / sizeof(names[0]);
        if (static_cast<size_t>(kind) < size) {
            return names[static_cast<size_t>(kind)];
        }
        return "";
    }

    static std::string fieldListPropertyToJson(const FieldListProperty &prop)
    {
        std::stringstream ss;
        ss << "{"
           << "\"kind\":\"" << ScriptElementKindWrapper::to_string(prop.kind) << "\","
           << "\"modifierKinds\":";
        if (prop.modifierKinds) {
            ss << "[";
            bool first = true;
            for (const auto &mod : *prop.modifierKinds) {
                if (!first)
                    ss << ",";
                ss << "\"" << mod << "\"";
                first = false;
            }
            ss << "]";
        } else {
            ss << "null";
        }
        ss << ",\"displayName\":\"" << prop.displayName << "\","
           << "\"start\":" << prop.start << ","
           << "\"end\":" << prop.end << "}";
        return ss.str();
    }

    static std::string fieldsInfoToJson(const FieldsInfo &info)
    {
        std::stringstream ss;
        ss << "{"
           << "\"name\":\"" << info.name << "\","
           << "\"properties\":[";
        bool first = true;
        for (const auto &prop : info.properties) {
            if (!first)
                ss << ",";
            ss << ScriptElementKindWrapper::fieldListPropertyToJson(prop);
            first = false;
        }
        ss << "]}";
        return ss.str();
    }
} ScriptElementKindWrapper;

typedef struct TextChange {
    TextSpan span;
    std::string newText;
} TextChange;

typedef struct FileTextChanges {
    std::string fileName;
    const std::vector<TextChange> textChanges;
    bool isNewFile;
    FileTextChanges(std::string fileName, std::vector<TextChange> textChanges, bool isNewFile)
        : fileName(std::move(fileName)), textChanges(std::move(textChanges)), isNewFile(isNewFile)
    {
    }
} FileTextChanges;

typedef struct InstallPackageAction {
    const std::string type;
    std::optional<std::string> file;
    std::optional<std::string> packageName;
    InstallPackageAction() : type("install package") {}
} InstallPackageAction;

using CodeActionCommand = InstallPackageAction;

typedef struct RefactorEditInfo {
    std::vector<FileTextChanges> edits;
    std::optional<std::string> renameFilename;
    std::optional<int> renameNumber;
    std::optional<std::vector<CodeActionCommand>> commands;
} RefactorEditInfo;
// NOLINTEND(misc-non-private-member-variables-in-classes)

std::vector<FieldsInfo> GetClassPropertyInfo(ark::es2panda::lsp::Initializer &initializer, const SourceFile &file,
                                             size_t pos);
}  // namespace ark::es2panda::lsp

#endif