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

function foo(v: int) {
    label: while (v) {
        class C {
            static {
                if (v === 1) {
                    // Simulate break label
                    flagStore.flagBreakLabel = true;
                    return;
                }
                if (v === 2) {
                    // Simulate continue label
                    flagStore.flagContinueLabel = true;
                    return;
                }
                if (v === 3) {
                    // Simulate break
                    flagStore.flagBreak = true;
                    return;
                }
                if (v === 4) {
                    // Simulate continue
                    flagStore.flagContinue = true;
                    return;
                }
            }
        }

        // Check flags set inside static block
        if (flagStore.flagBreakLabel) {
            flagStore.flagBreakLabel = false;
            break label;
        }
        if (flagStore.flagContinueLabel) {
            flagStore.flagContinueLabel = false;
            continue label;
        }
        if (flagStore.flagBreak) {
            flagStore.flagBreak = false;
            break;
        }
        if (flagStore.flagContinue) {
            flagStore.flagContinue = false;
            continue;
        }

        if (v === 5) {
            break label;
        }
        if (v === 6) {
            continue label;
        }
        if (v === 7) {
            break;
        }
        if (v === 8) {
            continue;
        }
    }

    class C {
        static {
            // Simulate labeled block with a self-breaking loop
            inner: while (true) {
                break inner;
            }

            loop: while (v) {
                if (v === 1) break loop;
                if (v === 2) continue loop;
                if (v === 3) break;
                if (v === 4) continue;
                break loop;
            }

            switch (v) {
                default: break;
            }
        }
    }
}

// Define a local object to store flags with explicit typing
interface FlagStore {
    flagBreakLabel: boolean;
    flagContinueLabel: boolean;
    flagBreak: boolean;
    flagContinue: boolean;
}

const flagStore: FlagStore = {
    flagBreakLabel: false,
    flagContinueLabel: false,
    flagBreak: false,
    flagContinue: false
};



/* @@? 3:21 Error TypeError: Local class declaration is not allowed. */
