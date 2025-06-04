/**
 * Copyright (c) 2021-2024 Huawei Device Co., Ltd.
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
#ifndef ES2PANDA_UTIL_PERF_H
#define ES2PANDA_UTIL_PERF_H

#include <chrono>
#include <map>
#include <string_view>

namespace ark::es2panda::util {

void RecordPerf(std::string_view name, double nsec);

class PerfRecord {
public:
    PerfRecord(std::string_view name) : name_ {name}
    {
        start_ = std::chrono::high_resolution_clock::now();
    }

    ~PerfRecord()
    {
        auto stop = std::chrono::high_resolution_clock::now();
        double nsec = std::chrono::duration_cast<std::chrono::nanoseconds>(stop - start_).count();
        RecordPerf(name_, nsec);
    }

private:
    std::string_view name_ {};
    std::chrono::time_point<std::chrono::system_clock, std::chrono::nanoseconds> start_ {};
};

}  // namespace ark::es2panda::util

#endif
