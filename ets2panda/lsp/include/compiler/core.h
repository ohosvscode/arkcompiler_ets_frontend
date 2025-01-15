//
// Created by y00841964 on 12/29/2024.
//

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
