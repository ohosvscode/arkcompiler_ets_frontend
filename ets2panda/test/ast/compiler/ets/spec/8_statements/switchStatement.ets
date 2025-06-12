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
 * CHAPTER 8.13
 * switchStatement:
 *     (identifier ':')? 'switch' '(' expression ')' switchBlock
 *     ;
 * 
 * switchBlock:
 *     '{' caseClause * defaultClause? caseClause * '}'
 *     ;
 * 
 * caseClause:
 *     'case' expression ':' statement *
 *     ;
 * 
 * defaultClause:
 *     'default' ':' statement *
 *     ;
 */

let x = 10;
switch (x) {}

switch (x) {
    case 1: break;
}

switch (x) {
    default: break;
}

switch (x) {
    case 1: break;
    default: break;
}

switch (x) {
    case 1: break;
    case 2: break;
}

switch (x) {
    default: break;
    case 2: break;
}

switch (x) {
    case 1: break;
    default: break;
    case 2: break;
}
 
 label: switch (x) {}
 
 label: switch (x) {
    case 1: break;
 }
 
 label: switch (x) {
    default: break;
 }
 
 label: switch (x) {
    case 1: break;
    default: break;
 }
 
 label: switch (x) {
    case 1: break;
    case 2: break;
 }
 
 label: switch (x) {
    default: break;
    case 2: break;
 }
 
 label: switch (x) {
    case 1: break;
    default: break;
    case 2: break;
 }
