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

#include <regex>
#include "internal_api.h"
#include "todo_comments.h"
#include "lexer/token/letters.h"
#include "public/public.h"

namespace {
bool IsNodeModulesFile(const std::string_view &path)
{
    return path.find("/node_modules/") != std::string::npos;
}

bool IsOHModulesFile(const std::string_view &path)
{
    return path.find("/oh_modules/") != std::string::npos;
}

bool IsLetterOrDigit(char32_t c)
{
    return (c >= ark::es2panda::lexer::LEX_CHAR_LOWERCASE_A && c <= ark::es2panda::lexer::LEX_CHAR_LOWERCASE_Z) ||
           (c >= ark::es2panda::lexer::LEX_CHAR_UPPERCASE_A && c <= ark::es2panda::lexer::LEX_CHAR_UPPERCASE_Z) ||
           (c >= ark::es2panda::lexer::LEX_CHAR_0 && c <= ark::es2panda::lexer::LEX_CHAR_9);
}

// Function to escape regex special characters
std::string EscapeRegExp(const std::string &str)
{
    std::string escaped;
    for (char c : str) {
        if (std::string("-[]/{}()*+?.\\^$|").find(c) != std::string::npos) {
            escaped += '\\';  // Escape special characters
        }
        escaped += c;
    }
    return escaped;
}

std::regex GetTodoCommentsRegExp(const std::vector<ark::es2panda::lsp::TodoCommentDescriptor> &descriptors)
{
    // Single-line comments: // TO-DO or //// TO-DO
    std::string singleLineCommentStart = R"((?:\/\/+\s*))";

    // Multi-line comment start: `/* TO-DO or `/***** TO-DO
    std::string multiLineCommentStart = R"((?:\/\*+\s*))";

    // Any number of spaces or `*` at the start of a line (for block comments)
    std::string anyNumberOfSpacesAndAsterisksAtStartOfLine = R"((?:^(?:\s|\*)*))";

    // Match any of the comment start patterns
    std::string preamble = "(" + singleLineCommentStart + "|" + multiLineCommentStart + "|" +
                           anyNumberOfSpacesAndAsterisksAtStartOfLine + ")";

    // Create regex for descriptors like TO-DO or HACK
    std::string literals = "(?:";
    for (size_t i = 0; i < descriptors.size(); i++) {
        literals += "(" + EscapeRegExp(descriptors[i].GetText()) + ")";
        if (i < descriptors.size() - 1) {
            literals += "|";
        }
    }
    literals += ")";

    // Match the remainder of the line (up to the end of line or block comment end `*/`)
    std::string messageRemainder = R"((?:.*?))";
    std::string endOfLineOrEndOfComment = R"((?:$|\*\/))";

    // Final regex string
    std::string regExpString = preamble + "(" + literals + messageRemainder + ")" + endOfLineOrEndOfComment;

    // Return compiled regex (case insensitive and multi-line)
    return std::regex(regExpString, std::regex_constants::icase | std::regex_constants::multiline);
}

// Helper function to find the correct descriptor
const ark::es2panda::lsp::TodoCommentDescriptor *FindMatchedDescriptor(
    const std::cmatch &match, const std::vector<ark::es2panda::lsp::TodoCommentDescriptor> &descriptors,
    size_t &firstDescriptorCaptureIndex)
{
    for (size_t i = 0; i < descriptors.size(); i++) {
        if (match[i + firstDescriptorCaptureIndex].matched) {
            return &descriptors[i];
        }
    }
    return nullptr;
}
}  // namespace

namespace ark::es2panda::lsp {
std::vector<ark::es2panda::lsp::TodoComment> GetTodoCommentsImpl(
    es2panda_Context *context, std::vector<ark::es2panda::lsp::TodoCommentDescriptor> &descriptors,
    CancellationToken *cancellationToken)
{
    auto ctx = reinterpret_cast<public_lib::Context *>(context);

    if (cancellationToken->IsCancellationRequested()) {
        return {};
    }

    if (descriptors.empty() || IsNodeModulesFile(ctx->sourceFile->filePath) ||
        IsOHModulesFile(ctx->sourceFile->filePath)) {
        return {};
    }

    auto fileContents = ctx->sourceFile->source;
    std::vector<TodoComment> result;

    std::regex regExp = GetTodoCommentsRegExp(descriptors);
    std::cmatch match;

    std::string_view::const_iterator searchStart(fileContents.cbegin());
    while (std::regex_search(searchStart, fileContents.cend(), match, regExp)) {
        if (cancellationToken->IsCancellationRequested()) {
            return {};
        }

        // If we got a match, here is what the match array will look like.  Say the source text is:
        //      // HACK Fix this
        // And descriptors is like the following:
        // {TO-DO, HACK}
        //
        // The result array with the regexp:    will be:
        //
        //      ["// HACK Fix this", "// ", "HACK Fix this", "", "HACK"]
        //
        // Here are the relevant capture groups:
        //  0) The full match for the entire regexp.
        //  1) The preamble to the message portion.
        //  2) The message portion.
        //  3...N) The descriptor that was matched - by index.  "" for each
        //         descriptor that didn't match.  an actual value if it did match.
        //
        //  i.e. "" in position 3 above means TO-DO didn't match.
        // "HACK" in position 4 means HACK did match.
        size_t messageIndex = 2;
        size_t preambleIndex = 1;
        size_t fullMatchIndex = 0;
        size_t firstDescriptorCaptureIndex = 3;

        const TodoCommentDescriptor *descriptor =
            FindMatchedDescriptor(match, descriptors, firstDescriptorCaptureIndex);
        if (descriptor == nullptr) {
            searchStart = match.suffix().first;
            continue;
        }

        // Convert iterator to absolute position
        size_t searchStartPos = std::distance(fileContents.begin(), searchStart);

        std::string preamble = match[preambleIndex].str();
        size_t matchPosition = fileContents.find(match[fullMatchIndex].str(), searchStartPos);

        size_t afterTodoPos = matchPosition + preamble.length() + descriptor->GetText().length();
        if (afterTodoPos != std::string::npos && afterTodoPos < fileContents.size() &&
            IsLetterOrDigit(fileContents[afterTodoPos])) {
            searchStart = match.suffix().first;
            continue;
        }

        // GetTouchingToken will return a node if founds a valid TS syntax, and will return null if it's a comment line
        if (ark::es2panda::lsp::GetTouchingToken(context, afterTodoPos, true) != nullptr) {
            searchStart = match.suffix().first;
            continue;
        }

        // Extract the message part
        std::string message = match[messageIndex].str();
        result.emplace_back(*descriptor, message, matchPosition);

        // Move to the next part of the string
        searchStart = match.suffix().first;
    }
    return result;
}

}  // namespace ark::es2panda::lsp
