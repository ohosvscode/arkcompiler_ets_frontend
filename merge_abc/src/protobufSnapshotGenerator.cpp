/**
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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

#include "assemblyProgramProto.h"
#include "assembly-program.h"
#include "protobufSnapshotGenerator.h"
#include "util/helpers.h"

namespace panda::proto {
void ProtobufSnapshotGenerator::GenerateSnapshot(const panda::pandasm::Program &program, const std::string &outputName)
{
    protoPanda::Program protoProgram;

    Program::Serialize(program, protoProgram);
    ProtobufSnapshotGenerator::SerializeToProtoPath<protoPanda::Program>(protoProgram, outputName);
}

void ProtobufSnapshotGenerator::GenerateProgram(const std::string &inputName, panda::pandasm::Program &prog,
                                                panda::ArenaAllocator *allocator)
{
    std::fstream input = panda::es2panda::util::Helpers::FileStream<std::fstream>(
        panda::os::file::File::GetExtendedFilePath(inputName),
        std::ios::in | std::ios::binary);
    if (!input) {
        std::cerr << "Failed to open: " << inputName << std::endl;
        return;
    }
    protoPanda::Program proto_program;
    if (!proto_program.ParseFromIstream(&input)) {
        std::cerr << "Failed to parse: " << inputName << std::endl;
        return;
    }
    Program::Deserialize(proto_program, prog, allocator);
}

std::shared_ptr<panda::es2panda::util::ProgramCache> ProtobufSnapshotGenerator::GetCacheContext(
    const std::string &cacheFilePath, panda::ArenaAllocator *allocator)
{
    std::fstream input = panda::es2panda::util::Helpers::FileStream<std::fstream>(
        panda::os::file::File::GetExtendedFilePath(cacheFilePath),
        std::ios::in | std::ios::binary);
    if (!input) {
        return nullptr;
    }

    protoPanda::ProgramCache protoCache;
    if (!protoCache.ParseFromIstream(&input)) {
        std::cerr << "Failed to parse cache file: " << cacheFilePath << std::endl;
        return nullptr;
    }

    auto *program = new panda::pandasm::Program();
    CHECK_NOT_NULL(program);
    Program::Deserialize(protoCache.program(), *program, allocator);
    uint32_t hashCode = protoCache.hashcode();
    auto programCache = std::make_shared<panda::es2panda::util::ProgramCache>(hashCode, std::move(*program));
    delete program;
    program = nullptr;

    return programCache;
}

void ProtobufSnapshotGenerator::UpdateCacheFile(const std::shared_ptr<panda::es2panda::util::ProgramCache> programCache,
    const std::string &cacheFilePath)
{
    protoPanda::ProgramCache protoCache;
    protoCache.set_hashcode(programCache->hashCode);
    auto *protoProgram = protoCache.mutable_program();
    Program::Serialize(programCache->program, *protoProgram);
    ProtobufSnapshotGenerator::SerializeToProtoPath<protoPanda::ProgramCache>(protoCache, cacheFilePath);
}

std::shared_ptr<panda::es2panda::util::AbcProgramsCache> ProtobufSnapshotGenerator::GetAbcInputCacheContext(
    const std::string &cacheFilePath, panda::ArenaAllocator *allocator)
{
    std::fstream input = panda::es2panda::util::Helpers::FileStream<std::fstream>(
        panda::os::file::File::GetExtendedFilePath(cacheFilePath),
        std::ios::in | std::ios::binary);
    if (!input) {
        return nullptr;
    }

    protoPanda::AbcProtoProgramsCache abcProtoCache;
    if (!abcProtoCache.ParseFromIstream(&input)) {
        std::cerr << "Failed to parse cache file: " << cacheFilePath << std::endl;
        return nullptr;
    }

    std::map<std::string, std::shared_ptr<panda::es2panda::util::ProgramCache>> abcProgsInfo {};
    for (const auto &item : abcProtoCache.abcprotoprogramsmap()) {
        auto *program = new panda::pandasm::Program();
        auto &protoName = item.name();
        auto &protoProgram = item.program();
        Program::Deserialize(protoProgram, *program, allocator);
        auto programCache = std::make_shared<panda::es2panda::util::ProgramCache>(std::move(*program));
        abcProgsInfo.emplace(protoName, programCache);
        delete program;
        program = nullptr;
    }

    uint32_t hashCode = abcProtoCache.hashcode();
    auto abcProgarmsCache = std::make_shared<panda::es2panda::util::AbcProgramsCache>(hashCode, abcProgsInfo);

    return abcProgarmsCache;
}

void ProtobufSnapshotGenerator::UpdateAbcCacheFile(
    std::shared_ptr<panda::es2panda::util::AbcProgramsCache> abcProgramsCache,
    const std::string &cacheFilePath)
{
    protoPanda::AbcProtoProgramsCache abcProtoCache;
    abcProtoCache.set_hashcode(abcProgramsCache->hashCode);

    for (const auto &pair : abcProgramsCache->programsCache) {
        auto *abcProtoProgramItem = abcProtoCache.add_abcprotoprogramsmap();
        abcProtoProgramItem->set_name(pair.first);
        auto *protoProgram = abcProtoProgramItem->mutable_program();
        Program::Serialize(pair.second->program, *protoProgram);
    }
    ProtobufSnapshotGenerator::SerializeToProtoPath<protoPanda::AbcProtoProgramsCache>(abcProtoCache, cacheFilePath);
}

} // panda::proto
