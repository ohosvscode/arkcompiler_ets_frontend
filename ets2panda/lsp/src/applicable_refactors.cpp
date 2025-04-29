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

#include <map>

#include "applicable_refactors.h"

namespace ark::es2panda::lsp {
std::map<std::string, std::shared_ptr<Refactor>> g_refactors;

void RegisterRefactor(std::string name, const std::shared_ptr<Refactor> &refactor)
{
    auto it = g_refactors.find(name);
    if (it != g_refactors.end()) {
        g_refactors.erase(it);
    }
    g_refactors[name] = refactor;
}

Refactor::Refactor(const Refactor &other)
{
    kinds_.insert(kinds_.end(), other.kinds_.begin(), other.kinds_.end());
}

Refactor &Refactor::operator=(const Refactor &other)
{
    kinds_.insert(kinds_.end(), other.kinds_.begin(), other.kinds_.end());
    return *this;
}

Refactor &Refactor::operator=(Refactor &&other)
{
    kinds_.insert(kinds_.end(), other.kinds_.begin(), other.kinds_.end());
    return *this;
}

Refactor::Refactor(Refactor &&other)
{
    kinds_.insert(kinds_.end(), other.kinds_.begin(), other.kinds_.end());
}

bool Refactor::IsKind(std::string kind)
{
    for (std::string rKind : kinds_) {
        if (rKind.substr(0, kind.length()) == kind) {
            return true;
        }
    }
    return false;
}

void Refactor::AddKind(std::string kind)
{
    kinds_.push_back(kind);
}

std::vector<ApplicableRefactorInfo> GetApplicableRefactorsImpl(ark::es2panda::lsp::CancellationToken *tkn,
    es2panda_Context *context, std::string kind, size_t startPos, size_t endPos)
{
    std::vector<ApplicableRefactorInfo> result {};
    for (const auto& [refactorKind, refactor] : g_refactors) {
        if (!tkn->IsCancellationRequested() && refactor->IsKind(kind)) {
            auto refactorInfos = refactor->GetAvailableActions(context, kind, startPos, endPos);
            result.insert(result.end(), refactorInfos.begin(), refactorInfos.end());
        }
    }
    return result;
}
}  // namespace ark::es2panda::lsp