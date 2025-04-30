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
    UNKNOWN,
    WARNING,
    KEYWORD,
    SCRIPT,
    MODULE,
    CLASS_ELEMENT,
    LOCAL_CLASS_ELEMENT,
    STRUCT_ELEMENT,
    INTERFACE_ELEMENT,
    TYPE_ELEMENT,
    ENUM_ELEMENT,
    ENUM_MEMBER_ELEMENT,
    VARIABLE_ELEMENT,
    LOCAL_VARIABLE_ELEMENT,
    FUNCTION_ELEMENT,
    LOCAL_FUNCTION_ELEMENT,
    MEMBER_FUNCTION_ELEMENT,
    MEMBER_GET_ACCESSOR_ELEMENT,
    MEMBER_SET_ACCESSOR_ELEMENT,
    MEMBER_VARIABLE_ELEMENT,
    CONSTRUCTOR_IMPLEMENTATION_ELEMENT,
    CALLS_SIGNATURE_ELEMENT,
    INDEX_SIGNATURE_ELEMENT,
    CONSTRUCT_SIGNATURE_ELEMENT,
    PARAMETER_ELEMENT,
    TYPE_PARAMETER_ELEMENT,
    PRIMITIVE_TYPE,
    LABEL,
    ALIAS,
    CONST_ELEMENT,
    LET_ELEMENT,
    DIRECTORY,
    EXTERNAL_MODULE_NAME,
    JSX_ATTRIBUTE,
    STRING,
    LINK,
    LINK_NAME,
    LINK_TEXT
};

struct FieldListProperty {
    ScriptElementKind kind;
    std::optional<std::vector<std::string>> modifierKinds;
    std::string displayName;
    int start;
    int end;
    FieldListProperty(ScriptElementKind k, std::optional<std::vector<std::string>> m, std::string &d, int s, int e)
        : kind(k), modifierKinds(std::move(m)), displayName(d), start(s), end(e)
    {
    }
};

struct FieldsInfo {
    std::string name;
    std::vector<FieldListProperty> properties;
    bool operator<(const FieldsInfo &other) const
    {
        return name < other.name;
    }
};

struct ScriptElementKindWrapper {
public:
    static std::string ToString(ScriptElementKind kind)
    {
        static constexpr std::array<const char *, 40> K_NAMES {"",  // UNKNOWN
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
        if (static_cast<size_t>(kind) < K_NAMES.size()) {
            return K_NAMES[static_cast<size_t>(kind)];
        }
        return "";
    }
};

struct TextChange {
    TextSpan span;
    std::string newText;
};

struct FileTextChanges {
    std::string fileName;
    const std::vector<TextChange> textChanges_;
    bool isNewFile;

    FileTextChanges(std::string fileName, std::vector<TextChange> textChanges, bool isNewFile)
        : fileName(std::move(fileName)), textChanges_(std::move(textChanges)), isNewFile(isNewFile)
    {
    }
};

struct InstallPackageAction {
    const std::string type_;
    std::optional<std::string> file;
    std::optional<std::string> packageName;

    InstallPackageAction() : type_("install package") {}
};

using CodeActionCommand = InstallPackageAction;

struct RefactorEditInfo {
    std::vector<FileTextChanges> edits;
    std::optional<std::string> renameFilename;
    std::optional<int> renameNumber;
    std::optional<std::vector<CodeActionCommand>> commands;
};
// NOLINTEND(misc-non-private-member-variables-in-classes)

std::vector<FieldsInfo> GetClassPropertyInfo(ark::es2panda::lsp::Initializer &initializer, const SourceFile &file,
                                             size_t pos);
}  // namespace ark::es2panda::lsp

#endif