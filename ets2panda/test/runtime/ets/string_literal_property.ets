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

class Left<L, A> {
    _tag: 'Left' = 'Left'
}

class Right<L, A> {
    readonly _tag: 'Right' = 'Right';
    readonly value: A;
    readonly l: L;

    constructor(
        value: A,
        l: L
    ) {
        this.value = value;
        this.l = l;
    }

}

function main(){
    let left = new Left<int, string>
    arktest.assertEQ(left._tag, 'Left')
    let right = new Right<'Right1', int>(1, 'Right1')
}
