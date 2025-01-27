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
#include <algorithm>
#include <optional>
#include <string>
#include <vector>
#include <sstream>

#include "../include/patternMatcher.h"
#include "../include/scanner.h"
#include "../include/utilitiesPublic.h"
#include "../../lexer/token/letters.h"

namespace ark::es2panda::lsp {

bool isUpperCaseLetter(int ch) {
    if (ch >= static_cast<int>(lexer::LEX_CHAR_UPPERCASE_A) && ch <= static_cast<int>(lexer::LEX_CHAR_LOWERCASE_Z)) {
        return true;
    }

    if (ch < static_cast<int>(lexer::LEX_CHAR_MAX_ASCII_CHARACTER) || !isUnicodeIdentifierStart(ch, ScriptTarget::Latest)) {
        return false;
    }

    // TODO (Cloned from TS-LSP): find a way to determine this for any unicode characters in a non-allocating manner.
    char originalStr = ch;
    char upperStr = std::toupper(originalStr);

    return upperStr == originalStr;
}

bool isLowerCaseLetter(int ch) {
    if (ch >= static_cast<int>(lexer::LEX_CHAR_LOWERCASE_A) && ch <= static_cast<int>(lexer::LEX_CHAR_LOWERCASE_Z)) {
        return true;
    }

    if (ch < static_cast<int>(ch < static_cast<int>(lexer::LEX_CHAR_MAX_ASCII_CHARACTER) || !isUnicodeIdentifierStart(ch, ScriptTarget::Latest))) {
        return false;
    }

    char originalStr = ch;
    char lowerStr = std::tolower(originalStr);

    return lowerStr == originalStr;

}

bool transitionFromLowerToUpper(std::string identifier, bool word, int index) {
    const bool lastIsUpper = isUpperCaseLetter(identifier[index - 1]);
    const bool currentIsUpper = isUpperCaseLetter(identifier[index]);

    return currentIsUpper && (!word || !lastIsUpper);
}

bool transitionFromUpperToLower(std::string identifier, int index, int wordStart) {
    if (index == wordStart) {
        return false;
    }

    if (!isUpperCaseLetter(identifier[index])) {
        return false;
    }

    if (!isLowerCaseLetter(identifier[index + 1])) {
        return false;
    }

    for (int i = index; i < wordStart; i++) {
        if (!isUpperCaseLetter(identifier[i])) {
            return false;
        }
    }

    return true;
}

bool charIsPunctuation(const int ch) {
    switch (ch) {
        case static_cast<int>(lexer::LEX_CHAR_EXCLAMATION):
        case static_cast<int>(lexer::LEX_CHAR_DOUBLE_QUOTE):
        case static_cast<int>(lexer::LEX_CHAR_HASH_MARK):
        case static_cast<int>(lexer::LEX_CHAR_PERCENT):
        case static_cast<int>(lexer::LEX_CHAR_AMPERSAND):
        case static_cast<int>(lexer::LEX_CHAR_SINGLE_QUOTE):
        case static_cast<int>(lexer::LEX_CHAR_LEFT_PAREN):
        case static_cast<int>(lexer::LEX_CHAR_RIGHT_PAREN):
        case static_cast<int>(lexer::LEX_CHAR_ASTERISK):
        case static_cast<int>(lexer::LEX_CHAR_COMMA):
        case static_cast<int>(lexer::LEX_CHAR_MINUS):
        case static_cast<int>(lexer::LEX_CHAR_DOT):
        case static_cast<int>(lexer::LEX_CHAR_SLASH):
        case static_cast<int>(lexer::LEX_CHAR_COLON):
        case static_cast<int>(lexer::LEX_CHAR_SEMICOLON):
        case static_cast<int>(lexer::LEX_CHAR_QUESTION):
        case static_cast<int>(lexer::LEX_CHAR_AT):
        case static_cast<int>(lexer::LEX_CHAR_LEFT_SQUARE):
        case static_cast<int>(lexer::LEX_CHAR_BACKSLASH):
        case static_cast<int>(lexer::LEX_CHAR_RIGHT_SQUARE):
        case static_cast<int>(lexer::LEX_CHAR_UNDERSCORE):
        case static_cast<int>(lexer::LEX_CHAR_LEFT_BRACE):
        case static_cast<int>(lexer::LEX_CHAR_RIGHT_BRACE):
            return true;
        default:
            return false;
    }
}

bool isAllPunctuation(std::string &identifier, int start, int end) {
    for (int i = start; i < end; i++) {
        if (!charIsPunctuation(identifier[i]) || identifier[i] == static_cast<int>(lexer::LEX_CHAR_UNDERSCORE)) {
            return false;
        }
    }
    return true;
}

bool isDigit(int ch) {
    // TODO(cyrusn / Cloned from TS-LSP): Find a way to support this for unicode digits.
    return ch >= static_cast<int>(lexer::LEX_CHAR_0) && ch <= static_cast<int>(lexer::LEX_CHAR_9);
}

bool isWordChar(int ch) {
    return isUpperCaseLetter(ch)
           || isLowerCaseLetter(ch)
           || isDigit(ch)
           || ch == static_cast<int>(lexer::LEX_CHAR_UNDERSCORE)
           || ch == static_cast<int>(lexer::LEX_CHAR_DOLLAR_SIGN);
}

std::vector<TextSpan> breakIntoSpans(std::string identifier, bool word) {
    std::vector<TextSpan> result;

    int wordStart = 0;

    for (size_t i = 0; i < identifier.length(); i++) {
        auto lastIsDigit = isDigit(identifier[i - 1]);
        auto currentIsDigit = isDigit(identifier[i]);

        auto hasTransitionFromLowerToUpper = transitionFromLowerToUpper(identifier, word, i);
        auto hasTransitionFromUpperToLower = word && transitionFromUpperToLower(identifier, i, wordStart);

        if (charIsPunctuation(identifier[i - 1]) || charIsPunctuation(identifier[i]) || lastIsDigit != currentIsDigit
            || hasTransitionFromLowerToUpper || hasTransitionFromUpperToLower) {

            if (!isAllPunctuation(identifier, wordStart, i)) {
                result.push_back(createTextSpan(wordStart, i - wordStart));
            }

            wordStart = i;
        }
    }

    if (!isAllPunctuation(identifier, wordStart, identifier.length())) {
        result.push_back(createTextSpan(wordStart, identifier.length() - wordStart));
    }

    return result;
}

std::vector<TextSpan> breakIntoCharacterSpans(std::string identifier) {
    return breakIntoSpans(identifier, false);
}

TextChunk createTextChunk(std::string text) {
    std::string textLowerCase = text;
    std::transform(textLowerCase.begin(), textLowerCase.end(), textLowerCase.begin(), [](unsigned char c) {
        return std::tolower(c);
    });

    TextChunk result(text, textLowerCase, text == textLowerCase, breakIntoCharacterSpans(text));
    return result;
}

std::vector<TextChunk> breakPatternIntoTextChunks(std::string pattern) {
    std::vector<TextChunk> result;
    int wordStart = 0;
    int wordLength = 0;

    for (size_t i = 0; i < pattern.length(); i++) {
        int ch = pattern[i];
        if (isWordChar(ch)) {
            if (wordLength == 0) {
                wordStart = i;
            }
            wordLength++;
        }
        else {
            if (wordLength > 0) {
                result.push_back(createTextChunk(pattern.substr(wordStart, wordLength)));
            }
        }
    }

    if (wordLength > 0) {
        result.push_back(createTextChunk(pattern.substr(wordStart, wordLength)));
    }

    return result;
}

Segment createSegment(std::string &text) {
    Segment segment(createTextChunk(text), breakPatternIntoTextChunks(text));
    return segment;
}

int toLowerCase(const int &ch) {
    // Fast convert for the ascii range.
    if (ch >= static_cast<int>(lexer::LEX_CHAR_UPPERCASE_A) && ch <= static_cast<int>(lexer::LEX_CHAR_UPPERCASE_Z)) {
        return static_cast<int>(lexer::LEX_CHAR_LOWERCASE_A) + (ch - static_cast<int>(lexer::LEX_CHAR_UPPERCASE_A));
    }

    if (ch < static_cast<int>(lexer::LEX_CHAR_MAX_ASCII_CHARACTER)) {
        return ch;
    }

    return std::tolower(ch);
}

std::vector<TextSpan> breakIntoWordSpans(const std::string &identifier) {
    return breakIntoSpans(identifier, true);
}

bool equalChars(const int &ch1, const int &ch2, const bool &ignoreCase) {
    if (ignoreCase) {
        return toLowerCase(ch1) == toLowerCase(ch2);
    }
    return ch1 == ch2;
}

bool partStartsWith(const std::string &candidate, const TextSpan &candidateSpan,
    const std::string &pattern, const bool &ignoreCase) {
    TextSpan patternSpan(0, pattern.length());

    // If pattern part is longer than the candidate part there can never be a match.
    if (patternSpan.length > candidateSpan.length) {
        return false;
    }

    for (int i = 0; i < patternSpan.length; i++) {
        if (!equalChars(pattern[patternSpan.start + i], candidate[candidateSpan.start + i], ignoreCase)) {
            return false;
        }
    }

    return true;
}

// TODO merge partStartsWith functions
bool partStartsWith(const std::string &candidate, const TextSpan &candidateSpan,
    const std::string &pattern, const bool &ignoreCase, TextSpan &patternSpan) {
    // If pattern part is longer than the candidate part there can never be a match.
    if (patternSpan.length > candidateSpan.length) {
        return false;
    }

    for (int i = 0; i < patternSpan.length; i++) {
        if (!equalChars(pattern[patternSpan.start + i], candidate[candidateSpan.start + i], ignoreCase)) {
            return false;
        }
    }

    return true;
}

int indexOfIgnoringCase(const std::string &str, const std::string &value) {
    for (size_t start = 0; start <= str.length() - value.length(); start++) {
        for (size_t i = 0; i < value.length(); i++) {
            if (toLowerCase(str[i + start]) == value[i]) {
                return start;
            }
        }
    }
    return -1;
}

PatternMatch createPatternMatch(PatternMatchKind kind, bool isCaseSensitive) {
    PatternMatch patternMatch(kind, isCaseSensitive);
    return patternMatch;
}

std::vector<TextSpan> getWordSpans(std::string &word, std::unordered_map<std::string, std::vector<TextSpan>> &stringToWordSpans) {
    auto it = stringToWordSpans.find(word);

    if (it != stringToWordSpans.end()) {
        return it -> second;
    }

    std::vector<TextSpan> spans = breakIntoWordSpans(word);
    stringToWordSpans[word] = spans;
    return spans;
}

bool tryCamelCaseMatch(std::string &candidate, std::vector<TextSpan> &candidateParts, TextChunk &chunk, bool ignoreCase) {
    std::vector<TextSpan> chunkCharacterSpans = chunk.characterSpans;

    // Note: we may have more pattern parts than candidate parts.  This is because multiple
    // pattern parts may match a candidate part.  For example "SiUI" against "SimpleUI".
    // We'll have 3 pattern parts Si/U/I against two candidate parts Simple/UI.  However, U
    // and I will both match in UI.

    size_t currentCandidate = 0;
    size_t currentChunkSpan = 0;
    int firstMatch = 0; // default int value
    std::optional<bool> contiguous;

    while (true) {
        // Let's consider our termination cases
        if (currentChunkSpan == chunkCharacterSpans.size()) {
            return true;
        }

        // No match, since we still have more of the pattern to hit
        else if (currentCandidate == candidateParts.size()) {
            return false;
        }

        TextSpan candidatePart = candidateParts[currentCandidate];
        bool gotOneMatchThisCandidate = false;

        // Consider the case of matching SiUI against SimpleUIElement. The candidate parts
        // will be Simple/UI/Element, and the pattern parts will be Si/U/I.  We'll match 'Si'
        // against 'Simple' first.  Then we'll match 'U' against 'UI'. However, we want to
        // still keep matching pattern parts against that candidate part.
        for (; currentChunkSpan < chunkCharacterSpans.size(); currentChunkSpan++) {
            TextSpan chunkCharacterSpan = chunkCharacterSpans[currentChunkSpan];

            if (gotOneMatchThisCandidate) {
                // We've already gotten one pattern part match in this candidate.  We will
                // only continue trying to consumer pattern parts if the last part and this
                // part are both upper case.
                if (!isUpperCaseLetter(chunk.text[chunkCharacterSpans[currentChunkSpan - 1].start]) ||
                    !isUpperCaseLetter(chunk.text[chunkCharacterSpans[currentChunkSpan].start])) {
                    break;
                }
            }

            if (!partStartsWith(candidate, candidatePart, chunk.text, ignoreCase, chunkCharacterSpan)) {
                break;
            }

            gotOneMatchThisCandidate = true;

            firstMatch = firstMatch = 0 ? currentCandidate : firstMatch;

            // If we were contiguous, then keep that value.  If we weren't, then keep that
            // value. If we don't know, then set the value to 'true' as an initial match is
            // obviously contiguous.
            contiguous = contiguous.has_value() ? true : contiguous;

            candidatePart = createTextSpan(candidatePart.start + chunkCharacterSpan.length, candidatePart.length - chunkCharacterSpan.length);

            // Check if we matched anything at all.  If we didn't, then we need to unset the
            // contiguous bit if we currently had it set.
            // If we haven't set the bit yet, then that means we haven't matched anything so
            // far, and we don't want to change that.
            if (!gotOneMatchThisCandidate && contiguous.has_value()) {
                contiguous = false;
            }
        }

        // Move onto the next candidate.
        currentCandidate++;
    }
}

std::optional<PatternMatch> matchTextChunk(std::string &candidate, TextChunk &chunk, std::unordered_map<std::string, std::vector<TextSpan>> &stringToWordSpans) {
    int index = indexOfIgnoringCase(candidate, chunk.textLowerCase);

    if (index == 0) {
        // a) Check if the word is a prefix of the candidate, in a case insensitive or
        //    sensitive manner. If it does, return that there was an exact match if the word and candidate are the same length, else a prefix match.
        return createPatternMatch(chunk.text.length() == candidate.length() ? PatternMatchKind::exact : PatternMatchKind::prefix, candidate.rfind(chunk.text, 0));    
    }

    if (chunk.isLowerCase) {
        if (index == -1) {
            return std::nullopt;
        }

        // b) If the part is entirely lowercase, then check if it is contained anywhere in the
        //    candidate in a case insensitive manner.  If so, return that there was a substring
        //    match.
        //
        //    Note: We only have a substring match if the lowercase part is prefix match of some
        //    word part. That way we don't match something like 'Class' when the user types 'a'.
        //    But we would match 'FooAttribute' (since 'Attribute' starts with 'a').
        std::vector<TextSpan> wordSpans = getWordSpans(candidate, stringToWordSpans);
        for (auto span : wordSpans) {
            if (partStartsWith(candidate, span, chunk.text, true)) {
                return createPatternMatch(PatternMatchKind::substring, partStartsWith(candidate, span, chunk.text, false));
            }
        }

        // c) Is the pattern a substring of the candidate starting on one of the candidate's word boundaries?
        // We could check every character boundary start of the candidate for the pattern. However, that's
        // an m * n operation in the wost case. Instead, find the first instance of the pattern
        // substring, and see if it starts on a capital letter. It seems unlikely that the user will try to
        // filter the list based on a substring that starts on a capital letter and also with a lowercase one.
        // (Pattern: fogbar, Candidate: quuxfogbarFogBar).
        if (chunk.text.length() < candidate.length() && isUpperCaseLetter(candidate[index])) {
            return createPatternMatch(PatternMatchKind::substring, false);
        }
    }

    else {
        // d) If the part was not entirely lowercase, then check if it is contained in the
        //    candidate in a case *sensitive* manner. If so, return that there was a substring
        //    match.
        if (candidate.find(chunk.text) > 0) {
            return createPatternMatch(PatternMatchKind::substring, true);
        }

        // e) If the part was not entirely lowercase, then attempt a camel cased match as well.
        if (chunk.characterSpans.size() > 0) {
            std::vector<TextSpan> candidateParts = getWordSpans(candidate, stringToWordSpans);
            std::optional<bool> isCaseSensitive = tryCamelCaseMatch(candidate, candidateParts, chunk, false) 
                ? std::optional<bool>(true)
                : tryCamelCaseMatch(candidate, candidateParts, chunk, true) 
                ? std::optional<bool>(false) 
                : std::nullopt;
            if (isCaseSensitive.has_value()) {
                return createPatternMatch(PatternMatchKind::camelCase, isCaseSensitive.value());
            }
        }
    }
    return std::nullopt;
}

std::optional<PatternMatch> matchSegment(std::string &candidate, Segment &segment, std::unordered_map<std::string, std::vector<TextSpan>> &stringToWordSpans) {
    // First check if the segment matches as is.  This is also useful if the segment contains
    // characters we would normally strip when splitting into parts that we also may want to
    // match in the candidate.  For example if the segment is "@int" and the candidate is
    // "@int", then that will show up as an exact match here.
    //
    // Note: if the segment contains a space or an asterisk then we must assume that it's a
    // multi-word segment.
    bool allValid = true;
    for (char ch : segment.totalTextChunk.text) {
        if (ch == static_cast<char>(lexer::LEX_CHAR_SPACE) || ch == static_cast<char>(lexer::LEX_CHAR_ASTERISK)) {
            allValid = false;
            break;
        }
    }

    if (allValid) {
        std::optional<PatternMatch> match = matchTextChunk(candidate, segment.totalTextChunk, stringToWordSpans);
        if (match.has_value()) {
            return match.value();
        }
    }

    // The logic for pattern matching is now as follows:
    //
    // 1) Break the segment passed in into words.  Breaking is rather simple and a
    //    good way to think about it that if gives you all the individual alphanumeric words
    //    of the pattern.
    //
    /// 2) For each word try to match the word against the candidate value.
    //
    // 3) Matching is as follows:
    //
    //   a) Check if the word is a prefix of the candidate, in a case insensitive or
    //      sensitive manner. If it does, return that there was an exact match if the word and candidate are the same length, else a prefix match.
    //
    //   If the word is entirely lowercase:
    //      b) Then check if it is contained anywhere in the
    //          candidate in a case insensitive manner.  If so, return that there was a substring
    //          match.
     //
    //          Note: We only have a substring match if the lowercase part is prefix match of
    //          some word part. That way we don't match something like 'Class' when the user
    //          types 'a'. But we would match 'FooAttribute' (since 'Attribute' starts with
    //          'a').
    //
    //       c) The word is all lower case. Is it a case insensitive substring of the candidate starting
    //          on a part boundary of the candidate?
    //
    //   Else:
    //       d) If the word was not entirely lowercase, then check if it is contained in the
    //          candidate in a case *sensitive* manner. If so, return that there was a substring
    //          match.
    //
    //       e) If the word was not entirely lowercase, then attempt a camel cased match as
    //          well.
    //
    // Only if all words have some sort of match is the pattern considered matched.
    auto subWordTextChunks = segment.subWordTextChunks;
    std::optional<PatternMatch> bestMatch;

    for (auto subWordTextChunk : subWordTextChunks) {
        bestMatch = betterMatch(bestMatch, matchTextChunk(candidate, subWordTextChunk, stringToWordSpans));
    }
    return bestMatch;
}

std::optional<PatternMatch> betterMatch(std::optional<PatternMatch> &a, std::optional<PatternMatch> b) {
    // TODO make sure this works as intended
    return std::min(a, b, [](std::optional<PatternMatch> lhs, std::optional<PatternMatch> rhs) {
        return compareMatches(lhs, rhs) == Comparison::LessThan;
    });
}

Comparison compareMatches(std::optional<PatternMatch> &a, std::optional<PatternMatch> &b) {
    if (!a.has_value()) {
        return Comparison::GreaterThan;
    }
    else if (!b.has_value()) {
        return Comparison::LessThan;
    }

    // First compare values, if they are different return the result
    Comparison result = compareValues(a -> kind, b -> kind);
    if (result != Comparison::EqualTo) {
        return result;
    }

    // If values are equal, compare case sensitivity
    return compareBooleans(!a->isCaseSensitive, !b->isCaseSensitive);
}

Comparison compareValues(PatternMatchKind a, PatternMatchKind b) {
    return a == b ? Comparison::EqualTo
    : a < b
    ? Comparison::LessThan
    : Comparison::GreaterThan;
}

Comparison compareBooleans(bool a, bool b) {
    // return compareValues(a ? 1 : 0, b ? 1 : 0);
    return a == b ? Comparison::EqualTo
    : a < b
    ? Comparison::LessThan
    : Comparison::GreaterThan;
}


// todo null/empty check for dotSeparatedSegments
std::optional<PatternMatch> getFullMatch(std::vector<std::string> candidateContainers, std::string &candidate, std::vector<Segment> dotSeparatedSegments, std::unordered_map<std::string, std::vector<TextSpan>> &stringToWordSpans) {
    // First, check that the last part of the dot separated pattern matches the name of the
    // candidate. If not, then there's no point in proceeding and doing the more
    // expensive work.
    auto candidateMatch = matchSegment(candidate, dotSeparatedSegments.back(), stringToWordSpans);
    if (!candidateMatch.has_value()) {
        return std::nullopt;
    }

    // -1 because the last part was checked against the name, and only the rest
    // of the parts are checked against the container.
    if (dotSeparatedSegments.size() - 1 > candidateContainers.size()) {
        // There weren't enough container parts to match against the pattern parts.
        // So this definitely doesn't match.
        return std::nullopt;
    }

    std::optional<PatternMatch> bestMatch;
    for (int i = dotSeparatedSegments.size() - 2, j = candidateContainers.size() - 1; i >= 0; --i, --j) {
        bestMatch = betterMatch(bestMatch, matchSegment(candidateContainers[j], dotSeparatedSegments[i], stringToWordSpans));
    }
    return bestMatch;
}

std::optional<PatternMatcher> createPatternMatcher(std::string pattern) {
    // We'll often see the same candidate string many times when searching (For example, when
    // we see the name of a module that is used everywhere, or the name of an overload).  As
    // such, we cache the information we compute about the candidate for the life of this
    // pattern matcher so we don't have to compute it multiple times.
    std::unordered_map<std::string, std::vector<TextSpan>> stringToWordSpans;
    std::vector<Segment> dotSeparatedSegments;
    
    // trim string
    pattern.erase(std::find_if(pattern.rbegin(), pattern.rend(), std::not1(std::ptr_fun<int, int>(std::isspace))).base(), pattern.end());

    // Create a stringstream object to str
    std::stringstream stream(pattern);

    // Temporary object to store the splitted string
    std::string temp;

    // Delimiter
    char del = '.';

    while (std::getline(stream, temp, del)) {
        // trim string
        temp.erase(std::find_if(temp.rbegin(), temp.rend(), std::not1(std::ptr_fun<int, int>(std::isspace))).base(), temp.end());
        dotSeparatedSegments.push_back(createSegment(temp));
    }

    if (std::any_of(dotSeparatedSegments.begin(), dotSeparatedSegments.end(), [](const Segment &segment) {return segment.subWordTextChunks.empty();})) {
        return std::nullopt;
    }

    // Create and return a PatternMatcher object
    PatternMatcher patternMatcher;
    patternMatcher.getFullMatch = [&](std::vector<std::string>& containers, std::string& candidate) -> std::optional<PatternMatch> {
    return getFullMatch(containers, candidate, dotSeparatedSegments, stringToWordSpans);
    };

    patternMatcher.getMatchForLastSegmentOfPattern = [&](std::string& candidate) -> std::optional<PatternMatch> {
        return matchSegment(candidate, dotSeparatedSegments[dotSeparatedSegments.size() - 1], stringToWordSpans);
    };
    
    patternMatcher.patternContainsDots = dotSeparatedSegments.size() > 1;

    return patternMatcher;
};;

} // namespace ark::es2panda::lsp