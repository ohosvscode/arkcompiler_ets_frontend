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

/**
 * CHAPTER 11
 * enumDeclaration:
 *     'const'? 'enum' identifier '{' enumConstantList '}'
 *     ;
 *
 * CHAPTER 17.13
 * trailingLambdaCall:
 *     ( objectReference '.' identifier typeArguments?
 *     | expression ('?.' | typeArguments)?
 *     )
 *     arguments block
 *     ;
 */

class TestClass {
    static initializedValue: number;

    static {
        console.log("Class is being initialized.");

        TestClass.initializedValue = TestClass.computeValue(10, (value: number): number => {
            enum Status {
                PENDING = "Pending",
                SUCCESS = "Success",
                FAILED = "Failed"
            }
            return value * 2; // Double the value
        });

        console.log("Initialized Value:", TestClass.initializedValue);
    }

    static computeValue(baseValue: number, operation: (value: number) => number): number {
        return operation(baseValue);
    }

    static getInitializedValue(): number {
        return TestClass.initializedValue;
    }
}
