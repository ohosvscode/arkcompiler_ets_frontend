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

#include <cstdint>
#include <functional>
#include <optional>
#include <regex>
#include <stdexcept>
#include <string>
#include <any>

#include <string>
#include <functional>
#include <cctype>
#include "../../include/compiler/scanner.h"
#include "../../include/compiler/parser.h"

namespace ark::es2panda::lsp {

    bool isLineBreak(char ch) {
        // ES5 7.3:
        // The ECMAScript line terminator characters are listed in Table 3.
        //     Table 3: Line Terminator Characters
        //     Code Unit Value     Name                    Formal Name
        //     \u000A              Line Feed               <LF>
        //     \u000D              Carriage Return         <CR>
        //     \u2028              Line separator          <LS>
        //     \u2029              Paragraph separator     <PS>
        // Only the characters in Table 3 are treated as line terminators. Other new line or line
        // breaking characters are treated as white space but not as line terminators.

        return ch == GlobalEnums::lineFeed ||
               ch == GlobalEnums::carriageReturn ||
               ch == GlobalEnums::lineSeparator ||
               ch == GlobalEnums::paragraphSeparator;
    }

    bool isWhiteSpaceLike(char ch) {
        return scanner::isWhiteSpaceSingleLine(ch) || isLineBreak(ch);
    }

    bool isWhiteSpaceSingleLine(char ch) {
        // Note: nextLine is in the Zs space, and should be considered to be a whitespace.
        // It is explicitly not a line-break as it isn't in the exact set specified by EcmaScript.
        return ch == GlobalEnums::space ||
               ch == GlobalEnums::tab ||
               ch == GlobalEnums::verticalTab ||
               ch == GlobalEnums::formFeed ||
               ch == GlobalEnums::nonBreakingSpace ||
               ch == GlobalEnums::nextLine ||
               ch == GlobalEnums::ogham ||
               ch >= GlobalEnums::enQuad && ch <= GlobalEnums::zeroWidthSpace ||
               ch == GlobalEnums::narrowNoBreakSpace ||
               ch == GlobalEnums::mathematicalSpace ||
               ch == GlobalEnums::ideographicSpace ||
               ch == GlobalEnums::byteOrderMark;
    }

    std::string getShebang(const std::string &text) {
        // Define the shebang regex
        std::basic_regex shebangRegex("^#!.*");

        // Use regex_match to find the shebang
        std::smatch match;
        regex_search(text, match, shebangRegex);
        if (std::regex_search(text, match, shebangRegex) && !match.empty()) {
            return text;
        }
        return "";
    }

    template<typename T, typename U>
    std::optional<U> iterateCommentRanges(
        bool reduce,
        const std::string &text,
        int pos,
        bool trailing,
        std::function<U(int, int, GlobalEnums::CommentKind, bool, T, std::optional<U>)> cb,
        T state,
        std::optional<U> initial = nullptr
    ) {
        int pendingPos = 0;
        int pendingEnd = 0;
        GlobalEnums::CommentKind pendingKind;
        bool pendingHasTrailingNewLine = false;
        bool hasPendingCommentRange = false;
        bool collecting = trailing;
        std::optional<U> accumulator = initial;

        if (pos == 0) {
            collecting = true;
            std::string shebang = getShebang(text);
            if (!shebang.empty()) {
                pos = shebang.length();
            }
        }

        while (pos < text.size()) {
            char ch = text[pos];
            switch (ch) {
                case '\r':
                    if (text[pos + 1] == '\n') {
                        pos++;
                    }
                    [[fallthrough]];
                case '\n':
                    pos++;
                    if (trailing) {
                        goto end_scan;
                    }

                    collecting = true;
                    if (hasPendingCommentRange) {
                        pendingHasTrailingNewLine = true;
                    }
                    continue;

                case '\t':
                case '\v':
                case '\f':
                case ' ':
                    pos++;
                    continue;

                case '/':
                    if (pos + 1 < text.size()) {
                        char nextChar = text[pos + 1];
                        bool hasTrailingNewLine = false;
                        if (nextChar == '/' || nextChar == '*') {
                            GlobalEnums::CommentKind kind;
                            if(nextChar == '/')
                            {
                             kind = GlobalEnums::CommentKind::SINGLE_LINE;
                            } else {
                             kind = GlobalEnums::CommentKind::MULTI_LINE;
                            }
                            int startPos = pos;
                            pos += 2;

                            if (nextChar == '/') {
                                while (pos < text.size() && !isLineBreak(text[pos])) {
                                    pos++;
                                }
                                hasTrailingNewLine = pos < text.size();
                            } else {
                                while (pos + 1 < text.size()) {
                                    if (text[pos] == '*' && text[pos + 1] == '/') {
                                        pos += 2;
                                        break;
                                    }
                                    pos++;
                                }
                            }

                            if (collecting) {
                                if (hasPendingCommentRange) {
                                    accumulator = cb(pendingPos, pendingEnd, pendingKind, pendingHasTrailingNewLine,
                                                     state, accumulator);
                                    if (!reduce && accumulator) {
                                        return *accumulator;
                                    }
                                }

                                pendingPos = startPos;
                                pendingEnd = pos;
                                pendingKind = kind;
                                pendingHasTrailingNewLine = hasTrailingNewLine;
                                hasPendingCommentRange = true;
                            }

                            continue;
                        }
                    }
                    goto end_scan;

                default:
                    if (isWhiteSpaceLike(ch)) {
                        if (hasPendingCommentRange && isLineBreak(ch)) {
                            pendingHasTrailingNewLine = true;
                        }
                        pos++;
                        continue;
                    }
                    goto end_scan;
            }
        }

    end_scan:
        if (hasPendingCommentRange) {
            accumulator = cb(pendingPos, pendingEnd, pendingKind, pendingHasTrailingNewLine, state, accumulator);
        }

        return accumulator;
    }

    // Function to iterate over comment ranges and apply the callback
//    template<typename T, typename U>
//    U reduceEachLeadingCommentRange(const std::string &text, int pos, std::function<U(int, int, GlobalEnums::CommentKind, bool, T)> cb,
//                                    T state, U initial) {
//        return iterateCommentRanges(true, text, pos, false, cb, state, initial);
//    }

    std::vector<GlobalEnums::CommentRange> reduceEachLeadingCommentRange(const std::string &text, int pos, std::vector<GlobalEnums::CommentRange> comments, bool state, bool initial) {
        return iterateCommentRanges(true, text, pos, false, comments, state, initial);
    }

    // Callback function to append comment ranges

    std::vector<GlobalEnums::CommentRange>  appendCommentRange(int pos,int end,GlobalEnums::CommentKind kind,bool hasTrailingNewLine,std::vector<GlobalEnums::CommentRange> comments) {
        comments.push_back(GlobalEnums::CommentRange(0, end, GlobalEnums::CommentKind::MULTI_LINE));

        return comments;
    }

    // Function to get the leading comment ranges
    std::vector<GlobalEnums::CommentRange> getLeadingCommentRanges(const std::string &text, int pos) {
        std::vector<GlobalEnums::CommentRange> result;
        return reduceEachLeadingCommentRange(text, pos, appendCommentRange(0, 3, nullptr, true, result), true,true);
    }


    bool lookupInUnicodeMap(int code, const int *map, int mapSize) {
        // Bail out quickly if it couldn't possibly be in the map.
        if (mapSize == 0 || code < map[0]) {
            return false;
        }
        // Perform binary search in the array
        int lo = 0;
        int hi = mapSize;
        int mid;
        while (lo + 1 < hi) {
            mid = lo + (hi - lo) / 2;
            mid -= mid % 2; // Ensure mid is even to catch a range's beginning
            if (map[mid] <= code && code <= map[mid + 1]) {
                return true;
            }
            if (code < map[mid]) {
                hi = mid;
            } else {
                lo = mid + 2;
            }
        }
        return false;
    }

    bool isUnicodeIdentifierStart(int code, GlobalEnums::ScriptTarget languageVersion) {
        switch (languageVersion) {
            case GlobalEnums::ES2015:
                return lookupInUnicodeMap(code, unicodeESNextIdentifierPart, sizeof(unicodeES5IdentifierPart));
            case GlobalEnums::ES5:
                return lookupInUnicodeMap(code, unicodeES5IdentifierPart, sizeof(unicodeES5IdentifierPart));
            default:
                return lookupInUnicodeMap(code, unicodeES3IdentifierPart, sizeof(unicodeES3IdentifierPart));
        }
    }

    bool isUnicodeIdentifierPart(int code, GlobalEnums::ScriptTarget languageVersion) {
        switch (languageVersion) {
            case GlobalEnums::ES2015:
                return lookupInUnicodeMap(code, unicodeESNextIdentifierStart, sizeof(unicodeESNextIdentifierStart));
            case GlobalEnums::ES5:
                return lookupInUnicodeMap(code, unicodeES5IdentifierStart, sizeof(unicodeESNextIdentifierStart));
            default:
                return lookupInUnicodeMap(code, unicodeES3IdentifierStart, sizeof(unicodeESNextIdentifierStart));;
        }
    }

    bool isIdentifierStart(uint32_t ch, GlobalEnums::ScriptTarget languageVersion) {
        return ch >= GlobalEnums::A && ch <= GlobalEnums::Z ||
               ch >= GlobalEnums::a && ch <= GlobalEnums::z ||
               ch == GlobalEnums::$ || ch == GlobalEnums::_ ||
               ch > GlobalEnums::maxAsciiCharacter &&
               isUnicodeIdentifierStart(ch, languageVersion);
    }

    bool isIdentifierPart(uint32_t ch, GlobalEnums::ScriptTarget languageVersion, GlobalEnums::LanguageVariant identifierVariant) {
        return ch >= GlobalEnums::A && ch <= GlobalEnums::Z ||
               ch >= GlobalEnums::a && ch <= GlobalEnums::z ||
               ch >= GlobalEnums::_0 && ch <= GlobalEnums::_9 ||
               ch == GlobalEnums::$ || ch == GlobalEnums::_ || // "-" and ":" are valid in JSX Identifiers
               (languageVersion == GlobalEnums::JSX
                    ? (ch == GlobalEnums::minus ||
                       ch == GlobalEnums::colon)
                    : false) ||
               ch > GlobalEnums::maxAsciiCharacter &&
               isUnicodeIdentifierPart(ch, languageVersion);
    }

    uint32_t codePointAt(const std::string str, int index) {
        int size = str.size();

        // Check for out-of-bounds indices
        if (index < 0 || index >= size) {
            throw std::out_of_range("Index out of bounds");
        }
        // Get the first code unit
        uint16_t first = str[index];
        // Check if it's the start of a surrogate pair
        if (first >= 0xD800 && first <= 0xDBFF && size > index + 1) {
            // High surrogate
            uint16_t second = str[index + 1];
            if (second >= 0xDC00 && second <= 0xDFFF) {
                // Low surrogate
                // Calculate the code point using the surrogate formula
                return (first - 0xD800) * 0x400 + (second - 0xDC00) + 0x10000;
            }
        }
        // If not a surrogate pair, return the first code unit
        return first;
    }

    int charSize(int ch) {
        if (ch >= 0x10000) {
            return 2;
        }
        return 1;
    }

    std::vector<int> computeLineStarts(std::string text){
        std::vector<int> result;
        int pos = 0;
        int lineStart = 0;
        while (pos < text.size()) {
            char ch = text[pos];
            pos++;
            switch (ch) {
                case GlobalEnums::CharacterCodes::carriageReturn:
                    if (text[pos] == GlobalEnums::CharacterCodes::lineFeed) {
                        pos++;
                    }
                // falls through
                case GlobalEnums::CharacterCodes::lineFeed:
                    result.push_back(lineStart);
                    lineStart = pos;
                    break;
                default:
                    if (ch > GlobalEnums::CharacterCodes::maxAsciiCharacter && isLineBreak(ch)) {
                        result.push_back(lineStart);
                        lineStart = pos;
                    }
                break;
            }
        }
        result.push_back(lineStart);
        return result;
    }

    int computeLineStarts(std::string text){
        std::vector<int> result;
        int pos = 0;
        int lineStart = 0;
        while (pos < text.size()) {
            char ch = text[pos];
            pos++;
            switch (ch) {
                case GlobalEnums::CharacterCodes::carriageReturn:
                    if (text[pos] == GlobalEnums::CharacterCodes::lineFeed) {
                        pos++;
                    }
                // falls through
                case GlobalEnums::CharacterCodes::lineFeed:
                    result.push_back(lineStart);
                    lineStart = pos;
                    break;
                default:
                    if (ch > GlobalEnums::CharacterCodes::maxAsciiCharacter && isLineBreak(ch)) {
                        result.push_back(lineStart);
                        lineStart = pos;
                    }
                break;
            }
        }
        result.push_back(lineStart);
        return result.size();
    }

    bool isIdentifierText(const std::string name, GlobalEnums::ScriptTarget languageVersion, GlobalEnums::LanguageVariant identifierVariant) {
        uint16_t ch = codePointAt(name, 0);
        if (!isIdentifierStart(ch, languageVersion)) {
            return false;
        }

        for (int i = charSize(ch); i < name.length(); i += charSize(ch)) {
            if (!isIdentifierPart(ch = codePointAt(name, i), languageVersion, identifierVariant)) {
                return false;
            }
        }

        return true;
    }

}
