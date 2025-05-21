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

#include "lsp/include/services/text_change/change_tracker.h"
#include <cstddef>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
namespace ark::es2panda::lsp {

ConfigurableStartEnd useNonAdjustedPositions = {{LeadingTriviaOption::EXCLUDE}, {TrailingTriviaOption::EXCLUDE}};

ChangeTracker ChangeTracker::FromContext(TextChangesContext &context)
{
    std::string carriageReturnLineFeed = "\r\n";
    return ChangeTracker(context.formattingContext, carriageReturnLineFeed);
}

std::vector<FileTextChanges> ChangeTracker::With(TextChangesContext &context,
                                                 const std::function<void(ChangeTracker &)> &cb)
{
    auto tracker = FromContext(context);
    cb(tracker);
    ValidateNonFormattedText validateNonFormattedText(nullptr, "");
    return tracker.GetChanges(validateNonFormattedText);
}
ir::AstNode *ChangeTracker::GetAstFromContext(const es2panda_Context *context)
{
    auto ctx = reinterpret_cast<ark::es2panda::public_lib::Context *>(const_cast<es2panda_Context *>(context));
    auto ast = reinterpret_cast<ir::AstNode *>(ctx->parserProgram->Ast());
    return ast;
}

size_t ChangeTracker::GetStartPositionOfLine(size_t line, const es2panda_Context *context)
{
    auto ast = GetAstFromContext(context);
    ir::AstNode *targetNode;
    ast->FindChild([line, &targetNode](ark::es2panda::ir::AstNode *node) {
        if (node->Start().line == line) {
            targetNode = node;
        }
        return false;
    });
    if (targetNode != nullptr) {
        return targetNode->Start().index;
    }
    return 0;
}
bool ChangeTracker::RangeContainsPosition(TextRange r, size_t pos)
{
    return r.pos <= pos && pos <= r.end;
}

void ChangeTracker::ReplaceRangeWithNodes(es2panda_Context *context, const TextRange range,
                                          const std::vector<const ir::AstNode *> &newNodes,
                                          ReplaceWithMultipleNodesOptions options)
{
    auto astContext = reinterpret_cast<ark::es2panda::public_lib::Context *>(context);
    const auto sourceFile = astContext->sourceFile;
    ReplaceWithMultipleNodes replaceNodes = {sourceFile, range, ChangeKind::REPLACEWITHMULTIPLENODES, newNodes,
                                             options};
    changes_.emplace_back(replaceNodes);
}
ir::AstNode *ChangeTracker::NextCommaToken(es2panda_Context *context, const ir::AstNode *node)
{
    auto astContext = reinterpret_cast<ark::es2panda::public_lib::Context *>(context);
    const auto *astNodes = astContext->parserProgram->Ast();
    const auto children = GetChildren(astNodes, astContext->allocator);
    const auto next = FindRightToken(node->Start().index, children);
    return next;
}

void ChangeTracker::InsertNodesAt(es2panda_Context *context, const size_t pos,
                                  const std::vector<const ir::AstNode *> &newNodes,
                                  ReplaceWithMultipleNodesOptions options)
{
    const auto posRange = CreateRange(pos);
    ReplaceRangeWithNodes(context, posRange, newNodes, std::move(options));
}

void ChangeTracker::InsertAtTopOfFile(es2panda_Context *context,
                                      const std::variant<const ir::AstNode *, std::vector<const ir::AstNode *>> &insert,
                                      bool blankLineBetween)
{
    auto astContext = reinterpret_cast<ark::es2panda::public_lib::Context *>(const_cast<es2panda_Context *>(context));
    const auto sourceFile = astContext->sourceFile;
    const auto sourceFileAst = GetAstFromContext(context);
    const size_t pos = GetInsertionPositionAtSourceFileTop(sourceFileAst);

    std::string prefix = (pos == 0) ? "" : "\n";
    char currentChar = pos < sourceFile->source.size() ? sourceFile->source.at(pos) : '\0';
    std::string suffix = (IsLineBreak(currentChar) ? "" : "\n");
    if (blankLineBetween) {
        suffix += "\n";
    }
    if (std::holds_alternative<std::vector<const ir::AstNode *>>(insert)) {
        ReplaceWithMultipleNodesOptions options;
        options.suffix = suffix;
        options.prefix = prefix;
        InsertNodesAt(context, pos, std::get<std::vector<const ir::AstNode *>>(insert), options);
    } else {
        InsertNodeOptions options;
        options.suffix = suffix;
        options.prefix = prefix;
        InsertNodeAt(context, pos, std::get<const ir::AstNode *>(insert), options);
    }
}

InsertNodeOptions ChangeTracker::GetOptionsForInsertNodeBefore(const ir::AstNode *before, const ir::AstNode *inserted,
                                                               const bool blankLineBetween)
{
    InsertNodeOptions options;
    if (before->IsStatement() || before->IsClassProperty()) {
        options.suffix = blankLineBetween ? "\n\n" : "\n";
    } else if (before->IsVariableDeclaration()) {
        options.suffix = ", ";
    } else if (before->IsTSTypeParameterDeclaration()) {
        options.suffix = (inserted->IsTSTypeParameterDeclaration() ? ", " : "");
    } else if ((before->IsStringLiteral() && before->Parent()->IsImportDeclaration()) || before->IsNamedType()) {
        options.suffix = ", ";
    } else if (before->IsImportSpecifier()) {
        options.suffix = "," + std::string(blankLineBetween ? "\n" : " ");
    }
    return options;  // We haven't handled this kind of node yet -- add it
}

std::vector<ir::AstNode *> ChangeTracker::GetMembersOrProperties(const ir::AstNode *node)
{
    std::vector<ir::AstNode *> membersOrProperties;
    if (node->IsObjectExpression()) {
        const auto &properties = node->AsObjectExpression()->Properties();
        membersOrProperties.reserve(properties.size());
        for (auto *property : properties) {
            membersOrProperties.emplace_back(property->AsExpression());
        }
    } else {
        node->FindChild([&membersOrProperties](ir::AstNode *n) {
            if (n->IsMemberExpression() || n->IsTSEnumMember()) {
                membersOrProperties.emplace_back(n);
            }
            return false;
        });
    }
    return membersOrProperties;
}

InsertNodeOptions ChangeTracker::GetInsertNodeAtStartInsertOptions(const ir::AstNode *node)
{
    // Rules:
    // - Always insert leading newline.
    // - For object literals:
    //   - Add a trailing comma if there are existing members in the node, or the source file is not a JSON file
    //     (because trailing commas are generally illegal in a JSON file).
    //   - Add a leading comma if the source file is not a JSON file, there are existing insertions,
    //     and the node is empty (because we didn't add a trailing comma per the previous rule).
    // - Only insert a trailing newline if body is single-line and there are no other insertions for the node.
    //   NOTE: This is handled in `finishClassesWithNodesInsertedAtStart`.

    const auto members = GetMembersOrProperties(node);
    const auto isEmpty = members.empty();
    const auto isFirstInsertion = classesWithNodesInsertedAtStart_.at(0).node == node;
    const auto insertTrailingComma = node->IsObjectExpression();
    const auto insertLeadingComma = node->IsObjectExpression() && isEmpty && !isFirstInsertion;
    InsertNodeOptions options;
    options.prefix = (insertLeadingComma ? "," : "") + std::string("\n");
    options.suffix = insertTrailingComma ? "," : (node->IsTSInterfaceDeclaration() && isEmpty ? ";" : "");
    options.delta = 0;
    return {options};
}

void ChangeTracker::InsertNodeAtStartWorker(es2panda_Context *context, const ir::AstNode *node,
                                            const ir::AstNode *newElement)
{
    if (!node->IsClassDeclaration() || !node->IsTSInterfaceDeclaration() || !node->IsTSTypeLiteral() ||
        !node->IsObjectExpression()) {
        return;
    }
    if (!newElement->IsClassProperty() || !newElement->IsSpreadElement() || !newElement->IsMethodDefinition() ||
        !newElement->IsTSPropertySignature()) {
        return;
    }
    const auto membersOrProperties = GetMembersOrProperties(node);
    const auto size = membersOrProperties.size();
    InsertNodeOptions options = GetInsertNodeAtStartInsertOptions(node);
    InsertNodeAt(context, membersOrProperties.at(size - 1)->End().index, newElement, options);
}

bool ChangeTracker::NeedSemicolonBetween(const ir::AstNode *a, const ir::AstNode *b)
{
    return (a->IsTSPropertySignature() || a->IsTSParameterProperty()) && (b->IsClassProperty() || b->IsTyped()) &&
           (a->IsStatement() || !a->IsDeclare()) && (b->IsStatement() || !b->IsDeclare());
}

size_t ChangeTracker::InsertNodeAfterWorker(es2panda_Context *context, const ir::AstNode *after,
                                            const ir::AstNode *newNode)
{
    if (NeedSemicolonBetween(after, newNode)) {
        // check if previous statement ends with semicolon
        // if not - insert semicolon to preserve the code from changing the meaning
        // due to ASI
        auto astContext =
            reinterpret_cast<ark::es2panda::public_lib::Context *>(const_cast<es2panda_Context *>(context));
        const auto sourceFile = astContext->sourceFile;
        if (sourceFile->source.at(after->End().index - 1) != ':') {
            InsertNodeOptions options;
            ReplaceRange(context, CreateRange(after->End().index), nullptr,
                         options);  // newNode should get from factory.createToken(':')
        }
    }
    const auto endPosition = GetAdjustedEndPosition(context, after, {});
    return endPosition;
}

InsertNodeOptions ChangeTracker::GetInsertNodeAfterOptionsWorker(const ir::AstNode *node)
{
    InsertNodeOptions options;
    switch (node->Type()) {
        case ark::es2panda::ir::AstNodeType::CLASS_DECLARATION:
        case ark::es2panda::ir::AstNodeType::STRUCT_DECLARATION:
        case ark::es2panda::ir::AstNodeType::TS_MODULE_DECLARATION:
            options.prefix = "\n";
            options.suffix = "\n";
            return options;
        case ark::es2panda::ir::AstNodeType::VARIABLE_DECLARATION:
        case ark::es2panda::ir::AstNodeType::STRING_LITERAL:
        case ark::es2panda::ir::AstNodeType::IDENTIFIER:
            options.prefix = ", ";
            return options;
        case ark::es2panda::ir::AstNodeType::PROPERTY:
            options.suffix = "," + std::string("\n");
            return options;
        case ark::es2panda::ir::AstNodeType::EXPORT_SPECIFIER:
            options.prefix = ", ";
            return options;
        case ark::es2panda::ir::AstNodeType::TS_TYPE_PARAMETER:
            return options;
        default:
            // Else we haven't handled this kind of node yet -- add it
            options.suffix = "\n";
            return options;
    }
}
struct StartandEndOfNode {
    size_t start;
    size_t end;
};

StartandEndOfNode GetClassOrObjectBraceEnds(ir::AstNode *node)
{
    const auto open = node->Start().index;
    const auto close = node->End().index;
    return StartandEndOfNode {open, close};
}

void ChangeTracker::FinishClassesWithNodesInsertedAtStart()
{
    for (const auto mapElem : classesWithNodesInsertedAtStart_) {
        StartandEndOfNode braceEnds = GetClassOrObjectBraceEnds(mapElem.second.node);
        const auto isEmpty = GetMembersOrProperties(mapElem.second.node).empty();
        const auto isSingleLine = mapElem.second.node->Start().line == mapElem.second.node->End().line;
        if (isEmpty && isSingleLine) {
            // For `class C { }` remove the whitespace inside the braces.
            DeleteRange(mapElem.second.sourceFile, CreateRange(braceEnds.start, braceEnds.end - 1));
        }
        if (isSingleLine) {
            InsertText(mapElem.second.sourceFile, braceEnds.end - 1, "\n");
        }
    }
}

void ChangeTracker::FinishDeleteDeclarations()
{
    // its about delete declarations
    // will develop next version
    std::cout << deletedNodes_.size() << std::endl;
}
/*should get from utılıtıes createTextTangeFromSpan method*/
void ChangeTracker::PushRaw(const SourceFile *sourceFile, const FileTextChanges &change)
{
    for (const auto &c : change.textChanges) {
        ChangeText changeText {
            sourceFile, {c.span.start, c.span.start + c.newText.length()}, ChangeKind::TEXT, c.newText};
        changes_.emplace_back(changeText);
    }
}

void ChangeTracker::DeleteRange(const SourceFile *sourceFile, TextRange range)
{
    RemoveNode removeNode = {
        sourceFile,
        range,
        ChangeKind::REMOVE,
    };
    changes_.emplace_back(removeNode);
}
void ChangeTracker::Delete(const SourceFile *sourceFile,
                           std::variant<const ir::AstNode *, const std::vector<const ir::AstNode *>> &node)
{
    if (std::holds_alternative<const std::vector<const ir::AstNode *>>(node)) {
        std::vector<const ir::AstNode *> constNodes;
        auto nodes = std::get<const std::vector<const ir::AstNode *>>(node);
        constNodes.reserve(nodes.size());
        for (auto n : nodes) {
            constNodes.emplace_back(n);
        }
        deletedNodes_.push_back({sourceFile, constNodes});
    } else {
        deletedNodes_.push_back({sourceFile, node});
    }
}
TextRange ChangeTracker::GetAdjustedRange(es2panda_Context *context, const ir::AstNode *startNode,
                                          const ir::AstNode *endNode, ConfigurableStartEnd options)
{
    return {GetAdjustedStartPosition(context, startNode, options), GetAdjustedEndPosition(context, endNode, options)};
}

void ChangeTracker::DeleteNode(es2panda_Context *context, const SourceFile *sourceFile, const ir::AstNode *node,
                               ConfigurableStartEnd options)
{
    const auto adjustedRange = GetAdjustedRange(context, node, node, options);
    DeleteRange(sourceFile, adjustedRange);
}

size_t ChangeTracker::GetAdjustedStartPosition(es2panda_Context *context, const ir::AstNode *node,
                                               ConfigurableStartEnd options, bool hasTrailingComment)
{
    const auto leadingTriviaOption = options.leadingTriviaOption;
    if (leadingTriviaOption == LeadingTriviaOption::EXCLUDE) {
        return node->Start().index;
    }
    if (leadingTriviaOption == LeadingTriviaOption::STARTLINE) {
        const auto startPos = node->Start().index;
        const auto pos = GetStartPositionOfLine(node->Start().line, context);

        return startPos >= pos ? pos : startPos;
    }

    const auto fullStart = GetStartPositionOfLine(node->Start().line, context);
    const auto start = node->Start().index;
    if (fullStart == start) {
        return start;
    }
    const auto fullStartLine = GetStartPositionOfLine(fullStart, context);
    const auto startLine = GetStartPositionOfLine(start, context);
    if (startLine == fullStartLine) {
        // full start and start of the node are on the same line
        //   a,     b;
        //    ^     ^
        //    |   start
        // fullstart
        // when b is replaced - we usually want to keep the leading trvia
        // when b is deleted - we delete it
        return options.leadingTriviaOption == LeadingTriviaOption::INCLUDEALL ? fullStart : start;
    }

    // if node has a trailing comments, use comment end position as the text
    // has already been included.
    if (hasTrailingComment) {
        // Check first for leading comments as if the node is the first import,
        // we want to exclude the trivia;
        // otherwise we get the trailing comments.

        CommentRange *comment = {};
        GetRangeOfEnclosingComment(context, fullStart, comment);
        if (comment != nullptr) {
            return comment->pos_;
        }
    }
    // get start position of the line following the line that contains fullstart
    // position (but only if the fullstart isn't the very beginning of the file)
    const auto nextLineStart = fullStart > 0 ? 1 : 0;
    const auto adjustedStartPosition = GetStartPositionOfLine(fullStartLine + nextLineStart, context);
    // skip whitespaces\newlines
    return GetStartPositionOfLine(adjustedStartPosition, context);
}

size_t ChangeTracker::GetAdjustedEndPosition(es2panda_Context *context, const ir::AstNode *node,
                                             ConfigurableStartEnd options)
{
    const auto end = node->End().index;
    const auto trailingTriviaOption = options.trailingTriviaOption;
    if (trailingTriviaOption == TrailingTriviaOption::EXCLUDE) {
        return end;
    }
    CommentRange *ranges = {};
    GetRangeOfEnclosingComment(context, end, ranges);

    if (ranges != nullptr) {
        return ranges->pos_;
    }
    return end;
}

void ChangeTracker::DeleteNodeRange(es2panda_Context *context, ir::AstNode *startNode, ir::AstNode *endNode,
                                    ConfigurableStartEnd options)
{
    const auto startPosition = GetAdjustedStartPosition(context, startNode, options);
    const auto endPosition = GetAdjustedEndPosition(context, endNode, options);
    auto astContext = reinterpret_cast<ark::es2panda::public_lib::Context *>(context);
    const auto sourceFile = astContext->sourceFile;
    DeleteRange(sourceFile, {startPosition, endPosition});
}

void ChangeTracker::DeleteModifier(es2panda_Context *context, ir::AstNode *modifier)
{
    auto astContext = reinterpret_cast<ark::es2panda::public_lib::Context *>(context);
    const auto sourceFile = astContext->sourceFile;
    DeleteRange(sourceFile, {modifier->Start().index, modifier->End().index});  // skipTrivia method will ask
}

void ChangeTracker::DeleteNodeRangeExcludingEnd(es2panda_Context *context, ir::AstNode *startNode,
                                                ir::AstNode *afterEndNode, ConfigurableStartEnd options)
{
    auto astContext = reinterpret_cast<ark::es2panda::public_lib::Context *>(context);
    const auto sourceFile = astContext->sourceFile;
    const auto startPosition = GetAdjustedStartPosition(context, startNode, options);
    const auto endPosition =
        afterEndNode == nullptr ? sourceFile->source.size() : GetAdjustedStartPosition(context, afterEndNode, options);
    DeleteRange(sourceFile, {startPosition, endPosition});
}

void ChangeTracker::ReplaceRange(es2panda_Context *context, TextRange range, const ir::AstNode *newNode,
                                 InsertNodeOptions &options)
{
    auto astContext = reinterpret_cast<ark::es2panda::public_lib::Context *>(context);
    const auto sourceFile = astContext->sourceFile;
    ReplaceWithSingleNode replaceNode = {sourceFile, range, ChangeKind::REPLACEWITHSINGLENODE, newNode, options};
    changes_.emplace_back(replaceNode);
}

void ChangeTracker::ReplaceNode(es2panda_Context *context, const ir::AstNode *oldNode, const ir::AstNode *newNode,
                                ChangeNodeOptions &options)
{
    const auto adjRange = GetAdjustedRange(context, oldNode, oldNode, useNonAdjustedPositions);
    ReplaceRange(context, adjRange, newNode, options);
}

void ChangeTracker::ReplaceNodeRange(es2panda_Context *context, ir::AstNode *startNode, ir::AstNode *endNode,
                                     ir::AstNode *newNode)
{
    const auto adjRange = GetAdjustedRange(context, startNode, endNode, useNonAdjustedPositions);
    InsertNodeOptions options;
    ReplaceRange(context, adjRange, newNode, options);
}

void ChangeTracker::ReplaceNodeWithNodes(es2panda_Context *context, const ir::AstNode *oldNode,
                                         std::vector<const ir::AstNode *> &newNodes)
{
    const auto adjRange = GetAdjustedRange(context, oldNode, oldNode, useNonAdjustedPositions);
    ReplaceRangeWithNodes(context, adjRange, newNodes);
}

void ChangeTracker::ReplaceNodeWithText(es2panda_Context *context, ir::AstNode *oldNode, std::string &text)
{
    auto astContext = reinterpret_cast<ark::es2panda::public_lib::Context *>(context);
    const auto sourceFile = astContext->sourceFile;
    const auto adjRange = GetAdjustedRange(context, oldNode, oldNode, useNonAdjustedPositions);
    ReplaceRangeWithText(sourceFile, adjRange, text);
}

void ChangeTracker::ReplaceRangeWithText(const SourceFile *sourceFile, TextRange range, const std::string &text)
{
    ChangeText change = {sourceFile, range, ChangeKind::TEXT, text};
    changes_.emplace_back(change);
}

void ChangeTracker::ReplaceNodeRangeWithNodes(es2panda_Context *context, const ir::AstNode *startNode,
                                              const ir::AstNode *endNode,
                                              const std::vector<const ir::AstNode *> &newNodes)
{
    ReplaceRangeWithNodes(context, GetAdjustedRange(context, startNode, endNode, useNonAdjustedPositions), newNodes);
}

TextRange ChangeTracker::CreateRange(size_t pos, size_t end)
{
    if (end == 0) {
        end = pos;
    }
    return {pos, end};
}

void ChangeTracker::ReplacePropertyAssignment(es2panda_Context *context, const ir::AstNode *oldNode,
                                              const ir::AstNode *newNode)
{
    const auto suffix = NextCommaToken(context, oldNode) ? "" : ("," + std::string("\n"));
    InsertNodeOptions insertOptions;
    insertOptions.suffix = suffix;
    ChangeNodeOptions options = {useNonAdjustedPositions, insertOptions};
    ReplaceNode(context, oldNode, newNode, options);
}

void ChangeTracker::ReplaceConstructorBody(es2panda_Context *context, const ir::AstNode *ctr,
                                           const std::vector<ir::Statement *> &statements)
{
    if (statements.empty()) {
    }
    ChangeNodeOptions options = {};
    ReplaceNode(context, ctr, nullptr,
                options);  // newNode should get from factory.createBlock(statements, / *multiLine* ̇/ true)
}

bool ChangeTracker::IsLineBreak(char ch)
{
    const auto lineFeed = '\n';
    const auto carriageReturn = '\r';

    // ES5 7.3:
    // The ECMAScript line terminator characters are listed in Table 3.
    //     Table 3: Line Terminator Characters
    //     Code Unit Value     Name                    Formal Name
    //     \u000A              Line Feed               <LF>
    //     \u000D              Carriage Return         <CR>
    //     \u2028              Line separator          <LS>
    //     \u2029              Paragraph separator     <PS>
    // Only the characters in Table 3 are treated as line terminators. Other new
    // line or line breaking characters are treated as white space but not as line
    // terminators.

    return ch == lineFeed || ch == carriageReturn;
}
void ChangeTracker::InsertNodeAt(es2panda_Context *context, size_t pos, const ir::AstNode *newNode,
                                 InsertNodeOptions &options)
{
    ReplaceRange(context, CreateRange(pos), newNode, options);
}

size_t ChangeTracker::GetInsertionPositionAtSourceFileTop(ir::AstNode *sourceFileAst)
{
    const auto topOfFile = sourceFileAst->FindChild([](ir::AstNode *child) { return child->IsClassDeclaration(); });
    return topOfFile->Start().index;
}

void ChangeTracker::InsertNodeAtTopOfFile(es2panda_Context *context, const ir::AstNode *newNode, bool blankLineBetween)
{
    InsertAtTopOfFile(context, newNode, blankLineBetween);
}

void ChangeTracker::InsertNodeBefore(es2panda_Context *context, const ir::AstNode *before, const ir::AstNode *newNode,
                                     bool blankLineBetween, ConfigurableStartEnd options)
{
    InsertNodeOptions insertOptions = GetOptionsForInsertNodeBefore(before, newNode, blankLineBetween);
    InsertNodeAt(context, GetAdjustedStartPosition(context, before, options), newNode, insertOptions);
}

void ChangeTracker::InsertModifierAt(es2panda_Context *context, const size_t pos, const ir::AstNode *modifier,
                                     InsertNodeOptions &options)
{
    std::cout << "modifier: " << modifier << std::endl;
    InsertNodeAt(context, pos, nullptr, options);  // newNode should get from factory.createToken(modifier)
}

void ChangeTracker::InsertModifierBefore(es2panda_Context *context, const ir::AstNode *modifier, ir::AstNode *before)
{
    InsertNodeOptions options;
    options.suffix = " ";
    return InsertModifierAt(context, before->Start().index, modifier, options);
}

void ChangeTracker::InsertText(const SourceFile *sourceFile, size_t pos, const std::string &text)
{
    ReplaceRangeWithText(sourceFile, CreateRange(pos), text);
}

/** Prefer this over replacing a node with another that has a type annotation,
 * as it avoids reformatting the other parts of the node. */
bool ChangeTracker::TryInsertTypeAnnotation(es2panda_Context *context, ir::AstNode *node, ir::AstNode *type)
{
    InsertNodeOptions options;
    options.prefix = ": ";
    InsertNodeAt(context, node->End().index, type, options);
    return true;
}

void ChangeTracker::TryInsertThisTypeAnnotation(es2panda_Context *context, ir::AstNode *node, ir::AstNode *type)
{
    InsertNodeOptions options;
    options.prefix = "this: ";
    if (node->IsFunctionExpression()) {
        options.suffix = node->AsFunctionExpression()->Function()->Params().empty() ? ", " : "";
    }

    InsertNodeAt(context, node->Start().index, type, options);
}

void ChangeTracker::InsertTypeParameters(es2panda_Context *context, const ir::AstNode *node,
                                         std::vector<const ir::AstNode *> &typeParameters)
{
    size_t start;
    if (node->IsFunctionDeclaration()) {
        start = node->AsFunctionExpression()->Function()->Params().at(0)->End().index;
    } else {
        start = node->End().index;
    }
    ReplaceWithMultipleNodesOptions options;
    options.prefix = "<";
    options.suffix = ">";
    options.joiner = ", ";
    InsertNodesAt(context, start, typeParameters, options);
}

void ChangeTracker::InsertNodeAtConstructorStart(es2panda_Context *context, const ir::AstNode *ctr,
                                                 ir::Statement *newStatement)
{
    if (!ctr->IsConstructor()) {
        return;
    }
    std::vector<ir::Statement *> statements;
    ctr->FindChild([&statements](ir::AstNode *n) {
        if (n->IsStatement()) {
            statements.push_back(n->AsStatement());
        }
        return false;
    });
    if (!statements.empty()) {
        ReplaceConstructorBody(context, ctr, statements);
    } else {
        InsertNodeBefore(context, ctr, newStatement->AsStatement());
    }
}

void ChangeTracker::InsertNodeAfter(es2panda_Context *context, ir::AstNode *after, ir::AstNode *newNode)
{
    const auto endPosition = InsertNodeAfterWorker(context, after, newNode);
    InsertNodeOptions options = GetInsertNodeAfterOptions(after);
    InsertNodeAt(context, endPosition, newNode, options);
}

void ChangeTracker::InsertNodeAtConstructorStartAfterSuperCall(es2panda_Context *context, ir::AstNode *ctr,
                                                               ir::Statement *newStatement)
{
    std::vector<ir::Statement *> statements;
    ir::Statement *superStatement;
    ctr->FindChild([&statements, &superStatement](ir::AstNode *n) {
        if (n->IsSuperExpression()) {
            superStatement = n->AsStatement();
            return true;
        }
        if (n->IsStatement()) {
            statements.push_back(n->AsStatement());
        }
        return false;
    });
    if (superStatement == nullptr) {
        ReplaceConstructorBody(context, ctr, statements);
    } else {
        InsertNodeAfter(context, superStatement, newStatement->AsStatement());
    }
}

void ChangeTracker::InsertNodeAtConstructorEnd(es2panda_Context *context, ir::AstNode *ctr, ir::Statement *newStatement)
{
    if (!ctr->IsConstructor()) {
        return;
    }
    std::vector<ir::Statement *> statements;
    ctr->FindChild([&statements](ir::AstNode *n) {
        if (n->IsStatement()) {
            statements.push_back(n->AsStatement());
        }
        return false;
    });

    if (statements.empty()) {
        ReplaceConstructorBody(context, ctr, statements);
    } else {
        InsertNodeAfter(context, statements[statements.size() - 1], newStatement);
    }
}

void ChangeTracker::InsertNodeAtEndOfScope(es2panda_Context *context, ir::AstNode *scope, ir::AstNode *newNode)
{
    InsertNodeOptions options;
    options.prefix = "\n";
    options.suffix = "\n";
    InsertNodeAt(context, scope->End().index, newNode, options);
}

void ChangeTracker::InsertMemberAtStart(es2panda_Context *context, ir::AstNode *node, ir::AstNode *newElement)
{
    if (!node->IsClassDeclaration() || !node->IsTSInterfaceDeclaration() || !node->IsTSTypeLiteral() ||
        !node->IsObjectExpression()) {
        return;
    }
    if (!newElement->IsClassProperty() || !newElement->IsTSPropertySignature() || !newElement->IsTSMethodSignature()) {
        return;
    }

    InsertNodeAtStartWorker(context, node, newElement);
}

void ChangeTracker::InsertNodeAtObjectStart(es2panda_Context *context, ir::ObjectExpression *obj,
                                            ir::AstNode *newElement)
{
    InsertNodeAtStartWorker(context, obj, newElement);
}

void ChangeTracker::InsertNodeAfterComma(es2panda_Context *context, ir::AstNode *after, ir::AstNode *newNode)
{
    const auto endPosition = InsertNodeAfterWorker(context, NextCommaToken(context, after), newNode);
    InsertNodeOptions options = GetInsertNodeAfterOptions(after);
    InsertNodeAt(context, endPosition, newNode, options);
}

void ChangeTracker::InsertNodeAtEndOfList(es2panda_Context *context, std::vector<const ir::AstNode *> &list,
                                          ir::AstNode *newNode)
{
    InsertNodeOptions options;
    options.prefix = ", ";
    const auto size = list.size();
    InsertNodeAt(context, size - 1, newNode, options);
}
InsertNodeOptions ChangeTracker::GetInsertNodeAfterOptions(const ir::AstNode *after)
{
    return GetInsertNodeAfterOptionsWorker(after);
}

void ChangeTracker::InsertNodesAfter(es2panda_Context *context, ir::AstNode *after,
                                     std::vector<const ir::AstNode *> newNodes)
{
    const auto endPosition = InsertNodeAfterWorker(context, after, newNodes.at(0));
    InsertNodeOptions insertOptions = GetInsertNodeAfterOptions(after);
    ReplaceWithMultipleNodesOptions afterOptions;
    afterOptions.prefix = insertOptions.prefix;
    afterOptions.suffix = insertOptions.suffix;
    InsertNodesAt(context, endPosition, newNodes, afterOptions);
}

void ChangeTracker::InsertFirstParameter(es2panda_Context *context,
                                         std::vector<ir::TSTypeParameterDeclaration *> parameters,
                                         ir::TSTypeParameterDeclaration newParam)
{
    if (parameters.empty()) {
        InsertNodeBefore(context, parameters[0], newParam.AsTSTypeParameterDeclaration());
    } else {
        InsertNodeOptions insertOptions;
        InsertNodeAt(context, parameters.size(), newParam.AsTSTypeParameterDeclaration(), insertOptions);
    }
}

void ChangeTracker::InsertExportModifier(const SourceFile *sourceFile, ir::Statement *node)
{
    const std::basic_string exportModifier = "export ";
    InsertText(sourceFile, node->Start().index, exportModifier);
}

std::vector<const ir::AstNode *> ChangeTracker::GetContainingList(const ir::AstNode *node)
{
    std::vector<const ir::AstNode *> containingList;
    node->Parent()->FindChild([&containingList](ir::AstNode *child) {
        if (child->IsObjectExpression() || child->IsObjectExpression()) {
            for (auto *property : child->AsObjectExpression()->Properties()) {
                containingList.push_back(property);
            }
            return true;
        }
        return false;
    });
    return containingList;
}

/**
 * This function should be used to insert nodes in lists when nodes don't carry
 * separators as the part of the node range, i.e. arguments in arguments lists,
 * parameters in parameter lists etc. Note that separators are part of the node
 * in statements and class elements.
 */

void ChangeTracker::InsertNodeInListAfterMultiLine(bool multilineList, const size_t afterStartLinePosition,
                                                   es2panda_Context *context, const SourceFile *sourceFile, size_t end,
                                                   const ir::AstNode *newNode)
{
    if (multilineList) {
        InsertNodeOptions insertOptions;
        ReplaceRange(context, CreateRange(end), nullptr,
                     insertOptions);  // newNode should get from factory.createToken(separator)
        const int indentation = 4;
        std::cout << "afterStartLinePosition : " << afterStartLinePosition << std::endl;
        size_t insertPos = 4;
        while (insertPos != end && IsLineBreak(sourceFile->source.at(insertPos - 1))) {
            insertPos--;
        }
        insertOptions.indentation = indentation;
        insertOptions.prefix = "\n";
        ReplaceRange(context, CreateRange(insertPos), newNode, insertOptions);
    } else {
        InsertNodeOptions insertOptions;
        insertOptions.prefix = " ";
        ReplaceRange(context, CreateRange(end), newNode, insertOptions);
    }
}

void ChangeTracker::InsertNodeInListAfter(es2panda_Context *context, const ir::AstNode *after,
                                          const ir::AstNode *newNode, std::vector<const ir::AstNode *> &containingList)
{
    std::vector<const ir::AstNode *> containingListResult = GetContainingList(after);
    containingList = std::vector<const ir::AstNode *>(containingListResult.begin(), containingListResult.end());
    if (containingList.empty()) {
        return;
    }
    size_t index = 0;
    for (size_t i = 0; i < containingList.size(); i++) {
        if (containingList[i] == after) {
            index = i;
            break;
        }
    }
    if (index < 0) {
        return;
    }
    const auto end = after->End().index;
    Initializer initializer = Initializer();
    auto astContext = reinterpret_cast<ark::es2panda::public_lib::Context *>(context);
    auto sourceFile = astContext->sourceFile;
    if (index != containingList.size() - 1) {
        const auto nextToken = sourceFile->source.at(after->End().index);
        if (nextToken != 0 && (nextToken == ',' || nextToken == ';' || nextToken == ':' || nextToken == '.')) {
            const auto nextNode = containingList[index + 1];
            const auto startPos = nextNode->Start().index;
            ReplaceWithMultipleNodesOptions options;
            options.suffix = std::string(1, nextToken);
            InsertNodesAt(context, startPos, containingList, options);
        } else {
            const auto afterStart = after->Start().index;
            const auto afterStartLinePosition = GetStartPositionOfLine(afterStart, context);
            bool multilineList = false;
            char separator;
            if (containingList.size() == 1) {
                separator = ',';
            } else {
                const auto tokenBeforeInsertPosition =
                    FindPrecedingToken(after->Start().index, after, initializer.Allocator());
                separator = ',';
                const auto afterMinusOneStartLinePosition =
                    GetStartPositionOfLine(containingList.at(index - 1)->Start().line, context);
                multilineList = containingList[index - 1]->Start().line != containingList[index]->Start().line;
                std::cout << "BeforePosition : " << tokenBeforeInsertPosition
                          << "AfterPosition : " << afterMinusOneStartLinePosition << std::endl;
            }
            std::cout << "separator : " << separator << std::endl;
            InsertNodeInListAfterMultiLine(multilineList, afterStartLinePosition, context, sourceFile, end, newNode);
        }
    }
}

void ChangeTracker::InsertImportSpecifierAtIndex(es2panda_Context *context, ir::AstNode *importSpecifier,
                                                 std::vector<const ir::AstNode *> &namedImports, size_t index)
{
    const auto prevSpecifier = namedImports.at(index - 1);
    if (prevSpecifier != nullptr) {
        InsertNodeInListAfter(context, prevSpecifier, nullptr, namedImports);
    } else {
        InsertNodeBefore(context, namedImports[0], importSpecifier,
                         namedImports[0]->Parent()->Start().index == namedImports[0]->Parent()->End().index);
    }
}

std::vector<FileTextChanges> GetTextChangesFromChanges(Change &changes, std::string &newLineCharacter,
                                                       FormattingContext &formattingContext,
                                                       const ValidateNonFormattedText &validate)
{
    // will develop with changestoText
    // Its about finishing changes processes
    std::cout << "GetTextChangesFromChanges" << changes.index() << std::endl;
    std::cout << "newLineCharacter : " << newLineCharacter << std::endl;
    std::cout << "formattingContext : " << formattingContext.ContextNodeAllOnSameLine() << std::endl;
    std::cout << "validate.text : " << validate.text_ << std::endl;
    return {};
}

/**
 * Note: after calling this, the TextChanges object must be discarded!
 * @param validate only for tests
 *    The reason we must validate as part of this method is that
 * `getNonFormattedText` changes the node's positions, so we can only call this
 * once and can't get the non-formatted text separately.
 */
std::vector<FileTextChanges> ChangeTracker::GetChanges(const ValidateNonFormattedText &validate)
{
    FinishClassesWithNodesInsertedAtStart();
    std::cout << validate.text_ << std::endl;      // changesToTextChange methode should implament
    std::vector<FileTextChanges> fileTextChanges;  // = GetTextChangesFromChanges(changes_, validate.text_,
                                                   // validate.formattingContext, validate);
    fileTextChanges.reserve(changes_.size());
    return fileTextChanges;
}

void ChangeTracker::CreateNewFile(SourceFile *oldFile, const std::string &fileName,
                                  std::vector<const ir::Statement *> &statements)
{
    NewFile newFile;
    newFile.oldFile = oldFile;
    newFile.fileName = fileName;
    newFile.statements = statements;
    newFiles_.push_back(newFile);
}
}  // namespace ark::es2panda::lsp