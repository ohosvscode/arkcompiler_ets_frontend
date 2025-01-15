#ifndef DEBUG_H
#define DEBUG_H

#include <stdexcept>
#include <string>

namespace panda::es2panda::lsp {
    inline void fail(const std::string& message = "Debug Failure"){
        throw std::runtime_error(message);
    }

    template<typename T>
    void assertIsDefined(T* value, const std::string& message = "Value is undefined or null"){
        if (value == nullptr)
            fail(message);
    }
} // namespace panda::es2panda::lsp

#endif DEBUG_H