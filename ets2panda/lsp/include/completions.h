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

#ifndef ES2PANDA_LSP_COMPLETIONS_H
#define ES2PANDA_LSP_COMPLETIONS_H

#include "public/es2panda_lib.h"
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include <optional>
#include "checker/checker.h"
#include "util/arktsconfig.h"
#include "api.h"

namespace ark::es2panda::lsp {

namespace sort_text {
constexpr std::string_view LOCAL_DECLARATION_PRIORITY = "10";
constexpr std::string_view LOCATION_PRIORITY = "11";
constexpr std::string_view OPTIONAL_MEMBER = "12";
constexpr std::string_view MEMBER_DECLARED_BY_SPREAD_ASSIGNMENT = "13";
constexpr std::string_view SUGGESTED_CLASS_MEMBERS = "14";
constexpr std::string_view GLOBALS_OR_KEYWORDS = "15";
constexpr std::string_view AUTO_IMPORT_SUGGESTIONS = "16";
constexpr std::string_view CLASS_MEMBER_SNIPPETS = "17";
}  // namespace sort_text

enum class CompletionDataKind { DATA, KEYWORDS };

struct Request {
    CompletionDataKind kind;
    std::vector<CompletionEntry> keywordCompletions;
};

struct LabelDetails {
private:
    std::optional<std::string> detail_;
    std::optional<std::string> description_;
};

std::vector<CompletionEntry> AllKeywordsCompletions();
std::vector<CompletionEntry> GetKeywordCompletions(const std::string &input);
std::vector<CompletionEntry> GetMemberCompletions(es2panda_Context *context, size_t position);
Request KeywordCompletionData(const std::string &input);
std::string ToLowerCase(const std::string &str);
std::vector<CompletionEntry> GetCompletionsAtPositionImpl(es2panda_Context *context, size_t position);
ArenaVector<varbinder::Scope *> BuildScopePath(varbinder::Scope *startScope, ArenaAllocator *allocator);
CompletionEntry ProcessAutoImportForEntry(CompletionEntry &entry);

std::optional<CompletionEntryData> GetAutoImportCompletionEntry(CompletionEntryData *data,
                                                                const std::shared_ptr<ArkTsConfig> &config,
                                                                const std::string &name);
std::optional<CompletionEntryData> CompletionEntryDataToOriginInfo(CompletionEntryData *data,
                                                                   const std::shared_ptr<ArkTsConfig> &config,
                                                                   const std::string &name);
std::optional<bool> IsCompletionEntryDataResolved(CompletionEntryData *data,
                                                  const std::shared_ptr<ArkTsConfig> &config);

bool StartsWith(const std::string &str, const std::string &prefix);
std::shared_ptr<ArkTsConfig> GetArkTsConfigFromFile(const char *fileName);
std::vector<CompletionEntry> GetPropertyCompletions(ir::AstNode *preNode, const std::string &triggerWord);
std::string GetClassPropertyName(ir::AstNode *node);

}  // namespace ark::es2panda::lsp
#endif
