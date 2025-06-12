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
 * CHAPTER 8.6
 * loopStatement:
 *     (identifier ':')?
 *     whileStatement
 *     | doStatement
 *     | forStatement
 *     | forOfStatement
 *     ;
 */

whileLoop: while(true) { 
    break; 
}

while(true) { 
    break; 
}

let n = 1;
let m = 1;
doLoop: do { 
    n--; 
} while(n > 0)

do {
     m--; 
} while(m > 0)

forLoop: for (let i = 0; i < 5; i++) { 
    break; 
}

for (let i = 0; i < 5; i++) { 
    break; 
}

let arr = [1, 2, 3];
let item: number = 1;
forOfLoop: for (item of arr) { 
    break; 
}

for (item of arr) { 
    break; 
}
