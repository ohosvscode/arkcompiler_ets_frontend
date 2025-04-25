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
#include "lsp/include/organize_imports.h"
#include "lsp/include/api.h"
#include "lsp/include/internal_api.h"
#include "test/unit/lsp/lsp_api_test.h"

using ark::es2panda::lsp::OrganizeImports;
using ark::es2panda::lsp::Initializer;

class OrganizeImportsTest : public LSPAPITests {};

TEST_F(OrganizeImportsTest, NormalImports)
{
    std::vector<std::string> files = {
        "test.ets",
        "mod1/index1.ets",
        "mod2/index2.ets",
        "arktsconfig.json"
    };
    std::vector<std::string> texts = {
        R"(
        import {B, C} from "./mod1/index1";
        import { X } from "./mod2/index2";
        const a = B;
        )",
        R"(const A = 1; export default A; export const B = 2; export const C = 3;)",
        R"(export const X = 1;)",
        R"({
            "compilerOptions": {
                "baseUrl": ".",
                "paths": {
                    "./mod1/*": ["./mod1/*"],
                    "./mod2/*": ["./mod2/*"]
                }
            }
        })"
    };
    auto filePaths = CreateTempFile(files, texts);

    Initializer initializer;
    es2panda_Context *ctx = initializer.CreateContext(filePaths[0].c_str(), ES2PANDA_STATE_CHECKED);

    std::vector<FileTextChanges> changes = OrganizeImports::Organize(ctx, filePaths[0]);

    ASSERT_EQ(changes.size(), 1);
    ASSERT_EQ(changes[0].textChanges.size(), 1);

    std::string result = changes[0].textChanges[0].newText;

    EXPECT_TRUE(result.find("import { X } from \"./mod2/index2\";") == std::string::npos);
    EXPECT_TRUE(result.find("import { B } from \"./mod1/index1\";") != std::string::npos);

    initializer.DestroyContext(ctx);
}

TEST_F(OrganizeImportsTest, TypeOnlyImports)
{
    std::vector<std::string> files = {
        "test.ets",
        "mod1/index1.ets",
        "arktsconfig.json"
    };
    std::vector<std::string> texts = {
        R"(
        import type { T } from "./mod1/index1";
        import type {T as T1} from "./mod1/index1";
        import type {T as T2} from "./mod1/index1";
        let t: T1;
        function foo(arg: T2) {};
        )",
        R"(export type T = string;)",
        R"({
            "compilerOptions": {
                "baseUrl": ".",
                "paths": {
                    "./mod1/*": ["./mod1/*"]
                }
            }
        })"
    };

    auto filePaths = CreateTempFile(files, texts);
    Initializer initializer;
    es2panda_Context *ctx = initializer.CreateContext(filePaths[0].c_str(), ES2PANDA_STATE_CHECKED);

    std::vector<FileTextChanges> changes = OrganizeImports::Organize(ctx, filePaths[0]);

    ASSERT_EQ(changes.size(), 1);

    std::string result = changes[0].textChanges[0].newText;
    
    EXPECT_TRUE(result.find("import type { T } from \"./mod1/index1\";") == std::string::npos);
    EXPECT_TRUE(result.find("import type { T as T1 } from \"./mod1/index1\";") != std::string::npos);
    EXPECT_TRUE(result.find("import type { T as T2 } from \"./mod1/index1\";") != std::string::npos);

    initializer.DestroyContext(ctx);
}

TEST_F(OrganizeImportsTest, NamespaceImports)
{
    std::vector<std::string> files = {
        "test.ets",
        "mod1/index1.ets",
        "arktsconfig.json"
    };
    std::vector<std::string> texts = {
        R"(
        import * as NS1 from "./mod1/index1";
        import * as NS2 from "./mod1/index1";
        const b = NS1.color.red;
        )",
        R"(export const A = 1; export const B = 2;export enum color{red, blue, yellow};)",
        R"({
            "compilerOptions": {
                "baseUrl": ".",
                "paths": {
                    "./mod1/*": ["./mod1/*"]
                }
            }
        })"
    };
    auto filePaths = CreateTempFile(files, texts);

    Initializer initializer;
    es2panda_Context *ctx = initializer.CreateContext(filePaths[0].c_str(), ES2PANDA_STATE_CHECKED);

    std::vector<FileTextChanges> changes = OrganizeImports::Organize(ctx, filePaths[0]);

    ASSERT_EQ(changes.size(), 1);

    std::string result = changes[0].textChanges[0].newText;
    
    EXPECT_TRUE(result.find("import * as NS1 from \"./mod1/index1\";") != std::string::npos);
    EXPECT_TRUE(result.find("import * as NS2 from \"./mod1/index1\";") == std::string::npos);

    initializer.DestroyContext(ctx);
}

TEST_F(OrganizeImportsTest, AliasImports)
{
    std::vector<std::string> files = {
        "test.ets",
        "mod1/index1.ets",
        "arktsconfig.json"
    };
    std::vector<std::string> texts = {
        R"(
        import {B as B1, C} from "./mod1/index1";
        import { B as B2 } from "./mod1/index1";
        const b = B1;
        )",
        R"(export const B = 2; export const C = 3;)",
        R"({
            "compilerOptions": {
                "baseUrl": ".",
                "paths": {
                    "./mod1/*": ["./mod1/*"],
                }
            }
        })"
    };

    auto filePaths = CreateTempFile(files, texts);
    Initializer initializer;
    es2panda_Context *ctx = initializer.CreateContext(filePaths[0].c_str(), ES2PANDA_STATE_CHECKED);

    std::vector<FileTextChanges> changes = OrganizeImports::Organize(ctx, filePaths[0]);

    ASSERT_EQ(changes.size(), 1);

    std::string result = changes[0].textChanges[0].newText;
    
    EXPECT_TRUE(result.find("import { B as B1 } from \"./mod1/index1\"") != std::string::npos);
    EXPECT_TRUE(result.find("import { B as B2 } from \"./mod1/index1\"") == std::string::npos);

    initializer.DestroyContext(ctx);
}

TEST_F(OrganizeImportsTest, DefaultImports)
{
    std::vector<std::string> files = {
        "test.ets",
        "mod1/index1.ets",
        "arktsconfig.json"
    };
    std::vector<std::string> texts = {
        R"(
        import B from "./mod1/index1";
        import {C as C1} from "./mod1/index1";
        const b = B;
        const c = C1;
        )",
        R"(export default const B = 2; export const C = 3;)",
        R"({
            "compilerOptions": {
                "baseUrl": ".",
                "paths": {
                    "./mod1/*": ["./mod1/*"],
                }
            }
        })"
    };

    auto filePaths = CreateTempFile(files, texts);
    Initializer initializer;
    es2panda_Context *ctx = initializer.CreateContext(filePaths[0].c_str(), ES2PANDA_STATE_CHECKED);

    std::vector<FileTextChanges> changes = OrganizeImports::Organize(ctx, filePaths[0]);

    ASSERT_EQ(changes.size(), 1);

    std::string result = changes[0].textChanges[0].newText;
    
    EXPECT_TRUE(result.find("import B from \"./mod1/index1\"") != std::string::npos);
    EXPECT_TRUE(result.find("import { C as C1 } from \"./mod1/index1\"") != std::string::npos);

    initializer.DestroyContext(ctx);
}