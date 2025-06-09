/*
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
#include <iostream>
#include <string>
#include <utility>
#include <vector>
#include "assembly-function.h"
#include "assembly-parser.h"
#include "assembly-program.h"
#include "test/unit/annotations/annotations_emit_test.h"

namespace ark::es2panda::compiler::test {

class AnyInsTest : public ::test::utils::AsmTest {
public:
    AnyInsTest() = default;

    ~AnyInsTest() override = default;

    std::unique_ptr<ark::pandasm::Program> GetCurrentProgram(std::string_view src)
    {
        static constexpr std::string_view FILE_NAME = "dummy.ets";
        std::array<char const *, 4> args = {"./bin/es2panda", "--ets-unnamed",
                                            "--arktsconfig",
                                            "../tools/es2panda/test/unit/any_ins_test/arktsconfig.json"};  // NOLINT(modernize-avoid-c-arrays)

        auto program = GetProgram(args.size(), args.data(), FILE_NAME, src);
        return program;
    }

    void RunAnyInsTest(const std::string_view text)
    {
        std::cout << std::filesystem::current_path().string() << std::endl;
        auto program = GetCurrentProgram(text);
        ASSERT_NE(program, nullptr);
        AssertFuncIns(program.get(), "ETSGLOBAL.foo:void;", true);
    }

    void AssertFuncIns(pandasm::Program *program, const std::string &functionName, bool isStatic)
    {
        const auto &functionTable = isStatic ? program->functionStaticTable : program->functionInstanceTable;
        auto found = functionTable.find(functionName);
        ASSERT_NE(found, functionTable.end()) << "Unexpected function Name: " << functionName;
        // auto func = found->second;
        // func.ins.
    }

private:
    NO_COPY_SEMANTIC(AnyInsTest);
    NO_MOVE_SEMANTIC(AnyInsTest);
};

TEST_F(AnyInsTest, any_ins_test_01)
{
    std::string_view text = R"(
    function foo(){
        let a:number = 1
    })";

    RunAnyInsTest(text);
}

}  // namespace ark::es2panda::compiler::test