/**
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at*
 *
 * http://www.apache.org/licenses/LICENSE-2.0*
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "lsp/include/create_type_help_items.h"
#include "lsp_api_test.h"
#include <gtest/gtest.h>
#include <cstddef>
#include <iostream>
#include <vector>
#include <string>
#include "ir/astNode.h"
#include "lsp/include/internal_api.h"
#include "public/es2panda_lib.h"
#include "utils/arena_containers.h"

namespace {

using std::string;
using std::vector;

class LSPCreateTypeHelpItems : public LSPAPITests {
public:
    void TestGetSymbolRefMapForDeclAndSrcImpl(const string sourceText, const string declText)
    {
        const auto sourceTest = "sourecTest.ets";
        const auto declTest = "declTest.ets";
        std::vector<std::string> sourceFiles = {sourceTest};
        std::vector<std::string> sourceTexts = {sourceText};
        auto sourceFilePaths = CreateTempFile(sourceFiles, sourceTexts);
        ark::es2panda::lsp::Initializer initializer = ark::es2panda::lsp::Initializer();
        es2panda_Context *sourceCtx =
            initializer.CreateContext(sourceFiles.front().c_str(), ES2PANDA_STATE_CHECKED, sourceTexts.front().c_str());

        std::vector<std::string> declFiles = {declTest};
        std::vector<std::string> declTexts = {declText};
        auto declFilePaths = CreateTempFile(declFiles, declTexts);
        es2panda_Context *declCtx =
            initializer.CreateContext(declFiles.front().c_str(), ES2PANDA_STATE_CHECKED, declTexts.front().c_str());
        auto symbolMap = ark::es2panda::lsp::GetSymbolRefMapForDeclAndSrcImpl(declCtx, sourceCtx);
        for (const auto &referenceMap : symbolMap.referenceMaps) {
            ASSERT_EQ(referenceMap.source.length, referenceMap.declaration.length);
        }
        initializer.DestroyContext(sourceCtx);
        initializer.DestroyContext(declCtx);
    }
};

TEST_F(LSPCreateTypeHelpItems, GetTypeHelpItemInterfaceTest)
{
    const auto sourceText = R"(
class A {
    public fooA() {
        return 1;
    }
}
function foo() {
}
interface I {
    fooI(): void;
}
let varA = 1;
type UT = number | string;
function main() {}
)";
    const auto declText = R"(
export declare function foo(): void;
export declare let varA: number;
export declare function main(): void;
export declare class A {
    public fooA(): number;
    constructor();
}
export declare interface I {
    fooI(): void;
}
export type UT = number | string;
)";
    TestGetSymbolRefMapForDeclAndSrcImpl(sourceText, declText);
}

TEST_F(LSPCreateTypeHelpItems, GetSymbolRefMapForDeclAndSrcImplTest)
{
    const auto sourceText = R"(
class BaseClass {
    public name: string;
    public GetName(): string{
        return this.name;
    }
}
)";
    const auto declText = R"(
export declare function main(): void;
export declare class BaseClass {
    public get name(): string;
    public set name(value: string);
    public GetName(): string;
    constructor();
}
)";
    TestGetSymbolRefMapForDeclAndSrcImpl(sourceText, declText);
}

TEST_F(LSPCreateTypeHelpItems, GetSymbolRefMapForDeclAndSrcImplSizeTest)
{
    const auto sourceText = R"(
class Base {
    public name: string;
    public GetName(): string{
        return this.name;
    }
}
class Derived extends Base {
    method() {}
}
)";
    const auto declText = R"(
export declare function main(): void;
export declare class Base {
    public get name(): string;
    public set name(value: string);
    public GetName(): string;
    constructor();
}
export declare class Derived extends Base {
    public method(): void;
    constructor();
}
)";
    TestGetSymbolRefMapForDeclAndSrcImpl(sourceText, declText);
}
} // namespace