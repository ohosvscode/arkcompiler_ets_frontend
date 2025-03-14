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

#include "gtest/gtest.h"
#include "util/nameMangler.h"
#include "util/ustring.h"

using ark::es2panda::util::NameMangler;
using ark::es2panda::util::StringView;

class TestNameMangling : public ::testing::Test {
protected:
    NameMangler *mangler = nullptr;

    void SetUp() override
    {
        mangler = new NameMangler();
    }
};

TEST_F(TestNameMangling, annotationNameGen)
{
    std::string mangledName =
        mangler->CreateMangledNameByTypeAndName(NameMangler::LangFeatureType::ANNOTATION, "TestAnnotation");
    std::string expectedResult = "%%-annotation-TestAnnotation";

    EXPECT_EQ(mangledName, expectedResult);
}

TEST_F(TestNameMangling, asyncNameGen)
{
    std::string mangledName = mangler->CreateMangledNameByTypeAndName(NameMangler::LangFeatureType::ASYNC, "testFunc");
    std::string expectedResult = "%%-async-testFunc";

    EXPECT_EQ(mangledName, expectedResult);
}

TEST_F(TestNameMangling, enumNameGen)
{
    std::string mangledName = mangler->CreateMangledNameByTypeAndName(NameMangler::LangFeatureType::ENUM, "TestEnum");
    std::string expectedResult = "%%-enum-TestEnum";

    EXPECT_EQ(mangledName, expectedResult);
}

TEST_F(TestNameMangling, getterNameGen)
{
    std::string mangledName = mangler->CreateMangledNameByTypeAndName(NameMangler::LangFeatureType::GET, "myProp");
    std::string expectedResult = "%%-get-myProp";

    EXPECT_EQ(mangledName, expectedResult);
}

TEST_F(TestNameMangling, literalArrayNameGen)
{
    std::string mangledName =
        mangler->CreateMangledNameByTypeAndName(NameMangler::LangFeatureType::LIT_ARRAY, "myArray");
    std::string expectedResult = "%%-lit_array-myArray";

    EXPECT_EQ(mangledName, expectedResult);
}

TEST_F(TestNameMangling, localClassNameGen)
{
    std::string mangledName =
        mangler->CreateMangledNameByTypeAndName(NameMangler::LangFeatureType::LOCAL_CLASS, "TestLocalClass");
    std::string expectedResult = "%%-local_class-TestLocalClass-0";

    EXPECT_EQ(mangledName, expectedResult);

    mangledName = mangler->CreateMangledNameByTypeAndName(NameMangler::LangFeatureType::LOCAL_CLASS, "MyLocalClass");
    expectedResult = "%%-local_class-MyLocalClass-1";

    EXPECT_EQ(mangledName, expectedResult);
}

TEST_F(TestNameMangling, partialNameGen)
{
    std::string mangledName =
        mangler->CreateMangledNameByTypeAndName(NameMangler::LangFeatureType::PARTIAL, "MyPartialClass");
    std::string expectedResult = "%%-partial-MyPartialClass";

    EXPECT_EQ(mangledName, expectedResult);
}

TEST_F(TestNameMangling, propertyNameGen)
{
    std::string mangledName = mangler->CreateMangledNameByTypeAndName(NameMangler::LangFeatureType::PROPERTY, "myProp");
    std::string expectedResult = "%%-property-myProp";

    EXPECT_EQ(mangledName, expectedResult);
}

TEST_F(TestNameMangling, setterNameGen)
{
    std::string mangledName = mangler->CreateMangledNameByTypeAndName(NameMangler::LangFeatureType::SET, "myProp");
    std::string expectedResult = "%%-set-myProp";

    EXPECT_EQ(mangledName, expectedResult);
}

TEST_F(TestNameMangling, lambdaInvokeNameGen)
{
    std::string mangledName = mangler->CreateMangledNameForLambdaInvoke();
    std::string expectedResult = "%%-lambda_invoke-0";

    EXPECT_EQ(mangledName, expectedResult);

    mangledName = mangler->CreateMangledNameForLambdaInvoke();
    expectedResult = "%%-lambda_invoke-1";

    EXPECT_EQ(mangledName, expectedResult);
}

TEST_F(TestNameMangling, lambdaObjNameGen)
{
    std::string lambdaInvokeName = mangler->CreateMangledNameForLambdaInvoke();
    std::string mangledName = mangler->CreateMangledNameForLambdaObject(StringView(lambdaInvokeName));
    std::string expectedResult = "%%-lambda_obj-lambda_invoke-0";

    EXPECT_EQ(mangledName, expectedResult);

    lambdaInvokeName = mangler->CreateMangledNameForLambdaInvoke();
    mangledName = mangler->CreateMangledNameForLambdaObject(StringView(lambdaInvokeName));
    expectedResult = "%%-lambda_obj-lambda_invoke-1";

    EXPECT_EQ(mangledName, expectedResult);
}

TEST_F(TestNameMangling, unionPropNameGen)
{
    std::string mangledName =
        mangler->CreateMangledNameForUnionProperty(StringView("std.core.Double"), StringView("myProp"));
    std::string expectedResult = "%%-union_prop-std_core_Double-myProp";

    EXPECT_EQ(mangledName, expectedResult);
}

TEST_F(TestNameMangling, literalArrayPropNameGen)
{
    std::string mangledName =
        mangler->CreateMangledNameForLiteralArrayProperty(StringView("TestClass"), StringView("myFieldName"));
    std::string expectedResult = "%%-lit_array_prop-TestClass-myFieldName";

    EXPECT_EQ(mangledName, expectedResult);
}

TEST_F(TestNameMangling, arrayTypeNameGen)
{
    std::string mangledName = mangler->CreateMangledNameForArrayType(StringView("MyClassName"), "classPropName");
    std::string expectedResult = "%%-array_type-MyClassName-classPropName";

    EXPECT_EQ(mangledName, expectedResult);
}

TEST_F(TestNameMangling, moduleInitNameGen)
{
    std::string mangledName = mangler->CreateMangledNameForModuleInit();
    std::string expectedResult = "%%_init_%%";

    EXPECT_EQ(mangledName, expectedResult);
}
