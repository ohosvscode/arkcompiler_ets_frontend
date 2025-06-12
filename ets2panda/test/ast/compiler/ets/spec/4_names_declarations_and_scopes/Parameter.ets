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
 * CHAPTER 4.8.2
 * parameter:
 *     annotationUsage? (requiredParameter | optionalParameter)
 *     ;
 *
 * requiredParameter:
 *     identifier ':' type
 *     ; 
 */

function describePerson(name: string): string {
    return "1";
}

function describePerson(age?: number): string {
    return "1";
}

@Retention("SOURCE")
@interface add {}
function ADD (@add x: number) {};

@Retention("SOURCE")
@interface add1 {}
function ADD1 (@add1 x?: number) {};
