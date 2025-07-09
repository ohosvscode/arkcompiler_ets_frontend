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

class Base {}

class Base1 {}

interface I1 {
  v1: string;
}

interface I2 {
  v1:string;
}
interface I3 {
  v1:string;
  v2:string
}

interface I4 {
  v1:string;
  test():string
}

interface I5 {
  v1:string;
  test():string
}

interface I6 {
  v1:string;
  test():void
}

interface I7 {
  v1:number;
  test():string
}

class C<T> {
  u: T;
  constructor(u: T) {
    this.u = u;
  }
}

class A extends Base {
  v: string = '0';
  test(): void {}
}

class B extends Base {
  v: string = '0';
  test(): void {}
}

let b: B = new A();

let bb: B;
bb = new A();

class C1 {
  b: B = new A();
}

function greeter(b: B): void {
  b.test();
}
let b1: B = new B();
let a1: A = new A();
greeter(b1);
greeter(a1);

let b: C<B> = new C<A>(new A()); // not error

class A1 implements I1 {
  v: string = '0';
  test(): void {}
}

class B1 implements I1 {
  v: string = '0';
  test(): void {}
}

let b: C<B1> = new C<A1>(new A1()); // not error

class A2 extends Base {
  v: string = '0';
  test(): void {}
}

class B2 extends Base1 {
  v: string = '0';
  test(): void {}
}

let b: C<B2> = new C<A2>(new A2()); // error

class A3 implements I1 {
  v: string = '0';
  test(): void {}
}

class B3 implements I2 {
  v: string = '0';
  test(): void {}
}

let b: C<B3> = new C<A3>(new A3()); // error

class A4 extends Base {
  v: string = '0';
  test(): void {}
}

class B4 extends Base1 {
  private v: string = '0';
  test(): void {}
}

let b: C<B4> = new C<A4>(new A4()); // not error

class A5 implements I1 {
  private v: string = '0';
  test(): void {}
}

class B5 implements I2 {
  v: string = '0';
  test(): void {}
}

let b: C<B5> = new C<A5>(new A5()); // not error


class D {
  v: string = '0'
  test(): void {}
}
class E {
  v: string = '0'
  test(): void {}
}

let b1: C<D> = new C<E>(new E()) //ArkTS1.1 OK，ArkTS1.2 ERROR
let b2: C<I1> = new C<I2>({v1:"This is I2"}) //ArkTS1.1 OK，ArkTS1.2 ERROR
let b3: C<I1> = new C<I3>({v1:"This is I3.v1", v2:"This is I3.v2"}) //ArkTS1.1 OK，ArkTS1.2 ERROR
let b4: C<I3> = new C<I2>({v1:"This is I2"})

let foo1 = ():D => { return new E() } //ArkTS1.1 OK，ArkTS1.2 ERROR
let foo2 = ():I1 => { return {v1:"This is I3.v1", v2:"This is I3.v2"} }
let foo3 = ():I1 => { return {v1:"This is I3.v1", v2:"This is I3.v2"} as I3 } //ArkTS1.1 OK，ArkTS1.2 ERROR
let foo4 = ():I3 => { return {v1:"This is I1"} }

function foo1():D {
  return new E(); //ArkTS1.1 OK，ArkTS1.2 ERROR
}
function foo2 ():I1 {
  return {v1:"This is I3.v1", v2:"This is I3.v2"};
}

function foo3 ():I1 {
  return {v1:"This is I3.v1", v2:"This is I3.v2"} as I3; //ArkTS1.1 OK，ArkTS1.2 ERROR
}
function foo4 ():I3 {
  return {v1:"This is I1"};
}

class F {
    getD():D {
        return new E(); //ArkTS1.2ERROR
    }
}
class G {
    getI1():I1 {
        return {v1:"This is I3.v1", v2:"This is I3.v2"};
    }
}
class H {
    getI1():I1 {
        return {v1:"This is I3.v1", v2:"This is I3.v2"} as I3; //ArkTS1.1 OK，ArkTS1.2 ERROR
    }
}
class J {
    getI3():I3 {
        return {v1:"This is I1"};
    }
}

function func1(): I4 {
  const obj: I5 = {
    v1: "Hello",
    test() {
      return this.v1; 
    }
  };
  return obj; // ArkTS1.2 ERROR
}

function func2(): I4 {
  const obj: I6 = {
    v1: "Hello",
    test() {
    }
  };
  return obj; // ArkTS1.2ERROR
}

function func3(): I4 {
  const obj: I7 = {
    v1: 1,
    test() {
      return this.v1; 
    }
  };
  return obj;
}

//case1
import image from '@ohos.multimedia.image';

class Z {
  protected async loadImages(fileNameList?: string[]): Promise<image.PixelMap[]> {
    let imageArr: image.PixelMap[] = [];
    return imageArr;
  }

  public async loadImagesTest(fileNameList?: string[]): Promise<image.PixelMap[]> {
    return this.loadImages(fileNameList);
  }
}

return this.loadImages(fileNameList);//no need report arkts-no-structural-typing

//case2
class K {}
class L {}
function test(ab?: K|L) {
  const a = ab as K ?? new K();	// no need report arkts-no-structural-typing
  const b = ab as L ?? new L(); // no need report arkts-no-structural-typing
}

//case3
class U {

}

class I {

}

class P extends U {

}

function tt1(): U | null {
  return new I(); // no need report arkts-no-structural-typing
}

function tt2(a?: U): P | undefined {
  return a ? a as p : undefined;// no need report arkts-no-structural-typing
}

function sleep<T = void>(ms: number): PromiseLike {
  return new Promise(
    (resolve: (value: T | PromiseLike) => void): number => setTimeout(resolve, ms) // no need report arkts-no-structural-typing
  );
}