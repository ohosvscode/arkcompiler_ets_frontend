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
    public Baz1(x: A, y: B): String {
        return "KlassA::Baz(B, B)";
    }

    public final Baz2(x: A, y: A): String {
        return "KlassA::Baz(A, A)";
    }

    overload Baz{ Baz1, Baz2 }
}

class KlassB extends KlassA {
    public override Foo(): String {
        return "KlassB::Foo()";
    }

    public override Bar(): String {
        return "KlassB::Bar()";
    }
    //这个重写能生效吗
    public override Baz(x: A, y: B): String {
        return "KlassB::Baz(A, B)";
    }
}

class KlassC extends KlassB {
    public override Foo(): String {
        return "KlassC::Foo()";
    }

    //需要写重载吗
    public Baz(x: B, y: B): String {
        return "KlassC::Baz(B, B)";
    }
    
    public final CheckThisAndSuper(): void {
        assertEQ(this.Foo(), "KlassC::Foo()");
        assertEQ(super.Foo(), "KlassB::Foo()");
    }
}

function Foo1(x: A, y: B): String { return "GLOBAL::Foo(A, B)"; }
function Foo2(x: B, y: B): String { return "GLOBAL::Foo(B, B)"; }

overload Foo{ Foo1, Foo2 }

function Bar11(x: int): String { return "GLOBAL::Bar(int)"; }
function Bar12(x: short): String { return "GLOBAL::Bar(short)"; }
function Bar13(x: char): String { return "GLOBAL::Bar(char)"; }
function Bar14(x: double): String { return "GLOBAL::Bar(double)"; }

overload Bar{ Bar11, Bar12, Bar13, Bar14 }

function Bar21(x: long): String { return "GLOBAL::Bar2(long)"; }
function Bar22(x: double): String { return "GLOBAL::Bar2(double)"; }

overload Bar2{ Bar21, Bar22 }

function Baz5(x: Object): String { return "GLOBAL::Baz(Object)"; }
function Baz1(x: Int): String { return "GLOBAL::Baz(Int)"; }
function Baz2(x: Short): String { return "GLOBAL::Baz(Short)"; }
function Baz3(x: Char): String { return "GLOBAL::Baz(Char)"; }
function Baz4(x: String): String { return "GLOBAL::Baz(String)"; }

overload Baz{ Baz1, Baz2, Baz3, Baz4, Baz5 }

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
