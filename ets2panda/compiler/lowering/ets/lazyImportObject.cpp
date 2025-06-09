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
    classDef->SetLazyImportObjectClass();
    ArenaVector<ir::AnnotationUsage *> annotations {allocator->Adapter()};
    return classDecl;
}

static void ClassInitializerFromImport(public_lib::Context *ctx, ir::ETSImportDeclaration *import,
                                       ArenaVector<ir::Statement *> *statements, util::StringView className)
{
    auto allocator = ctx->GetChecker()->AsETSChecker()->ProgramAllocator();

    auto builtin = compiler::Signatures::Dynamic::LoadModuleBuiltin(import->Language());
    auto [builtin_class_name, builtin_method_name] = util::Helpers::SplitSignature(builtin);
    auto *classId = allocator->New<ir::Identifier>(builtin_class_name, allocator);
    auto *methodId = allocator->New<ir::Identifier>(builtin_method_name, allocator);
    auto *callee = util::NodeAllocator::ForceSetParent<ir::MemberExpression>(
        allocator, classId, methodId, ir::MemberExpressionKind::PROPERTY_ACCESS, false, false);

    util::StringView ohmUrl = util::UString(import->OhmUrl(), allocator).View();
    if (ohmUrl.Empty()) {
        ohmUrl = import->ResolvedSource();
        if (ark::os::file::File::IsRegularFile(ohmUrl.Mutf8())) {
            ohmUrl = util::UString(ark::os::RemoveExtension(ohmUrl.Mutf8()), allocator).View();
        }
    }
    ArenaVector<ir::Expression *> callParams({allocator->New<ir::StringLiteral>(ohmUrl)}, allocator->Adapter());

    auto *loadCall = util::NodeAllocator::ForceSetParent<ir::CallExpression>(allocator, callee, std::move(callParams),
                                                                             nullptr, false);
    auto *moduleClassId = allocator->New<ir::Identifier>(className, allocator);
    auto *fieldId = allocator->New<ir::Identifier>("value", allocator);
    auto *property = util::NodeAllocator::ForceSetParent<ir::MemberExpression>(
        allocator, moduleClassId, fieldId, ir::MemberExpressionKind::PROPERTY_ACCESS, false, false);
    moduleClassId->SetParent(property);
    fieldId->SetParent(property);

    auto *initializer = util::NodeAllocator::ForceSetParent<ir::AssignmentExpression>(
        allocator, property, loadCall, lexer::TokenType::PUNCTUATOR_SUBSTITUTION);
    statements->push_back(util::NodeAllocator::ForceSetParent<ir::ExpressionStatement>(allocator, initializer));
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

    auto classDecl = CreateLazyImportObjectClass(allocator);
    auto importSpecifiers = importDecl->Specifiers();
    auto *ident = allocator->New<ir::Identifier>(classDecl->Definition()->Ident()->Name(), allocator);
    auto objType = checker->GetImportSpecifierObjectType(importDecl, ident)->AsETSObjectType();
    objType->AddTypeFlag(checker::TypeFlag::GRADUAL_MARK);
    objType->AddObjectFlag(checker::ETSObjectFlags::LAZY_IMPORT_OBJECT);
    auto moduleType = checker->GetOrCreateGradualType(objType);
    auto *typeAnnotation = allocator->New<ir::OpaqueTypeNode>(moduleType, allocator);
    auto classProp = parser->CreateFormattedClassFieldDefinition("value: @@T1", typeAnnotation)->AsClassProperty();
    typeAnnotation->SetParent(classProp);
    classProp->AddModifier(ir::ModifierFlags::CONST | ir::ModifierFlags::STATIC);
    classDecl->Definition()->EmplaceBody(classProp);
    classProp->SetParent(classDecl->Definition());
    // auto initializer = CreateClassInitializer(ctx, importDecl->Language());

    auto initializer = checker->CreateClassStaticInitializer(
        [ctx, importDecl, classDecl](ArenaVector<ir::Statement *> *statements,
                                     [[maybe_unused]] ArenaVector<ir::Expression *> *params) {
            ClassInitializerFromImport(ctx, importDecl, statements, classDecl->Definition()->Ident()->Name());
        });

    classDecl->Definition()->EmplaceBody(initializer);
    initializer->SetParent(classDecl->Definition());

    for (auto specifier : importSpecifiers) {
        varMap.insert({specifier[0].AsImportSpecifier()->Imported()->Variable(), classDecl->Definition()});
    }

    program->GlobalClass()->EmplaceBody(classDecl);
    classDecl->SetParent(program->GlobalClass());

    auto lexScope = varbinder::LexicalScope<varbinder::Scope>::Enter(varBinder, program->GlobalClassScope());
    InitScopesPhaseETS::RunExternalNode(classDecl, varBinder);
    varBinder->ResolveReferencesForScopeWithContext(classDecl, varBinder->TopScope());
    classDecl->Check(checker);
}

static AstNodePtr TransformIdentifier(ir::Identifier *ident, public_lib::Context *ctx,
                                      ArenaUnorderedMap<varbinder::Variable *, ir::ClassDefinition *> &varMap)
{
    if (ident->Parent()->IsImportSpecifier()) {
        return ident;
    }

    auto allocator = ctx->GetChecker()->AsETSChecker()->ProgramAllocator();

    auto found = varMap.find(ident->Variable());
    if (found == varMap.end()) {
        return ident;
    }

    auto parent = ident->Parent();
    auto classDef = found->second;
    auto *left = allocator->New<ir::Identifier>(classDef->Ident()->Name(), allocator);
    left->SetTsType(classDef->TsType());
    left->SetVariable(classDef->Ident()->Variable());
    auto *right = allocator->New<ir::Identifier>("value", allocator);
    auto var =
        classDef->TsType()->AsETSObjectType()->GetProperty("value", checker::PropertySearchFlags::SEARCH_STATIC_FIELD);
    right->SetTsType(var->TsType());
    right->SetVariable(var);
    auto *expr = util::NodeAllocator::ForceSetParent<ir::MemberExpression>(
        allocator, left, right, ir::MemberExpressionKind::PROPERTY_ACCESS, false, false);
    expr->SetTsType(var->TsType());
    expr->SetObjectType(classDef->TsType()->AsETSObjectType());
    auto *res = util::NodeAllocator::ForceSetParent<ir::MemberExpression>(
        allocator, expr, ident, ir::MemberExpressionKind::PROPERTY_ACCESS, false, false);
    res->SetObjectType(expr->TsType()->AsETSObjectType());
    res->SetTsType(ident->Variable()->TsType());
    res->SetParent(parent);
    // CheckLoweredNode(varBinder, checker, res);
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