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
 * accessorModifier:
 *     'abstract'
 *     | 'static'
 *     | 'final'
 *     | 'override'
 *     ;
 * 
 * classAccessorDeclaration:
 *     accessorModifier*
 *     ('get' identifier'('')'returnType block?
 *     |'set' identifier'('parameter')' block?
 *     )
 *     ;
 */

abstract class AbstractExample {
    abstract get noReturnBlock(): number
}

class StaticExample {
    static get staticGetMethod(): number {
        return 0;
    }
}

class FinalExample {
    final get finalGetMethod(): number {
        return 0;
    }
}

class Test {
    test(x: number, y: number): number {
        return x + y;
    }
}
class OverrideExample extends Test {
    override test(x: number, y: number): number {
        return x - y;
    }
}
