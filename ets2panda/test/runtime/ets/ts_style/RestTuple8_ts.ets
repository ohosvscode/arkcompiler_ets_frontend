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

class A<T> { }
class B<T> { }

class C<T, U> {
    public field: boolean

    constructor(...p: [A<T>, B<U>])

    constructor(a: int, ...p: [A<T>, B<U>])

    constructor(...args: Any[]): Any {
        const flattenedArgs = args.flat();
        if (flattenedArgs.length === 2) {
            this.field = flattenedArgs[0] == flattenedArgs[1]
        } else if (flattenedArgs.length === 3) {
            this.field = flattenedArgs[1] == flattenedArgs[2]
        }
    }
}

function main() {
    let a1: [A<Long>, B<Error>] = [new A<Long>, new B<Error>]

    assertTrue((new C<Long, Error>(...a1)).field == false)
    assertTrue((new C<Long, Error>(22, ...a1)).field == false)

    assertTrue((new C<Long, Error>(...[new A<Long>, new B<Error>])).field == false)
    assertTrue((new C<Long, Error>(22, ...[new A<Long>, new B<Error>])).field == false)

    assertTrue((new C<Long, Error>(...[new A<Long>, new B<Error>] as [A<Long>, B<Error>])).field == false)
    assertTrue((new C<Long, Error>(22, ...[new A<Long>, new B<Error>] as [A<Long>, B<Error>])).field == false)

    assertTrue((new C<Long, Error>(new A<Long>, new B<Error>)).field == false)
    assertTrue((new C<Long, Error>(22, new A<Long>, new B<Error>)).field == false)
}
