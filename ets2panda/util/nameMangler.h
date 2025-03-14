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

#ifndef NAMEMANGLER_H
#define NAMEMANGLER_H

#include <string>
#include "ustring.h"

namespace ark::es2panda::util {
class NameMangler {
public:
    enum LangFeatureType {
        ANNOTATION,
        ASYNC,
        ENUM,
        GET,
        LIT_ARRAY,
        LOCAL_CLASS,
        PARTIAL,
        PROPERTY,
        SET,
    };

    std::string CreateMangledNameByTypeAndName(LangFeatureType type, const util::StringView &nodeName);
    std::string CreateMangledNameForArrayType(const util::StringView &baseName, const util::StringView &classPropName);
    std::string CreateMangledNameForLambdaInvoke();
    std::string CreateMangledNameForLambdaObject(const util::StringView &lambdaInvokeName);
    std::string CreateMangledNameForLiteralArrayProperty(const util::StringView &baseName,
                                                         const util::StringView &fieldName);
    std::string CreateMangledNameForModuleInit();
    std::string CreateMangledNameForUnionProperty(const util::StringView &propTypeName,
                                                  const util::StringView &propName);

private:
    // Note (oeotvos) These might actually need to be made static. I tried that, but bugs happened, I suspect, because
    // of the static modifier, but I am not sure.
    int lambdaInvokeCounter = 0;
    int localClassCounter = 0;
};
}  // namespace ark::es2panda::util

#endif  // NAMEMANGLER_H
