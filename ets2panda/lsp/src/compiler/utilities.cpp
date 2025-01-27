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

#include "utilities.h"
#include "utilitiesPublic.h"
#include "../../include/compiler/nodeTests.h"
#include "../../include/compiler/global_enums.h"
#include "../../include/compiler/scanner.h"
#include "../../include/compiler/core.h"
#include <string>
#include <cctype>


namespace ark::es2panda::lsp {

    static GlobalEnums::LanguageVariant getLanguageVariant(GlobalEnums::ScriptKind scriptKind) {
        // .tsx and .jsx files are treated as jsx language variant.
        return scriptKind == GlobalEnums::TSX ||
            scriptKind == GlobalEnums::JSx ||
            scriptKind == GlobalEnums::JS ||
            scriptKind == GlobalEnums::JSon ? GlobalEnums::JSX : GlobalEnums::Standard;
    }

    bool isInfinityOrNaNString(std::string name) {
        return name == "Infinity" || name == "-Infinity" || name == "NaN";
    }

    // Need to be checked
    bool isInJSFile(const ir::AstNode* node){
        return (static_cast<int>(node->flags_) & static_cast<int>(GlobalEnums::NodeFlags::JavaScriptFile));
    }

    bool IsVarConst(ir::AstNode* node) {
        if (node == nullptr) {
            return false;
        }
        int combinedFlags = utilitiesPublic::GetCombinedNodeFlags(node);
        return (combinedFlags & GlobalEnums::Const) != 0;
    }

    static ir::AstNode* getRootDeclaration(ir::AstNode* node){
        while (node->getKind() == GlobalEnums::BindingElement) {
            node = node->Parent()->Parent();
        }
        return node;
    }

    bool isParameterDeclaration(ir::AstNode* node) {
        auto root = getRootDeclaration(node);
        return root->getKind() == GlobalEnums::Parameter;
    }

    ir::AstNode* isJSDocTypeAssertion(ir::AstNode* node) {
        return isParenthesizedExpression(node);
    }

    bool isOuterExpression(ir::AstNode* node,int kinds = static_cast<int>(GlobalEnums::OuterExpressionKinds::All)){
        switch (node->kind) {
            case GlobalEnums::SyntaxKind::ParenthesizedExpression:
                if ((kinds & static_cast<int>(GlobalEnums::OuterExpressionKinds::ExcludeJSDocTypeAssertion)) &&
                isJSDocTypeAssertion(node)) {
                    return false;
                }
                return (kinds & static_cast<int>(GlobalEnums::OuterExpressionKinds::Parentheses)) != 0;
            case GlobalEnums::SyntaxKind::TypeAssertionExpression:
            case GlobalEnums::SyntaxKind::AsExpression:
            case GlobalEnums::SyntaxKind::ExpressionWithTypeArguments:
            case GlobalEnums::SyntaxKind::SatisfiesExpression:
            return (kinds & static_cast<int>(GlobalEnums::OuterExpressionKinds::TypeAssertions)) != 0;
            case GlobalEnums::SyntaxKind::NonNullExpression:
                return (kinds & static_cast<int>(GlobalEnums::OuterExpressionKinds::NonNullAssertions)) != 0;
            case GlobalEnums::SyntaxKind::PartiallyEmittedExpression:
                return (kinds & static_cast<int>(GlobalEnums::OuterExpressionKinds::PartiallyEmittedExpressions)) != 0;
        }
        return false;
    }
    ir::AstNode* skipOuterExpressions(ir::AstNode* node, int kinds = static_cast<int>(GlobalEnums::OuterExpressionKinds::All)) {
        while (node && isOuterExpression(node, kinds)) {
            node = node->expression;
        }
        return node;
    }

    ir::AstNode* skipParentheses(ir::AstNode* node, bool excludeJSDocTypeAssertions = false) {
        int flags = static_cast<int>(GlobalEnums::OuterExpressionKinds::Parentheses);
        if (excludeJSDocTypeAssertions) {
            flags |= static_cast<int>(GlobalEnums::OuterExpressionKinds::ExcludeJSDocTypeAssertion);
        }
        return skipOuterExpressions(node, flags);
    }

    class MyEmitTextWriter : public GlobalEnums::EmitTextWriter {
    private:
        std::string text;
        bool hasTrailingComment = false;
        std::string output;
        int indent;
        bool lineStart;
        int lineCount;
        int linePos;

    public:
        void write(const std::string& s) {
            if (!s.empty()) {
                hasTrailingComment = false;
            }
            writeText(s);
        }

        void writeText(const std::string& s) {
            if (!s.empty()) {
                if (lineStart) {
                    output += getIndentString(indent) + s;
                    lineStart = false;
                } else {
                    output += s;
                }
                updateLineCountAndPosFor(s);
            }
        }

        std::vector<std::string> indentStrings = {"", "    "};
        std::string getIndentString(int level) {
            // prepopulate cache
            std::string singleLevel = indentStrings[1];
            for (int current = indentStrings.size(); current <= level; current++) {
                indentStrings.push_back(indentStrings[current - 1] + singleLevel);
            }
            return indentStrings[level];
        }

        void updateLineCountAndPosFor(const std::string& s) {
            std::vector<int> lineStartsOfS = scanner::computeLineStarts(s);

            if (lineStartsOfS.size() > 1) {
                lineCount += static_cast<int>(lineStartsOfS.size()) - 1;
                linePos = static_cast<int>(output.length() - s.length() + last(lineStartsOfS));
                lineStart = (linePos - static_cast<int>(output.length())) == 0;
            } else {
                lineStart = false;
            }
        }

        bool isSignatureSupportingReturnAnnotation(ir::AstNode* node) {
            return isArrowFunction(node) ||
                   isFunctionExpression(node) ||
                   isFunctionDeclaration(node) ||
                   isMethodDeclaration(node) ||
                   isGetAccessorDeclaration(node);
        }

    	ir::AstNode* getEffectiveReturnTypeNode(ir::AstNode* node) {

            return node->type();

//        	return isJSDocSignature(node) ?
//        	    node.type && node.type.typeExpression && node.type.typeExpression.type :
//        	    node.type || (isInJSFile(node) ? getJSDocReturnType(node) : undefined);
    	}

        template <typename T> T* findChildOfKind(ir::AstNode* n, int kind, File& file) {
    	auto children = n->getChildren();
    	auto it = std::find_if(children.begin(), children.end(), [kind](ir::AstNode* child) {
        	return child->getKind() == kind;
    	});

    	if (it != children.end()) {
        	return dynamic_cast<T*>(*it);  // Cast the found node to the type T
    	}
    	return nullptr;  // Return nullptr if no matching child found
		}


//        ir::AstNode* getEffectiveTypeAnnotationNode(ir::AstNode* node) {
//            if (!isInJSFile(node) && isFunctionDeclaration(node))
//                return nullptr;
//            auto type = node->getType();
//            if (type || !isInJSFile(node))
//                return type;
//            return isJSDocPropertyLikeTag(node) ? node->expression && node->expression->type : getJSDocType(node);
//        }
//
//        ir::AstNode* isJSDocPropertyLikeTag(ir::AstNode* node) {
//            return node->Kind() == GlobalEnums::SyntaxKind::JSDocPropertyTag || node->Kind() == GlobalEnums::SyntaxKind::JSDocParameterTag;
//        }
//
//        bool isInJSFile(ir::AstNode* node) {
//            return !!node && !!(node->flags & GlobalEnums::NodeFlags::JavaScriptFile);
//        }
//
//        ir::AstNode* isFunctionDeclaration(ir::AstNode* node){
//            return node->Kind() == GlobalEnums::SyntaxKind::FunctionDeclaration;
//        }
    };
}