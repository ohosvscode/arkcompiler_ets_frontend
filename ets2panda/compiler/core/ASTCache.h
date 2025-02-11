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

#ifndef ES2PANDA_PARSER_AST_CACHE_H
#define ES2PANDA_PARSER_AST_CACHE_H

#include "ir/statements/blockStatement.h"

namespace ark::es2panda {

class ASTCache {
public:
    void Store(util::StringView key, ir::BlockStatement *ast);
    ir::BlockStatement *Lookup(util::StringView key);

private:
    std::map<util::StringView, ir::BlockStatement *> map_;
    ArenaAllocator allocator_ {SpaceType::SPACE_TYPE_COMPILER};
};

}  // namespace ark::es2panda

#endif
