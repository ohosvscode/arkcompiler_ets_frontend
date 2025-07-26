/*
 * Copyright (c) 2021 - 2025 Huawei Device Co., Ltd.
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

#include "GenExtRecordQueue.h"
#include "util/diagnostic.h"
#include "varbinder/ETSBinder.h"
#include "public/public.h"

namespace ark::es2panda::compiler {

void GenExtRecordJob::Run()
{
    emitter_->GenExternalRecord(recordTable_, extProg_);
}

void GenExtRecordQueue::Schedule()
{
    auto *varbinder = static_cast<varbinder::ETSBinder *>(context_->parserProgram->VarBinder());
    for (auto [extProg, recordTable] : varbinder->GetExternalRecordTable()) {
        if (recordTable == varbinder->GetRecordTable()) {
            continue;

            ETSEmitter *emitter = static_cast<ETSEmitter *> (context_->emitter);
            GenExtRecordJob *pJob = new GenExtRecordJob(emitter, recordTable, extProg);
            jobs_.push_back(pJob);
            jobsCount_++;
        }
    }
}
}  // namespace ark::es2panda::compiler
