/*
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

#ifndef ES2PANDA_COMPILER_CORE_GENEXTRECORDQUEUE_H
#define ES2PANDA_COMPILER_CORE_GENEXTRECORDQUEUE_H

#include "util/workerQueue.h"
#include "ETSemitter.h"

namespace ark::es2panda::compiler {
class GenExtRecordJob : public ark::es2panda::util::WorkerJob {
public:
    explicit GenExtRecordJob(ETSEmitter *emitter, varbinder::RecordTable *recordTable, const parser::Program *extProg)
        : emitter_(emitter), recordTable_(recordTable), extProg_(extProg)
    {
    }
    NO_COPY_SEMANTIC(GenExtRecordJob);
    NO_MOVE_SEMANTIC(GenExtRecordJob);

    void Run() override;

    ETSEmitter *emitter_;
    varbinder::RecordTable *recordTable_;
    const parser::Program *extProg_;
};

class GenExtRecordQueue : public ark::es2panda::util::WorkerQueue {
public:
    explicit GenExtRecordQueue(size_t threadCount, const public_lib::Context *context)
        : util::WorkerQueue(threadCount), context_(context)
    {
    }
    void Schedule() override;

private:
    const public_lib::Context *context_;
};
}  // namespace ark::es2panda::compiler
#endif
