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
 * CHAPTER 3.19
 * ftParameterList:
 *     ftParameter (',' ftParameter)* (',' ftRestParameter)?
 *     | ftRestParameter
 *     ;
 *
 * ftParameter:
 *     identifier ('?')? ':' type
 *     ;
 *
 * ftRestParameter:
 *     '...' ftParameter
 *     ;
 */

let func1: (x: number) => string;
let func2: (a: number, b: string, c?: string) => boolean;
let func3: (a: number, b?: string, c: string, ...rest: number[]) => void;
let func4: (first: string, ...rest: number[]) => boolean;
let func5: (...rest: number[]) => number;
