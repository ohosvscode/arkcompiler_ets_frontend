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

#include "get_node.h"
#include "public/es2panda_lib.h"
#include "public/public.h"

namespace ark::es2panda::lsp {
es2panda_AstNode *GetProgramAstImpl(es2panda_Context *context)
{
    if (context == nullptr) {
        return nullptr;
    }
    auto ctx = reinterpret_cast<public_lib::Context *>(context);
    return reinterpret_cast<es2panda_AstNode *>(ctx->parserProgram->Ast());
}

es2panda_AstNode *GetClassDefinitionImpl(es2panda_AstNode *astNode, const std::string &nodeName)
{
    if (astNode == nullptr) {
        return nullptr;
    }
    auto ast = reinterpret_cast<ir::AstNode *>(astNode);
    auto targetNode = ast->FindChild([&nodeName](ir::AstNode *childNode) {
        return childNode->IsClassDefinition() &&
               std::string(childNode->AsClassDefinition()->Ident()->Name()) == nodeName;
    });
    return reinterpret_cast<es2panda_AstNode *>(targetNode);
}

es2panda_AstNode *GetClassPropertyImpl(es2panda_AstNode *astNode, const std::string &nodeName)
{
    if (astNode == nullptr) {
        return nullptr;
    }
    auto ast = reinterpret_cast<ir::AstNode *>(astNode);
    auto targetNode = ast->FindChild([&nodeName](ir::AstNode *childNode) {
        return childNode->IsClassProperty() && std::string(childNode->AsClassProperty()->Id()->Name()) == nodeName;
    });
    return reinterpret_cast<es2panda_AstNode *>(targetNode);
}

es2panda_AstNode *GetPropertyImpl(es2panda_AstNode *astNode, const std::string &nodeName)
{
    if (astNode == nullptr) {
        return nullptr;
    }
    auto ast = reinterpret_cast<ir::AstNode *>(astNode);
    auto targetNode = ast->FindChild([&nodeName](ir::AstNode *childNode) {
        return childNode->IsProperty() &&
               std::string(childNode->AsProperty()->Key()->AsIdentifier()->Name()) == nodeName;
    });
    return reinterpret_cast<es2panda_AstNode *>(targetNode);
}

es2panda_AstNode *GetIdentifierImpl(es2panda_AstNode *astNode, const std::string &nodeName)
{
    if (astNode == nullptr) {
        return nullptr;
    }
    auto ast = reinterpret_cast<ir::AstNode *>(astNode);
    auto targetNode = ast->FindChild([&nodeName](ir::AstNode *childNode) {
        return childNode->IsIdentifier() && std::string(childNode->AsIdentifier()->Name()) == nodeName;
    });
    return reinterpret_cast<es2panda_AstNode *>(targetNode);
}

es2panda_AstNode *GetMethodDefinitionImpl(es2panda_AstNode *astNode, const std::string &nodeName)
{
    if (astNode == nullptr) {
        return nullptr;
    }

    auto ast = reinterpret_cast<ir::AstNode *>(astNode);
    auto targetNode = ast->FindChild([&nodeName](ir::AstNode *childNode) {
        return childNode->IsMethodDefinition() &&
               std::string(childNode->AsMethodDefinition()->Function()->Id()->Name()) == nodeName;
    });
    return reinterpret_cast<es2panda_AstNode *>(targetNode);
}

es2panda_AstNode *GetTsEnumDeclarationImpl(es2panda_AstNode *astNode, const std::string &nodeName)
{
    if (astNode == nullptr) {
        return nullptr;
    }
    auto ast = reinterpret_cast<ir::AstNode *>(astNode);
    auto targetNode = ast->FindChild([&nodeName](ir::AstNode *childNode) {
        return childNode->IsTSEnumDeclaration() &&
               std::string(childNode->AsTSEnumDeclaration()->Key()->Name()) == nodeName;
    });
    return reinterpret_cast<es2panda_AstNode *>(targetNode);
}

es2panda_AstNode *GetTsEnumMemberImpl(es2panda_AstNode *astNode, const std::string &nodeName)
{
    if (astNode == nullptr) {
        return nullptr;
    }
    auto ast = reinterpret_cast<ir::AstNode *>(astNode);
    auto targetNode = ast->FindChild([&nodeName](ir::AstNode *childNode) {
        return childNode->IsTSEnumMember() &&
               std::string(childNode->AsTSEnumMember()->Name()) == nodeName;
    });
    return reinterpret_cast<es2panda_AstNode *>(targetNode);
}

es2panda_AstNode *GetTsInterfaceDeclarationImpl(es2panda_AstNode *astNode, const std::string &nodeName)
{
    if (astNode == nullptr) {
        return nullptr;
    }

    auto ast = reinterpret_cast<ir::AstNode *>(astNode);
    auto targetNode = ast->FindChild([&nodeName](ir::AstNode *childNode) {
        return childNode->IsTSInterfaceDeclaration() && 
        std::string(childNode->AsTSInterfaceDeclaration()->Id()->Name()) == nodeName;
    });

    return reinterpret_cast<es2panda_AstNode *>(targetNode);
} 

es2panda_AstNode *GetTsTypeAliasDeclarationImpl(es2panda_AstNode *astNode, const std::string &typeName)
{
    if (astNode == nullptr) {
        return nullptr;
    }
    auto ast = reinterpret_cast<ir::AstNode *>(astNode);
    auto targetNode = ast->FindChild([&typeName](ir::AstNode *childNode) {
        return childNode->IsTSTypeAliasDeclaration() &&
               std::string(childNode->AsTSTypeAliasDeclaration()->Id()->Name()) == typeName;
    });
    return reinterpret_cast<es2panda_AstNode *>(targetNode);
}

es2panda_AstNode *GetTsModuleDeclarationImpl(es2panda_AstNode *astNode, const std::string &nodeName)
{
    if (astNode == nullptr) {
        return nullptr;
    }
    auto ast = reinterpret_cast<ir::AstNode *>(astNode);
    auto targetNode = ast->FindChild([&nodeName](ir::AstNode *childNode) {
        return childNode->IsTSModuleDeclaration() &&
               std::string(childNode->AsTSModuleDeclaration()->AsIdentifier()->Name()) == nodeName;
    });
    return reinterpret_cast<es2panda_AstNode *>(targetNode);
}

es2panda_AstNode *GetMemberExpressionImpl(es2panda_AstNode *astNode, const std::string &nodeName)
{
    if (astNode == nullptr) {
        return nullptr;
    }
    auto ast = reinterpret_cast<ir::AstNode *>(astNode);
    auto targetNode = ast->FindChild([&nodeName](ir::AstNode *childNode) {
        return childNode->IsMemberExpression() && childNode->AsMemberExpression()->Property()->ToString() == nodeName;
    });
    return reinterpret_cast<es2panda_AstNode *>(targetNode);
}

es2panda_AstNode *GetInvocationExpressionImpl(es2panda_AstNode *astNode, const std::string &nodeName)
{
    if (astNode == nullptr) {
        return nullptr;
    }
    auto ast = reinterpret_cast<ir::AstNode *>(astNode);
    auto targetNode = ast->FindChild([&nodeName](ir::AstNode *childNode) {
        if (childNode->IsCallExpression()) {
            auto callExpr = childNode->AsCallExpression();
            auto callee = callExpr->Callee();
            if (callee->IsSuperExpression() && nodeName == "super") {
                std::cout << "Found super() call" << std::endl;
                return true;
            }
        }
        return false;
    });

    return reinterpret_cast<es2panda_AstNode *>(targetNode);
}
}  // namespace ark::es2panda::lsp