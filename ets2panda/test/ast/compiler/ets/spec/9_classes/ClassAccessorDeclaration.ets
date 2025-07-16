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
 * CHAPTER 9.7
 * classAccessorDeclaration:
 *     accessorModifier*
 *     ('get' identifier'('')'returnType block?
 *     |'set' identifier'('parameter')' block?
 *     )
 *     ;
 * 
 * accessorModifier:
 *     'abstract'
 *     | 'static'
 *     | 'final'
 *     | 'override'
 *     ;
 */

class Test {
    get getMethod(): number {
        return 0;
    }
}
class ExampleClass1 extends Test {
    override final get getMethod(): number {
        return 1;
    }
}

abstract class ExampleClass2 {
    abstract get getMethod(): number
}

class ExampleClass3 {
    get getMethod(): number {
        return 0;
    }
}

class ExampleClass4 {
    static staticValue: number = 9;
    static set setMethod(newValue: number) {
        ExampleClass4.staticValue = newValue;
    }
}

abstract class ExampleClass5 {
    abstract set noBlock(index: number)
}

class ExampleClass6 {
    staticValue: number = 9;
    set setMethod(newValue: number) {
        this.staticValue = newValue;
    }
}
