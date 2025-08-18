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

#include "ir/astNode.h"
#include "lsp/include/api.h"
#include "lsp_api_test.h"
#include "public/es2panda_lib.h"
#include "public/public.h"
#include <gtest/gtest.h>

namespace {
using ark::es2panda::lsp::Initializer;

class LspGetTsClassImplementsTests : public LSPAPITests {};

TEST_F(LspGetTsClassImplementsTests, GetTsClassImplements)
{
    Initializer initializer = Initializer();
    const std::string sourceCode = R"(
interface Printable {
    print(): void;
    getTitle(): string;
}

class Document implements Printable {
    constructor() {}

    print(): void {
    }

    getTitle(): string {
        return "";
    }
}
)";
    es2panda_Context *contexts =
        initializer.CreateContext("ScriptFunction.ets", ES2PANDA_STATE_PARSED, sourceCode.c_str());
    LSPAPI const *lspApi = GetImpl();
    const std::string memberName = "Printable";
    std::vector<NodeInfo> nodeInfos;
    nodeInfos.emplace_back(NodeInfo {memberName, ark::es2panda::ir::AstNodeType::TS_CLASS_IMPLEMENTS});
    std::vector<NodeInfo *> nodeInfoPtrs;
    nodeInfoPtrs.push_back(&nodeInfos[0]);

    auto res = lspApi->getDefinitionDataFromNode(contexts, nodeInfoPtrs);
    std::string extractedText(sourceCode.substr(res.start, res.length));
    std::cout << "extractedText " << extractedText << std::endl;
    // ASSERT_NE(extractedText.find(memberName), std::string::npos);
    initializer.DestroyContext(contexts);
}

TEST_F(LspGetTsClassImplementsTests, MultipleInterfaces)
{
    Initializer initializer = Initializer();
    const std::string sourceCode = R"(
interface Drawable { draw(): void; }

class Circle implements Drawable {
    draw(): void {}
}
)";
    es2panda_Context *contexts =
        initializer.CreateContext("ScriptFunction.ets", ES2PANDA_STATE_PARSED, sourceCode.c_str());
    LSPAPI const *lspApi = GetImpl();
    const std::string memberName = "Drawable";
    std::vector<NodeInfo> nodeInfos;
    nodeInfos.emplace_back(NodeInfo {memberName, ark::es2panda::ir::AstNodeType::TS_CLASS_IMPLEMENTS});
    std::vector<NodeInfo *> nodeInfoPtrs;
    nodeInfoPtrs.push_back(&nodeInfos[0]);

    auto res = lspApi->getDefinitionDataFromNode(contexts, nodeInfoPtrs);
    std::string extractedText(sourceCode.substr(res.start, res.length));
    std::cout << "extractedText " << extractedText << std::endl;
    std::cout << "start " << res.start << "length " << res.length << std::endl;
    ASSERT_NE(extractedText.find(memberName), std::string::npos);
    initializer.DestroyContext(contexts);
}

TEST_F(LspGetTsClassImplementsTests, MultipleInterfaces2)
{
    Initializer initializer = Initializer();
    const std::string sourceCode = R"(
interface Drawable { draw(): void; }
interface Serializable { serialize(): string; }

class Circle implements Drawable, Serializable {
    draw(): void {}
    serialize(): string { return "{}"; }
}
)";
    es2panda_Context *contexts =
        initializer.CreateContext("ScriptFunction.ets", ES2PANDA_STATE_PARSED, sourceCode.c_str());
    LSPAPI const *lspApi = GetImpl();
    const std::string memberName = "Serializable";
    std::vector<NodeInfo> nodeInfos;
    nodeInfos.emplace_back(NodeInfo {memberName, ark::es2panda::ir::AstNodeType::TS_CLASS_IMPLEMENTS});
    std::vector<NodeInfo *> nodeInfoPtrs;
    nodeInfoPtrs.push_back(&nodeInfos[0]);

    auto res = lspApi->getDefinitionDataFromNode(contexts, nodeInfoPtrs);
    std::string extractedText(sourceCode.substr(res.start, res.length));
    ASSERT_NE(extractedText.find(memberName), std::string::npos);
    initializer.DestroyContext(contexts);
}

TEST_F(LspGetTsClassImplementsTests, InterfaceNotFound)
{
    Initializer initializer = Initializer();
    const std::string sourceCode = R"(
interface Printable {
    print(): void;
    getTitle(): string;
}

class Document implements Printable {
    constructor() {}

    print(): void {
    }

    getTitle(): string {
        return "";
    }
}
)";
    es2panda_Context *contexts =
        initializer.CreateContext("ScriptFunction.ets", ES2PANDA_STATE_PARSED, sourceCode.c_str());
    LSPAPI const *lspApi = GetImpl();
    const std::string memberName = "NonExistentInterface";
    std::vector<NodeInfo> nodeInfos;
    nodeInfos.emplace_back(NodeInfo {memberName, ark::es2panda::ir::AstNodeType::TS_CLASS_IMPLEMENTS});
    std::vector<NodeInfo *> nodeInfoPtrs;
    nodeInfoPtrs.push_back(&nodeInfos[0]);
    auto res = lspApi->getDefinitionDataFromNode(contexts, nodeInfoPtrs);
    std::cout  << "start " << res.start << "length " << res.length << std::endl;
    std::string extractedText(sourceCode.substr(res.start, res.length));
    std::cout  << "extractedText " << extractedText << std::endl;
    ASSERT_EQ(extractedText.find(memberName), std::string::npos);
    initializer.DestroyContext(contexts);
}

TEST_F(LspGetTsClassImplementsTests, InNamespace)
{
    Initializer initializer = Initializer();
    const std::string sourceCode = R"(
namespace Graphics {
    interface Shape { area(): number; }
    
    class Rectangle implements Shape {
        area(): number { return 0; }
    }
}
)";
    es2panda_Context *contexts =
        initializer.CreateContext("ScriptFunction.ets", ES2PANDA_STATE_PARSED, sourceCode.c_str());
    LSPAPI const *lspApi = GetImpl();
    const std::string memberName = "Shape";

    std::vector<NodeInfo> nodeInfos;
    nodeInfos.emplace_back(NodeInfo {memberName, ark::es2panda::ir::AstNodeType::TS_CLASS_IMPLEMENTS});
    std::vector<NodeInfo *> nodeInfoPtrs;
    nodeInfoPtrs.push_back(&nodeInfos[0]);
    auto res = lspApi->getDefinitionDataFromNode(contexts, nodeInfoPtrs);
    std::string extractedText(sourceCode.substr(res.start, res.length));
    ASSERT_NE(extractedText.find(memberName), std::string::npos);
    initializer.DestroyContext(contexts);
}

TEST_F(LspGetTsClassImplementsTests, ExtendsAndImplements)
{
    Initializer initializer = Initializer();
    const std::string sourceCode = R"(
class Base {}

interface Loggable { log(): void; }

class Derived extends Base implements Loggable {
    log(): void {}
}
)";
    es2panda_Context *contexts =
        initializer.CreateContext("ScriptFunction.ets", ES2PANDA_STATE_PARSED, sourceCode.c_str());
    LSPAPI const *lspApi = GetImpl();
    const std::string memberName = "Loggable";

    std::vector<NodeInfo> nodeInfos;
    nodeInfos.emplace_back(NodeInfo {memberName, ark::es2panda::ir::AstNodeType::TS_CLASS_IMPLEMENTS});
    std::vector<NodeInfo *> nodeInfoPtrs;
    nodeInfoPtrs.push_back(&nodeInfos[0]);
    auto res = lspApi->getDefinitionDataFromNode(contexts, nodeInfoPtrs);
    std::string extractedText(sourceCode.substr(res.start, res.length));
    ASSERT_NE(extractedText.find(memberName), std::string::npos);
    initializer.DestroyContext(contexts);
}

TEST_F(LspGetTsClassImplementsTests, GenericInterface)
{
    Initializer initializer = Initializer();
    const std::string sourceCode = R"(
interface Repository<T> { 
    save(item: T): void; 
}

class User {
    id: number;
    name: string;
    constructor(id: number, name: string) {
        this.id = id;
        this.name = name;
    }
}

class UserRepository implements Repository<User> {
    save(item: User): void {}
}
)";
    es2panda_Context *contexts =
        initializer.CreateContext("ScriptFunction.ets", ES2PANDA_STATE_PARSED, sourceCode.c_str());
    LSPAPI const *lspApi = GetImpl();
    const std::string memberName = "Repository";

    std::vector<NodeInfo> nodeInfos;
    nodeInfos.emplace_back(NodeInfo {memberName, ark::es2panda::ir::AstNodeType::TS_CLASS_IMPLEMENTS});
    std::vector<NodeInfo *> nodeInfoPtrs;
    nodeInfoPtrs.push_back(&nodeInfos[0]);
    auto res = lspApi->getDefinitionDataFromNode(contexts, nodeInfoPtrs);
    std::string extractedText(sourceCode.substr(res.start, res.length));
    ASSERT_NE(extractedText.find(memberName), std::string::npos);
    initializer.DestroyContext(contexts);
}


TEST_F(LspGetTsClassImplementsTests, CaseSensitivity)
{
    Initializer initializer = Initializer();
    const std::string sourceCode = R"(
interface MyInterface { 
    method(): void; 
}

class MyClass implements MyInterface { 
    method(): void {} 
}
)";
    es2panda_Context *contexts =
        initializer.CreateContext("ScriptFunction.ets", ES2PANDA_STATE_PARSED, sourceCode.c_str());
    LSPAPI const *lspApi = GetImpl();
    const std::string memberName = "MyInterface";
    std::vector<NodeInfo> nodeInfos;
    nodeInfos.emplace_back(NodeInfo {memberName, ark::es2panda::ir::AstNodeType::TS_CLASS_IMPLEMENTS});
    std::vector<NodeInfo *> nodeInfoPtrs;
    nodeInfoPtrs.push_back(&nodeInfos[0]);
    auto res = lspApi->getDefinitionDataFromNode(contexts, nodeInfoPtrs);
    std::string extractedText(sourceCode.substr(res.start, res.length));
    ASSERT_NE(extractedText.find(memberName), std::string::npos);
    initializer.DestroyContext(contexts);
}
}  // namespace