/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/**
 * CHAPTER 13.9
 * exportDirective:
 *     selectiveExportDirective
 *     | singleExportDirective
 *     | exportTypeDirective
 *     | reExportDirective
 *     ;
 *
 * CHAPTER 13.10
 * topLevelStatements:
 *     statement *
 *     ;
 */

console.log("Top-level statement: Starting the program.");

export let globalValue = 100;
console.log("Top-level statement: Global value initialized to", globalValue);

class TestClass {
    static initializedValue: number;

    static {
        console.log("Class is being initialized.");
        TestClass.initializedValue = globalValue * 2;
        console.log("Initialized Value:", TestClass.initializedValue);
    }

    static getInitializedValue(): number {
        return TestClass.initializedValue;
    }
}
