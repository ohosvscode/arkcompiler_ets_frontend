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

#include "nameMangler.h"

namespace ark::es2panda::util {
std::string NameMangler::CreateMangledNameByTypeAndName(LangFeatureType type, const util::StringView &nodeName)
{
    ASSERT(!nodeName.Empty());

    std::string mangledName = "%%";
    int counter = -1;

    switch (type) {
        case ANNOTATION: {
            mangledName += "-annotation";
            break;
        }
        case ASYNC: {
            mangledName += "-async";
            break;
        }
        case ENUM: {
            mangledName += "-enum";
            break;
        }
        case GET: {
            mangledName += "-get";
            break;
        }
        case LIT_ARRAY: {
            mangledName += "-lit_array";
            break;
        }
        case LOCAL_CLASS: {
            mangledName += "-local_class";
            counter = localClassCounter++;
            break;
        }
        case PARTIAL: {
            mangledName += "-partial";
            break;
        }
        case PROPERTY: {
            mangledName += "-property";
            break;
        }
        case SET: {
            mangledName += "-set";
            break;
        }
        default:
            UNREACHABLE();
    }

    mangledName += "-" + nodeName.Mutf8();

    return (counter != -1) ? mangledName += "-" + std::to_string(counter) : mangledName;
}

std::string NameMangler::CreateMangledNameForArrayType(const util::StringView &baseName,
                                                       const util::StringView &classPropName)
{
    ASSERT(!baseName.Empty() && !classPropName.Empty());

    std::string mangledName = "%%-array_type";

    mangledName += "-" + baseName.Mutf8();
    mangledName += "-" + classPropName.Mutf8();

    return mangledName;
}

std::string NameMangler::CreateMangledNameForLambdaInvoke()
{
    std::string mangledName = "%%-lambda_invoke";

    mangledName += "-" + std::to_string(lambdaInvokeCounter++);

    return mangledName;
}

std::string NameMangler::CreateMangledNameForLambdaObject(const util::StringView &lambdaInvokeName)
{
    ASSERT(!lambdaInvokeName.Empty());

    std::string mangledName = "%%-lambda_obj";
    int splitPos = 2;

    mangledName += lambdaInvokeName.Substr(splitPos, lambdaInvokeName.Length()).Mutf8();

    return mangledName;
}

std::string NameMangler::CreateMangledNameForLiteralArrayProperty(const util::StringView &baseName,
                                                                  const util::StringView &fieldName)
{
    ASSERT(!baseName.Empty() && !fieldName.Empty());

    std::string mangledName = "%%-lit_array_prop";

    mangledName += "-" + baseName.Mutf8();
    mangledName += "-" + fieldName.Mutf8();

    return mangledName;
}

std::string NameMangler::CreateMangledNameForModuleInit()
{
    return "%%_init_%%";
}

std::string NameMangler::CreateMangledNameForUnionProperty(const util::StringView &propTypeName,
                                                           const util::StringView &propName)
{
    ASSERT(!propTypeName.Empty() && !propName.Empty());

    std::string mangledName = "%%-union_prop";

    mangledName += "-" + propTypeName.Mutf8();
    mangledName += "-" + propName.Mutf8();

    std::replace(mangledName.begin(), mangledName.end(), '.', '_');

    return mangledName;
}
}  // namespace ark::es2panda::util
