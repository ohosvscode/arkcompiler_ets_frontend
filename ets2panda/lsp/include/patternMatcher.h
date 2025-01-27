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

#ifndef PATTERNMATCHER_H
#define PATTERNMATCHER_H

#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#include "global_enums.h"

namespace ark::es2panda::lsp {
    bool isUpperCaseLetter(int ch);
    bool isLowerCaseLetter(int ch);

    bool transitionFromLowerToUpper(std::string identifier, bool word, int index);
    bool transitionFromUpperToLower(std::string identifier, int index, int wordStart);

    bool charIsPunctuation(int ch);
    bool isAllPunctuation(std::string &identifier, int start, int end);

    bool isDigit(int ch);
    bool isWordChar(int ch);

    std::vector<TextSpan> breakIntoSpans(std::string identifier, bool word);
    std::vector<TextSpan> breakIntoCharacterSpans(std::string identifier);

    TextChunk createTextChunk(std::string text);
    std::vector<TextChunk> breakPatternIntoTextChunks(std::string pattern);

    Segment createSegment(std::string &text);

    int toLowerCase(const int &ch);
    std::vector<TextSpan> breakIntoWordSpans(const std::string &identifier);
    bool equalChars(const int &ch1, const int &ch2, const bool &ignoreCase);
    bool partStartsWith(const std::string &candidate, const TextSpan &candidateSpan, const std::string &pattern, const bool &ignoreCase);
    bool partStartsWith(const std::string &candidate, const TextSpan &candidateSpan, const std::string &pattern, const bool &ignoreCase, TextSpan &patternSpan);
    int indexOfIgnoringCase(const std::string &str, const std::string &value);

    PatternMatch createPatternMatch(PatternMatchKind kind, bool isCaseSensitive);
    std::vector<TextSpan> getWordSpans(std::string &word, std::unordered_map<std::string, std::vector<TextSpan>> &stringToWordSpans);
    bool tryCamelCaseMatch(std::string &candidate, std::vector<TextSpan> &candidateParts, TextChunk &chunk, bool ignoreCase);
    std::optional<PatternMatch> matchTextChunk(std::string &candidate, TextChunk &chunk, std::unordered_map<std::string, std::vector<TextSpan>> &stringToWordSpans);

    Comparison compareValues(PatternMatchKind a, PatternMatchKind b);
    Comparison compareBooleans(bool a, bool b);
    std::optional<PatternMatch> betterMatch(std::optional<PatternMatch> &a, std::optional<PatternMatch> b);
    Comparison compareMatches(std::optional<PatternMatch> &a, std::optional<PatternMatch> &b);
    std::optional<PatternMatch> matchSegment(std::string &candidate, Segment &segment, std::unordered_map<std::string, std::vector<TextSpan>> &stringToWordSpans);

    std::optional<PatternMatch> getFullMatch(std::vector<std::string> candidateContainers, std::string &candidate, std::vector<Segment> dotSeparatedSegments, std::unordered_map<std::string, std::vector<TextSpan>> &stringToWordSpans);

    std::optional<PatternMatcher> createPatternMatcher(std::string pattern);
}  // namespace ark::es2panda::lsp

#endif //PATTERNMATCHER_H