/*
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

#ifndef ES2PANDA_COMPILER_LOWERING_PHASE_H
#define ES2PANDA_COMPILER_LOWERING_PHASE_H

#include "parser/program/program.h"
#include "public/public.h"
#include "phase_id.h"

namespace ark::es2panda::compiler {

class Phase {
public:
    /* If Apply returns false, processing is stopped. */
    bool Apply(public_lib::Context *ctx, parser::Program *program);

    virtual std::string_view Name() const = 0;

    virtual void FetchCache([[maybe_unused]] public_lib::Context *ctx, [[maybe_unused]] parser::Program *program) {}

    virtual bool Precondition([[maybe_unused]] public_lib::Context *ctx,
                              [[maybe_unused]] const parser::Program *program)
    {
        return true;
    }
    virtual bool Perform(public_lib::Context *ctx, parser::Program *program) = 0;
    virtual bool Postcondition([[maybe_unused]] public_lib::Context *ctx,
                               [[maybe_unused]] const parser::Program *program)
    {
        return true;
    }

private:
    friend class PhaseManager;
    int32_t id_ {INVALID_PHASE_ID};
};

/* Phase that modifies declarations. Need to process external dependencies */
class PhaseForDeclarations : public Phase {
    bool Precondition(public_lib::Context *ctx, const parser::Program *program) override;
    bool Perform(public_lib::Context *ctx, parser::Program *program) override;
    bool Postcondition(public_lib::Context *ctx, const parser::Program *program) override;

    /* Called from Perform, Pre/Postcondition */
    virtual bool PreconditionForModule([[maybe_unused]] public_lib::Context *ctx,
                                       [[maybe_unused]] const parser::Program *program)
    {
        return true;
    }
    virtual bool PerformForModule(public_lib::Context *ctx, parser::Program *program) = 0;
    virtual bool PostconditionForModule([[maybe_unused]] public_lib::Context *ctx,
                                        [[maybe_unused]] const parser::Program *program)
    {
        return true;
    }
};

/* Phase that only modifies bodies.
   No need to process external dependencies unless we are compiling stdlib.
*/
class PhaseForBodies : public Phase {
    bool Precondition(public_lib::Context *ctx, const parser::Program *program) override;
    bool Perform(public_lib::Context *ctx, parser::Program *program) override;
    bool Postcondition(public_lib::Context *ctx, const parser::Program *program) override;

    /* Called from Perform, Pre/Postcondition */
    virtual bool PreconditionForModule([[maybe_unused]] public_lib::Context *ctx,
                                       [[maybe_unused]] const parser::Program *program)
    {
        return true;
    }
    virtual bool PerformForModule(public_lib::Context *ctx, parser::Program *program) = 0;
    virtual bool PostconditionForModule([[maybe_unused]] public_lib::Context *ctx,
                                        [[maybe_unused]] const parser::Program *program)
    {
        return true;
    }
};
class PhaseManager;

void SetPhaseManager(PhaseManager *phaseManager);
PhaseManager *GetPhaseManager();

class PhaseManager {
public:
    PhaseManager(ScriptExtension ext, ArenaAllocator *allocator) : allocator_ {allocator}, ext_ {ext}, readOnly_(false)
    {
        InitializePhases();
        Restart();
    }

    PhaseId PreviousPhaseId() const
    {
        return prev_;
    }

    PhaseId CurrentPhaseId() const
    {
        return curr_;
    }

    void SetCurrentPhaseId(int32_t phaseId)
    {
        if (phaseId == curr_.minor) {
            return;
        }
        prev_ = curr_;

        if (curr_.minor > phaseId) {
            curr_.major++;
        }
        curr_.minor = phaseId;
    }

    ArenaAllocator *Allocator() const
    {
        return allocator_;
    }

    bool IsInitialized() const
    {
        return allocator_ != nullptr && ext_ != ScriptExtension::INVALID;
    }

    void Restart();

    Phase *NextPhase()
    {
        if (next_ < static_cast<int32_t>(phases_.size())) {
            return phases_[next_++];
        }
        return nullptr;
    }

    std::vector<Phase *> AllPhases();
    std::vector<Phase *> RebindPhases();
    std::vector<Phase *> RecheckPhases();

    void SetCurrentPhaseIdToJSPlugin3()
    {
        GetPhaseManager()->SetCurrentPhaseId(JSPluginId3_);
    }

    void SetCurrentPhaseIdToJSPlugin3Next()
    {
        GetPhaseManager()->SetCurrentPhaseId(0);
    }

    void SetCurrentPhaseIdToJSPlugin1()
    {
        GetPhaseManager()->SetCurrentPhaseId(JSPluginId1_);
    }

    bool IsReadOnly()
    {
        return readOnly_;
    }

    void SetReadOnly()
    {
        readOnly_ = true;
    }

    int32_t GetCurrentMajor();

    std::vector<Phase *> GetSubPhases(const std::vector<std::string_view> &phaseNames);

private:
    void InitializePhases();
    PhaseId prev_ {0, INVALID_PHASE_ID};
    PhaseId curr_ {0, INVALID_PHASE_ID};
    int32_t next_ {INVALID_PHASE_ID};
    [[maybe_unused]] int32_t JSPluginId1_;
    // [[maybe_unused]] int32_t JSPluginId2_;
    int32_t JSPluginId3_;
    // [[maybe_unused]] int32_t JSPluginId4_;

    ArenaAllocator *allocator_ {nullptr};
    ScriptExtension ext_ {ScriptExtension::INVALID};
    std::vector<Phase *> phases_;

    bool readOnly_;
};

}  // namespace ark::es2panda::compiler

#endif
