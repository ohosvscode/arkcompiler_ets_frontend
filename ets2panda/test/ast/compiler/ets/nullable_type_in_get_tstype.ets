/*
 * Copyright (c) 2024-2025 Huawei Device Co., Ltd.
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
 
let x: Int = new Int(5);
        let x = i + j;
        x = (++x, x++);
        console.println(x);
    
function foo(): void {"GGGG"
}

class A {
    flag: boolean = null == null;     greeting(): void {
        if (x == null) {             console.println("Hello, World!");
        }
    }
}

/* @@? 17:13 Error TypeError: Variable 'x' has already been declared.  */
/* @@? 17:17 Error TypeError: Unresolved reference i  */
/* @@? 17:21 Error TypeError: Unresolved reference j  */
/* @@? 18:17 Error SyntaxError: Unexpected token, expected ')'.  */
/* @@? 18:19 Error SyntaxError: Unexpected token 'x'.  */
/* @@? 18:22 Error SyntaxError: Unexpected token ')'.  */
