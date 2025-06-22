/*
 * Copyright (c) 2023-2025 Huawei Device Co., Ltd.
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

#include "localClassLowering.h"

#include "checker/ETSchecker.h"
#include "../util.h"

namespace ark::es2panda::compiler {

std::string_view LocalClassConstructionPhase::Name() const
{
    return "LocalClassConstructionPhase";
}

struct LocalClassConstructionInfo {
public:
    explicit LocalClassConstructionInfo(public_lib::Context *context)
        : ctx_(context), capturedVarsMap_(context->allocator->Adapter()), parameterMap_(context->allocator->Adapter())
    {
    }

    public_lib::Context *Ctx()
    {
        return ctx_;
    }

    ArenaUnorderedMap<ir::ClassDefinition *, ArenaSet<varbinder::Variable *>> &CapturedVarsMap()
    {
        return capturedVarsMap_;
    }

    ArenaMap<varbinder::Variable *, varbinder::Variable *> &ParameterMap()
    {
        return parameterMap_;
    }

private:
    public_lib::Context *ctx_;
    ArenaUnorderedMap<ir::ClassDefinition *, ArenaSet<varbinder::Variable *>> capturedVarsMap_;
    // Map the captured variable to the constructor parameter
    ArenaMap<varbinder::Variable *, varbinder::Variable *> parameterMap_;
};

static ir::ClassProperty *CreateCapturedField(public_lib::Context *ctx, const varbinder::Variable *capturedVar,
                                              varbinder::ClassScope *scope, size_t &idx)
{
    auto *allocator = ctx->Allocator();
    auto *varBinder = ctx->GetChecker()->AsETSChecker()->VarBinder();

    // Enter the lambda class instance field scope, every property will be bound to the lambda instance itself
    auto fieldCtx = varbinder::LexicalScope<varbinder::LocalScope>::Enter(varBinder, scope->InstanceFieldScope());

    // Create the name for the synthetic property node
    util::UString fieldName(util::StringView("field#"), allocator);
    fieldName.Append(std::to_string(idx));
    // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
    auto *fieldIdent = allocator->New<ir::Identifier>(fieldName.View(), allocator);

    // Create the synthetic class property node
    auto *field =
        allocator->New<ir::ClassProperty>(fieldIdent, nullptr, nullptr, ir::ModifierFlags::NONE, allocator, false);
    fieldIdent->SetParent(field);

    // Add the declaration to the scope, and set the type based on the captured variable's scope
    auto [decl, var] = varBinder->NewVarDecl<varbinder::LetDecl>(fieldIdent->Start(), fieldIdent->Name());
    var->SetScope(scope->InstanceFieldScope());
    var->AddFlag(varbinder::VariableFlags::PROPERTY);
    var->SetTsType(capturedVar->TsType());

    fieldIdent->SetVariable(var);
    field->SetTsType(capturedVar->TsType());
    decl->BindNode(field);
    return field;
}

static ir::Statement *CreateCtorFieldInit(public_lib::Context *ctx, util::StringView lhs, util::StringView rhs,
                                          varbinder::Variable *var)
{
    // Create synthetic field initializers for the local class fields
    // The node structure is the following: this.field0 = field0, where the left hand side refers to the local
    // classes field, and the right hand side is refers to the constructors parameter
    // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
    auto *allocator = ctx->Allocator();

    auto *thisExpr = allocator->New<ir::ThisExpression>();
    auto *fieldAccessExpr = allocator->New<ir::Identifier>(lhs, allocator);
    auto *leftHandSide = util::NodeAllocator::ForceSetParent<ir::MemberExpression>(
        allocator, thisExpr, fieldAccessExpr, ir::MemberExpressionKind::PROPERTY_ACCESS, false, false);
    auto *rightHandSide = allocator->New<ir::Identifier>(rhs, allocator);
    rightHandSide->SetVariable(var);
    auto *initializer = util::NodeAllocator::ForceSetParent<ir::AssignmentExpression>(
        allocator, leftHandSide, rightHandSide, lexer::TokenType::PUNCTUATOR_SUBSTITUTION);
    initializer->SetTsType(var->TsType());
    return util::NodeAllocator::ForceSetParent<ir::ExpressionStatement>(allocator, initializer);
}

static void CreateClassPropertiesForCapturedVariables(
    public_lib::Context *ctx, ir::ClassDefinition *classDef, ArenaSet<varbinder::Variable *> const &capturedVars,
    ArenaMap<varbinder::Variable *, varbinder::Variable *> &variableMap,
    ArenaMap<varbinder::Variable *, ir::ClassProperty *> &propertyMap)
{
    size_t idx = 0;
    ArenaVector<ir::AstNode *> properties(ctx->allocator->Adapter());
    for (auto var : capturedVars) {
        ES2PANDA_ASSERT(classDef->Scope()->Type() == varbinder::ScopeType::CLASS);
        auto *property =
            CreateCapturedField(ctx, var, reinterpret_cast<varbinder::ClassScope *>(classDef->Scope()), idx);
        LOG(DEBUG, ES2PANDA) << "  - Creating property (" << property->Id()->Name()
                             << ") for captured variable: " << var->Name();
        properties.push_back(property);
        variableMap[var] = property->Id()->Variable();
        propertyMap[var] = property;
        idx++;
    }

    classDef->AddProperties(std::move(properties));
}

static ir::ETSParameterExpression *CreateParam(public_lib::Context *ctx, varbinder::FunctionParamScope *scope,
                                               util::StringView name, checker::Type *type)
{
    auto *checker = ctx->GetChecker()->AsETSChecker();
    auto newParam = checker->AddParam(name, nullptr);
    newParam->SetTsType(type);
    newParam->Ident()->SetTsType(type);
    auto paramCtx = varbinder::LexicalScope<varbinder::FunctionParamScope>::Enter(checker->VarBinder(), scope, false);

    auto *paramVar = checker->VarBinder()->AddParamDecl(newParam);
    paramVar->SetTsType(newParam->TsType());
    newParam->Ident()->SetVariable(paramVar);
    return newParam;
}

static ArenaSet<varbinder::Variable *> CollectSuperCapturedVars(LocalClassConstructionInfo &maps,
                                                                ir::ClassDefinition *classDef)
{
    ArenaSet<varbinder::Variable *> allCapturedVars {maps.Ctx()->allocator->Adapter()};

    auto *superClassExpr = classDef->Super();
    while (superClassExpr != nullptr && superClassExpr->TsType()->IsETSObjectType()) {
        auto *superDecl = superClassExpr->TsType()->AsETSObjectType()->GetDeclNode();
        if (superDecl != nullptr && superDecl->IsClassDefinition()) {
            auto *superClassDef = superDecl->AsClassDefinition();
            auto it = maps.CapturedVarsMap().find(superClassDef);
            if (it != maps.CapturedVarsMap().end()) {
                ArenaSet<varbinder::Variable *> superCapturedVars = it->second;
                allCapturedVars.insert(superCapturedVars.begin(), superCapturedVars.end());
            }
            superClassExpr = superClassDef->Super();
        } else {
            break;
        }
    }
    return allCapturedVars;
}

static void ModifyConstructorParameters(LocalClassConstructionInfo &maps, ir::ClassDefinition *classDef,
                                        ArenaSet<varbinder::Variable *> const &capturedVars,
                                        ArenaMap<varbinder::Variable *, varbinder::Variable *> &variableMap)
{
    auto *classType = classDef->TsType()->AsETSObjectType();
    ArenaSet<varbinder::Variable *> allCapturedVars = CollectSuperCapturedVars(maps, classDef);
    allCapturedVars.insert(capturedVars.begin(), capturedVars.end());

    for (auto *signature : classType->ConstructSignatures()) {
        auto constructor = signature->Function();
        auto &sigParams = signature->Params();
        auto &parameters = constructor->ParamsForUpdate();
        signature->GetSignatureInfo()->minArgCount += allCapturedVars.size();

        ES2PANDA_ASSERT(signature == constructor->Signature());
        for (auto var : allCapturedVars) {
            auto *newParam = CreateParam(maps.Ctx(), constructor->Scope()->ParamScope(), var->Name(), var->TsType());
            newParam->SetParent(constructor);
            // NOTE(psiket) : Moving the parameter after the 'this'. Should modify the AddParam
            // to be able to insert after the this.
            auto &paramScopeParams = constructor->Scope()->ParamScope()->Params();
            auto thisParamIt = ++paramScopeParams.begin();
            paramScopeParams.insert(thisParamIt, paramScopeParams.back());
            paramScopeParams.pop_back();

            parameters.insert(parameters.begin(), newParam);
            ES2PANDA_ASSERT(newParam->Variable()->Type() == varbinder::VariableType::LOCAL);
            sigParams.insert(sigParams.begin(), newParam->Ident()->Variable()->AsLocalVariable());
            maps.ParameterMap()[var] = newParam->Ident()->Variable()->AsLocalVariable();
        }
        reinterpret_cast<varbinder::ETSBinder *>(maps.Ctx()->GetChecker()->AsETSChecker()->VarBinder())
            ->BuildFunctionName(constructor);

        auto *body = constructor->Body();
        ArenaVector<ir::Statement *> initStatements(maps.Ctx()->allocator->Adapter());
        for (auto var : capturedVars) {
            auto *propertyVar = variableMap[var];
            auto *ctorParamVar = maps.ParameterMap()[var];
            auto *initStatement =
                CreateCtorFieldInit(maps.Ctx(), propertyVar->Name(), ctorParamVar->Name(), propertyVar);
            auto *fieldInit = initStatement->AsExpressionStatement()->GetExpression()->AsAssignmentExpression();
            auto *fieldVar = variableMap[var];
            auto *leftHandSide = fieldInit->Left();
            leftHandSide->AsMemberExpression()->SetObjectType(classType);
            leftHandSide->AsMemberExpression()->SetPropVar(fieldVar->AsLocalVariable());
            leftHandSide->AsMemberExpression()->SetIgnoreBox();
            leftHandSide->AsMemberExpression()->SetTsType(fieldVar->TsType());
            leftHandSide->AsMemberExpression()->Object()->SetTsType(classType);
            fieldInit->Right()->AsIdentifier()->SetVariable(ctorParamVar);
            fieldInit->Right()->SetTsType(ctorParamVar->TsType());
            initStatement->SetParent(body);
            initStatements.push_back(initStatement);
        }
        if (body != nullptr && body->IsBlockStatement()) {
            auto &statements = body->AsBlockStatement()->StatementsForUpdates();
            statements.insert(statements.begin(), initStatements.begin(), initStatements.end());
        }
    }
}

static void RemapReferencesFromCapturedVariablesToClassProperties(
    ir::ClassDefinition *classDef, ArenaMap<varbinder::Variable *, varbinder::Variable *> &variableMap)
{
    auto *classType = classDef->TsType()->AsETSObjectType();
    auto remapCapturedVariables = [&variableMap](ir::AstNode *childNode) {
        if (childNode->Type() == ir::AstNodeType::IDENTIFIER) {
            LOG(DEBUG, ES2PANDA) << "    checking var:" << (void *)childNode;
            const auto &mapIt = variableMap.find(childNode->AsIdentifier()->Variable());
            if (mapIt != variableMap.end()) {
                LOG(DEBUG, ES2PANDA) << "      Remap: " << childNode->AsIdentifier()->Name()
                                     << " (identifier:" << (void *)childNode
                                     << ") variable:" << (void *)childNode->AsIdentifier()->Variable()
                                     << " -> property variable:" << (void *)mapIt->second;
                childNode->AsIdentifier()->SetVariable(mapIt->second);
            } else {
            }
        }
    };

    for (auto *it : classDef->Body()) {
        if (it->IsMethodDefinition() && !it->AsMethodDefinition()->IsConstructor()) {
            LOG(DEBUG, ES2PANDA) << "  - Rebinding variable rerferences in: "
                                 << it->AsMethodDefinition()->Id()->Name().Mutf8().c_str();
            if (it->AsMethodDefinition()->Function()->Body() == nullptr &&
                it->AsMethodDefinition()->AsyncPairMethod() != nullptr) {
                it->AsMethodDefinition()->AsyncPairMethod()->Function()->Body()->IterateRecursively(
                    remapCapturedVariables);
            } else {
                it->AsMethodDefinition()->Function()->Body()->IterateRecursively(remapCapturedVariables);
            }
        }
    }
    // Since the constructor with zero parameter is not listed in the class_def body the constructors
    // processed separately
    for (auto *signature : classType->ConstructSignatures()) {
        auto *constructor = signature->Function();
        LOG(DEBUG, ES2PANDA) << "  - Rebinding variable rerferences in: " << constructor->Id()->Name();
        if (constructor->Body() != nullptr) {
            constructor->Body()->IterateRecursively(remapCapturedVariables);
        }
    }
}

static void HandleLocalClass(LocalClassConstructionInfo &maps, ir::ClassDefinition *classDef)
{
    LOG(DEBUG, ES2PANDA) << "Altering local class with the captured variables: " << classDef->InternalName();
    auto capturedVars = FindCaptured(maps.Ctx()->allocator, classDef);

    // Map the captured variable to the variable of the class property
    ArenaMap<varbinder::Variable *, varbinder::Variable *> variableMap(maps.Ctx()->allocator->Adapter());
    // Map the captured variable to the class property
    ArenaMap<varbinder::Variable *, ir::ClassProperty *> propertyMap(maps.Ctx()->allocator->Adapter());

    CreateClassPropertiesForCapturedVariables(maps.Ctx(), classDef, capturedVars, variableMap, propertyMap);
    ModifyConstructorParameters(maps, classDef, capturedVars, variableMap);
    RemapReferencesFromCapturedVariablesToClassProperties(classDef, variableMap);
    maps.CapturedVarsMap().emplace(classDef, std::move(capturedVars));
}

static void HandleLocalClassInstantiation(LocalClassConstructionInfo &maps, ir::ClassDefinition *classDef,
                                          ir::ETSNewClassInstanceExpression *newExpr)
{
    LOG(DEBUG, ES2PANDA) << "Instantiating local class: " << classDef->Ident()->Name();
    auto capturedVarsIt = maps.CapturedVarsMap().find(classDef);
    ES2PANDA_ASSERT(capturedVarsIt != maps.CapturedVarsMap().cend());
    auto &capturedVars = capturedVarsIt->second;
    ArenaSet<varbinder::Variable *> allCapturedVars = CollectSuperCapturedVars(maps, classDef);
    allCapturedVars.insert(capturedVars.begin(), capturedVars.end());
    for (auto *var : allCapturedVars) {
        LOG(DEBUG, ES2PANDA) << "  - Extending constructor argument with captured variable: " << var->Name();

        auto *param = maps.Ctx()->AllocNode<ir::Identifier>(var->Name(), maps.Ctx()->allocator);
        param->SetVariable(var);
        param->SetIgnoreBox();
        param->SetTsType(param->Variable()->TsType());
        param->SetParent(newExpr);
        newExpr->AddToArgumentsFront(param);
    }
}

static void HandleSuperCallExpression(public_lib::Context *ctx, ArenaSet<varbinder::Variable *> &parametersForCaptures,
                                      ir::CallExpression *callExpr)
{
    ir::AstNode *iter = callExpr;
    while (iter != nullptr && iter->Parent() != nullptr) {
        iter = iter->Parent();
        if (iter->IsScriptFunction()) {
            break;
        }
    }
    if (iter == nullptr || !iter->IsScriptFunction()) {
        return;
    }
    auto *outerFunction = iter->AsScriptFunction();
    if (!outerFunction->IsConstructor()) {
        return;
    }
    for (auto *param : outerFunction->Params()) {
        if (!param->IsETSParameterExpression()) {
            continue;
        }
        auto *var = param->AsETSParameterExpression()->Ident()->Variable();
        if (parametersForCaptures.count(var) > 0) {
            auto *p = ctx->AllocNode<ir::Identifier>(var->Name(), ctx->allocator);
            p->SetVariable(var);
            p->SetIgnoreBox();
            p->SetTsType(p->Variable()->TsType());
            p->SetParent(callExpr);
            callExpr->Arguments().insert(callExpr->Arguments().begin(), p);
        }
    }
}

bool LocalClassConstructionPhase::PerformForModule(public_lib::Context *ctx, parser::Program *program)
{
    checker::ETSChecker *const checker = ctx->GetChecker()->AsETSChecker();
    LocalClassConstructionInfo maps {ctx};

    program->Ast()->IterateRecursivelyPostorder([&](ir::AstNode *ast) {
        if (ast->IsClassDefinition() && ast->AsClassDefinition()->IsLocal()) {
            HandleLocalClass(maps, ast->AsClassDefinition());
        }
    });

    // Alter the instantiations
    program->Ast()->IterateRecursivelyPostorder([&](ir::AstNode *ast) {
        if (ast->IsETSNewClassInstanceExpression()) {
            auto *newExpr = ast->AsETSNewClassInstanceExpression();
            checker::Type *calleeType = newExpr->GetTypeRef()->Check(checker);
            if (calleeType->IsETSAnyType()) {
                return;
            }

            ES2PANDA_ASSERT(calleeType->IsETSObjectType());
            auto *calleeObj = calleeType->AsETSObjectType();
            if (!calleeObj->GetDeclNode()->IsClassDefinition()) {
                return;
            }

            auto *classDef = calleeObj->GetDeclNode()->AsClassDefinition();
            if (classDef->IsLocal()) {
                HandleLocalClassInstantiation(maps, classDef, newExpr);
            }
        }
    });
    // Alter the super call expressions
    ArenaSet<varbinder::Variable *> parametersForCaptures {ctx->allocator->Adapter()};
    for (const auto &pair : maps.ParameterMap()) {
        parametersForCaptures.insert(pair.second);
    }
    program->Ast()->IterateRecursivelyPostorder([&](ir::AstNode *ast) {
        if (ast->IsCallExpression() && ast->AsCallExpression()->Callee()->IsSuperExpression()) {
            auto *superExpr = ast->AsCallExpression()->Callee()->AsSuperExpression();
            auto *calleeType = superExpr->TsType();
            if (!calleeType->IsETSObjectType()) {
                return;
            }
            auto *superDecl = calleeType->AsETSObjectType()->GetDeclNode();
            if (!superDecl->IsClassDefinition()) {
                return;
            }
            if (maps.CapturedVarsMap().count(superDecl->AsClassDefinition()) == 0) {
                return;
            }
            HandleSuperCallExpression(ctx, parametersForCaptures, ast->AsCallExpression());
        }
    });
    return true;
}

}  // namespace ark::es2panda::compiler
