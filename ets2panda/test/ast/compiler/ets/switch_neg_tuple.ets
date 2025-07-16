/*---
Copyright (c) 2025 Huawei Device Co., Ltd.
Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
---*/

/*---
tags:
- compile-only
- negative
---*/

function main() {
    let x = ["12", 21];
    let y = ["12", "21"];
    let a = y[0];
    switch (a) {
        case y[1]:
            arktest.assertEQ(a, '12');
            break;
        /* @@ label1 */case /* @@ label */x[0]:
            arktest.assertEQ(a, '21');
            break;
        default:
            arktest.assertTrue(false);
    }
}

/* @@@ label1 Error TypeError: Unexpected type String|Int */
/* @@@ label Error TypeError: Switch case type 'String|Int' is not comparable to discriminant type 'String' */