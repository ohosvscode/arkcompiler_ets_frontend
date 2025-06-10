/*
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

#include "declareOverloadLowering.h"

#include "compiler/lowering/scopesInit/scopesInitPhase.h"
#include "compiler/lowering/util.h"
#include "util/options.h"

namespace ark::es2panda::compiler {
static bool CheckFunctionSignature(ir::ScriptFunction *func)
{
    auto *returnTypeAnnotation = func->ReturnTypeAnnotation();
    if (returnTypeAnnotation == nullptr) {
        return false;
    }
    if (returnTypeAnnotation->ToString() != "any") {
        // If the function has a void return type, we do not need to build a signature implementation.
        return false;
    }

    auto &params = func->Params();
    if (params.size() != 1 || !params.front()->IsSpreadElement()) {
        // If the function has no type parameters, we do not need to build a signature implementation.
        return false;
    }
    auto *param = params.front()->AsSpreadElement();
    if (param->TypeAnnotation() == nullptr || !(param->TypeAnnotation()->ToString() != "Any[]")) {
        // If the function has no type parameters, we do not need to build a signature implementation.
        return false;
    }

    return true;
}

static ir::TSTypeParameterDeclaration *CreateParameterDeclaraion(ir::MethodDefinition *method, public_lib::Context *ctx)
{
    auto const allocator = ctx->allocator;
    if (method->Function()->TypeParams() == nullptr || method->Function()->TypeParams()->Params().empty()) {
        return nullptr;
    }

    ArenaVector<ir::TSTypeParameter *> typeParams(allocator->Adapter());

    auto parentParams = method->Function()->TypeParams()->Params();
    std::for_each(parentParams.begin(), parentParams.end(), [&typeParams, allocator](ir::TSTypeParameter *par) {
        ir::Identifier *ident = par->Name()->Clone(allocator, nullptr)->AsIdentifier();
        auto *constraint =
            par->Constraint() != nullptr ? par->Constraint()->Clone(allocator, nullptr)->AsTypeNode() : nullptr;
        auto *defaultType =
            par->DefaultType() != nullptr ? par->DefaultType()->Clone(allocator, nullptr)->AsTypeNode() : nullptr;
        auto *typeParam = util::NodeAllocator::ForceSetParent<ir::TSTypeParameter>(allocator, ident, constraint,
                                                                                   defaultType, allocator);
        typeParams.push_back(typeParam);
    });
    return util::NodeAllocator::ForceSetParent<ir::TSTypeParameterDeclaration>(allocator, std::move(typeParams),
                                                                               typeParams.size());
}

static ir::FunctionSignature CreateFunctionSignature(ir::MethodDefinition *method,
                                                     ArenaVector<ir::Expression *> funcParam, public_lib::Context *ctx)
{
    auto const allocator = ctx->allocator;

    ir::TSTypeParameterDeclaration *typeParamDecl = CreateParameterDeclaraion(method, ctx);
    auto *returnTypeAnnotation =
        method->Function()->ReturnTypeAnnotation() != nullptr
            ? method->Function()->ReturnTypeAnnotation()->Clone(allocator, nullptr)->AsTypeNode()
            : nullptr;

    return ir::FunctionSignature(typeParamDecl, std::move(funcParam), returnTypeAnnotation);
}

static ir::FunctionExpression *CreateAnyFunctionExpression(ir::MethodDefinition *method, public_lib::Context *ctx)
{
    lexer::SourcePosition startLoc(method->Start());
    lexer::SourcePosition endLoc = startLoc;
    ArenaVector<ir::Expression *> args(ctx->allocator->Adapter());
    // tofix: The function signature for overloads is always `xxx(...p: any[]) => any`
    auto *const anySpread = util::NodeAllocator::ForceSetParent<ir::SpreadElement>(
        ctx->allocator, ir::AstNodeType::REST_ELEMENT, ctx->allocator,
        ctx->AllocNode<ir::Identifier>("p", ctx->allocator));
    auto *const param = util::NodeAllocator::ForceSetParent<ir::ETSParameterExpression>(
        ctx->allocator, anySpread, ctx->Allocator(), ctx->Allocator());
    anySpread->SetParent(param);
    auto *const anyType = ctx->AllocNode<ir::ETSPrimitiveType>(ir::PrimitiveType::INT, ctx->allocator);
    auto *const anyArrayType = ctx->AllocNode<ir::TSArrayType>(anyType, ctx->allocator);
    anyType->SetParent(anyArrayType);
    anyArrayType->SetParent(anySpread);
    param->SetTypeAnnotation(anyArrayType);
    args.push_back(param);
    ir::FunctionSignature signature = CreateFunctionSignature(method, std::move(args), ctx);

    auto const allocator = ctx->allocator;
    ir::Identifier *id = nullptr;

    auto *funcNode = util::NodeAllocator::ForceSetParent<ir::ScriptFunction>(
        allocator, allocator,
        ir::ScriptFunction::ScriptFunctionData {
            nullptr, std::move(signature), method->Function()->Flags(), {}, method->Function()->Language()});
    funcNode->AddModifier(method->Function()->Modifiers());
    funcNode->SetRange({startLoc, endLoc});
    auto *const returnAnyType = ctx->AllocNode<ir::ETSPrimitiveType>(ir::PrimitiveType::INT, ctx->allocator);
    funcNode->SetReturnTypeAnnotation(returnAnyType);
    returnAnyType->SetParent(funcNode);

    id = method->Id()->Clone(allocator, nullptr)->AsIdentifier();
    funcNode->SetIdent(id);
    return util::NodeAllocator::ForceSetParent<ir::FunctionExpression>(allocator, funcNode);
}

static void UpdateMethodParent(public_lib::Context *ctx, ir::MethodDefinition *method, ir::MethodDefinition *overloadMethod)
{
    auto *parent = method->Parent();
    ArenaVector<ir::AstNode *> origBody {ctx->allocator->Adapter()};
    ES2PANDA_ASSERT(parent->IsClassDefinition() || parent->IsTSInterfaceBody());
    if (parent->IsClassDefinition()) {
        auto *classParent = method->Parent()->AsClassDefinition();
        origBody = classParent->Body();
    } else {
        auto *interfaceParent = method->Parent()->AsTSInterfaceBody();
        origBody = interfaceParent->Body();
    }

    ArenaVector<ir::AstNode *> body {ctx->allocator->Adapter()};
    for (auto *child : origBody) {
        if (child == method) {
            body.push_back(overloadMethod);
        } else {
            body.push_back(child);
        }
    }
    origBody.swap(body);
}

static void BuildBaseFunctionSignature(public_lib::Context *ctx, ir::MethodDefinition *method)
{
    ES2PANDA_ASSERT(method->IsTsOverload());
    auto const allocator = ctx->allocator;
    auto *funcExpression = CreateAnyFunctionExpression(method, ctx);
    auto *ident = funcExpression->Function()->Id()->Clone(allocator, nullptr);
    auto *const overloadMethod = util::NodeAllocator::ForceSetParent<ir::MethodDefinition>(
        allocator, method->Kind(), ident, funcExpression, method->Modifiers(), allocator, false);

    overloadMethod->Function()->AddFlag(ir::ScriptFunctionFlags::OVERLOAD);
    overloadMethod->SetRange(funcExpression->Range());
    overloadMethod->SetParent(method->Parent());
    for (auto *overload : method->Overloads()) {
        overload->SetBaseOverloadMethod(overloadMethod);
        overload->SetParent(overloadMethod);
        overloadMethod->AddOverload(overload);
    }
    method->SetBaseOverloadMethod(overloadMethod);
    method->ClearOverloads();
    overloadMethod->AddOverload(method);

    UpdateMethodParent(ctx, method, overloadMethod);
    method->SetParent(overloadMethod);
    auto *scope = NearestScope(method->Parent());
    auto localCtx =
        varbinder::LexicalScope<varbinder::Scope>::Enter(ctx->parserProgram->VarBinder()->AsETSBinder(), scope);
    InitScopesPhaseETS::RunExternalNode(overloadMethod, ctx->parserProgram->VarBinder());
    overloadMethod->SetStart(method->Start());
}

static void TryBuildSignatureImplementation(public_lib::Context *ctx, ir::MethodDefinition *method)
{
    ES2PANDA_ASSERT(method->IsTsOverload());
    if (CheckFunctionSignature(method->Function())) {
        return;
    }
    BuildBaseFunctionSignature(ctx, method);
}

bool DeclareOverloadLowering::PerformForModule(public_lib::Context *ctx, parser::Program *program)
{
    program->Ast()->TransformChildrenRecursively(
        [ctx](ir::AstNode *ast) {
            if (ast->IsMethodDefinition() && ast->AsMethodDefinition()->IsTsOverload()) {
                TryBuildSignatureImplementation(ctx, ast->AsMethodDefinition());
                return ast->Parent();
            }
            return ast;
        },
        Name());

    return true;
}

}  // namespace ark::es2panda::compiler
