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

#include "find_rename_locations.h"
#include "internal_api.h"
#include <cassert>
#include <string>
#include <vector>
#include "public/es2panda_lib.h"
#include "public/public.h"  
#include "ir/astNodeFlags.h" 
#include "utils/arena_containers.h"
#include "util/options.h"

using namespace ark::es2panda::lsp;
using namespace ark::es2panda::ir;
using namespace ark::es2panda;

namespace ark::es2panda::lsp {

ArenaVector<AstNode*> GetChildren(AstNode* node, ArenaAllocator* allocator) {
    ArenaVector<AstNode*> children(allocator->Adapter());
    
    if (!node) return children;
    
    // Recursive olarak tüm child'ları topla
    std::function<void(const AstNode*)> collectChildren = [&](const AstNode* current) {
        if (!current) return;
        
        // Önce current node'u ekle
        children.push_back(const_cast<AstNode*>(current));
        
        // Sonra child'ları ziyaret et
        current->Iterate([&](const AstNode* child) {
            if (child) {
                collectChildren(child);
            }
        });
    };
    
    collectChildren(node);
    
    return children;
}

std::optional<std::vector<RenameLocation>> findRenameLocations(
    const std::string& fileName,
    const std::string& position,
    [[maybe_unused]] bool findInStrings,
    [[maybe_unused]] bool findInComments,
    [[maybe_unused]] bool providePrefixAndSuffixTextForRename,
    [[maybe_unused]] bool isInteractive)
{
    es2panda_Context* context = getValidSourceFilea(fileName);
    if (!context) return std::nullopt;

    size_t pos = std::stoull(position);

    auto* ctx = reinterpret_cast<public_lib::Context*>(context);
    auto adjustedNode = getAdjustedLocation(GetTouchingPropertyName(context, pos), true, ctx->allocator);
    if (!adjustedNode) return std::nullopt;
    
    return std::vector<RenameLocation>{}; 
}

bool containsString(const std::vector<std::string>& vec, const std::string& target) {
    return std::find(vec.begin(), vec.end(), target) != vec.end();
}

extern "C" es2panda_Context* getSourceFilea(const std::string& fileName) {
    Initializer &initializer = Initializer::GetInstance();
    auto context = initializer.CreateContext(fileName.c_str(), ES2PANDA_STATE_CHECKED);
    assert(context && "Failed to create context");
    
    auto files = reinterpret_cast<public_lib::Context *>(context)->config->options->ArkTSConfig()->Files();
    
    if (!containsString(files, fileName)) {
        initializer.DestroyContext(context);
        return nullptr;
    }

    es2panda_Context* sourceFile = reinterpret_cast<es2panda_Context*>(context);
    return sourceFile;
}

extern "C" es2panda_Context* getValidSourceFilea(const std::string& fileName) {
    assert(!fileName.empty() && "File name cannot be empty");

    es2panda_Context* sourceFile = getSourceFilea(fileName);
    if (!sourceFile) {
        std::string errorMsg = "Could not find source file: '" + fileName + "'\n";
        errorMsg += "Available files:\n";

        Initializer& initializer = Initializer::GetInstance();
        auto tempContext = initializer.CreateContext(fileName.c_str(), ES2PANDA_STATE_CHECKED);
        if (tempContext) {
            auto files = reinterpret_cast<public_lib::Context*>(tempContext)->config->options->ArkTSConfig()->Files();
            for (const auto& file : files) {
                errorMsg += "  " + file + "\n";
            }
            initializer.DestroyContext(tempContext);
        } else {
            errorMsg += "  (No files available - failed to create context)\n";
        }
        
        assert(false && errorMsg.c_str());
    }
    
    return sourceFile;
}

AstNode* GetTouchingPropertyName(es2panda_Context* context, size_t pos) {
    AstNode* token = GetTouchingToken(context, pos, false);
    if (!token) return nullptr;

    if (token->IsProperty() || token->IsIdentifier()) {
        return token;
    }

    if (token->IsClassDeclaration() || token->IsFunctionDeclaration() || token->IsTSConstructorType()) {
        return token;
    }

    return nullptr;
}

std::optional<AstNode*> getAdjustedLocation(AstNode* node, bool forRename, ArenaAllocator* allocator) {
    if (!node) return std::nullopt;

    node = GetOriginalNode(node);
    if (!node) return std::nullopt;

    auto* parent = node->Parent();
    if (!parent) return std::make_optional(node);

    ArenaVector<AstNode*> parentChildren = GetChildren(parent, allocator);

    if ((isModifier(node) && forRename && 
         canHaveModifiers(*parent) && (parent->Modifiers() & node->Modifiers())) ||
        (node->IsTSClassImplements() && (parent->IsClassDeclaration() || node->IsClassExpression())) ||
        (node->IsFunctionDeclaration() && (parent->IsFunctionDeclaration() || node->IsFunctionExpression())) ||
        (node->IsTSInterfaceDeclaration() && parent->IsTSInterfaceDeclaration()) ||
        (node->IsTSEnumDeclaration() && parent->IsTSEnumDeclaration()) ||
        (node->IsTSTypeAliasDeclaration() && parent->IsTSTypeAliasDeclaration()) ||
        ((node->IsImportNamespaceSpecifier() || node->IsTSModuleDeclaration()) && 
         parent->IsTSModuleDeclaration()) ||
        (node->IsTSImportEqualsDeclaration() && parent->IsTSImportEqualsDeclaration())) {
        if (auto location = getAdjustedLocationForDeclaration(parent, forRename, parentChildren, allocator)) {
            return location;
        }
    }
    if (parent->IsVariableDeclaration()) {
        if (auto* identifier = findFirstIdentifier(parent, false, parentChildren)) {
            return std::make_optional(identifier);
        }
    }

    if (node->IsTSImportType()) {
        if ((parent->Modifiers() & ModifierFlags::EXPORT_TYPE)) {
            if (auto location = getAdjustedLocationForDeclaration(parent->Parent(), forRename, parentChildren, allocator)) {
                return location;
            }
        }
        if (parent->IsExportAllDeclaration() && (parent->Modifiers() & ModifierFlags::EXPORT_TYPE)) {
            if (auto location = getAdjustedLocationForExportDeclaration(parent, forRename, parentChildren, allocator)) {
                return location;
            }
        }
    }

    if (node->IsTSAsExpression()) {
        if (parent->IsImportSpecifier() || parent->IsExportSpecifier() ||
            parent->IsImportNamespaceSpecifier()) {
            return std::make_optional(findFirstIdentifier(parent, false, parentChildren));
        }
        if (parent->IsExportAllDeclaration()) {
            if (auto* exportClause = findNodeOfType(parent, AstNodeType::EXPORT_SPECIFIER, parentChildren)) {
                if (exportClause->AsExportSpecifier()->Local()->IsIdentifier() && 
                    exportClause->AsExportSpecifier()->Local()->AsIdentifier()->Name() == "*") {
                    return std::make_optional(findFirstIdentifier(exportClause, false, parentChildren));
                }
            }
        }
    }

    if (node->IsImportDeclaration() && parent->IsImportDeclaration()) {
        if (auto location = getAdjustedLocationForImportDeclaration(parent, forRename, parentChildren, allocator)) {
            return location;
        }
    }

    if (node->IsExportAllDeclaration()) {
        if (parent->IsExportAllDeclaration()) {
            if (auto location = getAdjustedLocationForExportDeclaration(parent, forRename, parentChildren, allocator)) {
                return location;
            }
        }
    }

    if (node->IsTSClassImplements() && parent->IsTSClassImplements()) {
        if (auto location = getAdjustedLocationForHeritageClause(parent)) {
            return location;
        }
    }

    if (node->IsTSInferType() && parent->IsTSInferType()) {
        if (auto* typeParam = findTypeParameter(parent, parentChildren)) {
            return std::make_optional(findFirstIdentifier(typeParam, false, parentChildren));
        }
    }

    if (parent->IsTSTypeParameterDeclaration() && parent->Parent()->IsTSTypeParameterDeclaration()) {
        return std::make_optional(findFirstIdentifier(parent, false, parentChildren));
    }

    if (parent->IsTSTypeOperator()) {
        if (auto* typeRef = findTypeReference(parent, parentChildren)) {
            return std::make_optional(findFirstIdentifier(typeRef, false, parentChildren));
        }
        
        if (auto* arrayType = findArrayType(parent, parentChildren)) {
            if (auto* elementType = findTypeReference(arrayType, parentChildren)) {
                return std::make_optional(findFirstIdentifier(elementType, false, parentChildren));
            }
        }
    }

    if (!forRename) {
        if ((node->IsNewExpression() && parent->IsNewExpression()) ||
            (node->IsTSVoidKeyword() && parent->IsTSVoidKeyword()) ||
            (node->IsTypeofExpression() && parent->IsTypeofExpression()) ||
            (node->IsAwaitExpression() && parent->IsAwaitExpression()) ||
            (node->IsYieldExpression() && parent->IsYieldExpression())) {
            if (auto* expr = findFirstExpression(parent, parentChildren)) {
                return std::make_optional(skipOuterExpressions(expr));
            }
        }

        if (parent->IsBinaryExpression()) {
            if (node->IsTSTypeOperator()) {
                auto* firstExpr = findFirstExpression(parent, parentChildren);
                if (auto* rightExpr = findFirstExpressionAfter(parent, firstExpr, parentChildren)) {
                    return std::make_optional(skipOuterExpressions(rightExpr));
                }
            }
            if (node->IsForInStatement() && 
                parent->FindChild([node](AstNode* child) { return child == node; }) != nullptr) {
                auto* firstExpr = findFirstExpression(parent, parentChildren);
                if (auto* rightExpr = findFirstExpressionAfter(parent, firstExpr, parentChildren)) {
                    return std::make_optional(skipOuterExpressions(rightExpr));
                }
            }
        }

        if (node->IsTSAsExpression() && parent->IsTSAsExpression() && parent->IsTSTypeReference()) {
            return std::make_optional(findFirstIdentifier(parent, false, parentChildren));
        }

        if ((node->IsForInStatement() && parent->IsForInStatement()) ||
            (node->IsForOfStatement() && parent->IsForOfStatement())) {
            if (auto* expr = findFirstExpression(parent, parentChildren)) {
                return std::make_optional(skipOuterExpressions(expr));
            }
        }
    }

    if (parent->IsTSExternalModuleReference()) {
        if (auto* expr = findFirstExpression(parent, parentChildren)) {
            return std::make_optional(expr);
        }
    }

    if ((parent->IsImportDeclaration() || parent->IsExportAllDeclaration())) {
        if (auto* moduleSpecifier = findNodeOfType(parent, AstNodeType::STRING_LITERAL, parentChildren)) {
            return std::make_optional(moduleSpecifier);
        }
    }

    if (node->Modifiers() & ModifierFlags::DEFAULT_EXPORT) {
        const std::array<AstNodeType, 21> declarationTypes = {
            AstNodeType::VARIABLE_DECLARATION,
            AstNodeType::PROPERTY,
            AstNodeType::FUNCTION_DECLARATION,
            AstNodeType::CLASS_DECLARATION,
            AstNodeType::TS_INTERFACE_DECLARATION,
            AstNodeType::TS_ENUM_DECLARATION,
            AstNodeType::TS_TYPE_ALIAS_DECLARATION,
            AstNodeType::TS_TYPE_PARAMETER_DECLARATION,
            AstNodeType::TS_MODULE_DECLARATION,
            AstNodeType::TS_CONSTRUCTOR_TYPE,
            AstNodeType::TS_TYPE_ASSERTION,
            AstNodeType::TS_AS_EXPRESSION,
            AstNodeType::TS_NON_NULL_EXPRESSION,
            AstNodeType::BINARY_EXPRESSION,
            AstNodeType::FOR_IN_STATEMENT,
            AstNodeType::FOR_OF_STATEMENT,
            AstNodeType::NEW_EXPRESSION,
            AstNodeType::TS_VOID_KEYWORD,
            AstNodeType::TYPEOF_EXPRESSION,
            AstNodeType::AWAIT_EXPRESSION,
            AstNodeType::YIELD_EXPRESSION
        };

        auto children = GetChildren(node, allocator);
        for (const auto type : declarationTypes) {
            if (auto* declaration = findNodeOfType(node, type, children)) {
                return std::make_optional(declaration);
            }
        }
    }

    return std::make_optional(node);
}


std::optional<AstNode*> getAdjustedLocationForDeclaration(AstNode* node, bool forRename, const ArenaVector<AstNode*>& children, ArenaAllocator* allocator) {
    if (!node) return std::nullopt;
    
    if (!forRename) {
        switch (node->Type()) {
            case AstNodeType::CLASS_DECLARATION:
            case AstNodeType::CLASS_EXPRESSION:
            case AstNodeType::STRUCT_DECLARATION:
                return getAdjustedLocationForClass(node, allocator);
            case AstNodeType::FUNCTION_DECLARATION:
            case AstNodeType::FUNCTION_EXPRESSION:
                return getAdjustedLocationForFunction(node, allocator);
            case AstNodeType::TS_CONSTRUCTOR_TYPE:
                return std::make_optional(node);
            default:
                break;
        }
    }
    
    if (node->IsExportNamedDeclaration()) {
        return std::make_optional(findFirstIdentifier(node, false, children));
    }

    return std::nullopt;
}

std::optional<AstNode*> getAdjustedLocationForImportDeclaration(
    AstNode* node, 
    bool forRename, 
    const ArenaVector<AstNode*>& children, 
    [[maybe_unused]] ArenaAllocator* allocator)
{
    if (!node || !node->IsImportDeclaration()) return std::nullopt;

    if (forRename) {
        auto* importNode = node->FindChild([](AstNode* child) {
            return child->IsImportSpecifier() || child->IsImportNamespaceSpecifier();
        });
        if (importNode) {
            return std::make_optional(findFirstIdentifier(importNode, false, children));
        }
        return std::nullopt;
    }

    auto* importNode = node->FindChild([](AstNode* child) {
        return child->IsImportSpecifier() || child->IsImportNamespaceSpecifier();
    });
    if (importNode) {
        if (auto* identifier = findFirstIdentifier(importNode, false, children)) {
            return std::make_optional(identifier);
        }
        return std::make_optional(importNode);
    }

    return std::nullopt;
}

std::optional<AstNode*> getAdjustedLocationForExportDeclaration(
    AstNode* node,
    bool forRename,
    const ArenaVector<AstNode*>& children,
    [[maybe_unused]] ArenaAllocator* allocator)
{
    if (!node || !node->IsExportAllDeclaration()) return std::nullopt;

    if (forRename) {
        return std::make_optional(findFirstIdentifier(node, false, children));
    }

    auto* exportSpecifier = findNodeOfType(node, AstNodeType::EXPORT_SPECIFIER, children);
    if (exportSpecifier) {
        if (auto* identifier = findFirstIdentifier(exportSpecifier, false, children)) {
            return std::make_optional(identifier);
        }
        return std::make_optional(exportSpecifier);
    }

    if (node->Modifiers() & ModifierFlags::DEFAULT_EXPORT) {
        const std::array<AstNodeType, 21> declarationTypes = {
            AstNodeType::VARIABLE_DECLARATION,
            AstNodeType::PROPERTY,
            AstNodeType::FUNCTION_DECLARATION,
            AstNodeType::CLASS_DECLARATION,
            AstNodeType::TS_INTERFACE_DECLARATION,
            AstNodeType::TS_ENUM_DECLARATION,
            AstNodeType::TS_TYPE_ALIAS_DECLARATION,
            AstNodeType::TS_TYPE_PARAMETER_DECLARATION,
            AstNodeType::TS_MODULE_DECLARATION,
            AstNodeType::TS_CONSTRUCTOR_TYPE,
            AstNodeType::TS_TYPE_ASSERTION,
            AstNodeType::TS_AS_EXPRESSION,
            AstNodeType::TS_NON_NULL_EXPRESSION,
            AstNodeType::BINARY_EXPRESSION,
            AstNodeType::FOR_IN_STATEMENT,
            AstNodeType::FOR_OF_STATEMENT,
            AstNodeType::NEW_EXPRESSION,
            AstNodeType::TS_VOID_KEYWORD,
            AstNodeType::TYPEOF_EXPRESSION,
            AstNodeType::AWAIT_EXPRESSION,
            AstNodeType::YIELD_EXPRESSION
        };

        for (const auto type : declarationTypes) {
            if (auto* declaration = findNodeOfType(node, type, children)) {
                return std::make_optional(declaration);
            }
        }
    }

    return std::nullopt;
}

std::optional<AstNode*> getAdjustedLocationForClass(AstNode* node, ArenaAllocator* allocator) {
    if (!node || (!node->IsClassDeclaration() && !node->IsClassExpression())) {
        return std::nullopt;
    }
    auto children = GetChildren(node, allocator);
    return std::make_optional(findFirstIdentifier(node, false, children));
}

std::optional<AstNode*> getAdjustedLocationForFunction(AstNode* node, ArenaAllocator* allocator) {
    if (!node || (!node->IsFunctionDeclaration() && !node->IsFunctionExpression())) {
        return std::nullopt;
    }
    auto children = GetChildren(node, allocator);
    return std::make_optional(findFirstIdentifier(node, false, children));
}

bool isNamedDeclaration(const AstNode* node) {
    if (!node) return false;
    
    switch (node->Type()) {
        case AstNodeType::FUNCTION_DECLARATION:
        case AstNodeType::CLASS_DECLARATION:
        case AstNodeType::TS_INTERFACE_DECLARATION:
        case AstNodeType::TS_ENUM_DECLARATION:
        case AstNodeType::TS_TYPE_ALIAS_DECLARATION:
        case AstNodeType::VARIABLE_DECLARATION:
        case AstNodeType::PROPERTY:
        case AstNodeType::TS_TYPE_PARAMETER_DECLARATION:
        case AstNodeType::TS_MODULE_DECLARATION:
            return node->FindChild([](AstNode* child) {
                return child->IsIdentifier();
            }) != nullptr;
        default:
            return false;
    }
}

AstNode* GetOriginalNode(AstNode* node);
AstNode* GetTouchingToken(es2panda_Context* context, size_t position, bool includeItemAtPosition);

bool isModifier(const AstNode* node) {
    if (!node) return false;
    
    switch (node->Modifiers()) {
        case ModifierFlags::ABSTRACT:
        case ModifierFlags::ACCESS:
        case ModifierFlags::ASYNC:
        case ModifierFlags::CONST:
        case ModifierFlags::DECLARE:
        case ModifierFlags::DEFAULT_EXPORT:
        case ModifierFlags::IN:
        case ModifierFlags::EXPORT:
        case ModifierFlags::PUBLIC:
        case ModifierFlags::PRIVATE:
        case ModifierFlags::PROTECTED:
        case ModifierFlags::READONLY:
        case ModifierFlags::STATIC:
        case ModifierFlags::OUT:
        case ModifierFlags::OVERRIDE:
            return true;
        default:
            return false;
    }
}

bool isOuterExpression(const AstNode* node) {
    if (!node) return false;
    
    switch (node->Type()) {
        case AstNodeType::TS_TYPE_ASSERTION:
        case AstNodeType::TS_AS_EXPRESSION:
        case AstNodeType::TS_NON_NULL_EXPRESSION:
            return true;
        default:
            return false;  
    }
}

AstNode* skipOuterExpressions(AstNode* node) {
    while (node && isOuterExpression(node)) {
        if (auto* expr = node->AsExpression()) {
            node = reinterpret_cast<AstNode*>(expr);
        } else {
            break;
        }
    }
    return node;
}

std::optional<AstNode*> getAdjustedLocationForHeritageClause(AstNode* node) {
    if (!node || node->Type() != AstNodeType::TS_INTERFACE_HERITAGE) {
        return std::nullopt;
    }
    auto* expression = node->FindChild([](AstNode* child) {
        return child->IsExpression() || child->IsIdentifier() || 
               child->IsTSTypeReference();
    });
    return expression ? std::make_optional(expression) : std::nullopt;
}

bool canHaveModifiers(const AstNode& node) {
    switch (node.Type()) {
        case AstNodeType::CLASS_DECLARATION:
        case AstNodeType::FUNCTION_DECLARATION:
        case AstNodeType::METHOD_DEFINITION:
        case AstNodeType::PROPERTY:
        case AstNodeType::TS_CONSTRUCTOR_TYPE:
        case AstNodeType::TS_INTERFACE_DECLARATION:
        case AstNodeType::TS_TYPE_ALIAS_DECLARATION:
        case AstNodeType::TS_ENUM_DECLARATION:
        case AstNodeType::TS_MODULE_DECLARATION:
        case AstNodeType::VARIABLE_DECLARATION:
            return true;
        default:
            return false;
    }
}

AstNode* findFirstIdentifier(AstNode* node, bool skipModifiers, const ArenaVector<AstNode*>& children) {
    if (!node) return nullptr;
    
    for (auto* child : children) {
        if (child->IsIdentifier() && (!skipModifiers || !isModifier(child))) {
            return child;
        }
    }
    return nullptr;
}

AstNode* findFirstExpression(AstNode* node, const ArenaVector<AstNode*>& children) {
    if (!node) return nullptr;
    
    for (auto* child : children) {
        if (child->IsExpression()) {
            return child;
        }
    }
    return nullptr;
}

AstNode* findFirstExpressionAfter(AstNode* node, AstNode* after, const ArenaVector<AstNode*>& children) {
    if (!node || !after) return nullptr;
    
    bool foundAfter = false;
    for (auto* child : children) {
        if (child == after) {
            foundAfter = true;
            continue;
        }
        if (foundAfter && child->IsExpression()) {
            return child;
        }
    }
    return nullptr;
}

AstNode* findNodeOfType(AstNode* node, AstNodeType type, const ArenaVector<AstNode*>& children) {
    if (!node) return nullptr;
    
    for (auto* child : children) {
        if (child->Type() == type) {
            return child;
        }
    }
    return nullptr;
}

AstNode* findTypeReference(AstNode* node, const ArenaVector<AstNode*>& children) {
    if (!node) return nullptr;
    
    for (auto* child : children) {
        if (child->IsTSTypeReference()) {
            return child;
        }
    }
    return nullptr;
}

AstNode* findTypeParameter(AstNode* node, const ArenaVector<AstNode*>& children) {
    if (!node) return nullptr;
    
    for (auto* child : children) {
        if (child->IsTSTypeParameterDeclaration()) {
            return child;
        }
    }
    return nullptr;
}

AstNode* findArrayType(AstNode* node, const ArenaVector<AstNode*>& children) {
    if (!node) return nullptr;
    
    for (auto* child : children) {
        if (child->IsTSArrayType()) {
            return child;
        }
    }
    return nullptr;
}

} // namespace ark::es2panda::lsp