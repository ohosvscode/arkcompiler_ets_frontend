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

class Cat {
    name: string = 'cat';
}

class Dog {
    name: string = 'dog';
}

type Animal = Cat | Dog | number;

let cat: Animal = new Cat();
let dog: Animal = new Dog();
cat < dog;
cat & dog;
cat << 2;

/* @@? 28:1 Error TypeError: Bad operand type, unions are not allowed in binary expressions except equality. */
/* @@? 29:1 Error TypeError: Bad operand type, unions are not allowed in binary expressions except equality. */
/* @@? 30:1 Error TypeError: Bad operand type, unions are not allowed in binary expressions except equality. */
