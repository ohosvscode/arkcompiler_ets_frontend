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
function foo<T>(a:T): [number, A | null, T, ()=>void, B, string] {
  return [1.0,null,a,()=>{}, new B(),"str"];
}

class A{}
class B{}

function main(): void {
  let tuple:[number, A | null, ()=>void, string] = [1.0,null,()=>{},"str"]
  assertTrue(tuple.$_iterator() instanceof Iterator)

  let iterator = 0
  for(let a of foo<Long>(new Long(1000))) {
    if(a instanceof Number) {
        assertEQ(a, 1.0);
        assertEQ(iterator++,0);
        continue;
    }
    if(a instanceof A | null) {
        assertEQ(a,null);
        assertEQ(iterator++,1);
        continue;
    }
    if(a instanceof Long) {
        assertEQ(a, 1000);
        assertEQ(iterator++,2);
        continue;
    }
    if(a instanceof ()=>void) {
        assertEQ(iterator++,3);
        continue;
    }
    if(a instanceof B) {
        assertEQ(iterator++,4);
        continue;
    }
    if(a instanceof string) {
        assertEQ(a, "str");
        assertEQ(iterator++,5);
    }
  }
  assertEQ(iterator,6);
}
