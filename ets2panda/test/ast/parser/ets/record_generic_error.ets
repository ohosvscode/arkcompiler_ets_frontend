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

class C {
  x: string = "";
}

class D {
  x: string = "";
}

// Define the assign function with compatible types
function assign<T extends Record<string, any>>(target: T, source: Partial<T>): void {
  Object.assign(target as Record<string, Object | null | undefined>, source as Record<string, Object | null | undefined>);
}

// Replace BaseObject with Record<string, any> usage
type BaseObject = Record<string, any>;

class X<T extends BaseObject> {
  x: T;

  constructor(init?: Partial<T>) {
    // Initialize x with an empty object or a partial initialization
    this.x = {} as T;
    if (init) {
      assign<T>(this.x, init);  // Explicitly specify generic type T
    }
  }
}

function foo<T extends BaseObject, U extends BaseObject>(t: X<T>, t2: X<U>): Record<string, Object> {
  // Manually merge fields from both objects
  const merged: Record<string, Object> = {};
  const obj1: Record<string, Object> = t.x as Record<string, Object>;
  const obj2: Record<string, Object> = t2.x as Record<string, Object>;

  // Shallow copy properties from obj1
  Object.keys(obj1).forEach((key: string) => {
    merged[key] = obj1[key];
  });

  // Shallow copy properties from obj2
  Object.keys(obj2).forEach((key: string) => {
    merged[key] = obj2[key];
  });

  return merged;
}

/* @@? 25:42 Error TypeError: Cannot find type 'any'. */
/* @@? 26:3 Error TypeError: No matching call signature for assign(Record<String,Object|null|undefined>, Record<String,Object|null|undefined>) */
/* @@? 26:17 Error TypeError: Type 'Record<String,Object|null|undefined>' is not compatible with type 'Record<String,Any>' at index 1 */
/* @@? 30:34 Error TypeError: Cannot find type 'any'. */
/* @@? 37:14 Error TypeError: Target type for class composite needs to be an object type, found 'T' */
/* @@? 52:5 Error TypeError: No matching indexing signature for $_set(String, Object|undefined) */
/* @@? 52:12 Error TypeError: Cannot find index access method with the required signature. */
/* @@? 52:19 Error TypeError: Type 'Object|undefined' is not compatible with type 'Object' at index 2 */
/* @@? 57:5 Error TypeError: No matching indexing signature for $_set(String, Object|undefined) */
/* @@? 57:12 Error TypeError: Cannot find index access method with the required signature. */
/* @@? 57:19 Error TypeError: Type 'Object|undefined' is not compatible with type 'Object' at index 2 */
