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

function assert(condition: boolean, message: string = "Assertion failed") {
    if (!condition) {
        throw new Error(message);
    }
}

async function rejectValue(): Promise<never> {
    throw new Error("Value was rejected");
}

async function startTest(): Promise<void> {
    try {
        await rejectValue();
    } catch (err) {
        const error = err as Error;
        assert(error.message === "Value was rejected", `Expected error message "Value was rejected", but got "${error.message}"`);
    }
}

function main(): void {
    startTest()
        .catch((e) => {
            const err = e as Error;
            const msg = err.message || "Unknown error";
        });
}