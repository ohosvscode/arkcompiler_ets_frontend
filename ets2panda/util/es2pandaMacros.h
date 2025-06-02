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

#ifndef ES2PANDA_UTIL_ES2PANDA_MACROS_H
#define ES2PANDA_UTIL_ES2PANDA_MACROS_H

#include "macros.h"
#include "lexer/token/sourceLocation.h"

// CC-OFFNXT(G.PRE.06, G.PRE.09) solid logic
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define HISTORY_GET(field)                                                                                            \
    AstNode::GetHistoryNodeAs<typename std::remove_const<typename std::remove_pointer<decltype(this)>::type>::type>() \
        ->field

// CC-OFFNXT(G.PRE.06, G.PRE.09) solid logic
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define HISTORY_GET_OR_CREATE(field)                                                            \
    AstNode::GetOrCreateHistoryNodeAs<                                                          \
        typename std::remove_const<typename std::remove_pointer<decltype(this)>::type>::type>() \
        ->field

// CC-OFFNXT(G.PRE.06, G.PRE.09) solid logic
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define HISTORY_SET(field, value)                   \
    do {                                            \
        if (HISTORY_GET(field) != (value)) {        \
            HISTORY_GET_OR_CREATE(field) = (value); \
        }                                           \
    } while (0)

namespace ark::es2panda::parser {
class Program;
}  // namespace ark::es2panda::parser

namespace ark::es2panda {
lexer::SourcePosition GetPositionForDiagnostic();
void CompilerBugAction(const lexer::SourcePosition &pos);
[[noreturn]] void AssertionFail1(const char *expr, const char *file, unsigned line, const char *function);
}  // namespace ark::es2panda

// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define ASSERT_FAIL1(expr) ark::es2panda::AssertionFail1(expr, __FILE__, __LINE__, __FUNCTION__)

// CC-OFFNXT(G.PRE.06) solid logic
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define ES2PANDA_ASSERT_POS(cond, position)         \
    if (UNLIKELY(!(cond))) {                        \
        ark::es2panda::CompilerBugAction(position); \
        ASSERT_FAIL1(#cond);                        \
    }

// CC-OFFNXT(G.PRE.06) solid logic
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define ES2PANDA_ASSERT(cond) ES2PANDA_ASSERT_POS(cond, GetPositionForDiagnostic())

// CC-OFFNXT(G.PRE.06) solid logic
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define ES2PANDA_UNREACHABLE_POS(position)      \
    ark::es2panda::CompilerBugAction(position); \
    UNREACHABLE()

// CC-OFFNXT(G.PRE.06, G.PRE.09) solid logic
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define ES2PANDA_UNREACHABLE() ES2PANDA_UNREACHABLE_POS(GetPositionForDiagnostic())

#endif  // ES2PANDA_UTIL_ES2PANDA_MACROS_H
