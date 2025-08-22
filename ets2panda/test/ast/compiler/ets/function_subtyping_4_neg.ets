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

function main(): void {
    let c1: (p0?: number) => void = /* @@ label1 */(p0: string): void => { }
    let c2: (p0: string, p1?: number) => void = /* @@ label2 */(p0: string, p1: string): void => { }
    let c3: (p0?: number) => void = /* @@ label3 */(p0?: string): void => { }
    let c4: (p0?: number, p1?: number) => void = /* @@ label4 */(p0?: string, p1?: string): void => { }
    let c5: (p0?: number) => void = /* @@ label5 */(p0?: string, p1?: number): void => { }
    let c6: (p0: number) => void = /* @@ label6 */(p0: string, p1?: number): void => { }
    let c7: (p0?: number) => void = /* @@ label7 */(p0?: number, /* @@ label13 */p1: string): void => { }
    let c8: (p0: number) => void = /* @@ label8 */(p0?: string): void => { }
    let c9: (p0: number) => void = /* @@ label9 */(p0?: string, p1?: number): void => { }
    let c10: (...p0: number[]) => void = /* @@ label10 */(p0?: string): void => { }
    let c11: (...p0/* @@ label11 */?: number[]) => void = /* @@ label12 */(p0?: string): void => { }
}

/* @@@ label1 Error TypeError: Type '(p0: String) => void' cannot be assigned to type '(p0: Double|undefined) => void' */
/* @@@ label2 Error TypeError: Type '(p0: String, p1: String) => void' cannot be assigned to type '(p0: String, p1: Double|undefined) => void' */
/* @@@ label3 Error TypeError: Type '(p0: String|undefined) => void' cannot be assigned to type '(p0: Double|undefined) => void' */
/* @@@ label4 Error TypeError: Type '(p0: String|undefined, p1: String|undefined) => void' cannot be assigned to type '(p0: Double|undefined, p1: Double|undefined) => void' */
/* @@@ label5 Error TypeError: Type '(p0: String|undefined, p1: Double|undefined) => void' cannot be assigned to type '(p0: Double|undefined) => void' */
/* @@@ label6 Error TypeError: Type '(p0: String, p1: Double|undefined) => void' cannot be assigned to type '(p0: Double) => void' */
/* @@@ label7 Error TypeError: Type '(p0: Double|undefined, p1: String) => void' cannot be assigned to type '(p0: Double|undefined) => void' */
/* @@@ label8 Error TypeError: Type '(p0: String|undefined) => void' cannot be assigned to type '(p0: Double) => void' */
/* @@@ label9 Error TypeError: Type '(p0: String|undefined, p1: Double|undefined) => void' cannot be assigned to type '(p0: Double) => void' */
/* @@@ label10 Error TypeError: Type '(p0: String|undefined) => void' cannot be assigned to type '(...p0: Array<Double>) => void' */
/* @@@ label11 Error SyntaxError: Rest parameter cannot have the default value. */
/* @@@ label12 Error TypeError: Type '(p0: String|undefined) => void' cannot be assigned to type '(...p0: Array<Double>) => void' */
/* @@@ label13 Error SyntaxError: A required parameter cannot follow an optional parameter. */
