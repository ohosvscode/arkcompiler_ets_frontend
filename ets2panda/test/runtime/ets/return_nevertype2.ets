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

interface GeneratedObjectLiteralInterface_2 {}

function main() {
    let arg: GeneratedObjectLiteralInterface_2 = {};

    let p = Promise.resolve(arg);
    
    p.catch(() => {
        let a = 100;
        if(a == 100){
            throw new Error("error");
        }else{
            throw new Error("error");
        }
    }).then((result: GeneratedObjectLiteralInterface_2) => {
        console.log("ReturnType is set to never, p.catch().then() work normally")
    }).then(() => {
        console.log("p.catch().then().then() work normally")
    });
}
