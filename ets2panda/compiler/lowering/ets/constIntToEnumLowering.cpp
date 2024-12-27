/**
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "constIntToEnumLowering.h"

#include "checker/ETSchecker.h"
#include "compiler/lowering/util.h"

namespace ark::es2panda::compiler {

using AstNodePtr = ir::AstNode *;

static bool PreCheckNode(checker::ETSChecker *checker , ir::AstNode *node)
{
    auto type = node->AsExpression()->TsType();
    if (!type->IsIntType()) {
        checker->LogTypeError("Cannot convert non-int value to Enum", node->Start());
        return false;
    }

    if (!node->IsNumberLiteral() && !node->IsIdentifier()) {
        checker->LogTypeError("Cannot convert constant expression to Enum", node->Start());
        return false;
    }

    if (!type->HasTypeFlag(checker::TypeFlag::CONSTANT)) {
        checker->LogTypeError("Cannot convert non constant int to Enum", node->Start());
        return false;
    }
    return true;
}

std::string_view ConstIntToEnumLowering::Name() const
{
    return "ConstIntToEnumLowering";
}

ir::AstNode *ConstIntToEnumLowering::TryConvertToEnum(ir::AstNode *ast)
{
    auto *const checker = context_->checker->AsETSChecker();
    auto *const varbinder = context_->checker->VarBinder()->AsETSBinder();

    if (!ast->HasBoxingUnboxingFlags(ir::BoxingUnboxingFlags::BOX_TO_ENUM) || !ast->IsExpression() ||
        ast->AsExpression()->TsType() == nullptr ||
        !ast->AsExpression()->TsType()->HasTypeFlag(checker::TypeFlag::ETS_NUMERIC) || !PreCheckNode(checker, ast)) {
        return nullptr;
    }

    auto intType = ast->AsExpression()->TsType()->AsIntType();
    auto parent = ast->Parent();
    auto enumType = ast->Variable()->TsType()->AsETSEnumType();
    ir::TSEnumMember *member = enumType->LookupIntConstant(intType);

    if (member == nullptr) {
        checker->LogTypeError({"No enum constant with the given value in ", enumType}, ast->Start());
        return nullptr;
    }

    auto *enumIdent = member->Parent()->AsTSEnumDeclaration()->Key()->Clone(checker->Allocator(), nullptr);
    auto *memberIdent = member->Key()->AsIdentifier()->Clone(checker->Allocator(), nullptr);
    auto *loweringResult = checker->AllocNode<ir::MemberExpression>(
        enumIdent, memberIdent, ir::MemberExpressionKind::PROPERTY_ACCESS, false, false);
    loweringResult->SetParent(parent);
    loweringResult->SetRange(ast->Range());

    CheckLoweredNode(varbinder, checker, loweringResult);

    return loweringResult;
}

bool ConstIntToEnumLowering::Perform(public_lib::Context *const ctx, parser::Program *const program)
{
    for (const auto &[_, ext_programs] : program->ExternalSources()) {
        (void)_;
        for (auto *const extProg : ext_programs) {
            Perform(ctx, extProg);
        }
    }

    context_ = ctx;

    program->Ast()->TransformChildrenRecursively(
        // CC-OFFNXT(G.FMT.14-CPP) project code style
        [this](ir::AstNode *ast) -> AstNodePtr {
            if (auto newValue = TryConvertToEnum(ast); newValue != nullptr) {
                return newValue;
            }

            return ast;
        },
        Name());

    return true;
}

}  // namespace ark::es2panda::compiler
