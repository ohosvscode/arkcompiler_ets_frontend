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

#include "class_hierarchy.h"
#include "compiler/lowering/util.h"
#include "public/public.h"
#include "lsp/include/internal_api.h"

namespace ark::es2panda::lsp {

std::string GetHierarchyDeclarationFileName(const ir::AstNode *node)
{
    if (node == nullptr) {
        return "";
    }
    if (node->IsClassDeclaration()) {
        return std::string(node->AsClassDeclaration()->Definition()->Ident()->Range().start.Program()->AbsoluteName());
    }
    if (node->IsTSInterfaceDeclaration()) {
        return std::string(node->AsTSInterfaceDeclaration()->Id()->Range().start.Program()->AbsoluteName());
    }
    return "";
}

std::string GetHierarchyDeclarationName(const ir::AstNode *node)
{
    if (node == nullptr) {
        return "";
    }
    if (node->IsClassDeclaration()) {
        return std::string(node->AsClassDeclaration()->Definition()->Ident()->Name());
    }
    if (node->IsTSInterfaceDeclaration()) {
        return std::string(node->AsTSInterfaceDeclaration()->Id()->Name());
    }
    return "";
}

HierarchyType GetHierarchyType(const ir::AstNode *node)
{
    if (node == nullptr) {
        return HierarchyType::OTHERS;
    }
    if (node->IsClassDeclaration()) {
        return HierarchyType::CLASS;
    }
    if (node->IsTSInterfaceDeclaration()) {
        return HierarchyType::INTERFACE;
    }
    return HierarchyType::OTHERS;
}

size_t GetPosition(const ir::AstNode *node)
{
    if (node == nullptr) {
        return 0;
    }
    return node->Start().index;
}

const ir::AstNode *GetEffectiveBaseTypeNode(const ir::AstNode *node)
{
    if (node == nullptr || !node->IsClassDeclaration()) {
        return nullptr;
    }
    auto super = node->AsClassDeclaration()->Definition()->Super();
    if (super == nullptr || !super->IsETSTypeReference()) {
        return nullptr;
    }
    auto id = super->AsETSTypeReference()->Part()->Name();
    if (id == nullptr || !id->IsIdentifier()) {
        return nullptr;
    }
    auto result = compiler::DeclarationFromIdentifier(id->AsIdentifier());
    if (result == nullptr || !result->IsClassDefinition()) {
        return nullptr;
    }
    return result->Parent();
}

std::vector<const ir::AstNode *> GetInterfaceExtendsHeritageElement(const ir::AstNode *node)
{
    std::vector<const ir::AstNode *> result;
    if (node == nullptr || !node->IsTSInterfaceDeclaration()) {
        return result;
    }
    auto extends = node->AsTSInterfaceDeclaration()->Extends();
    for (auto e : extends) {
        auto id = e->Expr()->AsETSTypeReference()->Part()->Name();
        result.push_back(compiler::DeclarationFromIdentifier(id->AsIdentifier()));
    }
    return result;
}

void FindSuper(const ir::AstNode *node, TypeHierarchies &typeHierarchies, std::set<TypeHierarchies> &superLists)
{
    auto name = GetHierarchyDeclarationName(node);
    if (name.empty()) {
        return;
    }
    TypeHierarchies subOrSuper(GetHierarchyDeclarationFileName(node), name, GetHierarchyType(node), GetPosition(node));
    if (superLists.find(subOrSuper) != superLists.end()) {
        return;
    }
    superLists.insert(subOrSuper);
    GetSuperTypeHierarchies(node, subOrSuper, superLists);
    typeHierarchies.subOrSuper.emplace_back(subOrSuper);
}

std::vector<ir::AstNode *> GetEffectiveImplementsTypeNodes(const ir::AstNode *node)
{
    std::vector<ir::AstNode *> result;
    if (node == nullptr || !node->IsClassDeclaration()) {
        return result;
    }
    auto implements = node->AsClassDeclaration()->Definition()->Implements();
    for (auto imp : implements) {
        result.emplace_back(compiler::DeclarationFromIdentifier(
            imp->AsTSClassImplements()->Expr()->AsETSTypeReference()->Part()->Name()->AsIdentifier()));
    }
    return result;
}

void GetSuperTypeHierarchies(const ir::AstNode *node, TypeHierarchies &typeHierarchies,
                             std::set<TypeHierarchies> &superLists)
{
    std::set<TypeHierarchies> currentList;
    auto extendsNode = GetEffectiveBaseTypeNode(node);
    if (extendsNode != nullptr) {
        currentList = superLists;
        FindSuper(extendsNode, typeHierarchies, currentList);
    }
    auto implementsNodes = GetEffectiveImplementsTypeNodes(node);
    for (auto n : implementsNodes) {
        currentList = superLists;
        FindSuper(n, typeHierarchies, currentList);
    }
    auto extendsNodes = GetInterfaceExtendsHeritageElement(node);
    for (auto n : extendsNodes) {
        currentList = superLists;
        FindSuper(n, typeHierarchies, currentList);
    }
}

ir::AstNode *GetCurrentClassOrInterfaceDeclaration(ir::AstNode *node)
{
    auto tmp = node;
    while (tmp != nullptr) {
        if (tmp->IsClassDeclaration() || tmp->IsTSInterfaceDeclaration()) {
            return tmp;
        }
        tmp = tmp->Parent();
    }
    return nullptr;
}

ir::AstNode *GetTargetDeclarationNodeByPosition(es2panda_Context *context, size_t pos)
{
    auto node = ark::es2panda::lsp::GetTouchingToken(context, pos, false);
    if (node == nullptr) {
        return nullptr;
    }
    return GetCurrentClassOrInterfaceDeclaration(node);
}

bool IsChildNode(const ir::AstNode *child, const ir::AstNode *parent)
{
    std::vector<const ir::AstNode *> parentList = GetInterfaceExtendsHeritageElement(child);
    auto baseNode = GetEffectiveBaseTypeNode(child);
    if (baseNode != nullptr) {
        parentList.emplace_back(baseNode);
    }
    auto parentName = GetHierarchyDeclarationName(parent);
    auto parentFileName = GetHierarchyDeclarationFileName(parent);
    auto parentPosition = GetPosition(parent);
    auto result = std::find_if(parentList.begin(), parentList.end(), [&](const ir::AstNode *n) {
        auto p = GetPosition(n);
        return parentName == GetHierarchyDeclarationName(n) && parentFileName == GetHierarchyDeclarationFileName(n) &&
               p == parentPosition;
    });
    return result != parentList.end();
}

std::vector<ir::AstNode *> GetImplementationReferenceEntries(es2panda_Context *context, const ir::AstNode *node,
                                                             std::set<TypeHierarchies> &subLists)
{
    std::vector<ir::AstNode *> result;
    if (context == nullptr) {
        return result;
    }
    auto ctx = reinterpret_cast<public_lib::Context *>(context);
    if (ctx->parserProgram == nullptr || ctx->parserProgram->Ast() == nullptr) {
        return result;
    }
    auto astNode = reinterpret_cast<ir::AstNode *>(ctx->parserProgram->Ast());
    astNode->IterateRecursively([&subLists, node, &result](ir::AstNode *ast) {
        if (ast == nullptr || !ast->IsIdentifier()) {
            return;
        }
        auto child = compiler::DeclarationFromIdentifier(ast->AsIdentifier());
        if (child == nullptr || (!child->IsClassDeclaration() && !child->IsTSInterfaceDeclaration())) {
            return;
        }
        auto name = GetHierarchyDeclarationName(child);
        if (name.empty()) {
            return;
        }
        TypeHierarchies childTypeHierarchies(GetHierarchyDeclarationFileName(child), name, GetHierarchyType(child),
                                             GetPosition(child));
        if (subLists.find(childTypeHierarchies) != subLists.end()) {
            return;
        }
        if (!IsChildNode(child, node)) {
            return;
        }
        result.emplace_back(child);
        subLists.insert(childTypeHierarchies);
    });
    return result;
}

void GetSubTypeHierarchies(es2panda_Context *context, const ir::AstNode *node, TypeHierarchies &typeHierarchies,
                           std::set<TypeHierarchies> &subLists)
{
    if (node == nullptr || (!node->IsTSInterfaceDeclaration() && !node->IsClassDeclaration())) {
        return;
    }
    auto name = GetHierarchyDeclarationName(node);
    if (name.empty()) {
        return;
    }
    auto childList = GetImplementationReferenceEntries(context, node, subLists);
    for (auto child : childList) {
        TypeHierarchies childType(GetHierarchyDeclarationFileName(child), GetHierarchyDeclarationName(child),
                                  GetHierarchyType(child), GetPosition(child));
        std::set<TypeHierarchies> curList;
        curList.insert(childType);
        GetSubTypeHierarchies(context, child, childType, curList);
        typeHierarchies.subOrSuper.emplace_back(childType);
    }
}

void InitHierarchies(TypeHierarchies &typeHierarchies, std::string &fileName, std::string &name, HierarchyType type,
                     size_t pos)
{
    typeHierarchies.fileName = fileName;
    typeHierarchies.name = name;
    typeHierarchies.type = type;
    typeHierarchies.pos = pos;
}

TypeHierarchiesInfo GetTypeHierarchiesImpl(es2panda_Context *context, const ClassHierarchyInfoType &declInfo,
                                           const ir::AstNode *declaration)
{
    TypeHierarchiesInfo result;
    if (context == nullptr) {
        return result;
    }
    auto ctx = reinterpret_cast<public_lib::Context *>(context);
    if (ctx->parserProgram == nullptr || ctx->parserProgram->Ast() == nullptr) {
        return result;
    }
    if (declaration == nullptr) {
        declaration = GetTargetDeclarationNodeByPosition(context, std::get<0>(declInfo));
    }
    if (declaration == nullptr || (!declaration->IsTSInterfaceDeclaration() && !declaration->IsClassDeclaration())) {
        return result;
    }
    result.fileName = GetHierarchyDeclarationFileName(declaration);
    result.name = GetHierarchyDeclarationName(declaration);
    result.type = GetHierarchyType(declaration);
    result.pos = GetPosition(declaration);
    InitHierarchies(result.superHierarchies, result.fileName, result.name, result.type, result.pos);
    InitHierarchies(result.subHierarchies, result.fileName, result.name, result.type, result.pos);
    std::set<TypeHierarchies> superLists;
    superLists.insert(result.superHierarchies);
    GetSuperTypeHierarchies(declaration, result.superHierarchies, superLists);
    std::set<TypeHierarchies> subLists;
    subLists.insert(result.subHierarchies);
    GetSubTypeHierarchies(context, declaration, result.subHierarchies, subLists);
    return result;
}

ir::AstNode *FindClassDeclarationAtPosition(parser::Program *program, const size_t &pos)
{
    auto ast = program->Ast();
    return ast->FindChild([pos](ir::AstNode *node) {
        if (node == nullptr) {
            return false;
        }
        if (!node->IsTSInterfaceDeclaration() && !node->IsClassDeclaration()) {
            return false;
        }
        if (node->Start().index > pos || node->End().index < pos) {
            return false;
        }
        return node->IsClassDeclaration() || node->IsTSInterfaceDeclaration();
    });
}

// 查找当前类的父类
ir::AstNode *GetClassDirectSuperClass(ir::AstNode *node)
{
    if (node == nullptr) {
        return nullptr;
    }
    if (!node->IsClassDeclaration()) {
        return nullptr;
    }
    auto classNode = node->AsClassDeclaration()->Definition();
    auto super = classNode->Super();
    if (super == nullptr || !super->IsETSTypeReference()) {
        return nullptr;
    }
    auto part = super->AsETSTypeReference()->Part();
    if (part == nullptr || !part->IsETSTypeReferencePart()) {
        return nullptr;
    }
    auto partNode = part->AsETSTypeReferencePart()->Name();
    if (partNode == nullptr || !partNode->IsIdentifier()) {
        return nullptr;
    }
    auto superClass = compiler::DeclarationFromIdentifier(partNode->AsIdentifier());
    if (superClass->IsClassDefinition()) {
        return superClass->Parent();
    }
    return nullptr;
}

// 1. 查找当前类的(所有)父类
std::vector<ir::AstNode *> GetClassSuperClasses([[maybe_unused]] es2panda_Context *context, ir::AstNode *node)
{
    std::vector<ir::AstNode *> res;

    ir::AstNode *subClass = node;
    ir::AstNode *superClass = nullptr;
    do {
        superClass = GetClassDirectSuperClass(subClass);
        if (superClass != nullptr) {
            res.push_back(superClass);
        }
        subClass = superClass;
    } while (superClass != nullptr);

    return res;
}

// 查找当前类的子类
std::unordered_set<ir::AstNode *> GetClassDirectSubClasses(ark::es2panda::parser::Program *program, ir::AstNode *node)
{
    std::unordered_set<ir::AstNode *> res;

    if (node == nullptr) {
        return res;
    }
    if (!node->IsClassDeclaration()) {
        return res;
    }
    auto rootNode = program->Ast();
    if (rootNode == nullptr) {
        return res;
    }
    auto statements = rootNode->Statements();
    for (auto statement : statements) {
        if (!statement->IsClassDeclaration()) {
            continue;
        }
        auto super = GetClassDirectSuperClass(statement);
        if (super == node) {
            res.insert(statement);
        }
    }

    return res;
}

// 2. 查找当前类的(所有)子类
std::vector<ir::AstNode *> GetClassSubClasses(es2panda_Context *context, ir::AstNode *node)
{
    auto pctx = reinterpret_cast<public_lib::Context *>(context);
    auto program = pctx->parserProgram;
    std::vector<ir::AstNode *> result;
    std::unordered_set<ir::AstNode *> resultSet;
    std::unordered_set<ir::AstNode *> gottenSet;
    std::unordered_set<ir::AstNode *> superClasses;
    superClasses.insert(node);
    std::unordered_set<ir::AstNode *> directSubClasses;

    do {
        directSubClasses.clear();
        for (auto superClass : superClasses) {
            auto it = gottenSet.find(superClass);
            if (it == gottenSet.end()) {
                auto subClasses = GetClassDirectSubClasses(program, superClass);
                directSubClasses.insert(subClasses.begin(), subClasses.end());
            }
        }
        gottenSet.insert(superClasses.begin(), superClasses.end());
        if (!directSubClasses.empty()) {
            resultSet.insert(directSubClasses.begin(), directSubClasses.end());
            superClasses.clear();
            superClasses.insert(directSubClasses.begin(), directSubClasses.end());
        }
    } while (!directSubClasses.empty());

    result.insert(result.end(), resultSet.begin(), resultSet.end());
    return result;
}

// 查找当前类的父接口
std::unordered_set<ir::AstNode *> GetClassDirectImplementedInterfaces(ir::AstNode *node)
{
    std::unordered_set<ir::AstNode *> res;
    if (node == nullptr) {
        return res;
    }
    if (!node->IsClassDeclaration()) {
        return res;
    }
    auto classDefinition = node->AsClassDeclaration()->Definition();
    auto implements = classDefinition->Implements();
    for (auto implement : implements) {
        auto expression = implement->Expr();
        if (expression == nullptr || !expression->IsETSTypeReference()) {
            continue;
        }
        auto part = expression->AsETSTypeReference()->Part();
        if (part == nullptr || !part->IsETSTypeReferencePart()) {
            continue;
        }
        auto partNode = part->AsETSTypeReferencePart()->Name();
        if (partNode == nullptr || !partNode->IsIdentifier()) {
            continue;
        }
        auto interfaceDecl = compiler::DeclarationFromIdentifier(partNode->AsIdentifier());
        if (interfaceDecl->IsTSInterfaceDeclaration()) {
            res.insert(interfaceDecl);
        }
    }
    return res;
}

// 查找当前接口的父接口
std::unordered_set<ir::AstNode *> GetInterfaceDirectExtendedInterfaces(ir::AstNode *node)
{
    std::unordered_set<ir::AstNode *> res;
    if (node == nullptr) {
        return res;
    }
    if (!node->IsTSInterfaceDeclaration()) {
        return res;
    }
    auto childInterface = node->AsTSInterfaceDeclaration();
    auto extends = childInterface->Extends();
    for (auto extend : extends) {
        auto expression = extend->Expr();
        if (expression == nullptr || !expression->IsETSTypeReference()) {
            continue;
        }
        auto part = expression->AsETSTypeReference()->Part();
        if (part == nullptr || !part->IsETSTypeReferencePart()) {
            continue;
        }
        auto partNode = part->AsETSTypeReferencePart()->Name();
        if (partNode == nullptr || !partNode->IsIdentifier()) {
            continue;
        }
        auto interfaceDecl = compiler::DeclarationFromIdentifier(partNode->AsIdentifier());
        if (interfaceDecl->IsTSInterfaceDeclaration()) {
            res.insert(interfaceDecl);
        }
    }
    return res;
}

// 3. 查找当前类的(所有)父接口
std::vector<ir::AstNode *> GetClassImplementedInterfaces([[maybe_unused]] es2panda_Context *context, ir::AstNode *node)
{
    std::vector<ir::AstNode *> result;
    std::unordered_set<ir::AstNode *> resultSet;
    std::unordered_set<ir::AstNode *> subClasses;
    std::unordered_set<ir::AstNode *> subInterfaces;
    subClasses.insert(node);
    std::unordered_set<ir::AstNode *> directSuperClasses;
    std::unordered_set<ir::AstNode *> directSuperInterfaces;
    std::unordered_set<ir::AstNode *> gottenSet;
    do {
        directSuperInterfaces.clear();
        directSuperClasses.clear();
        for (auto subClass : subClasses) {
            auto it = gottenSet.find(subClass);
            if (it != gottenSet.end()) {
                continue;
            }
            auto superInterfaces = GetClassDirectImplementedInterfaces(subClass);
            if (!superInterfaces.empty()) {
                directSuperInterfaces.insert(superInterfaces.begin(), superInterfaces.end());
            }
            auto superClass = GetClassDirectSuperClass(subClass);
            if (superClass != nullptr) {
                directSuperClasses.insert(superClass);
            }
        }
        gottenSet.insert(subClasses.begin(), subClasses.end());
        for (auto subInterface : subInterfaces) {
            auto it = gottenSet.find(subInterface);
            if (it != gottenSet.end()) {
                continue;
            }
            auto superInterfaces = GetInterfaceDirectExtendedInterfaces(subInterface);
            if (!superInterfaces.empty()) {
                directSuperInterfaces.insert(superInterfaces.begin(), superInterfaces.end());
            }
        }
        gottenSet.insert(subInterfaces.begin(), subInterfaces.end());
        if (!directSuperInterfaces.empty()) {
            resultSet.insert(directSuperInterfaces.begin(), directSuperInterfaces.end());
            subInterfaces.clear();
            subInterfaces.insert(directSuperInterfaces.begin(), directSuperInterfaces.end());
        }
        if (!directSuperClasses.empty()) {
            subClasses.clear();
            subClasses.insert(directSuperClasses.begin(), directSuperClasses.end());
        }
    } while (!directSuperInterfaces.empty() || !directSuperClasses.empty());
    result.insert(result.end(), resultSet.begin(), resultSet.end());
    return result;
}

// 子接口找父接口
std::vector<ir::AstNode *> GetExtends(ir::AstNode *node)
{
    std::vector<ir::AstNode *> result {};
    if (node == nullptr) {
        return result;
    }
    if (node->AsTSInterfaceDeclaration() == nullptr) {
        return result;
    }
    auto extends = node->AsTSInterfaceDeclaration()->Extends();
    for (auto extend : extends) {
        auto expression = extend->Expr();
        if (expression == nullptr || !expression->IsETSTypeReference()) {
            continue;
        }
        auto part = expression->AsETSTypeReference()->Part();
        if (part == nullptr || !part->IsETSTypeReferencePart()) {
            continue;
        }
        auto partNode = part->AsETSTypeReferencePart()->Name();
        if (partNode == nullptr || !partNode->IsIdentifier()) {
            continue;
        }
        auto interfaceDecl = compiler::DeclarationFromIdentifier(partNode->AsIdentifier());
        if (interfaceDecl->IsTSInterfaceDeclaration()) {
            result.push_back(interfaceDecl->AsTSInterfaceDeclaration());
        }
    }
    return result;
}

// 4. 查找当前接口的(所有)父接口
std::vector<ir::AstNode *> GetInterfaceSuperInterfaces([[maybe_unused]] es2panda_Context *context, ir::AstNode *node)
{
    std::vector<ir::AstNode *> superInterfaces {};
    std::unordered_set<ir::AstNode *> visited;
    std::function<void(ir::AstNode *)> findSuperInterfaces = [&](ir::AstNode *currentNode) {
        if (currentNode == nullptr) {
            return;
        }
        if (!visited.insert(currentNode).second) {
            return;
        }
        auto extends = node->AsTSInterfaceDeclaration()->Extends();
        for (auto extend : extends) {
            auto expression = extend->Expr();
            if (expression == nullptr || !expression->IsETSTypeReference()) {
                continue;
            }
            auto part = expression->AsETSTypeReference()->Part();
            if (part == nullptr || !part->IsETSTypeReferencePart()) {
                continue;
            }
            auto partNode = part->AsETSTypeReferencePart()->Name();
            if (partNode == nullptr || !partNode->IsIdentifier()) {
                continue;
            }
            auto interfaceDecl = compiler::DeclarationFromIdentifier(partNode->AsIdentifier());
            if (interfaceDecl->IsTSInterfaceDeclaration()) {
                ir::AstNode *superInterface = interfaceDecl->AsTSInterfaceDeclaration();
                superInterfaces.push_back(superInterface);
                findSuperInterfaces(superInterface);
            }
        }
    };
    findSuperInterfaces(node);
    return superInterfaces;
}

// 5. 查找当前接口的(所有)子接口
std::vector<ir::AstNode *> GetInterfaceSubInterfaces(es2panda_Context *context, ir::AstNode *node)
{
    std::vector<ir::AstNode *> subInterfaces;
    std::unordered_set<ir::AstNode *> visited;
    auto ctx = reinterpret_cast<public_lib::Context *>(context);
    auto rootNode = ctx->parserProgram->Ast();
    if (rootNode == nullptr) {
        return subInterfaces;
    }
    std::function<void(ir::AstNode *)> findSubInterfaces = [&](ir::AstNode *parent) {
        if (!visited.insert(parent).second) {
            return;
        }
        std::unordered_set<ir::AstNode *> parentSet;
        parentSet.insert(parent);
        for (auto statement : rootNode->Statements()) {
            if (!statement->IsTSInterfaceDeclaration()) {
                continue;
            }
            auto child = statement->AsTSInterfaceDeclaration();
            auto extends = GetExtends(child);
            bool isSubInterface = std::any_of(extends.begin(), extends.end(),
                                              [&](ir::AstNode *base) { return parentSet.count(base) > 0; });
            if (isSubInterface) {
                subInterfaces.push_back(child);
                findSubInterfaces(child);
            }
        }
    };
    findSubInterfaces(node);
    return subInterfaces;
}

std::vector<ir::AstNode *> GetImplements(ir::AstNode *node)
{
    std::vector<ir::AstNode *> result {};
    if (node == nullptr) {
        return result;
    }
    auto classDefinition = node->AsClassDefinition();
    auto implements = classDefinition->Implements();
    for (auto implement : implements) {
        auto expression = implement->Expr();
        if (expression == nullptr || !expression->IsETSTypeReference()) {
            continue;
        }
        auto part = expression->AsETSTypeReference()->Part();
        if (part == nullptr || !part->IsETSTypeReferencePart()) {
            continue;
        }
        auto partNode = part->AsETSTypeReferencePart()->Name();
        if (partNode == nullptr || !partNode->IsIdentifier()) {
            continue;
        }
        auto interfaceDecl = compiler::DeclarationFromIdentifier(partNode->AsIdentifier());
        if (interfaceDecl->IsTSInterfaceDeclaration()) {
            result.push_back(interfaceDecl->AsTSInterfaceDeclaration());
        }
    }
    return result;
}

// 6. 查找当前接口的(所有)子类
std::vector<ir::AstNode *> GetInterfaceImplementingClasses(es2panda_Context *context, ir::AstNode *node)
{
    std::vector<ir::AstNode *> implementingClasses;
    std::unordered_set<ir::AstNode *> visited;
    auto ctx = reinterpret_cast<public_lib::Context *>(context);
    auto rootNode = ctx->parserProgram->Ast();
    if (rootNode == nullptr) {
        return implementingClasses;
    }
    std::function<void(ir::AstNode *)> findImplementingClasses = [&](ir::AstNode *interfaceNode) {
        if (interfaceNode == nullptr || !visited.insert(interfaceNode).second) {
            return;
        }
        std::unordered_set<ir::AstNode *> parentSet;
        parentSet.insert(interfaceNode);
        for (auto statement : rootNode->Statements()) {
            if (!statement->IsClassDeclaration()) {
                continue;
            }
            auto classDef = statement->AsClassDeclaration()->Definition();
            auto implements = GetImplements(classDef);
            bool isImplement = std::any_of(implements.begin(), implements.end(),
                                           [&](ir::AstNode *base) { return parentSet.count(base) > 0; });
            if (isImplement) {
                implementingClasses.push_back(classDef);
            }
        }
        // Find the implementation class of the sub-interface of the current interface;
        std::vector<ir::AstNode *> subInterfaces = GetInterfaceSubInterfaces(context, interfaceNode);
        for (auto subInterface : subInterfaces) {
            findImplementingClasses(subInterface);
        }
    };
    findImplementingClasses(node);
    return implementingClasses;
}

// 7. 查找当前接口的所有字段和方法
std::vector<ir::AstNode *> GetInterfaceMembers([[maybe_unused]] es2panda_Context *context, ir::AstNode *node)
{
    auto classBody = node->AsTSInterfaceDeclaration()->Body()->Body();
    std::vector<ir::AstNode *> res;
    for (auto field : classBody) {
        if (field->IsClassProperty()) {
            ir::ClassProperty *property = field->AsClassProperty();
            auto propertyName = GetIdentifierName(property);
        } else if (field->IsMethodDefinition()) {
            ir::MethodDefinition *method = field->AsMethodDefinition();
            auto methodName = GetIdentifierName(method);
            if (method->IsPrivate() || method->IsStatic() || method->IsConstructor()) {
                continue;
            }
        } else {
            continue;
        }
        res.emplace_back(field);
    }
    return res;
}

// 8. 查找当前类的所有属性和方法
std::vector<ir::AstNode *> GetClassMembers([[maybe_unused]] es2panda_Context *context, ir::AstNode *node)
{
    if (node->IsClassDefinition()) {
        node = node->Parent();
    }
    auto classBody = node->AsClassDeclaration()->Definition()->Body();
    std::vector<ir::AstNode *> res;
    for (ir::AstNode *prop : classBody) {
        if (prop->IsClassProperty()) {
            ir::ClassProperty *property = prop->AsClassProperty();
            auto propertyName = GetIdentifierName(property);
        } else if (prop->IsMethodDefinition()) {
            ir::MethodDefinition *method = prop->AsMethodDefinition();
            auto methodName = GetIdentifierName(method);
            if (method->IsPrivate() || method->IsStatic() || method->IsConstructor()) {
                continue;
            }
        } else {
            continue;
        }
        res.emplace_back(prop);
    }
    return res;
}

bool IsMethodMatch(ir::AstNode *a, ir::AstNode *b)
{
    if (!a->IsMethodDefinition() || !b->IsMethodDefinition()) {
        return false;
    }
    return GetIdentifierName(a) == GetIdentifierName(b);
}

void CompareMembersForImplementation(const std::vector<ir::AstNode *> &currentMembers,
                                     const std::vector<ir::AstNode *> &interfaceMembers, ClassHierarchyItemInfo &info,
                                     const std::string &fileName)
{
    for (auto *interfaceMember : interfaceMembers) {
        auto kind = interfaceMember->IsMethodDefinition() ? ClassRelationKind::METHOD : ClassRelationKind::PROPERTY;
        bool isMethodMatch = false;
        for (auto *currentMember : currentMembers) {
            if (IsMethodMatch(currentMember, interfaceMember)) {
                isMethodMatch = true;
                info.implemented.emplace_back(fileName, currentMember->Start().index, kind);
                break;
            }
        }
        if (!isMethodMatch) {
            info.implementing.emplace_back(fileName, interfaceMember->Start().index, kind);
        }
    }
}

void CompareMembersForOverride(const std::vector<ir::AstNode *> &currentMembers,
                               const std::vector<ir::AstNode *> &targetMembers, ClassHierarchyItemInfo &info,
                               const std::string &fileName)
{
    for (auto *targetMember : targetMembers) {
        auto kind = targetMember->IsMethodDefinition() ? ClassRelationKind::METHOD : ClassRelationKind::PROPERTY;
        bool isMethodMatch = false;
        for (auto *currentMember : currentMembers) {
            if (IsMethodMatch(currentMember, targetMember)) {
                isMethodMatch = true;
                info.overridden.emplace_back(fileName, currentMember->Start().index, kind);
                break;
            }
        }
        if (!isMethodMatch) {
            info.overriding.emplace_back(fileName, targetMember->Start().index, kind);
        }
    }
}

void ProcessSuperClassesForClass(es2panda_Context *context, ir::AstNode *classNode,
                                 const std::vector<ir::AstNode *> &currentMembers,
                                 std::vector<ClassHierarchyItemInfo> &result, const std::string &fileName)
{
    auto superClassList = GetClassSuperClasses(context, classNode);
    for (auto *superClass : superClassList) {
        std::string superClassName = GetIdentifierName(superClass);
        ClassHierarchyItemInfo info(superClassName, ClassRelationKind::CLASS, superClass->Start().index);
        auto superClassMembers = GetClassMembers(context, superClass);
        CompareMembersForOverride(currentMembers, superClassMembers, info, fileName);
        result.emplace_back(info);
    }
}

void ProcessImplementedInterfacesForClass(es2panda_Context *context, ir::AstNode *classNode,
                                          const std::vector<ir::AstNode *> &currentMembers,
                                          std::vector<ClassHierarchyItemInfo> &result, const std::string &fileName)
{
    auto interfaceList = GetClassImplementedInterfaces(context, classNode);
    for (auto *interface : interfaceList) {
        std::string interfaceName = GetIdentifierName(interface);
        ClassHierarchyItemInfo info(interfaceName, ClassRelationKind::INTERFACE, interface->Start().index);
        auto interfaceMembers = GetInterfaceMembers(context, interface);
        CompareMembersForImplementation(currentMembers, interfaceMembers, info, fileName);
        result.emplace_back(info);
    }
}

void ProcessSubClassesForClass(es2panda_Context *context, ir::AstNode *classNode,
                               const std::vector<ir::AstNode *> &currentMembers,
                               std::vector<ClassHierarchyItemInfo> &result, const std::string &fileName)
{
    auto subClassList = GetClassSubClasses(context, classNode);
    for (auto *subClass : subClassList) {
        std::string subClassName = GetIdentifierName(subClass);
        ClassHierarchyItemInfo info(subClassName, ClassRelationKind::CLASS, subClass->Start().index);
        auto subClassMembers = GetClassMembers(context, subClass);
        CompareMembersForOverride(subClassMembers, currentMembers, info, fileName);
        result.emplace_back(info);
    }
}

void ProcessSuperInterfacesForInterface(es2panda_Context *context, ir::AstNode *interfaceNode,
                                        const std::vector<ir::AstNode *> &currentMembers,
                                        std::vector<ClassHierarchyItemInfo> &result, const std::string &fileName)
{
    auto superInterfaceList = GetInterfaceSuperInterfaces(context, interfaceNode);
    for (auto *superInterface : superInterfaceList) {
        std::string interfaceName = GetIdentifierName(superInterface);
        ClassHierarchyItemInfo info(interfaceName, ClassRelationKind::INTERFACE, superInterface->Start().index);
        auto superMembers = GetInterfaceMembers(context, superInterface);
        CompareMembersForOverride(currentMembers, superMembers, info, fileName);
        result.emplace_back(info);
    }
}

void ProcessSubInterfacesForInterface(es2panda_Context *context, ir::AstNode *interfaceNode,
                                      const std::vector<ir::AstNode *> &currentMembers,
                                      std::vector<ClassHierarchyItemInfo> &result, const std::string &fileName)
{
    auto subInterfaceList = GetInterfaceSubInterfaces(context, interfaceNode);
    for (auto *subInterface : subInterfaceList) {
        std::string subInterfaceName = GetIdentifierName(subInterface);
        ClassHierarchyItemInfo info(subInterfaceName, ClassRelationKind::INTERFACE, subInterface->Start().index);
        auto subMembers = GetInterfaceMembers(context, subInterface);
        CompareMembersForOverride(subMembers, currentMembers, info, fileName);
        result.emplace_back(info);
    }
}

void ProcessImplementingClassesForInterface(es2panda_Context *context, ir::AstNode *interfaceNode,
                                            const std::vector<ir::AstNode *> &currentMembers,
                                            std::vector<ClassHierarchyItemInfo> &result, const std::string &fileName)
{
    auto implementingClasses = GetInterfaceImplementingClasses(context, interfaceNode);
    for (auto *implementingClass : implementingClasses) {
        std::string implClassName = GetIdentifierName(implementingClass);
        ClassHierarchyItemInfo info(implClassName, ClassRelationKind::CLASS, implementingClass->Start().index);
        auto classMembers = GetClassMembers(context, implementingClass);
        CompareMembersForImplementation(currentMembers, classMembers, info, fileName);
        result.emplace_back(info);
    }
}

std::vector<ClassHierarchyItemInfo> GetClassHierarchies(es2panda_Context *context, const std::string &fileName,
                                                        size_t pos)
{
    auto pctx = reinterpret_cast<public_lib::Context *>(context);
    auto program = pctx->parserProgram;

    std::vector<ClassHierarchyItemInfo> result;

    if (program == nullptr) {
        return result;
    }

    auto classNode = FindClassDeclarationAtPosition(program, pos);
    if (classNode == nullptr) {
        return result;
    }

    std::vector<ir::AstNode *> currentMembers;
    if (classNode->IsClassDeclaration()) {
        currentMembers = GetClassMembers(context, classNode);
        ProcessSuperClassesForClass(context, classNode, currentMembers, result, fileName);
        ProcessImplementedInterfacesForClass(context, classNode, currentMembers, result, fileName);
        ProcessSubClassesForClass(context, classNode, currentMembers, result, fileName);
    } else if (classNode->IsTSInterfaceDeclaration()) {
        currentMembers = GetInterfaceMembers(context, classNode);
        ProcessSuperInterfacesForInterface(context, classNode, currentMembers, result, fileName);
        ProcessSubInterfacesForInterface(context, classNode, currentMembers, result, fileName);
        ProcessImplementingClassesForInterface(context, classNode, currentMembers, result, fileName);
    }
    return result;
}
}  // namespace ark::es2panda::lsp