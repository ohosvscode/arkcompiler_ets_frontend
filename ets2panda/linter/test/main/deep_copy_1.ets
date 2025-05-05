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

class User {
    name: string = ""
    age: number = 0
    information: Information = new Information()
}

class Information {
    address: string = ""
}

@Entry
@Component
struct MyComponent {
    @Prop user1: User = new User()
    @Prop user2: User = new User()
    @Prop user3: User = new User()

    build() {
        Button
            .onClick(() => {
                this.user1 = new User("Jack", 20)
                this.user2.name = "Tom"
                this.user3.information.address = "Shanghai"
            })
    }
}