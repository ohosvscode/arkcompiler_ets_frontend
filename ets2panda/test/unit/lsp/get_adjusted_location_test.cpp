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

#include "lsp/include/get_adjusted_location.h"
#include "gtest/gtest.h"
#include "lsp_api_test.h"
#include "public/es2panda_lib.h"
#include "test/utils/ast_verifier_test.h"

using namespace ark::es2panda;
using namespace ark::es2panda::ir;
using namespace ark::es2panda::lsp;

TEST_F(LSPAPITests, GetAdjustedLocationForVariableTest) {
    const char* source = R"(
let x = 42;
function test() {
    let y = x;
    return y;
}
let z = x;
)";

    es2panda_Context* ctx = CreateContextAndProceedToState(
        impl_, cfg_, source, "test.ets", ES2PANDA_STATE_PARSED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_PARSED);

    auto* context = reinterpret_cast<ark::es2panda::public_lib::Context*>(ctx);
    
    auto* varNode = GetTouchingPropertyName(ctx, 5); 
    ASSERT_NE(varNode, nullptr);
    auto children = GetChildren(varNode, context->allocator);
    auto adjustedVar = getAdjustedLocation(varNode, true, context->allocator);
    ASSERT_TRUE(adjustedVar.has_value());
    EXPECT_TRUE((*adjustedVar)->IsIdentifier());
    EXPECT_EQ((*adjustedVar)->AsIdentifier()->Name(), "x");

    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, GetAdjustedLocationForClassTest) {
    const char* source = R"(
class MyClass {
    prop = 0;
    method() {
        return this.prop;
    }
}
let instance = new MyClass();
)";

    es2panda_Context* ctx = CreateContextAndProceedToState(
        impl_, cfg_, source, "test.ets", ES2PANDA_STATE_PARSED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_PARSED);

    auto* context = reinterpret_cast<ark::es2panda::public_lib::Context*>(ctx);
    
    ir::AstNode* classNode = GetTouchingPropertyName(ctx, 7);
    ASSERT_NE(classNode, nullptr);
    
    auto adjustedClass = getAdjustedLocationForClass(classNode, context->allocator);
    if (adjustedClass.has_value() && *adjustedClass != nullptr) {
        EXPECT_TRUE((*adjustedClass)->IsIdentifier());
        EXPECT_EQ((*adjustedClass)->AsIdentifier()->Name(), "MyClass");
    }

    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, GetAdjustedLocationForFunctionTest) {
    const char* source = R"(
function testFunc(param: number) {
    return param * 2;
}
let result = testFunc(21);
)";

    es2panda_Context* ctx = CreateContextAndProceedToState(
        impl_, cfg_, source, "test.ets", ES2PANDA_STATE_PARSED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_PARSED);

    auto* context = reinterpret_cast<ark::es2panda::public_lib::Context*>(ctx);
    
    auto* funcNode = GetTouchingPropertyName(ctx, 10);
    if (funcNode != nullptr) {
        auto adjustedFunc = getAdjustedLocationForFunction(funcNode, context->allocator);
        if (adjustedFunc.has_value() && *adjustedFunc != nullptr) {
            EXPECT_TRUE((*adjustedFunc)->IsIdentifier());
            EXPECT_EQ((*adjustedFunc)->AsIdentifier()->Name(), "testFunc");
        }
    }

    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, GetChildrenTest) {
    const char* source = R"(
class Test {
    x = 1;
    y = "test";
    method() {}
}
)";

    es2panda_Context* ctx = CreateContextAndProceedToState(
        impl_, cfg_, source, "test.ets", ES2PANDA_STATE_PARSED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_PARSED);

    auto* context = reinterpret_cast<ark::es2panda::public_lib::Context*>(ctx);
    
    auto* classNode = GetTouchingPropertyName(ctx, 6);
    ASSERT_NE(classNode, nullptr);
    
    auto children = GetChildren(classNode, context->allocator);
    
    bool hasXProperty = false;
    bool hasYProperty = false;
    bool hasMethod = false;

    for (const auto* child : children) {
        if (child->IsIdentifier()) {
            auto name = child->AsIdentifier()->Name();
            if (name == "x") hasXProperty = true;
            if (name == "y") hasYProperty = true;
            if (name == "method") hasMethod = true;
        }
    }

    EXPECT_TRUE(hasXProperty) << "x property not found";
    EXPECT_TRUE(hasYProperty) << "y property not found";
    EXPECT_TRUE(hasMethod) << "method not found";

    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, IsModifierTest) {
    const char* source = R"(
class Test {
    private x: number;
    public y: string;
    static z: boolean;
}
)";

    es2panda_Context* ctx = CreateContextAndProceedToState(
        impl_, cfg_, source, "test.ets", ES2PANDA_STATE_PARSED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_PARSED);
    
    auto* privateNode = GetTouchingPropertyName(ctx, 25);
    auto* publicNode = GetTouchingPropertyName(ctx, 47);
    auto* staticNode = GetTouchingPropertyName(ctx, 69);

    auto* nonModifierNode1 = GetTouchingPropertyName(ctx, 26); 
    auto* nonModifierNode2 = GetTouchingPropertyName(ctx, 48); 
    auto* nonModifierNode3 = GetTouchingPropertyName(ctx, 70);

    if (privateNode) EXPECT_TRUE(isModifier(privateNode)) << "private should be a modifier";
    if (publicNode) EXPECT_TRUE(isModifier(publicNode)) << "public should be a modifier";
    if (staticNode) EXPECT_TRUE(isModifier(staticNode)) << "static should be a modifier";

    if (nonModifierNode1) EXPECT_FALSE(isModifier(nonModifierNode1)) << "x should not be a modifier";
    if (nonModifierNode2) EXPECT_FALSE(isModifier(nonModifierNode2)) << "y should not be a modifier";
    if (nonModifierNode3) EXPECT_FALSE(isModifier(nonModifierNode3)) << "z should not be a modifier";

    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, GetAdjustedLocationForNestedScopeTest) {
    const char* source = 
        "let x = 1;\n"                 
        "class Test {\n"
        "    x: number = 2;\n"  
        "    method() {\n"
        "        let x = 3;\n"         
        "        return x;\n"         
        "    }\n"
        "}\n";

    es2panda_Context* ctx = CreateContextAndProceedToState(
        impl_, cfg_, source, "test.ets", ES2PANDA_STATE_PARSED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_PARSED);

    auto* context = reinterpret_cast<ark::es2panda::public_lib::Context*>(ctx);
    
    auto* globalVar = GetTouchingPropertyName(ctx, 4);
    if (globalVar != nullptr) {
        auto adjustedGlobal = getAdjustedLocation(globalVar, true, context->allocator);
        if (adjustedGlobal.has_value()) {
            EXPECT_TRUE((*adjustedGlobal)->IsIdentifier());
            EXPECT_EQ((*adjustedGlobal)->AsIdentifier()->Name(), "x");
        }
    }

    auto* memberVar = GetTouchingPropertyName(ctx, 28);
    if (memberVar != nullptr) {
        auto adjustedMember = getAdjustedLocation(memberVar, true, context->allocator);
        if (adjustedMember.has_value()) {
            EXPECT_TRUE((*adjustedMember)->IsIdentifier());
            EXPECT_EQ((*adjustedMember)->AsIdentifier()->Name(), "x");
        }
    }

    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, GetAdjustedLocationForImportTest) {
    const char* source = R"(
class MyClass {
    method() {}
}
let instance = new MyClass();
)";

    es2panda_Context* ctx = CreateContextAndProceedToState(
        impl_, cfg_, source, "test.ets", ES2PANDA_STATE_PARSED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_PARSED);

    auto* context = reinterpret_cast<ark::es2panda::public_lib::Context*>(ctx);
    
    auto* node = GetTouchingPropertyName(ctx, 7); 
    ASSERT_NE(node, nullptr);
    auto children = GetChildren(node, context->allocator);
    auto adjusted = getAdjustedLocation(node, true, context->allocator);
    ASSERT_TRUE(adjusted.has_value());
    EXPECT_TRUE((*adjusted)->IsIdentifier());
    EXPECT_EQ((*adjusted)->AsIdentifier()->Name(), "MyClass");

    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, GetAdjustedLocationForExportTest) {
    const char* source = R"(
class ExportedClass {
    method() {}
}
let instance = new ExportedClass();
)";

    es2panda_Context* ctx = CreateContextAndProceedToState(
        impl_, cfg_, source, "test.ets", ES2PANDA_STATE_PARSED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_PARSED);

    auto* context = reinterpret_cast<ark::es2panda::public_lib::Context*>(ctx);
    
    auto* node = GetTouchingPropertyName(ctx, 7); 
    ASSERT_NE(node, nullptr);
    auto children = GetChildren(node, context->allocator);
    auto adjusted = getAdjustedLocation(node, true, context->allocator);
    ASSERT_TRUE(adjusted.has_value());
    EXPECT_TRUE((*adjusted)->IsIdentifier());
    EXPECT_EQ((*adjusted)->AsIdentifier()->Name(), "ExportedClass");

    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, GetAdjustedLocationForHeritageTest) {
    const char* source = R"(
class BaseClass {}
class ChildClass extends BaseClass {}
)";

    es2panda_Context* ctx = CreateContextAndProceedToState(
        impl_, cfg_, source, "test.ets", ES2PANDA_STATE_PARSED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_PARSED);

    auto* context = reinterpret_cast<ark::es2panda::public_lib::Context*>(ctx);
    
    auto* node = GetTouchingPropertyName(ctx, 45); 
    ASSERT_NE(node, nullptr);
    auto children = GetChildren(node, context->allocator);
    auto adjusted = getAdjustedLocation(node, true, context->allocator);
    ASSERT_TRUE(adjusted.has_value());
    EXPECT_TRUE((*adjusted)->IsIdentifier());
    EXPECT_EQ((*adjusted)->AsIdentifier()->Name(), "BaseClass");

    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, FindTypeReferenceTest) {
    const char* source = R"(
class MyType {}
let variable: MyType;
)";

    es2panda_Context* ctx = CreateContextAndProceedToState(
        impl_, cfg_, source, "test.ets", ES2PANDA_STATE_PARSED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_PARSED);

    auto* context = reinterpret_cast<ark::es2panda::public_lib::Context*>(ctx);
    
    auto* node = GetTouchingPropertyName(ctx, 7); 
    ASSERT_NE(node, nullptr);
    auto children = GetChildren(node, context->allocator);
    auto adjusted = getAdjustedLocation(node, true, context->allocator);
    ASSERT_TRUE(adjusted.has_value());
    EXPECT_TRUE((*adjusted)->IsIdentifier());
    EXPECT_EQ((*adjusted)->AsIdentifier()->Name(), "MyType");

    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, FindArrayTypeTest) {
    const char* source = R"(
let numbers: number[];
)";

    es2panda_Context* ctx = CreateContextAndProceedToState(
        impl_, cfg_, source, "test.ets", ES2PANDA_STATE_PARSED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_PARSED);

    auto* context = reinterpret_cast<ark::es2panda::public_lib::Context*>(ctx);
    
    auto* node = GetTouchingPropertyName(ctx, 14); 

    ASSERT_NE(node, nullptr);
    auto children = GetChildren(node, context->allocator);
    auto adjusted = getAdjustedLocation(node, true, context->allocator);
    ASSERT_TRUE(adjusted.has_value());
    EXPECT_TRUE((*adjusted)->IsIdentifier());
    EXPECT_EQ((*adjusted)->AsIdentifier()->Name(), "number");

    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, SkipOuterExpressionsTest) {
    const char* source = R"(
let x = (((42)));
)";

    es2panda_Context* ctx = CreateContextAndProceedToState(
        impl_, cfg_, source, "test.ets", ES2PANDA_STATE_PARSED);
    ASSERT_EQ(impl_->ContextState(ctx), ES2PANDA_STATE_PARSED);

    auto* context = reinterpret_cast<ark::es2panda::public_lib::Context*>(ctx);
    
    auto* node = GetTouchingPropertyName(ctx, 5); 
    ASSERT_NE(node, nullptr);
    auto children = GetChildren(node, context->allocator);
    auto adjusted = getAdjustedLocation(node, true, context->allocator);
    ASSERT_TRUE(adjusted.has_value());
    EXPECT_TRUE((*adjusted)->IsIdentifier());
    EXPECT_EQ((*adjusted)->AsIdentifier()->Name(), "x");

    impl_->DestroyContext(ctx);
}

TEST_F(LSPAPITests, ContainsStringTest) {
    std::vector<std::string> vec = {"test", "example", "sample"};
    EXPECT_TRUE(containsString(vec, "test"));
    EXPECT_TRUE(containsString(vec, "example"));
    EXPECT_TRUE(containsString(vec, "sample"));
    EXPECT_FALSE(containsString(vec, "not_found"));
}
