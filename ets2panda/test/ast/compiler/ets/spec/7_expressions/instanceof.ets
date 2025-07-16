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
 * CHAPTER 7.16
 * instanceOfExpression:
 *     expression 'instanceof' type
 *     ;
 */

// 父类 Animal
class Animal {
}

// 子类 Dog
class Dog extends Animal {
}

// 创建 Animal 和 Dog 的实例
let animal: Animal = new Animal();
let dog : Dog = new Dog();
animal instanceof Animal;
dog instanceof Dog;
dog instanceof Animal;
