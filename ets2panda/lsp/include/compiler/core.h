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

#ifndef CORE_H
#define CORE_H
#include <functional>
#include <vector>
namespace core {
    template<typename T>
        bool some(const std::vector<T> &array);
    template<typename T>
        bool some(const std::vector<T> &array, const std::function<bool(T)> &predicate);
    template <typename T, typename U>
    std::vector<U> FlatMap(const std::vector<T>* array,
                   const std::function<std::optional<std::variant<U, std::vector<U>>>(const T&, int)>& mapfn);
    template <typename U>
        bool isArray(const std::variant<U, std::vector<U>>& value);
    template <typename T>
        void addRange(std::vector<T>& to, const std::vector<T>& from, int start = 0, int end = std::string::npos);
    template <typename T>
        void append(std::vector<T>& to, const std::optional<T>& value);
    template <typename U>
        const std::vector<U>& emptyArray();

    int last (std::vector<int> array);
}

#endif //CORE_H
