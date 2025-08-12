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

#include "test/utils/asm_test.h"

namespace ark::es2panda::compiler::test {

class UnionCommonPropertyAccessTest : public ::test::utils::AsmTest {
protected:
    pandasm::Ins *FindInst(pandasm::Function *func, pandasm::Opcode opcode)
    {
        auto &ins = func->ins;
        auto found = std::find_if(ins.begin(), ins.end(), [opcode](pandasm::Ins &i) { return i.opcode == opcode; });
        return (found != ins.end()) ? &*(found) : nullptr;
    }

    bool HasId(pandasm::Ins *ins, std::string_view sig)
    {
        for (size_t i = 0; i < ins->IDSize(); ++i) {
            if (ins->GetID(i) == sig) {
                return true;
            }
        }
        return false;
    }
};

TEST_F(UnionCommonPropertyAccessTest, CommonBaseClass1)
{
    std::string_view src = R"(
        class A {
            meth(): number { return 1 }
            fld: number = 2
        }

        class B extends A {
            meth(): number { return 3 }
            fld: number = 4
        }

        class C extends A {
            meth(): number { return 5 }
            fld: number = 6
        }

        function foo(a: B|C) {
            return a.fld + a.meth();
        }
    )";

    auto program = GetCurrentProgram(src);
    ASSERT_NE(program, nullptr);

    auto func = GetFunction("ETSGLOBAL.foo:{UB,C};f64;", program->functionStaticTable);
    ASSERT_NE(func, nullptr);

    auto ldobj = FindInst(func, pandasm::Opcode::LDOBJ_64);
    ASSERT_NE(ldobj, nullptr);
    ASSERT_TRUE(HasId(ldobj, "A.fld"));

    auto call = FindInst(func, pandasm::Opcode::CALL_VIRT_SHORT);
    ASSERT_NE(call, nullptr);
    ASSERT_TRUE(HasId(call, "A.meth:f64;"));
}

TEST_F(UnionCommonPropertyAccessTest, CommonBaseClass2)
{
    std::string_view src = R"(
        class A<T> {
            meth(): number { return 1 }
            fld: number = 2
        }

        class B<T> extends A<T> {
            meth(): number { return 3 }
            fld: number = 4
        }

        function foo(a: B<int>|B<number>) {
            return a.fld + a.meth();
        }
    )";

    auto program = GetCurrentProgram(src);
    ASSERT_NE(program, nullptr);

    auto func = GetFunction("ETSGLOBAL.foo:B;f64;", program->functionStaticTable);
    ASSERT_NE(func, nullptr);

    auto ldobj = FindInst(func, pandasm::Opcode::LDOBJ_64);
    ASSERT_NE(ldobj, nullptr);
    ASSERT_TRUE(HasId(ldobj, "B.fld"));

    auto call = FindInst(func, pandasm::Opcode::CALL_VIRT_SHORT);
    ASSERT_NE(call, nullptr);
    ASSERT_TRUE(HasId(call, "B.meth:f64;"));
}

TEST_F(UnionCommonPropertyAccessTest, CommonBaseClass3)
{
    std::string_view src = R"(
        class A<T> {
            meth(): number { return 1 }
            fld: number = 2
        }

        class B1<T> extends A<T> {
            meth(): number { return 3 }
            fld: number = 4
        }

        class B2<T> extends A<T> {
            meth(): number { return 5 }
            fld: number = 6
        }

        function foo(a: B1<int>|B2<number>) {
            return a.fld + a.meth();
        }
    )";

    auto program = GetCurrentProgram(src);
    ASSERT_NE(program, nullptr);

    auto record = GetRecord("%%union_prop-B1$Int$_B2$Double$", program);
    ASSERT_NE(record, nullptr);

    auto &fields = record->fieldList;
    auto it = std::find_if(fields.begin(), fields.end(), [](const pandasm::Field &f) { return f.name == "fld"; });
    ASSERT_NE(it, fields.end());

    ASSERT_NE(GetFunction("%%union_prop-B1$Int$_B2$Double$.meth:f64;", program->functionInstanceTable), nullptr);

    auto func = GetFunction("ETSGLOBAL.foo:{UB1,B2};f64;", program->functionStaticTable);
    ASSERT_NE(func, nullptr);

    auto ldobj = FindInst(func, pandasm::Opcode::ETS_LDOBJ_NAME_64);
    ASSERT_NE(ldobj, nullptr);
    ASSERT_TRUE(HasId(ldobj, "%%union_prop-B1$Int$_B2$Double$.fld"));

    auto call = FindInst(func, pandasm::Opcode::ETS_CALL_NAME_SHORT);
    ASSERT_NE(call, nullptr);
    ASSERT_TRUE(HasId(call, "%%union_prop-B1$Int$_B2$Double$.meth:f64;"));
}

TEST_F(UnionCommonPropertyAccessTest, CommonBaseClass4)
{
    std::string_view src = R"(
        class A {}
        class B {}

        function foo(a: A|B) {
            return a.toString();
        }
    )";

    auto program = GetCurrentProgram(src);
    ASSERT_NE(program, nullptr);

    auto func = GetFunction("ETSGLOBAL.foo:{UA,B};std.core.String;", program->functionStaticTable);
    ASSERT_NE(func, nullptr);

    auto call = FindInst(func, pandasm::Opcode::CALL_VIRT_SHORT);
    ASSERT_NE(call, nullptr);
    ASSERT_TRUE(HasId(call, "std.core.Object.toString:std.core.String;"));
}

TEST_F(UnionCommonPropertyAccessTest, QualifiedClassName)
{
    std::string_view src = R"(
        namespace NS {
            export class A {
                meth(): number { return 0 }
                fld: number
            }

            export class B extends A {
                meth(): number { return 1 }
                fld: number
            }
        }

        export class B extends NS.A {
            meth(): number { return 3 }
            fld: number
        }

        function foo(a: NS.B|B) {
            return a.fld + a.meth();
        }
    )";

    auto program = GetCurrentProgram(src);
    ASSERT_NE(program, nullptr);

    auto func = GetFunction("ETSGLOBAL.foo:{UB,NS.B};f64;", program->functionStaticTable);
    ASSERT_NE(func, nullptr);

    auto ldobj = FindInst(func, pandasm::Opcode::LDOBJ_64);
    ASSERT_NE(ldobj, nullptr);
    ASSERT_TRUE(HasId(ldobj, "NS.A.fld"));

    auto call = FindInst(func, pandasm::Opcode::CALL_VIRT_SHORT);
    ASSERT_NE(call, nullptr);
    ASSERT_TRUE(HasId(call, "NS.A.meth:f64;"));
}

TEST_F(UnionCommonPropertyAccessTest, QualifiedClassName2)
{
    std::string_view src = R"(
        namespace NS {
            export class A {}
            export class B {}
        }

        function foo(a: NS.A|NS.B) {
            return a.toString();
        }
    )";

    auto program = GetCurrentProgram(src);
    ASSERT_NE(program, nullptr);

    auto func = GetFunction("ETSGLOBAL.foo:{UNS.A,NS.B};std.core.String;", program->functionStaticTable);
    ASSERT_NE(func, nullptr);

    auto call = FindInst(func, pandasm::Opcode::CALL_VIRT_SHORT);
    ASSERT_NE(call, nullptr);
    ASSERT_TRUE(HasId(call, "std.core.Object.toString:std.core.String;"));
}

TEST_F(UnionCommonPropertyAccessTest, ImplementInterface)
{
    std::string_view src = R"(
        namespace NS {
            export interface A<T> {
                meth(): number
                fld : number
            }
            export class B<T> implements A<T> {
                meth(): number { return 1 }
                fld: number = 2
            }
        }
        class B<T> implements NS.A<T> {
            meth(): number { return 3 }
            fld: number = 4
        }

        function foo(a: NS.B<Int>|B<Number>) {
            return a.fld + a.meth()
        }
    )";

    auto program = GetCurrentProgram(src);
    ASSERT_NE(program, nullptr);

    auto record = GetRecord("%%union_prop-NS_B$Int$_B$Double$", program);
    ASSERT_NE(record, nullptr);

    auto &fields = record->fieldList;
    auto it = std::find_if(fields.begin(), fields.end(), [](const pandasm::Field &f) { return f.name == "fld"; });
    ASSERT_NE(it, fields.end());

    ASSERT_NE(GetFunction("%%union_prop-NS_B$Int$_B$Double$.meth:f64;", program->functionInstanceTable), nullptr);

    auto func = GetFunction("ETSGLOBAL.foo:{UB,NS.B};f64;", program->functionStaticTable);
    ASSERT_NE(func, nullptr);

    auto ldobj = FindInst(func, pandasm::Opcode::ETS_LDOBJ_NAME_64);
    ASSERT_NE(ldobj, nullptr);
    ASSERT_TRUE(HasId(ldobj, "%%union_prop-NS_B$Int$_B$Double$.fld"));

    auto call = FindInst(func, pandasm::Opcode::ETS_CALL_NAME_SHORT);
    ASSERT_NE(call, nullptr);
    ASSERT_TRUE(HasId(call, "%%union_prop-NS_B$Int$_B$Double$.meth:f64;"));
}

TEST_F(UnionCommonPropertyAccessTest, Required)
{
    std::string_view src = R"(
        class Base {
            a? : number
        }

        namespace NS {
            export class A extends Base {}
        }

        class B extends Base {}

        function foo(x: Required<NS.A>|Required<B>) {
            return x.a.toString();
        }

        function bar(): Required<NS.A> {
            return {a: 10}
        }

        foo(bar())
    )";

    auto program = GetCurrentProgram(src);
    ASSERT_NE(program, nullptr);

    auto func = GetFunction("ETSGLOBAL.foo:{UB,NS.A};std.core.String;", program->functionStaticTable);
    ASSERT_NE(func, nullptr);

    auto ldobj = FindInst(func, pandasm::Opcode::LDOBJ_OBJ);
    ASSERT_NE(ldobj, nullptr);
    ASSERT_TRUE(HasId(ldobj, "Base.a"));

    auto call = FindInst(func, pandasm::Opcode::CALL_SHORT);
    ASSERT_NE(call, nullptr);
    ASSERT_TRUE(HasId(call, "std.core.Double.toString:std.core.String;"));
}

TEST_F(UnionCommonPropertyAccessTest, Partial)
{
    std::string_view src = R"(
        class Base {
            a? : number
        }

        namespace NS {
            export class A extends Base {}
        }

        class B extends Base {}

        function foo(x: Partial<NS.A>|Partial<B>) {
            return x.a!.toString();
        }

        function bar(): Partial<NS.A> {
            return {a: 10}
        }

        foo(bar())
    )";

    auto program = GetCurrentProgram(src);
    ASSERT_NE(program, nullptr);

    auto func = GetFunction("ETSGLOBAL.foo:{UB$partial,NS.A$partial};std.core.String;", program->functionStaticTable);
    ASSERT_NE(func, nullptr);

    auto ldobj = FindInst(func, pandasm::Opcode::LDOBJ_OBJ);
    ASSERT_NE(ldobj, nullptr);
    ASSERT_TRUE(HasId(ldobj, "Base.a"));

    auto call = FindInst(func, pandasm::Opcode::CALL_SHORT);
    ASSERT_NE(call, nullptr);
    ASSERT_TRUE(HasId(call, "std.core.Double.toString:std.core.String;"));
}

}  // namespace ark::es2panda::compiler::test
