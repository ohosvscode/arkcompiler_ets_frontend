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

#include "constCharToStringLowering.h"

#include "checker/ETSchecker.h"

namespace ark::es2panda::compiler {

std::string_view ConstCharToStringLowering::Name() const
{
    return "ConstCharToStringLowering";
}

ir::AstNode *TryConvertToStringLiteral(checker::ETSChecker *checker, ir::AstNode *ast)
{
    if (!ast->HasAstNodeFlags(ir::AstNodeFlags::CONVERT_TO_STRING) || !ast->IsExpression() ||
        ast->AsExpression()->TsType() == nullptr || !ast->AsExpression()->TsType()->IsCharType()) {
        return nullptr;
    }

    auto type = ast->AsExpression()->TsType()->AsCharType();
    if (!type->IsConstantType()) {
        return nullptr;
    }

    auto parent = ast->Parent();
    auto value = type->GetValue();

    std::string utf8Str;
    util::StringView::Utf8Encode(&utf8Str, static_cast<char32_t>(value));

    auto newValue = checker->Allocator()->New<ir::StringLiteral>(util::UString(utf8Str, checker->Allocator()).View());

    newValue->SetParent(parent);
    newValue->SetRange(ast->Range());

    newValue->Check(checker);
    return newValue;
}

bool ConstCharToStringLowering::PerformForModule(public_lib::Context *const ctx, parser::Program *const program)
{
    auto *const checker = ctx->checker->AsETSChecker();

    program->Ast()->TransformChildrenRecursively(
        // clang-format off
        [checker](ir::AstNode *ast) -> ir::AstNode* {
            // clang-format on
            if (auto newValue = TryConvertToStringLiteral(checker, ast); newValue != nullptr) {
                return newValue;
            }

            return ast;
        },
        Name());

    return true;
}

}  // namespace ark::es2panda::compiler
