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

#include "lsp/include/register_code_fix/add_missing_declare_property.h"
#include <iostream>
#include "code_fix_provider.h"
#include "internal_api.h"

namespace ark::es2panda::lsp {

void makeChange(ChangeTracker changeTracker, es2panda_Context *context, size_t pos,
                std::vector<ark::es2panda::ir::AstNode *> &fixedNodes)
{
    std::cout << "makechange 1 " << std::endl;

    const auto token = GetTouchingToken(context, pos, false);
    if (token == nullptr || !token->IsIdentifier()) {
        return;
    }
    const auto declaration = token->Parent();
    if (declaration->IsProperty()) {
        fixedNodes.push_back(declaration);
        changeTracker.InsertModifierBefore(context, token, declaration);
    }
}

std::vector<FileTextChanges> getCodeActionsToAddMissingDeclareOnProperty(const CodeFixContext &context)
{
    std::cout << "getCodeActions: getCodeActionsToAddMissingDeclareOnProperty " << std::endl;

    TextChangesContext textChangesContext = {context.host, context.formattingContext, context.preferences};
    std::cout << "getCodeActions: getCodeActionsToAddMissingDeclareOnProperty 1 " << std::endl;

    std::vector<ark::es2panda::ir::AstNode *> fixedNodes;

    auto fileTextChanges = ChangeTracker::With(textChangesContext, [&](ChangeTracker &tracker) {
        std::cout << "With.1 " << std::endl;
        makeChange(tracker, context.context, 3, fixedNodes);
    });
    std::cout << "getCodeActions: getCodeActionsToAddMissingDeclareOnProperty 3 " << std::endl;
    return fileTextChanges;
}

AddMissingDeclareProperty::AddMissingDeclareProperty()
{
    errorCodes = {1001};
    fixIds = {"addMissingDeclareProperty"};
}

std::vector<CodeFixAction> AddMissingDeclareProperty::getCodeActions(const CodeFixContext &context)
{
    std::vector<CodeFixAction> returnedActions;
    std::cout << "getCodeActions: addmissingDeclare " << std::endl;
    auto changes = getCodeActionsToAddMissingDeclareOnProperty(context);
    if (!changes.empty()) {
        CodeFixAction codeAction;
        codeAction.fixName = "DummyFix";
        codeAction.description = "Dummy Fix Description";
        codeAction.changes = changes;
        codeAction.fixId = "addMissingDeclareProperty";
        codeAction.fixAllDescription = "Dummy Fix All Description";
        codeAction.commands = {{"install package", "dummy.ts", "dummy-package"}};
        returnedActions.push_back(codeAction);
    }
    return returnedActions;
}

CombinedCodeActions AddMissingDeclareProperty::getAllCodeActions(const CodeFixAllContext &codeFixAll)
{
    std::vector<ark::es2panda::ir::AstNode *> fixedNodes;
    CodeFixProvider provider;

    const auto changes =
        provider.codeFixAll(codeFixAll, errorCodes, [&](ChangeTracker &tracker, const DiagnosticWithLocation &diag) {
            makeChange(tracker, codeFixAll.context, diag.start, fixedNodes);
        });

    CombinedCodeActions combinedCodeActions;
    combinedCodeActions.changes = changes.changes;
    combinedCodeActions.commands = changes.commands;
    return combinedCodeActions;
}

}  // namespace ark::es2panda::lsp

REGISTER_CODEFIX(AddMissingDeclareProperty, ark::es2panda::lsp::AddMissingDeclareProperty)
