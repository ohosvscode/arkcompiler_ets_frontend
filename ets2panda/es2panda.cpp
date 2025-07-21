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

#include "compiler/core/compilerImpl.h"
#include "generated/diagnostic.h"
#include "public/public.h"
#include "util/diagnostic.h"
#include "util/generateBin.h"

#include "es2panda.h"
#include <cstring>
#include <chrono>
#include <iostream>

namespace ark::es2panda {
constexpr size_t DEFAULT_THREAD_COUNT = 2;

namespace util {
class Options;
}  // namespace util

template <class T>
T DirName(T const &path, T const &delims = ark::os::file::File::GetPathDelim())
{
    std::size_t pos = path.find_last_of(delims);
    if (pos == std::string::npos) {
        return "./";
    }

    if (pos == 0) {
        return delims;
    }

    std::string_view dirPath = path.substr(0, pos);
    if (dirPath.compare(".") == 0 || dirPath.compare("..") == 0) {
        return path.substr(0, pos + 1);
    }

    return path.substr(0, pos);
}

SourceFile::SourceFile(std::string_view fn, std::string_view s) : filePath(fn), fileFolder(DirName(fn)), source(s) {}

SourceFile::SourceFile(std::string_view fn, std::string_view s, bool m)
    : filePath(fn), fileFolder(DirName(fn)), source(s), isModule(m)
{
}
SourceFile::SourceFile(std::string_view fn, std::string_view s, bool m, std::string_view d)
    : filePath(fn), fileFolder(DirName(fn)), source(s), isModule(m), dest(d)
{
}

SourceFile::SourceFile(std::string_view fn, std::string_view s, std::string_view rp, bool m, bool d)
    : filePath(fn),
      fileFolder(DirName(fn)),
      source(s),
      resolvedPath(DirName(rp)),
      isModule(m),
      isDeclForDynamicStaticInterop(d)
{
}

Compiler::Compiler(ScriptExtension ext) : Compiler(ext, DEFAULT_THREAD_COUNT, {}) {}

Compiler::Compiler(ScriptExtension ext, size_t threadCount) : Compiler(ext, threadCount, {}) {}

Compiler::Compiler(ScriptExtension ext, size_t threadCount, std::vector<util::Plugin> &&plugins)
    : plugins_(std::move(plugins)), compiler_(new compiler::CompilerImpl(threadCount, &plugins_)), ext_(ext)
{
    // 启动后台内存预分配线程（非阻塞）
    StartBackgroundMemoryPreallocation();
}

Compiler::~Compiler()
{
    // 后台预分配线程已经detach，会自动清理，不需要等待
    delete compiler_;
}

pandasm::Program *Compiler::Compile(const SourceFile &input, const util::Options &options,
                                    util::DiagnosticEngine &diagnosticEngine, uint32_t parseStatus)
{
    public_lib::Context context;
    ThreadSafeArenaAllocator allocator(SpaceType::SPACE_TYPE_COMPILER, nullptr, true);
    context.allocator = &allocator;
    context.compilingState = public_lib::CompilingState::SINGLE_COMPILING;

    try {
        return compiler_->Compile(compiler::CompilationUnit {input, options, parseStatus, ext_, diagnosticEngine},
                                  &context);
    } catch (const util::ThrowableDiagnostic &e) {
        error_ = e;
        return nullptr;
    }
}

unsigned int Compiler::CompileM(std::vector<SourceFile> &inputs, util::Options &options,
                                util::DiagnosticEngine &diagnosticEngine, std::vector<pandasm::Program *> &result)
{
    public_lib::Context context;
    context.transitionMemory =
        new public_lib::TransitionMemory(new ThreadSafeArenaAllocator(SpaceType::SPACE_TYPE_COMPILER, nullptr, true));
    context.allocator = context.transitionMemory->PermanentAllocator();

    context.compilingState = public_lib::CompilingState::MULTI_COMPILING_INIT;
    unsigned int overallRes = 0;
    for (auto &input : inputs) {
        try {
            options.SetOutput(std::string(input.dest));
            LOG_IF(options.IsListFiles(), INFO, ES2PANDA)
                << "> es2panda: compiling from '" << input.filePath << "' to '" << input.dest << "'";
            auto program =
                compiler_->Compile(compiler::CompilationUnit {input, options, 0, ext_, diagnosticEngine}, &context);
            result.push_back(program);
        } catch (const util::ThrowableDiagnostic &err) {
            overallRes |= 1U;
            diagnosticEngine.Log(err);
        }
        context.compilingState = public_lib::CompilingState::MULTI_COMPILING_FOLLOW;
    }
    delete context.transitionMemory;
    return overallRes;
}

std::string Compiler::GetPhasesList() const
{
    return compiler::CompilerImpl::GetPhasesList(ext_);
}

void Compiler::DumpAsm(const pandasm::Program *prog)
{
    compiler::CompilerImpl::DumpAsm(prog);
}

void Compiler::StartBackgroundMemoryPreallocation()
{
    // 避免重复启动
    if (preallocationStarted_.exchange(true)) {
        return;
    }

    // 创建后台预分配线程
    backgroundPreallocationThread_ = std::make_unique<std::thread>([]() {
        std::cout << "[Compiler] Starting background memory preallocation..." << std::endl;

        // 创建 ArenaAllocator，使用编译器空间类型
        ThreadSafeArenaAllocator allocator(SpaceType::SPACE_TYPE_COMPILER, nullptr, true);

        // 预分配 2GB 内存
        const size_t memorySize = 2ULL * 1024 * 1024 * 1024;  // 2GB
        void* memory = allocator.Alloc(memorySize);

        if (memory != nullptr) {
            // 访问内存以确保页面被映射
            std::memset(memory, 0, memorySize);

            // 等待一段时间让页面稳定
           //std::this_thread::sleep_for(std::chrono::milliseconds(100));

            // 释放内存
            allocator.Resize(0);

            std::cout << "[Compiler] Background memory preallocation completed successfully" << std::endl;
        } else {
            std::cout << "[Compiler] Background memory preallocation failed" << std::endl;
        }

        std::cout << "[Compiler] Background memory preallocation thread finished" << std::endl;
    });

    // 将线程设置为分离状态，这样主线程不需要等待
    backgroundPreallocationThread_->detach();

    std::cout << "[Compiler] Background memory preallocation thread started (non-blocking)" << std::endl;
}

// When compiling multi thread, this is need by each thread indenpengdentlt
thread_local util::DiagnosticEngine *g_diagnosticEngine = nullptr;
}  // namespace ark::es2panda
