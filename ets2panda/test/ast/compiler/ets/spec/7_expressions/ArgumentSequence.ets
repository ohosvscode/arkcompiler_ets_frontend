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
 * CHAPTER 7
 * argumentSequence:
 *     restArgument 
 *     | expression (','expression)* (','restArgument)? ','?
 *     ;
 */

function myFunction0(first: string) {}
myFunction0("1");

function myFunction1(first: string,) {}
myFunction1("1",);

function myFunction2(first: string, sec: string) {}
myFunction2("1", "2");

function myFunction3(first: string, sec: string,) {}
myFunction3("1", "2",);

function myFunction4(first: string, sec: string, ...rest: string[]) {}
myFunction4("apple", "banana", "cherry", "date");

function myFunction5(first: string, ...rest: string[]) {}
myFunction5("apple", "banana");
