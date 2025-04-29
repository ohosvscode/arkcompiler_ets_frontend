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

#include <string_view>
#include "convert_function.h"
#include "public/public.h"

static constexpr std::string_view CONVERT_FUNCTION_REFACTOR = "Convert arrow function or function expression";
static constexpr std::string_view TO_ANONYMOUS_FUNCTION_ACTION = "refactor.rewrite.function.anonymous";
static constexpr std::string_view TO_NAMED_FUNCTION_ACTION = "refactor.rewrite.function.named";
static constexpr std::string_view TO_ARROW_FUNCTION_ACTION = "refactor.rewrite.function.arrow";

namespace ark::es2panda::lsp {
int g_registerConvertFunctionRefactorResult = RegisterConvertFunctionRefactor();

int RegisterConvertFunctionRefactor()
{
    auto convertFunctionRefactor = new ConvertFunctionRefactor();
    RegisterRefactor(std::string(CONVERT_FUNCTION_REFACTOR), std::shared_ptr<Refactor>(convertFunctionRefactor));
    return 0;
}

ConvertFunctionRefactor::ConvertFunctionRefactor()
{
    AddKind(std::string(TO_ANONYMOUS_FUNCTION_ACTION));
    AddKind(std::string(TO_NAMED_FUNCTION_ACTION));
    AddKind(std::string(TO_ARROW_FUNCTION_ACTION));
}

std::vector<ApplicableRefactorInfo> ConvertFunctionRefactor::GetAvailableActions(es2panda_Context *context,
    std::string kind, size_t startPos, size_t endPos)
{
    std::vector<ApplicableRefactorInfo> res {};
    auto ctx = reinterpret_cast<public_lib::Context *>(context);
    auto rootNode = ctx->parserProgram->Ast();
    if (rootNode == nullptr) {
        return res;
    }
    auto statements = rootNode->Statements();
    for (auto statement : statements) {
        if (!statement->IsClassDeclaration()) {
            continue;
        }
        auto body = statement->AsClassDeclaration()->Definition()->Body();
        for (auto node : body) {
            if (std::string(TO_ANONYMOUS_FUNCTION_ACTION).substr(0, kind.length()) != kind &&
                std::string(TO_NAMED_FUNCTION_ACTION).substr(0, kind.length()) != kind) {
                continue;
            }
            if (node->IsClassProperty() && node->AsClassProperty()->Value()->IsArrowFunctionExpression() &&
                node->Start().index >= startPos && node->End().index <= endPos) {
                ApplicableRefactorInfo ari;
                ari.start.line = node->Start().line;
                ari.start.offset = node->Start().index;
                ari.end.line = node->End().line;
                ari.end.offset = node->End().index;
                res.push_back(ari);
            }
        }
    }

    return res;
}
}  // namespace ark::es2panda::lsp