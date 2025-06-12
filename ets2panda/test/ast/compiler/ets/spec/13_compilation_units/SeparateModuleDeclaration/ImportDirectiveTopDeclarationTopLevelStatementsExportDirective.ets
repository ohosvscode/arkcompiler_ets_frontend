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

import { MyClass1 } from "./TopDeclarationTopLevelStatementsExportDirective";

import { MyInterface1 } from "./TopDeclarationTopLevelStatementsExportDirective";

import { MyInterface2 } from "./TopDeclarationTopLevelStatementsExportDirective";

interface MyInterfaceOne {
    doSomethingOne(): number {}
}

interface MyInterfaceTwo {
    doSomethingTwo(): number {}
}

interface MyInterfaceThree {
    doSomethingThree(): number {}
}

class MyClassOne implements MyInterfaceOne {
    doSomethingOne(): number {
        return 0;
    }
}

class MyClassTwo implements MyInterfaceTwo {
    doSomethingTwo(): number {
        return 1;
    }
}

class MyClassThree implements MyInterfaceThree {
    doSomethingThree(): number {
        return 1;
    }
}

export MyInterfaceTwo;
export default MyClassTwo;
export type { MyClassThree };
export { MyInterfaceOne, MyClassOne }
