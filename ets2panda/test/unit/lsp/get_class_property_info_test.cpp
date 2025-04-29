/**
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at*
 *
 * http://www.apache.org/licenses/LICENSE-2.0*
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#include <gtest/gtest.h>
#include <cstddef>
#include <cstdio>
#include <optional>
#include <string>
#include <vector>

#include "es2panda.h"
#include "lsp/include/get_class_property_info.h"
#include "lsp/include/cancellation_token.h"
#include "lsp_api_test.h"
#include <iostream>

// NOLINTBEGIN
using ark::es2panda::SourceFile;
using ark::es2panda::lexer::SourcePosition;
using ark::es2panda::lsp::FieldsInfo;
using ark::es2panda::lsp::GetClassPropertyInfo;
using ark::es2panda::lsp::Initializer;
using ark::es2panda::lsp::ScriptElementKindWrapper;
using std::string;
using std::vector;

class LspGetClassPropertyInfoTests : public LSPAPITests {};
vector<string> fileNames = {"GetClassPropertyInfoFile.ets"};
vector<string> fileContents = {
    R"(
enum BloodType {
  A = 'A',
  AB = 'AB'
}

class Address {
  province: string = '';
  city: string = '';
}

interface Control {
  state: number
}

interface SelectableControl extends Control {
  select(): void
}

class SelectableControlClass extends Address implements SelectableControl {
  select(): void {
    throw new Error("Method not implemented.");
  }

  private state1: number = 0;
  protected readonly hobbies: string[] = [];
}

enum Sex {
  Male = 'Male'
}

export class Person extends SelectableControlClass implements SelectableControl {
  static MAX_HEIGHT: number = 250;
  static BLOOD_TYPES: BloodType = BloodType.AB;
  static defaultAddress: Address = {
    province: '北京',
    city: '北京市',
  };
  name: string = '';
  age: number = Person.MAX_HEIGHT;
  weight: number = 0;
  sex: Sex = Sex.Male;
  bloodType: BloodType = BloodType.A;
  address: Address = new Address();
  hobbies: string[] = [];
  maritalStatus: 'single' | 'married' | 'divorced' = 'single';
  birthday: Date = new Date();
  location: [number, number] = [0, 0];
  avatar: Resource = $r('app.media.startIcon');
  attributes: Map<string, object> = new Map();
  isEmployed: boolean = false;
  private privateIsEmployed: boolean = false;
  protected protectedIsEmployed: boolean = false;
  protected readonly readonlyIsEmployed: boolean = false;
  onUpdate: (() => void) | null = null;
}
)"};
TEST_F(LspGetClassPropertyInfoTests, GetClassPropertyInfoMethod1)
{
    constexpr size_t EXPECTED_PROPERTY_COUNT = 3;

    auto filePaths = CreateTempFile(fileNames, fileContents);
    std::vector<SourceFile> sourceFiles;

    for (size_t i = 0; i < filePaths.size(); ++i) {
        sourceFiles.emplace_back(filePaths[i], fileContents[i]);
    }

    ASSERT_EQ(fileNames.size(), sourceFiles.size());

    Initializer initializer;
    size_t sourceIndex = 0;
    size_t tokenOffset = 800;
    auto infos = GetClassPropertyInfo(initializer, sourceFiles[sourceIndex], tokenOffset);
    ASSERT_EQ(EXPECTED_PROPERTY_COUNT, infos.size());
}
// NOLINTEND