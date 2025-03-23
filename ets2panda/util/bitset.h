/**
 * Copyright (c) 2021-2025 Huawei Device Co., Ltd.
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

#ifndef ES2PANDA_UTIL_INCLUDE_BITSET_H
#define ES2PANDA_UTIL_INCLUDE_BITSET_H

#include "util/es2pandaMacros.h"

#include <cstddef>
#include <cstdint>

namespace ark::es2panda::util {
class BitSet {
public:
    explicit BitSet(size_t size);
    NO_COPY_SEMANTIC(BitSet);
    DEFAULT_MOVE_SEMANTIC(BitSet);
    ~BitSet();

    void Clear(bool value) ;
    void Set(size_t pos) ;
    void Set(size_t pos, bool value) ;
    bool Test(size_t pos) const ;
    bool Any(bool value) const ;
    bool All(bool value) const ;

private:
    static const size_t SHIFT_OFFSET = 3;
    static const size_t SHIFT_MASK = (1U << SHIFT_OFFSET) - 1;
    size_t DataSize() const ;

    uint8_t *data_;
    size_t size_;
};
}  // namespace ark::es2panda::util

#endif
