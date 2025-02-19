/*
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

#ifndef __NATIVE_INCLUDE_BRIDGE_COMMON_H__
#define __NATIVE_INCLUDE_BRIDGE_COMMON_H__

#include <string>
#include <vector>

#include "common-interop.h"
#include "es2panda_lib.h"

typedef KStringPtr KString;
typedef es2panda_Declaration es2panda_Decl;

namespace Es2panda::Bridge {

// class StringArray

es2panda_Impl *GetImpl();

inline KString& MakeStringObject(KString& str)
{
    return str;
}

class StringArrayObject {
public:
    inline static StringArrayObject Make(KStringArray array)
    {
        return StringArrayObject(makeStringVector(array));
    }

    inline size_t size() const
    {
        return dataArray.size();
    }

    inline char** data()
    {
        return dataArray.data();
    }                                                                                                                                                                                                                                                                                                                                                                                                          
 
    inline char* const* data() const
    {
        return dataArray.data();
    }

private:
    inline StringArrayObject(std::vector<KString>&& array) : stringArray(std::move(array))
    {
        for (auto& item : stringArray) {
            dataArray.push_back(item.data());
        }
    }

    std::vector<KString> stringArray;
    std::vector<char*>  dataArray;

    StringArrayObject(const StringArrayObject&) = delete;
    StringArrayObject operator=(const StringArrayObject&) = delete;
};

inline StringArrayObject MakeArrayObject(KStringArray array)
{
    return StringArrayObject::Make(array);
}

template <typename T>
KNativePointer MakeResult(const T* ptr)
{
    return reinterpret_cast<KNativePointer>(reinterpret_cast<uintptr_t>(ptr));
}

inline KNativePointer MakeResult(const char* str)
{
    auto stringPtr = new std::string(str);
    return MakeResult(stringPtr);
}

template <typename T>
inline KNativePointer MakeResult(T** array, size_t size)
{
    auto result = new std::vector<void*>();
    for (size_t i = 0; i < size; ++i) {
        result->emplace_back(array[i]);
    }
    return MakeResult(result);
}

template <typename T>
inline KNativePointer MakeResult(const T** array, size_t size)
{
    auto result = new std::vector<void*>();
    for (size_t i = 0; i < size; ++i) {
        result->emplace_back(const_cast<T*>(array[i]));
    }
    return MakeResult(result);
}

inline KNativePointer MakeResult(const char** array, size_t size)
{
    auto result = new std::vector<void*>();
    for (size_t i = 0; i < size; ++i) {
        result->emplace_back(new std::string(array[i]));
    }
    return MakeResult(result);
}

} // namespace Es2panda::Bridge

#endif // __NATIVE_INCLUDE_BRIDGE_COMMON_H__
