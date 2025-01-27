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

#ifndef GLOBAL_ENUMS_H
#define GLOBAL_ENUMS_H

#include <functional>
#include <optional>
#include <string>
#include <vector>

namespace ark::es2panda::lsp {
    enum class ScriptTarget {
        ES3 = 0,
        ES5 = 1,
        ES2015 = 2,
        ES2016 = 3,
        ES2017 = 4,
        ES2018 = 5,
        ES2019 = 6,
        ES2020 = 7,
        ES2021 = 8,
        ES2022 = 9,
        ESNext = 99,
        JSON = 100,
        Latest = ESNext
    };

    enum class Comparison {
        LessThan    = -1,
        EqualTo     = 0,
        GreaterThan = 1
    };

    struct TextSpan {
        int start;
        int length;

        TextSpan() : start(0), length(0) {}
        TextSpan(const int s, const int l) : start(s), length(l) {}
    };

    // Information about a chunk of text from the pattern.  The chunk is a piece of text, with
    // cached information about the character spans within in.  Character spans are used for
    // camel case matching.
    struct TextChunk {
        // The text of the chunk.  This should be a contiguous sequence of character that could
        // occur in a symbol name.
        std::string text;

        // The text of a chunk in lower case.  Cached because it is needed often to check for
        // case insensitive matches.
        std::string textLowerCase;

        // Whether or not this chunk is entirely lowercase. We have different rules when searching
        // for something entirely lowercase or not.
        bool isLowerCase;

        // The spans in this text chunk that we think are of interest and should be matched
        // independently.  For example, if the chunk is for "UIElement" the the spans of interest
        // correspond to "U", "I" and "Element".  If "UIElement" isn't found as an exact, prefix.
        // or substring match, then the character spans will be used to attempt a camel case match.
        std::vector<TextSpan> characterSpans;

        TextChunk(): isLowerCase(false) {}
        TextChunk(std::string t, std::string tlc, const bool ilc, std::vector<TextSpan> cs): text(t), textLowerCase(tlc), isLowerCase(ilc), characterSpans(cs) {}
    };

    // First we break up the pattern given by dots.  Each portion of the pattern between the
    // dots is a 'Segment'.  The 'Segment' contains information about the entire section of
    // text between the dots, as well as information about any individual 'Words' that we
    // can break the segment into.  A 'Word' is simply a contiguous sequence of characters
    // that can appear in a typescript identifier.  So "GetKeyword" would be one word, while
    // "Get Keyword" would be two words.  Once we have the individual 'words', we break those
    // into constituent 'character spans' of interest.  For example, while 'UIElement' is one
    // word, it make character spans corresponding to "U", "I" and "Element".  These spans
    // are then used when doing camel cased matches against candidate patterns.
    struct Segment {
        // Information about the entire piece of text between the dots.  For example, if the
        // text between the dots is 'GetKeyword', then TotalTextChunk.Text will be 'GetKeyword' and
        // TotalTextChunk.CharacterSpans will correspond to 'Get', 'Keyword'.
        TextChunk totalTextChunk;

        // Information about the subwords compromising the total word.  For example, if the
        // text between the dots is 'GetFoo KeywordBar', then the subwords will be 'GetFoo'
        // and 'KeywordBar'.  Those individual words will have CharacterSpans of ('Get' and
        // 'Foo') and('Keyword' and 'Bar') respectively.
        std::vector<TextChunk> subWordTextChunks;

        Segment(TextChunk tc, std::vector<TextChunk> chunks): totalTextChunk(tc), subWordTextChunks(chunks) {}
    };

    // Note(cyrusn): this enum is ordered from the strongest match type to the weakest match type.
    enum class PatternMatchKind {
        exact,
        prefix,
        substring,
        camelCase
    };

    // Information about a match made by the pattern matcher between a candidate and the
    // search pattern.
    struct PatternMatch {
        // What kind of match this was.  Exact matches are better than prefix matches which are
        // better than substring matches which are better than CamelCase matches.
        PatternMatchKind kind;

        // If this was a match where all constituent parts of the candidate and search pattern
        // matched case sensitively or case insensitively.  Case sensitive matches of the kind
        // are better matches than insensitive matches.
        bool isCaseSensitive;

        PatternMatch(PatternMatchKind k, bool ics): kind(k), isCaseSensitive(ics) {}
    };

    // The pattern matcher maintains an internal cache of information as it is used.  Therefore,
    // you should not keep it around forever and should get and release the matcher appropriately
    // once you no longer need it.
    struct PatternMatcher {
        // Used to match a candidate against the last segment of a possibly dotted pattern.  This
        // is useful as a quick check to prevent having to compute a container before calling
        // "getMatches".
        //
        // For example, if the search pattern is "ts.c.SK" and the candidate is "SyntaxKind", then
        // this will return a successful match, having only tested "SK" against "SyntaxKind".  At
        // that point a call can be made to 'getMatches("SyntaxKind", "ts.compiler")', with the
        // work to create 'ts.compiler' only being done once the first match succeeded.
        std::function<std::optional<PatternMatch>(std::string&)> getMatchForLastSegmentOfPattern;

        // Fully checks a candidate, with an dotted container, against the search pattern.
        // The candidate must match the last part of the search pattern, and the dotted container
        // must match the preceding segments of the pattern.
        std::function<std::optional<PatternMatch>(std::vector<std::string>& containers, std::string& candidate)> getFullMatch;

        // Whether or not the pattern contained dots or not.  Clients can use this to determine
        // If they should call getMatches, or if getMatchesForLastSegmentOfPattern is sufficient.
        bool patternContainsDots;
    };

} // namespace ark::es2panda::lsp

#endif //GLOBAL_ENUMS_H