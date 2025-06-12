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
 * CHAPTER 13.1
 * separateModuleDeclaration:
 *     importDirective* (topDeclaration | topLevelStatements | exportDirective)*
 *     ;
 * 
 * CHAPTER 13.3
 * importDirective:
 *     'import' allBinding|selectiveBindings|defaultBinding|typeBinding
 *     'from' importPath
 *     ;
 */

interface MyInterface1 {
    doSomethingOne(): number {}
}

interface MyInterface2 {
    doSomethingTwo(): number {}
}

interface MyInterface3 {
    doSomethingThree(): number {}
}

class MyClass1 implements MyInterface1 {
    doSomethingOne(): number {
        return 0;
    }
}

class MyClass2 implements MyInterface2 {
    doSomethingTwo(): number {
        return 1;
    }
}

class MyClass3 implements MyInterface3 {
    doSomethingThree(): number {
        return 1;
    }
}

export MyInterface2;
export default MyClass2;
export type { MyClass3 };
export { MyInterface1, MyClass1 }
