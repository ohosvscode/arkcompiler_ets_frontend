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

#include "JsdocHelper.h"

#include <ir/ets/etsModule.h>

namespace ark::es2panda::parser {
static constexpr std::string_view JSDOC_END = "*/";
static constexpr std::string_view JSDOC_START = "/**";
static constexpr std::string_view LICENSES_START = "/*";
static constexpr std::string_view EMPTY_JSDOC = "Empty Jsdoc";
static constexpr std::string_view EMPTY_LICENSE = "Empty License";

static constexpr size_t START_POS = 0;
static constexpr size_t COLLECT_CURRENT_POS = 1;

static constexpr std::string_view POTENTIAL_PREFIX[] = {"declare", "default", "export"};

std::string JsdocHelper::GetLicenseStringFromStart()
{
    if (!sourceCode_.StartsWith(LICENSES_START) && !sourceCode_.StartsWith(JSDOC_START)) {
        return std::string(EMPTY_LICENSE);
    }
    Iterator().Reset(START_POS);
    Forward(LICENSES_START.length());

    do {
        const char32_t cp = Iterator().Peek();
        switch (cp) {
            case util::StringView::Iterator::INVALID_CP: {
                break;
            }
            case lexer::LEX_CHAR_ASTERISK: {
                Forward(1);
                if (Iterator().Peek() == lexer::LEX_CHAR_SLASH) {
                    Forward(1);
                    break;
                }
                [[fallthrough]];
            }
            default: {
                Iterator().SkipCp();
                continue;
            }
        }
        break;
    } while (true);

    return SourceView(START_POS, Iterator().Index()).Mutf8();
}

void JsdocHelper::HandlePotentialPrefix()
{
    Iterator().Reset(node_->Start().index);
    BackwardAndSkipSpace(1);
    for (auto prefix : POTENTIAL_PREFIX) {
        auto currentSourceView = SourceView(START_POS, Iterator().Index() + COLLECT_CURRENT_POS);
        if (currentSourceView.EndsWith(prefix)) {
            BackwardAndSkipSpace(prefix.length());
        }
    }
}

std::string JsdocHelper::GetJsdocBackward()
{
    HandlePotentialPrefix();
    auto currentSourceView = SourceView(START_POS, Iterator().Index() + COLLECT_CURRENT_POS);
    if (!currentSourceView.EndsWith(JSDOC_END)) {
        return std::string(EMPTY_JSDOC);
    }
    size_t jsdocEndPos = Iterator().Index() + COLLECT_CURRENT_POS;
    BackwardAndSkipSpace(JSDOC_END.length());

    do {
        const char32_t cp = PeekBackWard();
        switch (cp) {
            case util::StringView::Iterator::INVALID_CP: {
                break;
            }
            case lexer::LEX_CHAR_ASTERISK: {
                Backward(1);
                if (PeekBackWard() != lexer::LEX_CHAR_ASTERISK) {
                    continue;
                }

                Backward(1);
                if (PeekBackWard() == lexer::LEX_CHAR_SLASH) {
                    break;
                }
                [[fallthrough]];
            }
            default: {
                SkipCpBackward();
                continue;
            }
        }
        break;
    } while (true);
    return SourceView(Iterator().Index(), jsdocEndPos).Mutf8();
}
}  // namespace ark::es2panda::parser
