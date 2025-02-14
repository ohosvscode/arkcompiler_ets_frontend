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

#include "ASTCache.h"

#include "ir/astDump.h"
#include "ir/ets/etsModule.h"
#include "util/perf.h"
#include "util/ustring.h"

namespace ark::es2panda {

void ASTCache::Store(util::StringView key, ir::BlockStatement *ast)
{
    util::PerfRecord {"ASTCache::Store"};
    ASSERT(ast->IsETSModule());
    auto clone = ast->DeepClone(&allocator_, nullptr,
                                /*ir::CloneFlags::SKIP_FUNCTION_BODIES | ir::CloneFlags::RESET_CHECKED_FLAGS |
                                    ir::CloneFlags::SKIP_SUPER_TYPES |*/
                                ir::CloneFlags::NO_OPTS)
                     ->AsETSModule();
    map_[util::UString {key, &allocator_}.View()] = clone;

#if 0
    auto filenameOriginal = (std::string)key + ".original-ast.txt";
    {
        std::ofstream out(filenameOriginal);
        out << ir::AstDumper {ast}.Str();
        out.close();
    }
    auto filenameCloned = (std::string)key + ".cloned-ast.txt";
    {
        std::ofstream out(filenameCloned);
        out << ir::AstDumper {clone}.Str();
        out.close();
    }
    /*if (!key.StartsWith("/home/huawei/projects/arkcompiler/runtime_core/static_core/plugins/ets/stdlib/std"))*/ {
        std::cout << "diff -B -w " << filenameOriginal << " " << filenameCloned << " &&\\" << std::endl;
    }
#endif

#if 0
    std::cout << "AST cache size: " << map_.size() << std::endl;
    for (auto &item : map_)
    {
        auto &k = item.first;
        auto a = item.second;
        std::cout << "Key: " << k.Utf8() << " key bytes: " << (void *)k.Bytes() << " AST: " << a << std::endl;
    }
#endif
}

ir::BlockStatement *ASTCache::Lookup(util::StringView key)
{
    util::PerfRecord {"ASTCache::Lookup"};
#if 1
    auto found = map_.find(key);
    return found != map_.end() ? found->second : nullptr;
#else
    (void)key;
    return nullptr;
#endif
}
}  // namespace ark::es2panda
