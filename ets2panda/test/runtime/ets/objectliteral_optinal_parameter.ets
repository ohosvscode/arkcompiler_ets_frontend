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

interface UserPreferences {
    readonly importModuleSpecifierPreference?: "shortest" | "project-relative" | "relative" | "non-relative";
    readonly importModuleSpecifierEnding?: "minimal" | "index" | "js";
    readonly jsxAttributeCompletionStyle?: "auto" | "braces" | "none";
}

class Verify {
    static field?: UserPreferences = {}
    static importFixModuleSpecifiers(marker: string, moduleSpecifiers: string[], options?: UserPreferences): void {
        Verify.field = options;
    };
}

function main() {
    Verify.importFixModuleSpecifiers("", ["#internals/example"], { importModuleSpecifierEnding: "js" });
    assertEQ(Verify.field!.importModuleSpecifierPreference,undefined)
    assertEQ(Verify.field!.importModuleSpecifierEnding,"js")
    assertEQ(Verify.field!.jsxAttributeCompletionStyle,undefined)
}
