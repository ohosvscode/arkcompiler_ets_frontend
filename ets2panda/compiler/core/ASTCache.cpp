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

#define ENABLE_CACHE 1

#if defined(AST_CACHE_VER_1)

void ASTCache::Store(ArenaAllocator &allocator, std::map<util::StringView, ir::BlockStatement *> &map,
                     util::StringView key, ir::BlockStatement *ast, ir::CloneFlags options)
{
    util::PerfRecord {"ASTCache::Store"};
#if ENABLE_CACHE
    ASSERT(ast->IsETSModule());
    // auto size = allocator.GetAllocatedSize();

    auto clone = ast->DeepClone(&allocator, nullptr, options)->AsETSModule();
    map[util::UString {key, &allocator}.View()] = clone;

    // std::cout << "Clone: " << allocator.GetAllocatedSize() - size << " | " << key << std::endl;

#else
    (void)allocator;
    (void)key;
    (void)ast;
    (void)options;
#endif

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
}

ir::BlockStatement *ASTCache::Lookup(std::map<util::StringView, ir::BlockStatement *> &map, util::StringView key)
{
    util::PerfRecord {"ASTCache::Lookup"};
#if ENABLE_CACHE
    auto found = map.find(key);
    return found != map.end() ? found->second : nullptr;
#else
    (void)key;
    return nullptr;
#endif
}

void ASTCache::StorePermanent(parser::ProgramState state, util::StringView key, ir::BlockStatement *ast,
                              ir::CloneFlags options)
{
    Store(storage_[state].permanent, storage_[state].map, key, ast, options);
}

void ASTCache::StoreLimited(parser::ProgramState state, util::StringView key, ir::BlockStatement *ast,
                            ir::CloneFlags options)
{
    Store(storage_[state].limited, storage_[state].map, key, ast, options);
}

ir::BlockStatement *ASTCache::Lookup(parser::ProgramState state, util::StringView key)
{
    return Lookup(storage_[state].map, key);
}

#elif defined(AST_CACHE_VER_2)

void ASTCache::Store(CacheStorage &storage, util::StringView key, ir::BlockStatement *ast, ir::CloneFlags options)
{
    util::PerfRecord {"ASTCache::Store"};

#if ENABLE_CACHE
    ASSERT(ast->IsETSModule());

    auto allocator =
        std::make_unique<ArenaAllocator>(SpaceType::SPACE_TYPE_COMPILER, nullptr, false, storage.arenaSize);
    auto entry = allocator->New<Entry>();
    entry->allocator = std::move(allocator);
    entry->key = util::UString {key, entry->allocator.get()}.View();

    // clang-format off
    entry->ast = ast->DeepClone(entry->allocator.get(), nullptr,
                                options |
                                ir::CloneFlags::SKIP_FUNCTION_BODIES |
                                ir::CloneFlags::SINGLE_MODULE_ONLY |
                                ir::CloneFlags::RESET_CHECKED_FLAGS |

                                // ir::CloneFlags::SKIP_SCOPES |
                                // ir::CloneFlags::SKIP_SCOPE_NODES |
                                ir::CloneFlags::SKIP_SCOPE_NODE_INTERNALS |
                                // ir::CloneFlags::SKIP_SCOPE_PARENTS |
                                ir::CloneFlags::SKIP_SCOPE_DECLS |
                                ir::CloneFlags::SKIP_SCOPE_BINDING_VARIABLES |
                                ir::CloneFlags::SKIP_GLOBAL_SCOPE_FOREING_BINDINGS |

                                // ir::CloneFlags::SKIP_DECLS |
                                ir::CloneFlags::SKIP_DECL_NODES |

                                // ir::CloneFlags::SKIP_VARIABLES |
                                // ir::CloneFlags::SKIP_VARIABLE_DECLS |
                                // ir::CloneFlags::SKIP_VARIABLE_SCOPES |
                                // ir::CloneFlags::SKIP_VARIABLE_TYPES |

                                // ir::CloneFlags::SKIP_TYPES |
                                // ir::CloneFlags::SKIP_OBJECT_TYPE_SUPER_TYPES |
                                // ir::CloneFlags::SKIP_OBJECT_TYPE_BASE_TYPES |
                                // ir::CloneFlags::SKIP_OBJECT_TYPE_ENCLOSING_TYPES |
                                ir::CloneFlags::SKIP_OBJECT_TYPE_DECL_NODES |
                                // ir::CloneFlags::SKIP_OBJECT_TYPE_INTREFACES |
                                // ir::CloneFlags::SKIP_OBJECT_TYPE_REEXPORTS |
                                // ir::CloneFlags::SKIP_OBJECT_TYPE_TYPE_ARGUMENTS |
                                // ir::CloneFlags::SKIP_OBJECT_TYPE_REEXPORT_ALIASES |
                                ir::CloneFlags::SKIP_OBJECT_TYPE_INSTANTIATION_MAPS |
                                // ir::CloneFlags::SKIP_OBJECT_TYPE_EFFECTIVE_SUBSTITUTIONS |
                                // ir::CloneFlags::SKIP_OBJECT_TYPE_CONSTRUCT_SIGNATURES |
                                // ir::CloneFlags::SKIP_OBJECT_TYPE_CALL_SIGNATURES |
                                // ir::CloneFlags::SKIP_OBJECT_TYPE_INDEX_INFOS |
                                ir::CloneFlags::SKIP_SKIP_OBJECT_TYPE_PROPERTY_VARIABLES |
                                ir::CloneFlags::NO_OPTS)
                     ->AsETSModule();
    // clang-format on

    // Store cached entries at the end of list as most recent
    auto item = storage.list.EmplaceBack(entry, entry->allocator.get());
    storage.map[entry->key] = item;

    entry->size = AlignUp(entry->allocator->GetAllocatedSize(), storage.arenaSize);
    storage.memoryAllocated += entry->size;

    std::cout << "Clone: " << entry->size << " | " << entry->key << std::endl;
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
        out << ir::AstDumper {entry->ast}.Str();
        out.close();
    }
    /*if (!key.StartsWith("/home/huawei/projects/arkcompiler/runtime_core/static_core/plugins/ets/stdlib/std")) {
        std::cout << "diff -B -w " << filenameOriginal << " " << filenameCloned << " &&\\" << std::endl;
    }*/
#endif
#else
    (void)storage;
    (void)key;
    (void)ast;
#endif
}

ir::BlockStatement *ASTCache::Lookup(CacheStorage &storage, util::StringView key)
{
    util::PerfRecord {"ASTCache::Lookup"};
#if ENABLE_CACHE
    auto found = storage.map.find(key);
    if (found != storage.map.end()) {
        auto item = found->second;
        auto entry = item->data;

        // Move recently accessed item to the end of list
        storage.list.Erase(item);
        storage.list.Append(item);

        return entry->ast;
    }
    return nullptr;
#else
    (void)storage;
    (void)key;
    return nullptr;
#endif
}

ir::BlockStatement *ASTCache::LookupPermanent(util::StringView key)
{
    return Lookup(permanent_, key);
}

ir::BlockStatement *ASTCache::LookupLimited(util::StringView key)
{
    return Lookup(limited_, key);
}

ir::BlockStatement *ASTCache::Lookup(util::StringView key)
{
    if (auto ast = LookupLimited(key); ast != nullptr) {
        return ast;
    }

    return LookupPermanent(key);
}

bool ASTCache::Erase(CacheStorage &storage, util::StringView key)
{
    util::PerfRecord {"ASTCache::Erase"};

    auto found = storage.map.find(key);
    if (found != storage.map.end()) {
        auto item = found->second;
        auto entry = item->data;

        ASSERT(storage.memoryAllocated >= entry->size);
        storage.memoryAllocated -= entry->size;

        storage.list.Erase(item);
        storage.map.erase(found);
        entry->allocator.reset();
        return true;
    }
    return false;
}

void ASTCache::Erase(util::StringView key)
{
    if (!Erase(limited_, key)) {
        Erase(permanent_, key);
    }
}

void ASTCache::Optimize()
{
    util::PerfRecord {"ASTCache::Optimize"};

    // Remove old entries from the beginning of limited storage list if allocated memory exceeds limit
    while (limited_.memoryAllocated > limited_.memoryLimit && limited_.list.Head() != nullptr) {
        auto entry = limited_.list.Head()->data;
        ASSERT(entry != nullptr);
        auto &key = entry->key;
        if (!Erase(limited_, key)) {
            UNREACHABLE();
        }
    }
}

template <typename T>
typename ASTCache::DoubleLinkedList<T>::Item *ASTCache::DoubleLinkedList<T>::EmplaceBack(T *data,
                                                                                         ArenaAllocator *allocator)
{
    auto item = allocator->New<DoubleLinkedList<T>::Item>();
    item->data = data;
    Append(item);
    return item;
}

template <typename T>
void ASTCache::DoubleLinkedList<T>::Append(typename ASTCache::DoubleLinkedList<T>::Item *item)
{
    item->next = nullptr;
    item->prev = nullptr;

    if (Empty()) {
        head_ = item;
        tail_ = item;
    } else {
        tail_->next = item;
        item->prev = tail_;
        tail_ = item;
    }
}

template <typename T>
void ASTCache::DoubleLinkedList<T>::Erase(typename ASTCache::DoubleLinkedList<T>::Item *item)
{
    ASSERT(!Empty());

    if (item == head_ && item == tail_) {
        // Item is the only element in list
        head_ = nullptr;
        tail_ = nullptr;
    } else if (item == head_) {
        head_ = head_->next;
        if (head_ != nullptr) {
            head_->prev = nullptr;
        }
    } else if (item == tail_) {
        tail_ = tail_->prev;
        if (tail_ != nullptr) {
            tail_->next = nullptr;
        }
    } else {
        // Item is not a head or tail element of list
        auto prev = item->prev;
        auto next = item->next;

        ASSERT(prev != nullptr && next != nullptr);
        prev->next = next;
        next->prev = prev;
    }

    item->next = nullptr;
    item->prev = nullptr;
}
#endif
}  // namespace ark::es2panda
