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
#include "../include/global_enums.h"


namespace ark::es2panda::lsp {

class InlayHints {

    std::string sourceFileText = "file.text";
    std::string file = "file.text";
    std::vector<lsp::InlayHints> result;
	panda::pandasm::Program program;
	panda::es2panda::checker checker = program.getTypeChecker();
    GlobalEnums::InlayHintsContext context;

    void visitor(ir::AstNode *node) {
            if (!node || node.getFullWidth() == 0) {
                return;
            }

            switch (node->kind) {
                case GlobalEnums::SyntaxKind::ModuleDeclaration:
                case GlobalEnums::SyntaxKind::ClassDeclaration:
                case GlobalEnums::SyntaxKind::InterfaceDeclaration:
                case GlobalEnums::SyntaxKind::FunctionDeclaration:
                case GlobalEnums::SyntaxKind::ClassExpression:
                case GlobalEnums::SyntaxKind::FunctionExpression:
                case GlobalEnums::SyntaxKind::MethodDeclaration:
                case GlobalEnums::SyntaxKind::ArrowFunction:
                    //TODO replace whıt throw
                    //cancellationToken.throwIfCancellationRequested();
                    std::cout << "throw if cancellation request" << std::endl;
            }

            if (!textSpanIntersectsWith(span, node.pos, node.getFullWidth())) {
                return;
            }

            if (node->isTypeNode && !node->is_expression_with_type_arguments) {
                return;
            }

            if (preferences.includeInlayVariableTypeHints && node->isVariable()) {
                visitVariableLikeDeclaration(node);
            }
            else if (preferences.includeInlayPropertyDeclarationTypeHints && node->isProperty()) {
                visitVariableLikeDeclaration(node);
            }
            else if (preferences.includeInlayEnumMemberValueHints && node->isEnumMember()) {
                visitEnumMember(node);
            }
            else if (shouldShowParameterNameHints(preferences) && (node->isCallExpression() || node->isNewExpression())) {
                visitCallOrNewExpression(node);
            }
            else {
                if (preferences.includeInlayFunctionParameterTypeHints && node->isFunctionExpression() && node->hasContextSensitiveParameters()) {
                    visitFunctionLikeForParameterType(node);
                }
                if (preferences.includeInlayFunctionLikeReturnTypeHints && 	node->isSignatureSupportingReturnAnnotation()) {
                    visitFunctionDeclarationLikeForReturnType(node);
                }
            }
            return forEachChild(node, visitor);
        }

        std::string getParameterDeclarationTypeDisplayString(GlobalEnums::Symbol symbol) {
            const valueDeclaration = symbol.valueDeclaration;
            if (!valueDeclaration || !isParameter(valueDeclaration)) {
                return undefined;
            }

            const signatureParamType = checker.getTypeOfSymbolAtLocation(symbol, valueDeclaration);
            if (isModuleReferenceType(signatureParamType)) {
                return undefined;
            }

            return printTypeInSingleLine(signatureParamType);
        }

        int getTypeAnnotationPosition(ir::AstNode* decl) {
            auto closeParenToken = findChildOfKind(decl, GlonalEnums::SyntaxKind::CloseParenToken, context.getFile());
            if (closeParenToken) {
                return closeParenToken.end;
            }
            return decl.parameters.end;
        }


        //todo convert this
        void visitFunctionLikeForParameterType(ir::AstNode *node) {
            const signature = node->getSignature();
            if (!signature) {
                return;
            }

            for (int i = 0; i < node.parameters.length && i < signature.parameters.length; ++i) {
                const param = node.parameters[i];
                if (!isHintableDeclaration(param)) {
                    continue;
                }

                const effectiveTypeAnnotation = getEffectiveTypeAnnotationNode(param);
                if (effectiveTypeAnnotation) {
                    continue;
                }

                const typeDisplayString = getParameterDeclarationTypeDisplayString(signature.parameters[i]);
                if (!typeDisplayString) {
                    continue;
                }

                addTypeHints(typeDisplayString, param.questionToken ? param.questionToken.end : param.name.end);
            }
        }

        bool shouldShowParameterNameHints(UserPreferences preferences) {
            return preferences.includeInlayParameterNameHints == "literals" || preferences.includeInlayParameterNameHints == "all";
        }

        void visitFunctionDeclarationLikeForReturnType(const ir::Expression *decl) {
            if (decl->isArrowFunction()) {
                if (!findChildOfKind(decl, GlobalEnums::SyntaxKind::OpenParenToken, file)) {
                    return;
                }
            }

            const effectiveTypeAnnotation = decl->isTypeNode() ? decl : decl->getParent();
            if (effectiveTypeAnnotation || !decl.body) {
                return;
            }

            const signature = decl->getSignature();
            if (!signature) {
                return;
            }

            const returnType = decl->getReturnType();
            if (isModuleReferenceType(returnType)) {
                return;
            }

            const typeDisplayString = printTypeInSingleLine(returnType);
            if (!typeDisplayString) {
                return;
            }

            addTypeHints(typeDisplayString, getTypeAnnotationPosition(decl));
        }

        //TODO develop after questions
//        function printTypeInSingleLine(type: Type) {
//            const flags = NodeBuilderFlags.IgnoreErrors | TypeFormatFlags.AllowUniqueESSymbolType | TypeFormatFlags.UseAliasDefinedOutsideCurrentScope;
//            const options: PrinterOptions = { removeComments: true };
//            const printer = createPrinter(options);
//
//            return usingSingleLineStringWriter(writer => {
//                const typeNode = checker.typeToTypeNode(type, /*enclosingDeclaration*/ undefined, flags, writer);
//                Debug.assertIsDefined(typeNode, "should always get typenode");
//                printer.writeNode(EmitHint.Unspecified, typeNode, /*sourceFile*/ file, writer);
//            });
//        }

        void addParameterHints(std::string text,int position,bool isFirstVariadicArgument) {
            result.push_back({
            text: ${isFirstVariadicArgument ? "..." : ""}${truncation(text, maxHintsLength)}:,
            position,
            kind: InlayHintKind.Parameter,
            whitespaceAfter: true,
        });
    }

    void addTypeHints(std::string text,int position) {
        result.push_back({
            text: : ${truncation(text, maxHintsLength)},
            position,
            kind: InlayHintKind.Type,
            whitespaceBefore: true,
        });
    }

    std::string truncation(std::string text,int maxLength) {
        if (text.length() > maxLength) {
            return text.substr(0, maxLength - "...".length()) + "...";
        }
        return text;
    }

    void visitEnumMember(ir::TSEnumMember member) {
        if (member.initializer) {
            return;
        }

        const enumValue = checker.getConstantValue(member);
        if (enumValue != undefined) {
            addEnumMemberValueHints(enumValue.toString(), member.end);
        }
    }

    void addEnumMemberValueHints(std::string text,int position) {
        result.push_back({
            text: = ${truncation(text, maxHintsLength)},
            position,
            kind: InlayHintKind.Enum,
            whitespaceBefore: true,
        });
    }

        void visitVariableLikeDeclaration(ir::VariableDeclaration decl) {
            if (!decl.initializer || isBindingPattern(decl.name) || decl.isVariable && !decl.isHintable) {
                return;
            }

            if (decl.effectiveTypeAnnotation) {
                return;
            }

            const declarationType = checker.getTypeAtLocation(decl);
            if (isModuleReferenceType(declarationType)) {
                return;
            }

            const typeDisplayString = printTypeInSingleLine(declarationType);
            if (typeDisplayString) {
                bool isVariableNameMatchesType = preferences.includeInlayVariableTypeHintsWhenTypeMatchesName == false && equateStringsCaseInsensitive(decl.name.getText(), typeDisplayString);
                if (isVariableNameMatchesType) {
                    return;
                }
                addTypeHints(typeDisplayString, decl.name.end);
            }
        }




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
                return node->is_literal || node->is_identifier && node->is_infinite ;
            }
            case GlobalEnums::SyntaxKind::TrueKeyword:
            case GlobalEnums::SyntaxKind::FalseKeyword:
            case GlobalEnums::SyntaxKind::NullKeyword:
            case GlobalEnums::SyntaxKind::NoSubstitutionTemplateLiteral:
            case GlobalEnums::SyntaxKind::TemplateExpression:
                return true;
            case GlobalEnums::SyntaxKind::Identifier: {
                return node->is_undefined || node->is_infinite;
            }
        }

        return node->is_literal;
    }

    bool isHintableDeclaration(const ir::Expression *node) {
        if ((node->is_parameter || node->is_variable && node->is_constant ) && node->is_initializer) {
            auto initializer = skipParentheses(node->initializer);
            return !(isHintableLiteral(initializer) || isNewExpression(initializer) || isObjectLiteralExpression(initializer) || isAssertionExpression(initializer));
        }
        return true;
    }

    bool shouldShowLiteralParameterNameHintsOnly(UserPreferences preferences) {
        return preferences.includeInlayParameterNameHints == "literals";
    }

    void visitCallOrNewExpression(checker::Type *expr) {
            auto args = expr.arguments;
            if (!args || args.isEmpty()) {
                return;
            }

            const signature = expr->signature;
            if (!signature) {
                return;
            }

            for (int i = 0; i < args.length; ++i) {
                auto originalArg = args[i];
                auto arg = skipParentheses(originalArg);
                if (shouldShowLiteralParameterNameHintsOnly(preferences) && !isHintableLiteral(arg)) {
                    continue;
                }

                const identifierInfo = expr->getIdentifierInfo();
                if (identifierNameInfo.name) {
                    std::string parameterName = identifierNameInfo.name;
                    bool isFirstVariadicArgument = identifierInfo.isFirstVariadicArgument;
                    bool isParameterNameNotSameAsArgument = preferences.includeInlayParameterNameHintsWhenArgumentMatchesName || !identifierOrAccessExpressionPostfixMatchesParameterName(arg, parameterName);
                    if (!isParameterNameNotSameAsArgument && !isFirstVariadicArgument) {
                        continue;
                    }

                    const name = unescapeLeadingUnderscores(parameterName);
                    if (leadingCommentsContainsParameterName(arg, name)) {
                        continue;
                    }

                    addParameterHints(name, originalArg.getStart(), isFirstVariadicArgument);
                }
            }
        }

        bool identifierOrAccessExpressionPostfixMatchesParameterName(const ir::Expression *expr, std::string parameterName) {
            if (expr->is_identifier) {
                return expr->text == parameterName;
            }
            if (isPropertyAccessExpression(expr)) {
            if (expr.isPropertyAccessExpression()) {
                return expr.name.text == parameterName;
            }
            return false;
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
