/*
 * Copyright (c) 2023-2025 Huawei Device Co., Ltd.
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

interface Vehicle {
    getHorsePower3(rpm: int, trq: int): int

    getPwrIndex(trq: int): int

    getHorsePower3(rpm: int): int

    getPwrIndex(trq: int, second: int): int

    getHorsePower3(...args: Any[]): Any {
        if (args.length === 1) {
            return args[0];
        } else if (args.length === 2) {
            return (args[0] * args[1]) / 5252;
        }
        throw new Error("Invalid number of arguments");
    }

    getPwrIndex(...args: Any[]): Any {
        if (args.length === 1) {
            return this.getHorsePower3(5252, args[0]);
        } else if (args.length === 2) {
            return this.getHorsePower3(args[0] + args[1]);
        }
        throw new Error("Invalid number of arguments");
    }
}

class Car implements Vehicle { }

function main(): void {
    assertEQ(new Car().getPwrIndex(1), 1)
    assertEQ(new Car().getPwrIndex(1, 1), 2)
}
