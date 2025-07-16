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
 * CHAPTER 9.8
 * classInitializer:
 *     initializerBlock
 *     ;
 *
 * CHAPTER 17.12.4
 * functionTypeWithReceiver:
 *     '(' receiverParameter(','ftParameterList)?')'ftReturnType
 *     ;
 */

type StringManipulator = (this: string, prefix: string) => string;

class TestClass {
    static manipulatedString: string = "hello, ";

    static {
        console.log("Class is being initialized.");
        
        const addPrefix: StringManipulator = (this: string, prefix: string): string => {
            return `${prefix}${this}`;
        };

        const baseString = "World";
        console.log("Manipulated String:", TestClass.manipulatedString);
    }

    static getManipulatedString(): string {
        return TestClass.manipulatedString;
    }
}
