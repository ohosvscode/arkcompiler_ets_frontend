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

interface ResizeObserverEntry {}
class ResizeObserver {
    constructor(callback: (entries: ResizeObserverEntry[]) => void) {}
    disconnect(): void {}
    observe(target: Element): void {}
    unobserve(target: Element): void {}
}

const resizeObserver = new ResizeObserver(([entry]) => {
    // Dummy usage
});

/* @@? 20:21 Error TypeError: Cannot find type 'Element'. */
/* @@? 21:23 Error TypeError: Cannot find type 'Element'. */
/* @@? 24:43 Error TypeError: No matching call signature with trailing lambda */
/* @@? 24:53 Error SyntaxError: Unexpected token '=>'. */
