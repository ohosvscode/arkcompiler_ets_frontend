//
// Created by y00841964 on 12/30/2024.
//
#include "inlayHints.h"
#include <string>
#include <bits/regex.h>

#include "nodeTests.h"
#include "internal_api.h"
#include "utilitiesPublic.h"
#include "utilities.h"


namespace ark::es2panda::lsp {


    std::string sourceFileText = "file.text";
    std::string file = "file.text";

    // Function that creates the regex pattern dynamically based on the 'name'
    std::regex leadingParameterNameCommentRegexFactory(const std::string& name) {
        // Escape the 'name' to ensure it's treated as literal text in the regex
        std::string pattern = "^\\s?/\\*\\*?\\s?" + name + "\\s?\\*/\\s?$";

        // Create and return the regex object
        return std::regex(pattern);
    }

    bool leadingCommentsContainsParameterName(ir::AstNode *node, std::string name) {
        if (!isIdentifierText(name, compilerOptions::target, getLanguageVariant(node->getKınd()))) {
            return false;
        }
        std::vector<CommentRange> ranges = getLeadingCommentRanges(sourceFileText, node.pos);
        if (ranges.empty()) {
            return false;
        }

        std::regex regex = leadingParameterNameCommentRegexFactory(name);
        return some(sourceFileText.substring(ranges.pos, ranges.end));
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
        if ((isParameterDeclaration(node) || isVariableDeclaration(node) && IsVarConst(node)) && node->initializer) {
            auto initializer = skipParentheses(node->initializer);
            return !(isHintableLiteral(initializer) || isNewExpression(initializer) || isObjectLiteralExpression(initializer) || isAssertionExpression(initializer));
        }
        return true;
    }
}
