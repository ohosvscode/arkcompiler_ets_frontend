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
#ifndef ES2PANDA_UTIL_REASOURCE_LOGGER_H
#define ES2PANDA_UTIL_REASOURCE_LOGGER_H

#include "es2panda.h"
#include <sys/resource.h>

namespace ark::es2panda::util {

class ResourceLogger {
public:
    ResourceLogger(util::StringView resourcePointName, std::string filepath = "", bool addNewLine = false)
        : addNewLine_(addNewLine),
          resourcePointName_(resourcePointName),
          startTime_(std::chrono::system_clock::now()),
          startRss_(getrss())
    {
        if (filepath.empty() && !isLoggerInited_) {
            return;
        }
        if (!filepath.empty() && !isLoggerInited_) {
            out_.open(filepath);
            if (!out_.is_open()) {
                std::cout << "log file open failed" << std::endl;
                return;
            }
            isInitLogger_ = true;
            isLoggerInited_ = true;
        }
        isLoggerEnabled_ = true;
    }

    ResourceLogger(util::StringView resourcePointName, bool addNewLine) : ResourceLogger(resourcePointName)
    {
        addNewLine_ = addNewLine;
    }

    NO_COPY_SEMANTIC(ResourceLogger);
    NO_MOVE_SEMANTIC(ResourceLogger);

    static long getrss()
    {
        struct rusage usage;
        if (getrusage(RUSAGE_SELF, &usage) != 0) {
            abort();
        }
        return usage.ru_maxrss;
    }

    ~ResourceLogger();

private:
    bool isInitLogger_ = false;
    bool isLoggerEnabled_ = false;
    bool addNewLine_ = false;
    static bool isLoggerInited_;
    static std::ofstream out_;
    util::StringView resourcePointName_;
    std::chrono::time_point<std::chrono::system_clock> startTime_;
    long startRss_;
};

}  // namespace ark::es2panda::util

#endif  // ES2PANDA_UTIL_REASOURCE_LOGGER_H