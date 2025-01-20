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

#include "../include/scanner.h"
#include "../include/global_constants.h"

namespace ark::es2panda::lsp {
    bool lookupInUnicodeMap(int code, const std::vector<int> &map) {
    // Bail out quickly if it couldn't possibly be in the map.
    if (code < map[0]) {
        return false;
    }

    // Perform binary search in one of the Unicode range maps
    size_t lo = 0;
    size_t hi = map.size();
    int mid = 0;

    while (lo + 1 < hi) {
        mid = lo + (hi - lo) / 2;
        // mid has to be even to catch a range's beginning
        mid -= mid % 2;
        if (map[mid] <= code && code <= map[mid + 1]) {
            return true;
        }

        if (code < map[mid]) {
            hi = mid;
        }

        else {
            lo = mid + 2;
        }
    }

    return false;
}

bool isUnicodeIdentifierStart(int code, ScriptTarget languageVersion) {
    if (languageVersion >= ScriptTarget::ES2015) {
        return lookupInUnicodeMap(code, unicodeESNextIdentifierStart);
    }
    if (languageVersion == ScriptTarget::ES5) {
        return lookupInUnicodeMap(code, unicodeES5IdentifierStart);
    }
    return lookupInUnicodeMap(code, unicodeES3IdentifierStart);
}

}  // namespace ark::es2panda::lsp