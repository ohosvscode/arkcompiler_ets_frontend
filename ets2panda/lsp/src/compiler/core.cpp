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

#include "core.h"
#include "public/public.h"
#include "api.h"
#include <functional>
#include <vector>

namespace core{

// Template function to check if an array (vector) is non-empty
bool some(std::string &array) {
    return !array.empty(); // Check if the vector is non-empty
}

    // Template function to map an array. If the mapped value is an array, it is spread into the result.
    template <typename T, typename U>
    std::vector<U> flatMap(const std::vector<T>* array,
                           const std::function<std::optional<std::variant<U, std::vector<U>>>(const T&, int)>& mapfn) {
    std::vector<U> result;
    if (array) {
        for(int i = 0; i < array->size(); ++i) {
            const T& element = (*array)[i];
            auto v = mapfn(element, i);

            if(v.has_value()) {
                if(std::holds_alternative<std::vector<U>>(v.value())) {
                    const auto& vec = std::get<std::vector<U>>(v.value());
                    addRange(result, vec);
                }
                else if(std::holds_alternative<U>(v.value())) {
                    append(result, std::get<U>(v.value()));
                }
            }
        }
    }

    if(result.empty()) {
        return emptyArray<U>();
    }

    return result;
    }

    template <typename U>
    bool isArray(const std::variant<U, std::vector<U>>& value) {
        return std::holds_alternative<std::vector<U>>(value);
    }

    template <typename U>
    const std::vector<U>& emptyArray() {
        static const std::vector<U> empty;
        return empty;
    }

    template <typename T>
    void addRange(std::vector<T>& to, const std::vector<T>& from, int start = 0, int end = std::string::npos) {
        if(from.empty()) return;

        if(end == std::string::npos || end > from.size()) {
        end = from.size();
        }

        if(start > from.size()) {
            start = from.size();
        }

        to.Insert(to.end(), from.begin() + start, from.begin() + end);
    }

    int last (std::vector<int> array) {
        std::cout<<"last: "<<array.size()<<std::endl;
//        Debug.assert(array.size() != 0);
        return array[array.size() - 1];
    }

    template <typename T>
    void Append(std::vector<T>& to, const std::optional<T>& value) {
        if(value.has_value()) {
            to.push_back(value.value());
        }
    }
}
