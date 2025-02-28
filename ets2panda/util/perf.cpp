/**
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "perf.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <vector>

#include <sys/time.h>
#include <sys/resource.h>

size_t PeakRSS()
{
    rusage rusage {};
    if (!getrusage(RUSAGE_SELF, &rusage)) {
        return ((size_t)rusage.ru_maxrss) << 10;
    }
    return (size_t)0;
}

namespace ark::es2panda::util {

std::map<std::string_view, double> PerfData {};

class PerfDataGuard {
public:
    ~PerfDataGuard()
    {
        std::vector<std::pair<std::string_view, double>> asVector {PerfData.begin(), PerfData.end()};
        std::sort(asVector.begin(), asVector.end(), [](auto &x, auto &y) { return x.second < y.second; });

        double total = 0.0;
        for (auto entry : asVector) {
            total += entry.second;
        }

        for (auto entry : asVector) {
            auto msec = (unsigned int)(entry.second * 1e-6);
            std::cout << std::setw(40) << entry.first << ": " << msec << " msec " << (entry.second / total * 100.0)
                      << "%" << std::endl;
        }
        std::cout << std::setw(40) << "----------------" << std::endl;
        std::cout << std::setw(40) << "Total time"
                  << ": " << (total * 1e-9) << " sec " << std::endl;
        std::cout << std::setw(40) << "Peak RSS"
                  << ": " << PeakRSS() << " bytes" << std::endl;
    }
} _;

void RecordPerf(std::string_view name, double nsec)
{
    PerfData[name] += nsec;
    // std::cout << "Performance record: " << name << " | " << nsec << " ns" << std::endl;
}

}  // namespace ark::es2panda::util
