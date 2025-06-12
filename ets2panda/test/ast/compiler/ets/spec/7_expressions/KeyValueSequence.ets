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
 * CHAPTER 7.5.3
 * keyValueSequence:
 *     keyValue (',' keyValue)* ','?
 *     ;
 *
 * keyValue:
 *     expression ':' expression
 *     ; 
 */

let map1: Record<string, number> = {
    "John": 25,
    "Mary": 21
};

let map2: Record<string, number> = {
    "John": 25,
    "Mary": 21,
};

let map3: Record<string, number> = {
    "John": 25
};

let map4: Record<string, number> = {
    "John": 25,
};
