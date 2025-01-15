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

#include "inlayHints.h"
#include <string>
#include <bits/regex.h>

#include "nodeTests.h"
#include "internal_api.h"
#include "utilitiesPublic.h"
#include "../include/compiler/utilities.h"
#include "utilities.h"
#include "debug.h"


namespace InlayHints {

class InlayHints {

    std::string sourceFileText = "file.text";
    std::string file = "file.text";
    std::vector<lsp::InlayHints> result;

    // Function that creates the regex pattern dynamically based on the 'name'
    std::regex leadingParameterNameCommentRegexFactory(const std::string& name) {
        // Escape the 'name' to ensure it's treated as literal text in the regex
        std::string pattern = "^\\s?/\\*\\*?\\s?" + name + "\\s?\\*/\\s?$";

        // Create and return the regex object
        return std::regex(pattern);
    }

    bool leadingCommentsContainsParameterName(ir::AstNode *node, std::string name) {
        if (!isIdentifierText(name, panda::es2panda::CompilerOptions::target, getLanguageVariant(node->getKınd()))) {
            return false;
        }
        std::vector<GlobalEnums::CommentRange> ranges = getLeadingCommentRanges(sourceFileText, node.pos);
        if (ranges.empty()) {
            return false;
        }
        std::regex regex = leadingParameterNameCommentRegexFactory(name);
        return some(sourceFileText.substr(ranges[0].pos, ranges[0].end));
    }

    bool isUndefined(std::string name) {
        return name == "undefined";
    }

    bool isHintableLiteral(ir::AstNode *node) {
        switch (node->kind) {
            case GlobalEnums::SyntaxKind::PrefixUnaryExpression: {
                auto operand = node->operand;
                return isLiteralExpression(operand) || isIdentifier(operand) && isInfinityOrNaNString(operand.escapedText);
            }
            case GlobalEnums::SyntaxKind::TrueKeyword:
            case GlobalEnums::SyntaxKind::FalseKeyword:
            case GlobalEnums::SyntaxKind::NullKeyword:
            case GlobalEnums::SyntaxKind::NoSubstitutionTemplateLiteral:
            case GlobalEnums::SyntaxKind::TemplateExpression:
                return true;
            case GlobalEnums::SyntaxKind::Identifier: {
                auto name = node->escapedText;
                return isUndefined(name) || isInfinityOrNaNString(name);
            }
        }
        return isLiteralExpression(node->operand);
    }

    bool isHintableDeclaration(ir::AstNode *node) {
        if ((isParameterDeclaration(node) || isVariableDeclaration(node) && sVarConst(node)) && node->initializer) {
            auto initializer = skipParentheses(node->initializer);
            return !(isHintableLiteral(initializer) || isNewExpression(initializer) || isObjectLiteralExpression(initializer) || isAssertionExpression(initializer));
        }
        return true;
    }

    //TODO questions
//    printTypeInSingleLine(Type type){
//        int flags = GlobalEnums::IgnoreErrors |
//                    GlobalEnums::AllowUniqueESSymbolType |
//                    GlobalEnums::UseAliasDefinedOutsideCurrentScope;
//
//        Printer printer = createPrinterWithRemoveComments();
//
//        std::string result = usingSingleLineStringWriter([&](EmitTextWriter & writer) {
//            TypeNode* typeNode = checker.typeToTypeNode(type, nullptr, flags);
//            assertIsDefined(typeNode, "should always get typenode");
//            printer.writeNode(Emithint,Unspecified, typeNode, /*sourceFile*/ nullptr, writer);
//        });
//
//        return result;
//    }
}
