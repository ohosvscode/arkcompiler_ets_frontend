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

 #include "navigate_to.h"
 #include "internal_api.h"
 #include "lsp/include/get_adjusted_location.h"
 #include "public/public.h"
 
 namespace ark::es2panda::lsp {
 
 PatternMatcher::PatternMatcher(const std::string &pattern, bool isCaseSensitive)
 {
     try {
         regexPattern_ = isCaseSensitive ? std::regex(pattern) : std::regex(pattern, std::regex_constants::icase);
     } catch (const std::regex_error &) {
         regexPattern_ = std::nullopt;
     }
 }
 
 bool PatternMatcher::isPatternValid() const
 {
     return regexPattern_.has_value();
 }
 
 bool PatternMatcher::matchesExact(const std::string &candidate) const
 {
     return regexPattern_ && std::regex_match(candidate, *regexPattern_);
 }
 
 bool PatternMatcher::matchesPrefix(const std::string &candidate) const
 {
     return regexPattern_ && std::regex_search(candidate, *regexPattern_);
 }
 
 bool PatternMatcher::matchesSubstring(const std::string &candidate) const
 {
     return regexPattern_ && std::regex_search(candidate, *regexPattern_);
 }
 
 MatchKind determineMatchKind(const std::string &candidate, const PatternMatcher &matcher)
 {
     if (matcher.matchesExact(candidate)) {
         return MatchKind::EXACT;
     }
     if (matcher.matchesPrefix(candidate)) {
         return MatchKind::PREFIX;
     }
     if (matcher.matchesSubstring(candidate)) {
         return MatchKind::SUBSTRING;
     }
     return MatchKind::NONE;
 }
 
 // FIX - quick info has same
 ir::AstNode *GetContainerNodes(ir::AstNode *node)
 {
     if (node == nullptr) {
         return nullptr;
     }
     while (!node->IsProgram()) {
         switch (node->Type()) {
             case ir::AstNodeType::TS_METHOD_SIGNATURE:
             case ir::AstNodeType::FUNCTION_DECLARATION:
             case ir::AstNodeType::FUNCTION_EXPRESSION:
             case ir::AstNodeType::CLASS_DECLARATION:
             case ir::AstNodeType::STRUCT_DECLARATION:
             case ir::AstNodeType::TS_INTERFACE_DECLARATION:
             case ir::AstNodeType::TS_ENUM_DECLARATION:
             case ir::AstNodeType::TS_MODULE_DECLARATION:
             case ir::AstNodeType::METHOD_DEFINITION:
                 return node;
             default:
                 node = node->Parent();
         }
     }
     return node;
 }
 
 // improve get declarations correct and better
 std::vector<NavigateToItem> getItemsFromNamedDeclaration(const SourceFile &file, const PatternMatcher &matcher)
 {
     std::vector<NavigateToItem> items;
     auto filePath = std::string {file.filePath};
     auto fileContent = std::string {file.source};
     auto fileContext = Initializer().CreateContext(filePath.c_str(), ES2PANDA_STATE_CHECKED, fileContent.c_str());
     auto ctx = reinterpret_cast<public_lib::Context *>(fileContext);
     auto ast = GetTouchingToken(fileContext, 1, false);
 
     auto children = GetChildren(ast, ctx->allocator);
 
     for (const auto child : children) {
         if (child->IsIdentifier()) {
             auto name = child->AsIdentifier()->Name();
             auto matchKind = determineMatchKind(std::string(name), matcher);
 
             if (matchKind != MatchKind::NONE) {
                 auto nodeType = child->Type();
                 auto containerId = GetContainerNodes(child);
                 auto containerName = GetIdentifierName(containerId);
                 auto containerType = containerId->Type();
 
                 items.push_back({std::string(name), ToString(nodeType), matchKind, true, filePath, containerName,
                                  ToString(containerType)});
             }
         }
     }
 
     return items;
 }
 
 std::vector<NavigateToItem> getNavigateToItems(const std::vector<SourceFile> &srcFiles, size_t maxResultCount,
                                                const std::string &searchValue, bool isCaseSensitive)
 {
     std::vector<NavigateToItem> results;
     PatternMatcher matcher(searchValue, isCaseSensitive);
 
     if (!matcher.isPatternValid()) {
         return results;
     }
 
     for (const auto &file : srcFiles) {
         auto items = getItemsFromNamedDeclaration(file, matcher);
         results.insert(results.end(), items.begin(), items.end());
 
         if (maxResultCount > 0 && results.size() >= maxResultCount) {
             results.resize(maxResultCount);
             break;
         }
     }
 
     return results;
 }
 
 }  // namespace ark::es2panda::lsp