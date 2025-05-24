"use static"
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

function foo(param? : Object)
{
   for (let i? of "blablabla") { }
}

function foo(b : int, a : int = 10, c : int = 15) : int
{
    return a + b;
}

class Door {
    private _width: int;
    native get width(): int {
        return this._width;
    }
}

abstract class A{
    abstract constructor(val: int);
};

let a: (c: int, b: int) => char rethrows;

function foo(undefined int) { return 1}

type 123 = int;

type null = byte;

type this = Object;

const x;

function f(a): void {}

function foo(...q: FixedArray<int>, ...p: FixedArray<int>): int {
    return q.length + p.length;
}

function foo(...p: Object): Object {
    return new Object();
}

function foo(...p: int): int {
    return 1;
}

function foo(a: int, ...p): int {
    return a;
}

class A {
  class B {
    public x: int;
  }
}

class A {
  private interface I { fee(): int }
}

class B implements A.I {
  public override fee(): int {
    return 1;
  }
}

class A {
  class B {
    i: int = 1;
  }
  getInner(): B {
    return new B();
  }
}

class A {
  class B {
    foo(): int {
      return 1;
    }
  }
  getInner(): B {
    return new B();
  }
}

function foo(... a: byte): void {}
native function foo(... b: byte): long;

function min(v: double, u: double): double {
    assertTrue(false)
    return v < u ? v : u;
}

class D1 {
  internal getValue(): int { return 1 }
}

function foo<T, U>(a: T, case: U): T {
    return a;
}

function foo<T, U>(a: T, case: U): T {
    return a;
}

let ,abc = 0;

declare async function foo(): Promise<void>

declare function addResult(): number;

function main(): void {
    try {
        throw new Exception();
    } catch () {
        //Do something.
    }
    try {
        throw new Exception();
    } catch (e = 0) {
        //Do something.
    }

    assertTrue(foo(), undefined);

    f(0);

    let a10: A = new A();
    assertTrue(a10.getInner().i ==  2); // #22840 assertEQ incorrect check types of operands

    let instance_A: A = new A(2, 3);
    let instanc_A: A = new A(2);

    let instance0: D0 = new D0();
    instance0.x;

    let instance1: D1 = new D1();
    instance1.getValue();

    let b: A = new A();
    assertTrue(b.getInner().foo() == 1); // #22840 assertEQ incorrect check types of operands

    min(1.0, 1.0)
    let let = 0;
    let const = 0;
    let new = 0;
    foo<Long, Boolean>(new Long(), new Boolean(true))
    foo<Long, Boolean>(new Long(), new Boolean(true))
    f();
}

/* @@? 19:14 Error SyntaxError: Optional variable is not allowed in for of statements. */
/* @@? 29:29 Error TypeError: Native, Abstract and Declare methods cannot have body. */
/* @@? 35:14 Error SyntaxError: The modifier for a constructor should be limited to access modifiers (private, internal, protected, public), and 'native' modifiers. */
/* @@? 38:41 Error SyntaxError: Only 'throws' can be used with function types. */
/* @@? 40:14 Error SyntaxError: Parameter declaration should have an explicit type annotation. */
/* @@? 40:14 Error SyntaxError: Unexpected token, expected ',' or ')'. */
/* @@? 40:14 Error SyntaxError: Unexpected token, expected an identifier. */
/* @@? 40:24 Error SyntaxError: Unexpected token 'int'. */
/* @@? 40:27 Error SyntaxError: Unexpected token ')'. */
/* @@? 40:29 Error SyntaxError: Unexpected token '{'. */
/* @@? 40:31 Error SyntaxError: return keyword should be used in function body. */
/* @@? 40:38 Error TypeError: All return statements in the function should be empty or have a value. */
/* @@? 42:1 Error TypeError: Unresolved reference type */
/* @@? 42:6 Error SyntaxError: Unexpected token '123'. */
/* @@? 42:6 Error TypeError: Invalid left-hand side of assignment expression */
/* @@? 42:10 Error SyntaxError: Invalid left-hand side in assignment expression. */
/* @@? 42:12 Error SyntaxError: Unexpected token 'int'. */
/* @@? 44:6 Error SyntaxError: Unexpected token 'null'. */
/* @@? 44:6 Error TypeError: Invalid left-hand side of assignment expression */
/* @@? 44:11 Error SyntaxError: Invalid left-hand side in assignment expression. */
/* @@? 44:13 Error SyntaxError: Unexpected token 'byte'. */
/* @@? 46:6 Error SyntaxError: Unexpected token 'this'. */
/* @@? 46:6 Error TypeError: Invalid left-hand side of assignment expression */
/* @@? 46:6 Error TypeError: Cannot reference 'this' in this context. */
/* @@? 46:11 Error SyntaxError: Invalid left-hand side in assignment expression. */
/* @@? 48:8 Error SyntaxError: Variable must be initialized or it's type must be declared. */
/* @@? 48:8 Error TypeError: Missing initializer in const declaration */
/* @@? 50:12 Error TypeError: The type of parameter 'a' cannot be inferred */
/* @@? 50:13 Error SyntaxError: Parameter declaration should have an explicit type annotation. */
/* @@? 52:35 Error SyntaxError: Rest parameter must be the last formal parameter. */
/* @@? 52:37 Error SyntaxError: Unexpected token '...'. */
/* @@? 52:40 Error SyntaxError: Unexpected token 'p'. */
/* @@? 52:43 Error SyntaxError: Label must be followed by a loop statement. */
/* @@? 52:43 Error TypeError: Unresolved reference FixedArray */
/* @@? 52:58 Error SyntaxError: Unexpected token, expected '('. */
/* @@? 52:59 Error SyntaxError: Unexpected token ':'. */
/* @@? 52:61 Error SyntaxError: Unexpected token, expected ',' or ')'. */
/* @@? 52:61 Error SyntaxError: Unexpected token 'int'. */
/* @@? 52:65 Error SyntaxError: Unexpected token '{'. */
/* @@? 53:5 Error SyntaxError: return keyword should be used in function body. */
/* @@? 53:12 Error TypeError: All return statements in the function should be empty or have a value. */
/* @@? 53:12 Error TypeError: Unresolved reference q */
/* @@? 53:23 Error TypeError: Unresolved reference p */
/* @@? 56:14 Error SyntaxError: Rest parameter should be either array or tuple type. */
/* @@? 64:26 Error SyntaxError: Parameter declaration should have an explicit type annotation. */
/* @@? 68:7 Error TypeError: Merging declarations is not supported, please keep all definitions of classes, interfaces and enums compact in the codebase! */
/* @@? 68:7 Error TypeError: Variable 'A' has already been declared. */
/* @@? 69:3 Error SyntaxError: Unexpected token. A constructor, method, accessor, or property was expected. */
/* @@? 74:7 Error TypeError: Merging declarations is not supported, please keep all definitions of classes, interfaces and enums compact in the codebase! */
/* @@? 74:7 Error TypeError: Variable 'A' has already been declared. */
/* @@? 75:11 Error SyntaxError: Unexpected token. A constructor, method, accessor, or property was expected. */
/* @@? 78:20 Error TypeError: Interface expected here. */
/* @@? 78:22 Error TypeError: 'I' type does not exist. */
/* @@? 79:22 Error TypeError: Method fee(): int in B not overriding any method */
/* @@? 84:7 Error TypeError: Merging declarations is not supported, please keep all definitions of classes, interfaces and enums compact in the codebase! */
/* @@? 84:7 Error TypeError: Variable 'A' has already been declared. */
/* @@? 85:3 Error SyntaxError: Unexpected token. A constructor, method, accessor, or property was expected. */
/* @@? 93:7 Error TypeError: Variable 'A' has already been declared. */
/* @@? 93:7 Error TypeError: Merging declarations is not supported, please keep all definitions of classes, interfaces and enums compact in the codebase! */
/* @@? 94:3 Error SyntaxError: Unexpected token. A constructor, method, accessor, or property was expected. */
/* @@? 116:26 Error SyntaxError: Unexpected token, expected an identifier. */
/* @@? 116:26 Error SyntaxError: Parameter declaration should have an explicit type annotation. */
/* @@? 116:26 Error SyntaxError: Unexpected token, expected ',' or ')'. */
/* @@? 116:26 Error SyntaxError: Unexpected token 'case'. */
/* @@? 116:30 Error SyntaxError: Unexpected token ':'. */
/* @@? 116:32 Error SyntaxError: Unexpected token 'U'. */
/* @@? 116:32 Error TypeError: Unresolved reference U */
/* @@? 116:33 Error SyntaxError: Unexpected token ')'. */
/* @@? 116:34 Error SyntaxError: Unexpected token ':'. */
/* @@? 116:36 Error SyntaxError: Unexpected token 'T'. */
/* @@? 116:36 Error TypeError: Unresolved reference T */
/* @@? 116:38 Error SyntaxError: Unexpected token '{'. */
/* @@? 117:5 Error SyntaxError: return keyword should be used in function body. */
/* @@? 117:12 Error TypeError: All return statements in the function should be empty or have a value. */
/* @@? 120:26 Error SyntaxError: Parameter declaration should have an explicit type annotation. */
/* @@? 120:26 Error SyntaxError: Unexpected token 'case'. */
/* @@? 120:26 Error SyntaxError: Unexpected token, expected ',' or ')'. */
/* @@? 120:26 Error SyntaxError: Unexpected token, expected an identifier. */
/* @@? 120:30 Error SyntaxError: Unexpected token ':'. */
/* @@? 120:32 Error SyntaxError: Unexpected token 'U'. */
/* @@? 120:33 Error SyntaxError: Unexpected token ')'. */
/* @@? 120:34 Error SyntaxError: Unexpected token ':'. */
/* @@? 120:36 Error SyntaxError: Unexpected token 'T'. */
/* @@? 120:38 Error SyntaxError: Unexpected token '{'. */
/* @@? 121:5 Error SyntaxError: return keyword should be used in function body. */
/* @@? 121:12 Error TypeError: All return statements in the function should be empty or have a value. */
/* @@? 124:5 Error SyntaxError: Identifier expected, got ','. */
/* @@? 124:6 Error SyntaxError: Variable must be initialized or it's type must be declared. */
/* @@? 124:6 Error SyntaxError: Unexpected token 'abc'. */
/* @@? 124:6 Error TypeError: Unresolved reference abc */
/* @@? 128:1 Error SyntaxError: The modifier async cannot be used in an ambient context. */
/* @@? 133:14 Error SyntaxError: Unexpected token, expected an identifier. */
/* @@? 138:16 Error SyntaxError: Unexpected token '='. */
/* @@? 138:16 Error SyntaxError: Expected '{', got '='. */
/* @@? 138:16 Error SyntaxError: Expected ')', got '='. */
/* @@? 138:16 Error SyntaxError: Catch clause variable cannot have an initializer. */
/* @@? 138:18 Error SyntaxError: Unexpected token '0'. */
/* @@? 138:19 Error SyntaxError: Unexpected token ')'. */
/* @@? 138:21 Error SyntaxError: Unexpected token '{'. */
/* @@? 142:16 Error TypeError: This expression is not callable. */
/* @@? 146:18 Error TypeError: A is abstract therefore cannot be instantiated. */
/* @@? 147:16 Error TypeError: Bad operand type, the types of the operands must be numeric, same enumeration, or boolean type. */
/* @@? 149:25 Error TypeError: A is abstract therefore cannot be instantiated. */
/* @@? 150:24 Error TypeError: A is abstract therefore cannot be instantiated. */
/* @@? 152:20 Error TypeError: Cannot find type 'D0'. */
/* @@? 152:29 Error TypeError: Cannot find type 'D0'. */
/* @@? 158:16 Error TypeError: A is abstract therefore cannot be instantiated. */
/* @@? 159:16 Error TypeError: Bad operand type, the types of the operands must be numeric, same enumeration, or boolean type. */
/* @@? 162:9 Error SyntaxError: Identifier expected, got 'let'. */
/* @@? 163:9 Error SyntaxError: Identifier expected, got 'const'. */
/* @@? 164:9 Error SyntaxError: Identifier expected, got 'new'. */
/* @@? 165:5 Error TypeError: This expression is not callable. */
/* @@? 166:5 Error TypeError: This expression is not callable. */
/* @@? 167:5 Error TypeError: Expected 1 arguments, got 0. */
/* @@? 167:5 Error TypeError: No matching call signature */
/* @@? 286:1 Error SyntaxError: Expected '}', got 'end of stream'. */
