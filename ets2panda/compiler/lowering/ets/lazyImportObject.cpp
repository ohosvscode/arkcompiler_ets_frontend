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

#include "lazyImportObject.h"
#include "checker/ETSchecker.h"

#include "compiler/lowering/util.h"
#include "compiler/lowering/scopesInit/scopesInitPhase.h"

namespace {
uint32_t g_lazyImportObjectCount = 0;
}  // namespace

namespace ark::es2panda::compiler {

using AstNodePtr = ir::AstNode *;
static constexpr std::string_view LAZY_IMPORT_OBJECT_SUFFIX = "%%lazyImportObject-";

ir::ClassDeclaration *CreateLazyImportObjectClass(ark::ArenaAllocator *allocator)
{
    auto className =
        util::UString(std::string {LAZY_IMPORT_OBJECT_SUFFIX} + std::to_string(g_lazyImportObjectCount++), allocator);
    auto *ident = allocator->New<ir::Identifier>(className.View(), allocator);
    auto *classDef = util::NodeAllocator::ForceSetParent<ir::ClassDefinition>(
        allocator, allocator, ident, ir::ClassDefinitionModifiers::CLASS_DECL, ir::ModifierFlags::ABSTRACT,
        Language(Language::Id::ETS));
    auto *classDecl = util::NodeAllocator::ForceSetParent<ir::ClassDeclaration>(allocator, classDef, allocator);
    ArenaVector<ir::AnnotationUsage *> annotations {allocator->Adapter()};
    return classDecl;
}

static void BuildLazyImportObject(public_lib::Context *ctx, ir::ETSImportDeclaration *importDecl,
                                  parser::Program *program,
                                  ArenaUnorderedMap<varbinder::Variable *, ir::ClassDefinition *> &varMap)
{
    auto parser = ctx->parser->AsETSParser();
    auto checker = ctx->GetChecker()->AsETSChecker();
    auto varBinder = checker->VarBinder()->AsETSBinder();
    auto allocator = ctx->GetChecker()->AsETSChecker()->ProgramAllocator();

    auto delcProgram = checker->SelectEntryOrExternalProgram(varBinder, importDecl->DeclPath());
    if (!delcProgram->IsDeclForDynamicStaticInterop() || delcProgram->IsASTChecked()) {
        return;
    }

    auto klass = CreateLazyImportObjectClass(allocator);
    auto importSpecifiers = importDecl->Specifiers();
    auto *ident = allocator->New<ir::Identifier>(klass->Definition()->Ident()->Name(), allocator);
    auto objType = checker->GetImportSpecifierObjectType(importDecl, ident)->AsETSObjectType();
    objType->AddObjectFlag(checker::ETSObjectFlags::DECL_MODULE);
    auto moduleType = checker->GetOrCreateGradualType(objType);
    auto *typeAnnotation = allocator->New<ir::OpaqueTypeNode>(moduleType, allocator);
    auto classProp = parser->CreateFormattedClassFieldDefinition("value: @@T1", typeAnnotation)->AsClassProperty();
    typeAnnotation->SetParent(classProp);
    classProp->AddModifier(ir::ModifierFlags::CONST | ir::ModifierFlags::STATIC);
    klass->Definition()->EmplaceBody(classProp);
    classProp->SetParent(klass->Definition());
    for (auto specifier : importSpecifiers) {
        varMap.insert({specifier[0].AsImportSpecifier()->Imported()->Variable(), klass->Definition()});
    }

    program->GlobalClass()->EmplaceBody(klass);
    klass->SetParent(program->GlobalClass());
    auto lexScope = varbinder::LexicalScope<varbinder::Scope>::Enter(varBinder, program->GlobalClassScope());
    InitScopesPhaseETS::RunExternalNode(klass, varBinder);
    varBinder->ResolveReferencesForScopeWithContext(klass, varBinder->TopScope());
    klass->Check(checker);
}

static AstNodePtr TransformIdentifier(ir::Identifier *ident, public_lib::Context *ctx,
                                      ArenaUnorderedMap<varbinder::Variable *, ir::ClassDefinition *> &varMap)
{
    if (ident->Parent()->IsImportSpecifier()) {
        return ident;
    }

    // auto parser = ctx->parser->AsETSParser();
    auto checker = ctx->GetChecker()->AsETSChecker();
    auto varBinder = checker->VarBinder()->AsETSBinder();
    auto allocator = ctx->GetChecker()->AsETSChecker()->ProgramAllocator();

    auto found = varMap.find(ident->Variable());
    if (found == varMap.end()) {
        return ident;
    }

    auto parent = ident->Parent();
    auto *object = allocator->New<ir::Identifier>(found->second->Ident()->Name(), allocator);
    auto *property = allocator->New<ir::Identifier>("value", allocator);
    auto *memberExpr = util::NodeAllocator::ForceSetParent<ir::MemberExpression>(
        allocator, object, property, ir::MemberExpressionKind::NONE, false, false);

    auto *res = util::NodeAllocator::ForceSetParent<ir::MemberExpression>(allocator, memberExpr, ident,
                                                                          ir::MemberExpressionKind::NONE, false, false);
    res->SetParent(parent);
    CheckLoweredNode(varBinder, checker, res);
    if (parent->IsCallExpression()) {
        ident->SetTsType(nullptr);
    }
    return res;
}

bool LazyImportObject::PerformForModule(public_lib::Context *ctx, parser::Program *program)
{
    ArenaUnorderedMap<varbinder::Variable *, ir::ClassDefinition *> varMap {ctx->Allocator()->Adapter()};
    for (auto *importDecl : program->VarBinder()->AsETSBinder()->DynamicImports()) {
        BuildLazyImportObject(ctx, importDecl, program, varMap);
    }

    program->Ast()->TransformChildrenRecursively(
        [ctx, &varMap](ir::AstNode *node) -> AstNodePtr {
            if (node->IsIdentifier() && node->AsIdentifier()->Variable() != nullptr) {
                return TransformIdentifier(node->AsIdentifier(), ctx, varMap);
            }
            return node;
        },
        Name());

    return true;
}
}  // namespace ark::es2panda::compiler
