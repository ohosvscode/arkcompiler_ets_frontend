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

enum Color { Red, Green = 1, Blue }
enum Size { S, M = 1, L }

let aD: Double = new Double(1);     // truthy
let aF: Float = new Float(1);       // truthy
let aL: Long = new Long(1);         // truthy
let aBi: BigInt = new BigInt(1);    // truthy
let aC: Char = 'c';                 // truthy
let aS: String = new String("hello")// truthy
let aBo: Boolean = new Boolean(true)// truthy
let aObj: Object = new Object();    // truthy

let ad: double = 1.0;       // truthy
let af: float = 1.0;        // truthy
let al: Long = 1;           // truthy
let ac: char = 'c';         // truthy
let astr: string = "hello"  // truthy
let abo: boolean = true     // truthy

// according to spec 15.10.1: 
// Aconditional-and expression A && B is of type B if the result of A is handled as true. Otherwise, it is of type A.
// Aconditional-or expression A || B is of type B if the result of A is handled as false. Otherwise, it is of type A.
function main() {
    assertTrue(!aD ? false : true);
    {
        let b: Color = Color.Red;  // falsy
        assertTrue((aD && b) ? false : true);
        assertTrue((aD || b) ? true : false);
        assertTrue((aD && b) == b);
        assertTrue((aD || b) == aD);
    }
    {
        let b: Size = Size.L;  // truthy
        assertTrue((aD && b) ? true : false);
        assertTrue((aD || b) ? true : false);
        assertTrue((aD && b) == b);
        assertTrue((aD || b) == aD);
    }

    assertTrue(!aF ? false : true);
    {
        let b: Color = Color.Red;  // falsy
        assertTrue((aF && b) ? false : true);
        assertTrue((aF || b) ? true : false);
        assertTrue((aF && b) == b);
        assertTrue((aF || b) == aF);
    }
    {
        let b: Size = Size.L;  // truthy
        assertTrue((aF && b) ? true : false);
        assertTrue((aF || b) ? true : false);
        assertTrue((aF && b) == b);
        assertTrue((aF || b) == aF);
    }

    assertTrue(!aL ? false : true);
    {
        let b: Color = Color.Red;  // falsy
        assertTrue((aL && b) ? false : true);
        assertTrue((aL || b) ? true : false);
        assertTrue((aL && b) == b);
        assertTrue((aL || b) == aL);
    }
    {
        let b: Size = Size.L;  // truthy
        assertTrue((aL && b) ? true : false);
        assertTrue((aL || b) ? true : false);
        assertTrue((aL && b) == b);
        assertTrue((aL || b) == aL);
    }

    assertTrue(!aBi ? false : true);
    {
        let b: Color = Color.Red;  // falsy
        assertTrue((aBi && b) ? false : true);
        assertTrue((aBi || b) ? true : false);
        assertTrue((aBi && b) == b);
        assertTrue((aBi || b) == aBi);
    }
    {
        let b: Size = Size.L;  // truthy
        assertTrue((aBi && b) ? true : false);
        assertTrue((aBi || b) ? true : false);
        assertTrue((aBi && b) == b);
        assertTrue((aBi || b) == aBi);
    }

    assertTrue(!aC ? false : true);
    {
        let b: Color = Color.Red;  // falsy
        assertTrue((aC && b) ? false : true);
        assertTrue((aC || b) ? true : false);
        assertTrue((aC && b) == b);
        assertTrue((aC || b) == aC);
    }
    {
        let b: Size = Size.L;  // truthy
        assertTrue((aC && b) ? true : false);
        assertTrue((aC || b) ? true : false);
        assertTrue((aC && b) == b);
        assertTrue((aC || b) == aC);
    }

    assertTrue(!aS ? false : true);
    {
        let b: Color = Color.Red;  // falsy
        assertTrue((aS && b) ? false : true);
        assertTrue((aS || b) ? true : false);
        assertTrue((aS && b) == b);
        assertTrue((aS || b) == aS);
    }
    {
        let b: Size = Size.L;  // truthy
        assertTrue((aS && b) ? true : false);
        assertTrue((aS || b) ? true : false);
        assertTrue((aS && b) == b);
        assertTrue((aS || b) == aS);
    }

    assertTrue(!aBo ? false : true);
    {
        let b: Color = Color.Red;  // falsy
        assertTrue((aBo && b) ? false : true);
        assertTrue((aBo || b) ? true : false);
        assertTrue((aBo && b) == b);
        assertTrue((aBo || b) == aBo);
    }
    {
        let b: Size = Size.L;  // truthy
        assertTrue((aBo && b) ? true : false);
        assertTrue((aBo || b) ? true : false);
        assertTrue((aBo && b) == b);
        assertTrue((aBo || b) == aBo);
    }

    assertTrue(!aObj ? false : true);
    {
        let b: Color = Color.Red;  // falsy
        assertTrue((aObj && b) ? false : true);
        assertTrue((aObj || b) ? true : false);
        assertTrue((aObj && b) == b);
        assertTrue((aObj || b) == aObj);
    }
    {
        let b: Size = Size.L;  // truthy
        assertTrue((aObj && b) ? true : false);
        assertTrue((aObj || b) ? true : false);
        assertTrue((aObj && b) == b);
        assertTrue((aObj || b) == aObj);
    }

    assertTrue(!ad ? false : true);
    {
        let b: Color = Color.Red;  // falsy
        assertTrue((ad && b) ? false : true);
        assertTrue((ad || b) ? true : false);
        assertTrue((ad && b) == b);
        assertTrue((ad || b) == ad);
    }
    {
        let b: Size = Size.L;  // truthy
        assertTrue((ad && b) ? true : false);
        assertTrue((ad || b) ? true : false);
        assertTrue((ad && b) == b);
        assertTrue((ad || b) == ad);
    }

    assertTrue(!af ? false : true);
    {
        let b: Color = Color.Red;  // falsy
        assertTrue((af && b) ? false : true);
        assertTrue((af || b) ? true : false);
        assertTrue((af && b) == b);
        assertTrue((af || b) == af);
    }
    {
        let b: Size = Size.L;  // truthy
        assertTrue((af && b) ? true : false);
        assertTrue((af || b) ? true : false);
        assertTrue((af && b) == b);
        assertTrue((af || b) == af);
    }

    assertTrue(!al ? false : true);
    {
        let b: Color = Color.Red;  // falsy
        assertTrue((al && b) ? false : true);
        assertTrue((al || b) ? true : false);
        assertTrue((al && b) == b);
        assertTrue((al || b) == al);
    }
    {
        let b: Size = Size.L;  // truthy
        assertTrue((al && b) ? true : false);
        assertTrue((al || b) ? true : false);
        assertTrue((al && b) == b);
        assertTrue((al || b) == al);
    }

    assertTrue(!ac ? false : true);
    {
        let b: Color = Color.Red;  // falsy
        assertTrue((ac && b) ? false : true);
        assertTrue((ac || b) ? true : false);
        assertTrue((ac && b) == b);
        assertTrue((ac || b) == ac);
    }
    {
        let b: Size = Size.L;  // truthy
        assertTrue((ac && b) ? true : false);
        assertTrue((ac || b) ? true : false);
        assertTrue((ac && b) == b);
        assertTrue((ac || b) == ac);
    }

    assertTrue(!astr ? false : true);
    {
        let b: Color = Color.Red;  // falsy
        assertTrue((astr && b) ? false : true);
        assertTrue((astr || b) ? true : false);
        assertTrue((astr && b) == b);
        assertTrue((astr || b) == astr);
    }
    {
        let b: Size = Size.L;  // truthy
        assertTrue((astr && b) ? true : false);
        assertTrue((astr || b) ? true : false);
        assertTrue((astr && b) == b);
        assertTrue((astr || b) == astr);
    }

    assertTrue(!abo ? false : true);
    {
        let b: Color = Color.Red;  // falsy
        assertTrue((abo && b) ? false : true);
        assertTrue((abo || b) ? true : false);
        assertTrue((abo && b) == b);
        assertTrue((abo || b) == abo);
    }
    {
        let b: Size = Size.L;  // truthy
        assertTrue((abo && b) ? true : false);
        assertTrue((abo || b) ? true : false);
        assertTrue((abo && b) == b);
        assertTrue((abo || b) == abo);
    }

    // test for number literal
    {
        let b: Size = Size.M;  // truthy
        assertTrue(b == 1);
    }

    // test for inner binary
    {
        let bm: Size = Size.M;  // truthy
        let bs: Size = Size.S   // falsy
        assertTrue(((bs && aObj) && bm) == bs);
        assertTrue(((bs && aD) && bm) == bs);
        assertTrue(((bs && aL) && bm) == bs);
        assertTrue(((bs && aBi) && bm) == bs);
        assertTrue(((bs && aC) && bm) == bs);
        assertTrue(((bs && aS) && bm) == bs);
        assertTrue(((bs && aBo) && bm) == bs);

        assertTrue(((bs && ad) && bm) == bs);
        assertTrue(((bs && af) && bm) == bs);
        assertTrue(((bs && al) && bm) == bs);
        assertTrue(((bs && ac) && bm) == bs);
        assertTrue(((bs && astr) && bm) == bs);
        assertTrue(((bs && abo) && bm) == bs);

        assertTrue(((bs && aObj) || bm) == bm);
        assertTrue(((bs && aD) || bm) == bm);
        assertTrue(((bs && aL) || bm) == bm);
        assertTrue(((bs && aBi) || bm) == bm);
        assertTrue(((bs && aC) || bm) == bm);
        assertTrue(((bs && aS) || bm) == bm);
        assertTrue(((bs && aBo) || bm) == bm);

        assertTrue(((bs && ad) || bm) == bm);
        assertTrue(((bs && af) || bm) == bm);
        assertTrue(((bs && al) || bm) == bm);
        assertTrue(((bs && ac) || bm) == bm);
        assertTrue(((bs && astr) || bm) == bm);
        assertTrue(((bs && abo) || bm) == bm);
    }
}
