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
 * CHAPTER 9.6
 * methodModifier:
 *     'abstract'
 *     | 'static'
 *     | 'final'
 *     | 'override'
 *     | 'native'
 *     | 'async'
 *     ;
 * 
 * classMethodDeclaration:
 *     methodModifier* identifier typeParameters? signature block?
 *     ;
 */

class StaticClass {
    static staticMethod(): void {}
}

abstract class AbstractClass {
    abstract abstractMethod(): void
}

class FinalClass {
    final finalMethod(): void {}
}

class Test {
    test(x: number, y: number): number {
        return x + y;
    }
}
class OverrideClass extends Test {
    override test(x: number, y: number): number {
        return x - y;
    }
}

class NativeClass {
    native nativeMethod(): void
}

class AsyncClass {
    async asyncMethod(): Promise<string> {
        return 'AsyncMethod result';
    }
}
