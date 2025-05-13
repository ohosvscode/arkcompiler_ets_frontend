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

#include "class_hierarchy_info.h"
#include "internal_api.h"
#include "public/public.h"
#include "compiler/lowering/util.h"

namespace ark::es2panda::lsp {
std::string GetNameFromIdentifierNode(const ir::AstNode *node)
{
    if (node == nullptr || !node->IsIdentifier()) {
        return "";
    }
    return std::string(node->AsIdentifier()->Name());
}

ir::ClassDefinition *GetClassDefinitionFromIdentifierNode(const ir::AstNode *node)
{
    if (node == nullptr || !node->IsIdentifier()) {
        return nullptr;
    }
    auto decl = compiler::DeclarationFromIdentifier(node->AsIdentifier());
    if (decl == nullptr) {
        return nullptr;
    }
    if (decl->IsClassDeclaration()) {
        decl = decl->AsClassDeclaration()->Definition();
    }
    if (decl == nullptr || !decl->IsClassDefinition()) {
        return nullptr;
    }
    return decl->AsClassDefinition();
}

std::string SpliceFunctionDetailStr(const std::string &functionName, const std::vector<FunctionParamStyle> &params,
                                    const std::string &returnType)
{
    std::string result;
    if (functionName.empty()) {
        return result;
    }
    result.append(functionName).append("(");
    auto iter = params.cbegin();
    while (iter != params.cend()) {
        auto name = iter->GetParamName();
        auto kind = iter->GetParamKind();
        if (name.empty() || kind.empty()) {
            ++iter;
            continue;
        }
        result.append(name).append(": ").append(kind);
        ++iter;
        if (iter != params.cend()) {
            result.append(", ");
        }
    }
    result.append(")");
    if (!returnType.empty()) {
        result.append(": ").append(returnType);
    }
    return result;
}

std::string GetFunctionNameFromScriptFunction(const ir::ScriptFunction *function)
{
    if (function == nullptr) {
        return "";
    }
    return function->Id()->ToString();
}

std::vector<FunctionParamStyle> GetParamListFromScriptFunction(const ir::ScriptFunction *function)
{
    std::vector<FunctionParamStyle> params;
    if (function == nullptr) {
        return params;
    }
    auto nodeParams = function->Params();
    for (const auto &nodeParam : nodeParams) {
        std::string paramName;
        std::string paramKind;
        if (!nodeParam->IsETSParameterExpression())
            continue;
        paramName = std::string(nodeParam->AsETSParameterExpression()->Name());
        nodeParam->AsETSParameterExpression()->FindChild([&paramKind](ir::AstNode *childNode) {
            if (childNode->IsETSTypeReference()) {
                paramKind = childNode->AsETSTypeReference()->Part()->Name()->ToString();
            }
            return false;
        });
        FunctionParamStyle tmp(paramName, paramKind);
        params.emplace_back(std::move(tmp));
    }
    return params;
}

std::string GetReturnTypeFromScriptFunction(const ir::ScriptFunction *function)
{
    if (function == nullptr) {
        return "";
    }
    auto nodeReturn = function->ReturnTypeAnnotation();
    if (nodeReturn == nullptr || !nodeReturn->IsETSTypeReference()) {
        return "";
    }
    auto ident = nodeReturn->AsETSTypeReference()->Part()->Name();
    if (ident == nullptr || !ident->IsIdentifier()) {
        return "";
    }
    return std::string(ident->AsIdentifier()->Name());
}

std::shared_ptr<ClassMethodItem> CreateClassMethodItem(const ir::MethodDefinition *methodDefinition,
                                                       std::string funcName, std::string detail)
{
    if (methodDefinition == nullptr || funcName.empty() || detail.empty()) {
        return nullptr;
    }
    SetterStyle setter = SetterStyle::METHOD;
    AccessModifierStyle access = AccessModifierStyle::PUBLIC;
    if (methodDefinition->IsGetter()) {
        setter = SetterStyle::GETTER;
    } else if (methodDefinition->IsSetter()) {
        setter = SetterStyle::SETTER;
    }
    if (methodDefinition->IsProtected()) {
        access = AccessModifierStyle::PROTECTED;
    }
    auto item = std::make_shared<ClassMethodItem>(std::move(detail), setter, access);
    item->SetFunctionName(funcName);
    return item;
}

std::shared_ptr<ClassMethodItem> ParseFunctionStyleWithCreateItem(const ir::MethodDefinition *methodDefinition,
                                                                  bool isCurrentToken)
{
    if (methodDefinition == nullptr) {
        return nullptr;
    }
    if ((isCurrentToken && methodDefinition->IsStatic()) ||
        (!isCurrentToken &&
         (methodDefinition->IsPrivate() || methodDefinition->IsStatic() || methodDefinition->IsConstructor()))) {
        return nullptr;
    }
    auto function = methodDefinition->Function();
    auto functionName = GetFunctionNameFromScriptFunction(function);
    if (functionName.empty()) {
        return nullptr;
    }
    auto paramList = GetParamListFromScriptFunction(function);
    auto returnType = GetReturnTypeFromScriptFunction(function);
    auto functionDetail = SpliceFunctionDetailStr(functionName, paramList, returnType);
    return CreateClassMethodItem(methodDefinition, functionName, functionDetail);
}

ClassHierarchyInfo CreateClassHierarchyInfoFromBody(const ir::ClassDefinition *classDefinition,
                                                    const std::string &className, bool isCurrentToken)
{
    ClassHierarchyInfo result;
    if (classDefinition == nullptr) {
        return result;
    }
    result.SetClassName(className);
    auto bodyNodes = classDefinition->Body();
    for (const auto &node : bodyNodes) {
        if (node == nullptr || !node->IsMethodDefinition()) {
            continue;
        }
        auto methodDefinition = node->AsMethodDefinition();
        if (methodDefinition == nullptr) {
            continue;
        }
        auto item = ParseFunctionStyleWithCreateItem(methodDefinition, isCurrentToken);
        if (item != nullptr) {
            result.AddClassMethodItem(item);
        }
        auto overLoads = methodDefinition->Overloads();
        for (const auto *overLoadMethodDefinition : overLoads) {
            auto overLoadItem = ParseFunctionStyleWithCreateItem(overLoadMethodDefinition, isCurrentToken);
            if (overLoadItem != nullptr) {
                result.AddClassMethodItem(overLoadItem);
            }
        }
    }
    return result;
}

ir::AstNode *GetSuperClassNode(const ir::ClassDefinition *classDefinition)
{
    if (classDefinition == nullptr) {
        return nullptr;
    }
    auto super = classDefinition->Super();
    if (super == nullptr || !super->IsETSTypeReference()) {
        return nullptr;
    }
    auto part = super->AsETSTypeReference()->Part();
    if (part == nullptr || !part->IsETSTypeReferencePart()) {
        return nullptr;
    }
    return part->AsETSTypeReferencePart()->Name();
}

void ComputeClassHierarchyInfo(const ClassHierarchyInfo &deriveInfo, ClassHierarchyInfo &superInfo)
{
    auto deriveMethods = deriveInfo.GetMethodList();
    for (const auto &method : deriveMethods) {
        superInfo.DeleteClassMethodItem(method.second);
    }
}

void ProcessClassHierarchy(const ir::AstNode *token, const ClassHierarchyInfo &baseInfo, ClassHierarchy &result)
{
    if (token == nullptr || !token->IsIdentifier()) {
        return;
    }
    std::string className = GetNameFromIdentifierNode(token);
    auto classDefinition = GetClassDefinitionFromIdentifierNode(token);
    if (classDefinition == nullptr) {
        return;
    }
    auto info = CreateClassHierarchyInfoFromBody(classDefinition, className, false);
    if (!className.empty()) {
        ComputeClassHierarchyInfo(baseInfo, info);
        if (info.GetClassName() == className && !info.GetMethodList().empty()) {
            result.emplace_back(info);
        }
    }
    auto superClass = GetSuperClassNode(classDefinition);
    if (superClass == nullptr) {
        return;
    }
    ProcessClassHierarchy(superClass, baseInfo, result);
}

ClassHierarchyInfo GetCurrentTokenClassHierarchyInfo(const ir::AstNode *token)
{
    ClassHierarchyInfo currentInfo;
    if (token == nullptr || !token->IsIdentifier()) {
        return currentInfo;
    }
    auto classDefinition = GetClassDefinitionFromIdentifierNode(token);
    if (classDefinition == nullptr) {
        return currentInfo;
    }
    auto className = GetNameFromIdentifierNode(token);
    return CreateClassHierarchyInfoFromBody(classDefinition, className, true);
}

ir::AstNode *GetTargetToken(es2panda_Context *context, size_t position)
{
    auto ctx = reinterpret_cast<public_lib::Context *>(context);
    if (ctx == nullptr || ctx->parserProgram == nullptr) {
        return nullptr;
    }
    auto allocator = ctx->allocator;
    auto ast = ctx->parserProgram->Ast();
    if (allocator == nullptr || ast == nullptr) {
        return nullptr;
    }
    std::string sourceCode(ctx->parserProgram->SourceCode());
    auto precedingToken = FindPrecedingToken(position, ast, allocator);
    if (precedingToken != nullptr) {
        return precedingToken;
    }
    return GetTouchingToken(context, position, false);
}

ClassHierarchy GetClassHierarchyInfoImpl(char const *fileName, size_t position)
{
    ClassHierarchy result;
    if (fileName == nullptr) {
        return result;
    }
    Initializer initializer = Initializer();
    auto context = initializer.CreateContext(fileName, ES2PANDA_STATE_CHECKED);
    if (context == nullptr) {
        return result;
    }
    auto token = GetTargetToken(context, position);
    auto currentInfo = GetCurrentTokenClassHierarchyInfo(token);
    auto classDefinition = GetClassDefinitionFromIdentifierNode(token);
    auto superClass = GetSuperClassNode(classDefinition);
    if (superClass == nullptr) {
        initializer.DestroyContext(context);
        return result;
    }
    ProcessClassHierarchy(superClass, currentInfo, result);
    initializer.DestroyContext(context);
    return result;
}
}  // namespace ark::es2panda::lsp
