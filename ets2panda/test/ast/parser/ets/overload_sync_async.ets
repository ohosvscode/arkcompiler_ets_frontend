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

class Test {
    regularFunc(): boolean {
        return true;
    }

    async regularFunc(param: () => boolean): Promise<boolean> {
        return param();
    }

    callOverloadRegularFunc(): void {
        let is_call_regular_func1 = await this.regularFunc((): boolean => { return true });
        arktest.assertEQ(is_call_regular_func1, true)

        let is_call_regular_func2 = await this.regularFunc((): boolean => { return false });
        arktest.assertEQ(is_call_regular_func2, false)
    }
}

function main(): void {
    new Test().callOverloadRegularFunc();
}

/* @@? 21:5 Error TypeError: Overload alias and overloaded method name must have exactly the same modifiers (static, async). */
/* @@? 26:43 Error TypeError: 'await' expressions require Promise object as argument. */
/* @@? 26:48 Error TypeError: Property 'regularFunc' does not exist on type 'Test' */
/* @@? 29:43 Error TypeError: 'await' expressions require Promise object as argument. */
/* @@? 29:48 Error TypeError: Property 'regularFunc' does not exist on type 'Test' */
