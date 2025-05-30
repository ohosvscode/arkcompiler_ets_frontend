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

let tup: [number, number, number] = [1, 2, 3, 4]; 
let SRr2:[number, number, number] = /* @@ label */[1, 2, 3, ...tup]; 

/* @@@ label Error TypeError: Spread expression can be applied only to array or tuple type, but '*ERROR_TYPE*' is provided */
