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

#ifndef CODE_FIX_TYPES_H
#define CODE_FIX_TYPES_H

#include <string>
#include <vector>
#include <cstddef>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include "../user_preferences.h"
#include "../cancellation_token.h"
#include "../types.h"
#include "../api.h"
#include "es2panda.h"
#include "public/es2panda_lib.h"
#include "public/public.h"

namespace ark::es2panda::lsp {

enum DiagnosticCategory { WARNING, ERROR, SUGGESTION, MESSAGE };

struct DiagnosticMessage {
    std::string key;
    DiagnosticCategory category;
    size_t code;
    std::string message;
    std::string reportsUnnecessary = {};
    std::string reportsDeprecated = {};
    bool elidedInCompatabilityPyramid;
};
struct DiagnosticAndArguments {
    DiagnosticMessage message;
    std::vector<std::string> arguments;
};

struct InstallPackageAction {
    std::string type = "install package";
    std::string file;
    std::string packageName;
};
using CodeActionCommand = InstallPackageAction;

struct CodeAction {
    std::string description;
    std::vector<FileTextChanges> changes;
    std::vector<CodeActionCommand> commands;
};
struct CombinedCodeActions {
    std::vector<FileTextChanges> changes;
    std::vector<CodeActionCommand> commands;
};
struct CodeFixAction : CodeAction {
    std::string fixName;
    std::string fixId = {};
    std::string fixAllDescription = {};
};

struct CodeFixContextBase : TextChangesContext {
    es2panda_Context *context;
    CancellationToken cancellationToken;
};

struct CodeFixAllContext : CodeFixContextBase {
    std::string fixId = {};
};

struct DiagnosticWithLocation : Diagnostic {
    SourceFile file;
    size_t start;
    size_t length;
};

struct CodeFixContext : CodeFixContextBase {
    int errorCode = 0;
    TextSpan span = {0, 0};
};

class CodeFixRegistration {
public:
    std::vector<int> errorCodes;
    std::vector<std::string> fixIds;
    CodeFixRegistration() = default;
    virtual std::vector<CodeFixAction> getCodeActions(const CodeFixContext &) = 0;
    virtual CombinedCodeActions getAllCodeActions(const CodeFixAllContext &) = 0;

    virtual ~CodeFixRegistration() {};
};

}  // namespace ark::es2panda::lsp

#endif
