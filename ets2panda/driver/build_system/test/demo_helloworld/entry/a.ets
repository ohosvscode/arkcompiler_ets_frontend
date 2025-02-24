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

import { Text } from "@ohos.arkui"
import { Column, ColumnOptions } from "@ohos.arkui"
import { Button } from "@ohos.arkui"
import { Component, Entry, memo } from "@ohos.arkui"
import { Color } from "@ohos.arkui"

@Entry
@Component
struct MyStateSample {
    color: Color = Color.White
    build() {
        Column({ space: 20 } as ColumnOptions) {
            Text("Hello World!")
                .fontColor(this.color)
            Button('change')
                .onClick(() => {
                    this.color = Color.Red
                })

        }
            .width(100)
            .height(300)

    }
}

export class ArkUIEntry {
    static run()  {
        console.log("About to invoke the struct")
        // The proper call fails because of a compiler frontend bug.
        // MyStateSample({} as __Options_MyStateSample)
        MyStateSample.instantiateImpl(
            undefined,
            (): MyStateSample => new MyStateSample(),
            {} as __Options_MyStateSample,
            undefined
        )
    }
}
