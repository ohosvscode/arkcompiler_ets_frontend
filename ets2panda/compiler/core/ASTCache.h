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
#include "parser/program/program.h"
#include "mem/arena_allocator.h"

#include <unordered_map>

namespace ark::es2panda {

#define AST_CACHE_VER_1

class ASTCache {
public:
#if defined(AST_CACHE_VER_1)
    ASTCache([[maybe_unused]] size_t arenaSize = DEFAULT_ARENA_SIZE, [[maybe_unused]] size_t memoryLimit = UNLIMITED) {}

#elif defined(AST_CACHE_VER_2)
    ASTCache(size_t arenaSize = DEFAULT_ARENA_SIZE, size_t memoryLimit = UNLIMITED)
        : permanent_ {arenaSize, UNLIMITED}, limited_ {arenaSize, memoryLimit}
    {
        ASSERT(helpers::math::IsPowerOfTwo(arenaSize));
        ASSERT(arenaSize == AlignUp(arenaSize, PANDA_POOL_ALIGNMENT_IN_BYTES));
    }

    ir::BlockStatement *LookupPermanent(util::StringView key);
    ir::BlockStatement *LookupLimited(util::StringView key);
    void Erase(util::StringView key);
    void Optimize();
#endif

    void StorePermanent(parser::ProgramState state, util::StringView key, ir::BlockStatement *ast,
                        ir::CloneFlags options = ir::CloneFlags::NO_OPTS);
    void StoreLimited(parser::ProgramState state, util::StringView key, ir::BlockStatement *ast,
                      ir::CloneFlags options = ir::CloneFlags::NO_OPTS);
    ir::BlockStatement *Lookup(parser::ProgramState state, util::StringView key);

    static constexpr size_t UNLIMITED = std::numeric_limits<size_t>::max();

private:
#if defined(AST_CACHE_VER_1)

    void Store(ArenaAllocator &allocator, std::map<util::StringView, ir::BlockStatement *> &map, util::StringView key,
               ir::BlockStatement *ast, ir::CloneFlags options);
    ir::BlockStatement *Lookup(std::map<util::StringView, ir::BlockStatement *> &map, util::StringView key);

    struct CacheStorage {
        std::map<util::StringView, ir::BlockStatement *> map;
        ArenaAllocator permanent {SpaceType::SPACE_TYPE_COMPILER};
        ArenaAllocator limited {SpaceType::SPACE_TYPE_COMPILER};
    };

    std::array<CacheStorage, parser::ProgramState::TOTAL> storage_;

#elif defined(AST_CACHE_VER_2)
    // AST cache constists of two storages: permanent and limited.
    // Each storage is based on double linked list and a map over list items.
    // List is used for fast modification of cache storage: append (at the end) and remove;
    // and stores AST in order from least recently accessed (head) to most recently accessed (tail).
    // Map is used for fast access to cached items by key.

    struct Entry {
        std::unique_ptr<ArenaAllocator> allocator {};
        ir::BlockStatement *ast {nullptr};
        util::StringView key {};
        size_t size {0};
    };

    template <typename T>
    class DoubleLinkedList {
    public:
        struct Item {
            T *data {nullptr};
            Item *next {nullptr};
            Item *prev {nullptr};
        };

        Item *Head()
        {
            return head_;
        }

        Item *Tail()
        {
            return tail_;
        }

        Item *EmplaceBack(T *data, ArenaAllocator *allocator);
        void Append(Item *item);
        void Erase(Item *item);

        bool Empty()
        {
            return head_ == nullptr;
        };

    private:
        Item *head_ {nullptr};
        Item *tail_ {nullptr};
    };

    struct CacheStorage {
        CacheStorage(size_t size, size_t limit) : arenaSize {size}, memoryLimit {limit} {}

        std::unordered_map<util::StringView, DoubleLinkedList<Entry>::Item *> map;
        DoubleLinkedList<Entry> list;
        size_t arenaSize;
        size_t memoryLimit;
        size_t memoryAllocated {0};
    };

    void Store(CacheStorage &storage, util::StringView key, ir::BlockStatement *ast,
               ir::CloneFlags options = ir::CloneFlags::NO_OPTS);
    ir::BlockStatement *Lookup(CacheStorage &storage, util::StringView key);
    bool Erase(CacheStorage &storage, util::StringView key);

    CacheStorage permanent_;
    CacheStorage limited_;
#endif
};

}  // namespace ark::es2panda

#endif
