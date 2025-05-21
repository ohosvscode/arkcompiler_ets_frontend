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

 #include <gtest/gtest.h>
 #include "lsp_api_test.h"
 #include "lsp/include/navigate_to.h"
 
 using ark::es2panda::SourceFile;
 using ark::es2panda::lsp::getNavigateToItems;
 using std::string;
 using std::vector;
 
 std::vector<ark::es2panda::SourceFile> files = {{"test1.sts", R"(
 class Test {
     yeke: number = 2;
     method() {
         let b = 3;
         return b;
     }
 }
 
 class AnotherClass {
     anotherMethod() {
         let c = 4;
         return c;
     }
 }
 )"},
                                                 {"test2.sts", R"(
 function foo() {
     let a = 1;
     return a;
 }
 
 function foobar() {
     let b = 2;
     return b;
 }
 
 function my_foo() {
     let c = 3;
     return c;
 }
 )"}};
 
 TEST_F(LSPAPITests, EmptySourceFiles)
 {
     std::vector<SourceFile> srcFiles;
     auto results = getNavigateToItems(srcFiles, 10, "foo", false);
     ASSERT_TRUE(results.empty());
 }
 
 // FIX - not final test cases, testing output
 TEST_F(LSPAPITests, ExactMatch)
 {
     auto results = getNavigateToItems(files, 10, "yeke", false);
     std::cerr << results.size() << std::endl;
     for (auto const &resultke : results) {
         std::cerr << resultke.name << std::endl;
     }
     std::cerr << " res" << results[0].name << std::endl;
     std::cerr << " res" << results[0].containerName << std::endl;
     ASSERT_EQ(results[0].matchKind, ark::es2panda::lsp::MatchKind::EXACT);
     ASSERT_EQ(results.size(), 1);
     ASSERT_EQ(results[0].name, "yeke");
     ASSERT_EQ(results[0].containerName, "Test");
 }
 
 TEST_F(LSPAPITests, PrefixMatch)
 {
     auto results = getNavigateToItems(files, 10, "foo", false);
     for (auto const &resultke : results) {
         std::cerr << " res" << resultke.name << std::endl;
     }
     ASSERT_EQ(results.size(), 2);  // "foo", "foobar"
     ASSERT_EQ(results[0].name, "foo");
     ASSERT_EQ(results[0].matchKind, ark::es2panda::lsp::MatchKind::PREFIX);
     ASSERT_EQ(results[1].name, "foobar");
     ASSERT_EQ(results[1].matchKind, ark::es2panda::lsp::MatchKind::PREFIX);
 }
 
 TEST_F(LSPAPITests, SubstringMatch)
 {
     auto results = getNavigateToItems(files, 10, "foo", false);
     ASSERT_EQ(results.size(), 3);  // "foo", "foobar", "my_foo"
     ASSERT_EQ(results[2].name, "my_foo");
     ASSERT_EQ(results[2].matchKind, ark::es2panda::lsp::MatchKind::SUBSTRING);
 }
 
 TEST_F(LSPAPITests, MaxResultCount)
 {
     auto results = getNavigateToItems(files, 2, "foo", false);
     ASSERT_EQ(results.size(), 2);
 }
 
 TEST_F(LSPAPITests, GetItemsFromNamedDeclaration)
 {
     auto results = ark::es2panda::lsp::getItemsFromNamedDeclaration(files[1], "foo", false);
     ASSERT_EQ(results.size(), 3);  // "foo", "foobar", "my_foo"
     ASSERT_EQ(results[0].matchKind, ark::es2panda::lsp::MatchKind::EXACT);
     ASSERT_EQ(results[1].matchKind, ark::es2panda::lsp::MatchKind::PREFIX);
     ASSERT_EQ(results[2].matchKind, ark::es2panda::lsp::MatchKind::SUBSTRING);
 }
 
 TEST_F(LSPAPITests, GetContainerNodesForInvalidNode)
 {
     auto container = ark::es2panda::lsp::GetContainerNodes(nullptr);
     ASSERT_EQ(container, nullptr);
 }