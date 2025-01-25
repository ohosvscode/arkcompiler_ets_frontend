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

#include "lsp/include/cancellation_token.h"
#include <gtest/gtest.h>
#include "lsp_api_test.h"

TEST_F(LSPAPITests, CancellationTokenHostNull)
{
    ark::es2panda::lsp::CancellationToken cancellation_token(20, nullptr);
    ASSERT_EQ(false, cancellation_token.IsCancellationRequested());
}

TEST_F(LSPAPITests, CancellationTokenHostNotNull)
{
    class LanguageHost : public ark::es2panda::lsp::HostCancellationToken {
    public:
        bool IsCancellationRequested()
        {
            return true;
        }
    };

    LanguageHost host;
    ark::es2panda::lsp::CancellationToken cancellation_token(20, &host);

    ASSERT_EQ(true, cancellation_token.IsCancellationRequested());
}

TEST_F(LSPAPITests, CancellationTokenThrottledCancellationCheck)
{
    class LanguageHost : public ark::es2panda::lsp::HostCancellationToken {
    public:
        bool IsCancellationRequested()
        {
            return true;
        }
    };

    LanguageHost host;
    ark::es2panda::lsp::CancellationToken cancellation_token(10, &host);

    ASSERT_EQ(true, cancellation_token.IsCancellationRequested());
    ASSERT_EQ(false, cancellation_token.ThrottledCancellationCheck());
}

TEST_F(LSPAPITests, CancellationTokenThrottledCancellationCheck2)
{
    class LanguageHost : public ark::es2panda::lsp::HostCancellationToken {
    public:
        bool IsCancellationRequested()
        {
            return true;
        }
    };

    LanguageHost host;
    ark::es2panda::lsp::CancellationToken cancellation_token(0, &host);

    ASSERT_EQ(true, cancellation_token.IsCancellationRequested());
    ASSERT_EQ(true, cancellation_token.ThrottledCancellationCheck());
}
