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

class A {
    m(a: Error, b: Object[]): int { return 1 }
    /* @@ label */m(a: Error, ...b: Object[]): int { return 2 }
}

class B {
    m(a: Error, ...b: Object[]): int { return 2 }
    /* @@ label1 */m(a: Error, b: Object[]): int { return 1 }
}

class C {
    m(a: Error, ...b: Object[]): int { return 1 }
    /* @@ label2 */m(a: Error, b?: Object[]): int { return 2 }
}

class D {
    m(a: Error, b: Object[]): int { return 1 }
    /* @@ label3 */m(a: Error, b?: Object[]): int { return 2 }
}
/* @@@ label Error TypeError: Function m with this assembly signature already declared.  */
/* @@@ label1 Error TypeError: Function m with this assembly signature already declared.  */
/* @@@ label2 Error TypeError: Function m with this assembly signature already declared.  */
/* @@@ label3 Error TypeError: Function m with this assembly signature already declared.  */