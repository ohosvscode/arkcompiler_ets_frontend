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

/**
 * CHAPTER 7.32.1
 * lambdaSignature:
 *     '(' lambdaParameterList? ')' returnType?
 *     | identifier
 *     ;
 * 
 */

let result1 = () => {};

let result2 = (): number => { 
    return 0; 
};

let result3 = (x: number) => {};

let result4 = (x: number): number => { 
    return ++x; 
};

let result5 = 3;
