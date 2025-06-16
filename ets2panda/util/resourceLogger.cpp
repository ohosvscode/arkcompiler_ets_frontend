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
#include "resourceLogger.h"
#include <iomanip>

namespace ark::es2panda::util {

std::ofstream ResourceLogger::out_;
bool ResourceLogger::isLoggerInited_ = false;

ResourceLogger::~ResourceLogger()
{
    if (resourcePointName_.Empty() || !isLoggerEnabled_) {
        return;
    }
    auto endTime = std::chrono::system_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime_).count();
    auto rss = getrss() - startRss_;
    std::stringstream ss;
    if (addNewLine_) {
        out_ << std::endl;
    }
    out_ << std::setw(50) << std::left << resourcePointName_ << std::right << std::setw(20) << duration << "ms "
         << std::setw(20) << rss << "KB" << std::endl;
    if (isInitLogger_) {
        out_.close();
    }
}

}  // namespace ark::es2panda::util