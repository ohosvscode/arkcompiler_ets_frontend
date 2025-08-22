#include "ir/astNode.h"
#include "lsp/include/api.h"
#include "lsp_api_test.h"
#include "public/es2panda_lib.h"
#include "public/public.h"
#include "ir/ets/etsReExportDeclaration.h"
#include <gtest/gtest.h>

namespace {
using ark::es2panda::lsp::Initializer;

class LspGetClassStaticBlockTests : public LSPAPITests {
protected:
    static void SetUpTestSuite()
    {
        initializer_ = new Initializer();
        sourceCode_ = R"(
class A {
    static staticProperty: string = 'Initial Value';

    static {
        console.log('Static block executed');
        A.staticProperty = 'Initialized in static block A';
    }
}

class B {
    static staticProperty: string = 'Initial Value';

    static {
        console.log('Static block executed');
        B.staticProperty = 'Initialized in static block B';
    }
}

// 类没有静态块
class C {
    method() {}
}

// 类有静态块和静态方法
class D {
    static staticMethod() {}
    
    static {
        console.log('Static block in D');
    }
}

// 空类
class E {}

let a = new A();
console.log(A.staticProperty);
let b = new B();
console.log(B.staticProperty);
        )";
        GenerateContexts(*initializer_);
    }

    static void TearDownTestSuite()
    {
        initializer_->DestroyContext(contexts_);
        delete initializer_;
        initializer_ = nullptr;
        sourceCode_ = "";
    }

    static void GenerateContexts(Initializer &initializer)
    {
        contexts_ =
            initializer.CreateContext("GetClassStaticBlockTest.ets", ES2PANDA_STATE_CHECKED, sourceCode_.c_str());
    }

    // NOLINTBEGIN(fuchsia-statically-constructed-objects, cert-err58-cpp)
    static inline es2panda_Context *contexts_ = nullptr;
    static inline Initializer *initializer_ = nullptr;
    static inline std::string sourceCode_ = "";
    // NOLINTEND(fuchsia-statically-constructed-objects, cert-err58-cpp)
};

TEST_F(LspGetClassStaticBlockTests, GetClassStaticBlockA)
{
    LSPAPI const *lspApi = GetImpl();
    const std::string className = "A";
    std::vector<NodeInfo> nodeInfos;
    nodeInfos.emplace_back(NodeInfo {className, ark::es2panda::ir::AstNodeType::CLASS_STATIC_BLOCK});
    std::vector<NodeInfo *> nodeInfoPtrs;
    nodeInfoPtrs.push_back(&nodeInfos[0]);

    auto res = lspApi->getDefinitionDataFromNode(contexts_, nodeInfoPtrs);
    ASSERT_EQ(res.start, 188);  // End position of the class static
    ASSERT_EQ(res.length, 1);
}

TEST_F(LspGetClassStaticBlockTests, GetClassStaticBlockB)
{
    LSPAPI const *lspApi = GetImpl();
    const std::string className = "B";
    std::vector<NodeInfo> nodeInfos;
    nodeInfos.emplace_back(NodeInfo {className, ark::es2panda::ir::AstNodeType::CLASS_STATIC_BLOCK});
    std::vector<NodeInfo *> nodeInfoPtrs;
    nodeInfoPtrs.push_back(&nodeInfos[0]);

    auto res = lspApi->getDefinitionDataFromNode(contexts_, nodeInfoPtrs);
    ASSERT_EQ(res.start, 380);
    ASSERT_EQ(res.length, 1);
}

TEST_F(LspGetClassStaticBlockTests, GetClassWithoutStaticBlock)
{
    LSPAPI const *lspApi = GetImpl();
    const std::string className = "C";
    std::vector<NodeInfo> nodeInfos;
    nodeInfos.emplace_back(NodeInfo {className, ark::es2panda::ir::AstNodeType::CLASS_STATIC_BLOCK});
    std::vector<NodeInfo *> nodeInfoPtrs;
    nodeInfoPtrs.push_back(&nodeInfos[0]);

    auto res = lspApi->getDefinitionDataFromNode(contexts_, nodeInfoPtrs);
    ASSERT_EQ(res.start, static_cast<size_t>(0));
    ASSERT_EQ(res.length, static_cast<size_t>(0));
}

TEST_F(LspGetClassStaticBlockTests, GetClassWithStaticBlockAndStaticMethod)
{
    LSPAPI const *lspApi = GetImpl();
    const std::string className = "D";
    std::vector<NodeInfo> nodeInfos;
    nodeInfos.emplace_back(NodeInfo {className, ark::es2panda::ir::AstNodeType::CLASS_STATIC_BLOCK});
    std::vector<NodeInfo *> nodeInfoPtrs;
    nodeInfoPtrs.push_back(&nodeInfos[0]);

    auto res = lspApi->getDefinitionDataFromNode(contexts_, nodeInfoPtrs);
    ASSERT_EQ(res.start, 573);
    ASSERT_EQ(res.length, 1);
}

TEST_F(LspGetClassStaticBlockTests, GetEmptyClass)
{
    LSPAPI const *lspApi = GetImpl();
    const std::string className = "E";
    std::vector<NodeInfo> nodeInfos;
    nodeInfos.emplace_back(NodeInfo {className, ark::es2panda::ir::AstNodeType::CLASS_STATIC_BLOCK});
    std::vector<NodeInfo *> nodeInfoPtrs;
    nodeInfoPtrs.push_back(&nodeInfos[0]);

    auto res = lspApi->getDefinitionDataFromNode(contexts_, nodeInfoPtrs);
    ASSERT_EQ(res.start, static_cast<size_t>(0));
    ASSERT_EQ(res.length, static_cast<size_t>(0));
}

TEST_F(LspGetClassStaticBlockTests, GetNonExistentClassStaticBlock)
{
    LSPAPI const *lspApi = GetImpl();
    const std::string className = "NonExistentClass";
    std::vector<NodeInfo> nodeInfos;
    nodeInfos.emplace_back(NodeInfo {className, ark::es2panda::ir::AstNodeType::CLASS_STATIC_BLOCK});
    std::vector<NodeInfo *> nodeInfoPtrs;
    nodeInfoPtrs.push_back(&nodeInfos[0]);

    auto res = lspApi->getDefinitionDataFromNode(contexts_, nodeInfoPtrs);
    ASSERT_EQ(res.start, static_cast<size_t>(0));
    ASSERT_EQ(res.length, static_cast<size_t>(0));
}
}  // namespace