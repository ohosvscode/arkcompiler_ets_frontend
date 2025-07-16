/*
 * Copyright (c) 2023-2025 Huawei Device Co., Ltd.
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

class A { }
class B extends A { }

class KlassA {
    public Foo(): String {
        return "KlassA::Foo()";
    }

    public Bar(): String {
        return "KlassA::Bar()";
    }

    // NOTE(vpukhov): Baz order affects override resoluition!
    public Baz(x: A, y: B): String

    public final Baz(x: A, y: A): String

    public Baz(...args: Any[]): Any {
        if (args.length === 2 && args[0] instanceof A) {
            if (args[1] instanceof A) {
                return "KlassA::Baz(A, A)";
            } else if (args[1] instanceof B) {
                return "KlassA::Baz(B, B)";
            }
        }
    }
}

class KlassB extends KlassA {
    public override Foo(): String {
        return "KlassB::Foo()";
    }

    public override Bar(): String {
        return "KlassB::Bar()";
    }

    public override Baz(x: A, y: B): String {
        return "KlassB::Baz(A, B)";
    }
}

class KlassC extends KlassB {
    public override Foo(): String {
        return "KlassC::Foo()";
    }

    public Baz(x: B, y: B): String {
        return "KlassC::Baz(B, B)";
    }

    public final CheckThisAndSuper(): void {
        assertEQ(this.Foo(), "KlassC::Foo()");
        assertEQ(super.Foo(), "KlassB::Foo()");
    }
}

function Foo(x: A, y: B): String
function Foo(x: B, y: B): String

function Foo(...args: Any[]): Any {
    if (args.length !== 2) {
        throw new Error("Foo requires exactly 2 arguments");
    }
    if (args[0] instanceof A && args[1] instanceof B) {
        return "GLOBAL::Foo(A, B)";
    }
    else if (args[0] instanceof B && args[1] instanceof B) {
        return "GLOBAL::Foo(B, B)";
    }

    throw new Error("No matching overload found for given arguments");
}


function Bar(x: int): String
function Bar(x: short): String
function Bar(x: char): String
function Bar(x: double): String

function Bar(...args: Any[]): Any {
    if (args.length !== 1) {
        throw new Error("Bar requires exactly 1 argument");
    }
    const x = args[0];
    const type = typeof x;

    if (type === 'int') {
        return "GLOBAL::Bar(int)";
    } else if (type === 'short') {
        return "GLOBAL::Bar(short)";
    } else if (type === 'char') {
        return "GLOBAL::Bar(char)";
    } else if (type === 'double') {
        return "GLOBAL::Bar(double)";
    }

    throw new Error("No matching overload found for given argument");
}

function Bar2(x: long): String
function Bar2(x: double): String

function Bar2(...args: Any[]): Any {
    if (args.length !== 1) {
        throw new Error("Bar2 requires exactly 1 argument");
    }
    const x = args[0];
    const type = typeof x;

    if (type === 'long') {
        return "GLOBAL::Bar2(long)";
    } else if (type === 'double') {
        return "GLOBAL::Bar2(double)";
    }

    throw new Error("No matching overload found for given argument");
}

function Baz(x: Object): String
function Baz(x: Int): String
function Baz(x: Short): String
function Baz(x: Char): String
function Baz(x: String): String

function Baz(...args: Any[]): Any {
    if (args.length !== 1) {
        throw new Error("Baz requires exactly 1 argument");
    }
    const x = args[0];

    if (x instanceof Int) {  // String 对象
        return "GLOBAL::Baz(Int)";
    } else if (x instanceof Short) {
        return "GLOBAL::Baz(Short)";
    } else if (x instanceof Char) {
        return "GLOBAL::Baz(Char)";
    } else if (typeof x === 'string') {
        return "GLOBAL::Baz(String)";
    } else if (typeof x === 'object') {
        return "GLOBAL::Baz(Object)";
    }

    throw new Error("No matching overload found for given argument");
}

function main(): void {
    let a: KlassA = new KlassA();
    let b: KlassB = new KlassB();
    let c: KlassC = new KlassC();

    assertEQ(a.Foo(), "KlassA::Foo()");
    assertEQ(b.Foo(), "KlassB::Foo()");
    assertEQ(c.Foo(), "KlassC::Foo()");

    let d: KlassA = new KlassC();
    let f: KlassB = new KlassC();

    assertEQ(d.Foo(), "KlassC::Foo()");
    assertEQ(f.Foo(), "KlassC::Foo()");
    assertEQ(c.Bar(), "KlassB::Bar()");

    let objA: A = new A();
    let objB: B = new B();

    assertEQ(c.Baz(objB, objB), "KlassC::Baz(B, B)");
    assertEQ(c.Baz(objA, objB), "KlassB::Baz(A, B)");
    assertEQ(c.Baz(objA, objA), "KlassA::Baz(A, A)");

    c.CheckThisAndSuper();

    assertEQ(Foo(objA, objB), "GLOBAL::Foo(A, B)");
    assertEQ(Foo(objB, objB), "GLOBAL::Foo(B, B)");

    assertEQ(Baz(new Int(1)), "GLOBAL::Baz(Int)");
    assertEQ(Baz(new Char(c'1')), "GLOBAL::Baz(Char)");
    assertEQ(Baz(new Short(1 as short)), "GLOBAL::Baz(Short)");
    assertEQ(Baz("hello"), "GLOBAL::Baz(String)");

    assertEQ(Bar(1), "GLOBAL::Bar(int)");
    assertEQ(Bar(c'1'), "GLOBAL::Bar(char)");
    assertEQ(Bar(3.14), "GLOBAL::Bar(double)");

    assertEQ(Bar2(1), "GLOBAL::Bar2(long)");
    assertEQ(Bar2(1 as long), "GLOBAL::Bar2(long)");
    assertEQ(Bar2(1.1), "GLOBAL::Bar2(double)");

}
