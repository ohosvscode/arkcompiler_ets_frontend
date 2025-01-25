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

#include "cancellation_token.h"

namespace ark::es2panda::lsp {
bool CancellationToken::ThrottledCancellationCheck()
{
    if (!this->host) {
        return false;
    }
    time_t time = std::time(nullptr);
    time_t duration = time - this->last_cancellation_time;
    if (duration >= this->throttle_time) {
        this->last_cancellation_time = time;
        return this->host->IsCancellationRequested();
    } else {
        return false;
    }
};
bool CancellationToken::IsCancellationRequested()
{
    if (!this->host) {
        return false;
    }
    this->last_cancellation_time = std::time(nullptr);
    return this->host->IsCancellationRequested();
};

CancellationToken::CancellationToken(time_t designated_throttle_time, HostCancellationToken *host_cancellation_token)
{
    this->last_cancellation_time = 0;
    this->throttle_time = designated_throttle_time;
    this->host = host_cancellation_token;
}
}  // namespace ark::es2panda::lsp
