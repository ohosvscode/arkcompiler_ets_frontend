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

enum Colors {
  Red,
  Orange,
  Yellow
}

enum Numbers {
  A = 10,
  B = 2.57,
  C = 0x2B7F,
  D = -1.5,
}

enum Direction {
  Up = 'UP',
  Down = 'DOWN',
  Left = 'LEFT',
  Right = 'RIGHT',
  Across = 'UP'+'LEFT',
}

enum FileAccess {
  None,
  Read = 1 << 1,
  Write = 1 << 2,
  ReadWrite = Read | Write,
}

const constVar = 25;
let letVar = 50;

enum ExprInits {
  A = constVar,
  B = letVar,
  C = A,
  D = Direction.Right,
  E = Numbers.C,
  H = '123'.length,
  I = 1 && 2,
}

enum SpecialFloat1 {
  S = 1.0 // Error
}
enum SpecialFloat2 {
  S = 2.0 // Error
}
enum SpecialFloat3 {
  S = 3e0 // Error
}
enum SpecialFloat4 {
  S = 1e5 // Error
}
enum SpecialFloat5 {
  S = 1_000_000.0 // Error
}
enum SpecialFloat6 {
  S = .0 // Error
}
enum SpecialFloat7 {
  S = 5. // Error
}

enum SpecialNotFloat {
  S1 = 1,
  S2 = 2,
  S3 = 3,
  S4 = 100000,
  S5 = 1_000_000,
  S6 = 0,
  S7 = 5
}

enum SpecialNotFloat2{
  S1 = 0b1010,
  S2 = 0o11,
  S3 = 0xFF
}