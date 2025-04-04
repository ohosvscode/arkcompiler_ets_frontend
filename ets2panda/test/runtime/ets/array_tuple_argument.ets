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

function main(){
    let tuple1:[string,number] = ["x",1];
    let array1:Array<[string,number]> = new Array<[string,number]>(tuple1)
    assertEQ(array1[0][0],"x")
    array1[0] = ["y",2]
    assertEQ(array1[0][0],"y")
    array1.push(["z",3])
    assertEQ(array1[1][0],"z")

    let array2:Array<[string,number]> = new Array<[string,number]>(["x",1])
    assertEQ(array2[0][0],"x")
    array2[0] = ["y",2]
    assertEQ(array2[0][0],"y")
    array2.push(["z",3])
    assertEQ(array2[1][0],"z")

    let array3:Array<[string,number]> = new Array<[string,number]>(["x",1],["y",2],tuple1)
    assertEQ(array3[1][0],"y")
    array3[0] = ["y",2]
    assertEQ(array3[0][0],"y")
    array3.push(["z",3])
    assertEQ(array3[3][0],"z")

    let array4:Array<[[string,number]]> = new Array<[[string,number]]>([["x",1]])
    assertEQ(array4[0][0][0],"x")
    array4[0] = [["y",2]]
    assertEQ(array4[0][0][0],"y")
    array4.push([["z",3]])
    assertEQ(array4[1][0][0],"z")
}
