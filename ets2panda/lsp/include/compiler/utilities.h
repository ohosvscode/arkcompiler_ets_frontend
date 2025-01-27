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

#ifndef UTILITIES_H
#define UTILITIES_H

#include "../../include/compiler/scanner.h"
#include "../../include/compiler/nodeTests.h"
#include "../global_enums.h"

namespace ark::es2panda::lsp {
    enum LanguageVariant getLanguageVariant(enum ScriptKind scriptKind);

    bool isInfinityOrNaNString(string name);

    bool isInJSFile(const ir::AstNode& node);

    bool IsVarConst(ir::AstNode* node);

    static ir::AstNode* getRootDeclaration(ir::AstNode* node);

    bool isParameterDeclaration(ir::AstNode* node);

    std::string usingSingleLineStringWriter(const std::function<void(GlobalEnums::EmitTextWriter)>& action);

    template <typename T> T* findChildOfKind(ir::AstNode* n, int kind, File& file);

    ir::AstNode* getEffectiveReturnTypeNode(ir::AstNode* node);

}

#endif //UTILITIES_H
