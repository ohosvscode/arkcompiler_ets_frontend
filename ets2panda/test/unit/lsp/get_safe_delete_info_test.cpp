/**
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

#include <gtest/gtest.h>
#include <cstddef>
#include <string>
#include <vector>
#include "lsp_api_test.h"
#include "lsp/include/internal_api.h"
#include "lsp/include/api.h"
#include "public/es2panda_lib.h"

using ark::es2panda::lsp::Initializer;
namespace {

class LspGetSafeDeleteInfoTest : public LSPAPITests {};

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase2)
{
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case2.ets", ES2PANDA_STATE_CHECKED, "class A<T> {\n\n}");
    ASSERT_EQ(ContextState(ctx), ES2PANDA_STATE_CHECKED);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 8;
    bool result = lspApi->isTouchingNodeLibraryDefinedOrTypeParam(ctx, offset, "");
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase3)
{
    Initializer initializer = Initializer();
    es2panda_Context *ctx = initializer.CreateContext("get-safe-delete-info-case3.ets", ES2PANDA_STATE_CHECKED,
                                                      "let arr: Array<number>;\n");
    ASSERT_EQ(ContextState(ctx), ES2PANDA_STATE_CHECKED);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 10;
    bool result = lspApi->isTouchingNodeLibraryDefinedOrTypeParam(ctx, offset, "stdlib/escompat/Array.ets");
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase4)
{
    const char *source = R"(
namespace MyNamespace {
  export const message = "Hello";
  export function greet(name: string) {
    return `Hello, ${name}!`;
  }
}
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx = initializer.CreateContext("get-safe-delete-in-case4.ets", ES2PANDA_STATE_CHECKED, source);
    ASSERT_EQ(ContextState(ctx), ES2PANDA_STATE_CHECKED);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 11;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase5)
{
    const char *source = R"(
function a(): number {return 0;}
a();
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx = initializer.CreateContext("get-safe-delete-in-case5.ets", ES2PANDA_STATE_CHECKED, source);
    ASSERT_EQ(ContextState(ctx), ES2PANDA_STATE_CHECKED);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 34;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase6)
{
    const char *source = R"(
export class TriangleUtilImpl implements TriangleUtil {
  public calcPrintHypotenuse(fstSide: number, secSide: number): void {
    const squareFst = fstSide * fstSide;
    const squareSec = secSide * secSide;
    const ret = sqrt(squareFst + squareSec);
    console.log(ret)
  }
}
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx = initializer.CreateContext("get-safe-delete-in-case6.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 150;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase7)
{
    std::vector<std::string> files = {"get-safe-delete-info-case7.ets", "DistributedObject.ets", "maths.ets"};
    std::vector<std::string> texts = {R"(import generateVideoPlayer from './DistributedObject';
import * as maths from './maths';)",
                                      R"(interface ComponentDetail {
  attrs?: string[];
  atomic?: boolean;
}

export interface VideoPlayer {
  prepare(): Promise<void>;
  [key: number]: ComponentDetail;
}

function bar(parameter: VideoPlayer) {
  parameter.prepare();
}

export class generateVideoPlayer implements VideoPlayer {

})",
                                      R"(export const calcDistance = (time: number) => {
  const ret = 0.5 * Physics.Gravity * time * time;
  return ret;
};)"};

    auto filePaths = CreateTempFile(files, texts);
    const int fileIndex = 0;

    Initializer initializer = Initializer();
    es2panda_Context *ctx = initializer.CreateContext(filePaths[fileIndex].c_str(), ES2PANDA_STATE_CHECKED);

    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 67;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase9)
{
    const char *source = R"(
@Entry
@Component
struct Index {
  @Styles
  newStyles() {
    .height("15%")
    .width("50%")
  }

  build() {}
}
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx = initializer.CreateContext("get-safe-delete-in-case9.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 46;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);

    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase11)
{
    const char *source = R"(
@Entry
@Component
struct MyComponent {
  @State count: number = 0;

  build() {
    Button()
      .onClick(() => {
        this.count += 1;
      })
  }
}
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case11.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 130;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase12)
{
    const char *source = R"(
import BuildProfile from 'BuildProfile';
BuildProfile.bundleName
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case12.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 13;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, false);
    size_t const offset3 = 50;
    result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset3);
    ASSERT_EQ(result, true);
    auto declInfo2 = lspApi->getDeclInfo(ctx, offset3);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo2);
    ASSERT_EQ(result, false);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase14)
{
    const char *source = R"(
PersistentStorage.PersistProp('aProp', 47);

@Entry
@Component
struct Index {
  @State message: string = 'Hello World'
  @StorageProp('aProp') aProp: number = 48

  build() {
    Row() {
      Column() {
        Text(this.message)
        Text(this.aProp)
          .onClick(() => {
            this.aProp += 1;
          })
      }
    }
  }
}
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case14.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 301;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase15)
{
    const char *source = R"(
@Component
struct ViewA {
  label: string = 'ViewA1';
  @ObjectLink a: ClassA;

  build() {
    Row() {
      Button()
        .onClick(() => {
          this.a.c += 1;
        })
    }
  }
}
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case15.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 160;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase16)
{
    const char *source = R"(
@Component
struct CompD {
  @Consume reviewVotes: number;

  build() {
    Column() {
      Button('reviewVotes, give +1)
        .onClick(() => this.reviewVotes += 1)
    }
    .width('50%')
  }
}
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case16.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 151;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase17)
{
    const char *source = R"(
@Entry
@Component
struct CompA {
  @Provide reviewVotes: number = 0;

  build() {
    Column() {
      Button('reviewVotes, give +1)
        .onClick(() => this.reviewVotes += 1)
    }
  }
}
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case17.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 162;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase18)
{
    const char *source = R"(
@Component
struct Child {
  @Link items: number[];

  build() {
    Column() {
      Button('Button1: push').onClick(() => {
        this.items.push(this.items.length + 1);
      })
      Button('Button2: replace whole item').onClick(() => {
        this.items = [100, 200, 300];
      })
    }
  }
}
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case18.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 139;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    size_t const offset2 = 256;
    result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset2);
    ASSERT_EQ(result, true);
    auto declInfo2 = lspApi->getDeclInfo(ctx, offset2);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo2);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase19)
{
    const char *source = R"(
@Component
struct Child {
  @Prop value: number;

  build() {
    Text(this.value)
      .fontSize(50)
      .onClick(()=>{this.value++})
  }
}
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case19.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 77;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase20)
{
    const char *source = R"(
@Entry
@Component
struct Index {
  message: string = 'Hello World'

  private procMessage() {
  }

  build() {}
}
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case20.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 36;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    size_t const offset2 = 79;
    result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset2);
    ASSERT_EQ(result, true);
    auto declInfo2 = lspApi->getDeclInfo(ctx, offset2);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo2);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase21)
{
    const char *source = R"(
@Component
struct Child {
  @Link message: string

  build() {
    Text(this.message)
      .fontSize(50)
      .fontWeight(FontWeight.Bold)
  }
}

@Entry
@Component
struct Index {
  @State message: string = 'Hello World'

  build() {
    Row() {
      Column() {
        Child({ message: this.message })
      }.width('100%')
    }
    .height('100%')
  }
}
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case21.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 273;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase22)
{
    const char *source = R"(
class GotoHospital {
  protected name = 'wuhan';

  process() {
    this.checkIn();
  }

  checkIn() {}
}
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case22.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 69;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase23)
{
    const char *source = R"(
const PI = 3.1415926;
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case23.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 7;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase24)
{
    const char *source = R"(
function setAlarmDefaultTime(alarmItem?: AlarmItem) {
    let hour;
    let minute;
}
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case24.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 63;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase25)
{
    const char *source = R"(
export default class AlarmSettingBean {
  public title: string;
  private content: string;
}
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case25.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 50;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase26)
{
    const char *source = R"(
export class VideoPlayerPhone implements VideoPlayer {
  public prepare(): Promise<void> {
    return Promise.resolve(undefined);
  }
}
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case26.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 65;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase27)
{
    const char *source = R"(
export function calcTrapezoidalArea(up: number, bottom: number, height: number) {
  const area = ((up + bottom) * height) / 2;
  return area;
}
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case27.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 17;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase28)
{
    const char *source = R"(
export class RightAngle {
  private fstSide: number;
  private secSide: number;

  calcPrintHypotenuse(): void {
  }
}
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case28.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 14;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase29)
{
    const char *source = R"(
enum WeekDays {
  Monday,
  Tuesday,
  Wednesday,
  Thursday,
  Friday,
  Saturday,
  Sunday
}
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case29.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 6;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase30)
{
    std::vector<std::string> files = {"get-safe-delete-info-case30.ets", "maths.ets"};
    std::vector<std::string> texts = {R"(export { calcDistance } from './maths';
export { calcDistance as distanceCalc } from './maths)",
                                      R"(export const calcDistance = (time: number) => {
  const ret = 0.5 * Physics.Gravity * time * time;
  return ret;
};)"};
    auto filePaths = CreateTempFile(files, texts);
    const int fileIndex = 0;

    Initializer initializer = Initializer();
    es2panda_Context *ctx = initializer.CreateContext(filePaths[fileIndex].c_str(), ES2PANDA_STATE_CHECKED);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 65;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase31)
{
    const char *source = R"(
type Coordinate = { x: number; y: number }
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case31.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 6;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase33)
{
    const char *source = R"(
const person = { name: "Sarah", country: "Nigeria", job: "Developer" };
const {name, country, job} = person;
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case33.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 80;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase35)
{
    const char *source = R"(
function bb(a: number, b: number): number;
function bb(b: string, c: string): number;
function bb(b: unknown, c: unknown): number {}

bb();
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case35.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 135;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase36)
{
    const char *source = R"(
@Component
struct Index {
  @State message: string = 'Hello World'

  @Builder newLocalBuilder1() {
    Child({ message: this.message })
  }

  build() {}
}
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case36.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 80;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase37)
{
    const char *source = R"(
@Builder
function globalBuilder1() {
  Button('Click Me')
    .width('50%')
    .height('10%')
}
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case37.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 19;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase38)
{
    const char *source = R"(
@Styles
function newStylesGlobal() {
  .height("15%")
  .width("50%")
}
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case38.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 18;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase39)
{
    const char *source = R"(
@Extend(Text)
function myExtends() {
  .backgroundColor(Color.Green)
}
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case39.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 24;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase40)
{
    const char *source = R"(
@Component
struct Child {
  @LocalStorageProp('PropA') storLink2: number = 1;

  build() {
    Button()
      .onClick(() => this.storLink2 += 1)
  }
}
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case40.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 131;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase41)
{
    const char *source = R"(
@Component
struct Child {
  @LocalStorageLink('PropA') storLink2: number = 1;

  build() {
    Button()
      .onClick(() => this.storLink2 += 1)
  }
}
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case41.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 131;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase42)
{
    const char *source = R"(
@Component
struct BasketViewer {
  @Link @Watch('onBasketUpdated') shopBasket: PurchaseItem[];
  @State totalPurchase: number = 0;

  updateTotal(): number {
    let total = this.shopBasket.reduce((sum, i) => sum + i.price, 0);
    if (total >= 100) {
      total = 0.9 * total;
    }
    return total;
  }
  onBasketUpdated(propName: string): void {
    this.totalPurchase = this.updateTotal();
  }

  build() {
    Column() {
      ForEach(this.shopBasket,
        (item) => {
          Text()
        },
        item => item.id.toString()
      )
      Text()
    }
  }
}
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case42.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 180;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase43)
{
    const char *source = R"(
export class Physics {
  public static readonly Gravity = 9.8;
  public static readonly Planck = 6.62607;
  public static readonly LightSpeed = 2.998;
}
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case43.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 49;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase44)
{
    const char *source = R"(
let person = {name: "Sarah", country: "Nigeria", job: "Developer"};

let {name, country, job} = person;

console.log(name);//"Sarah"
console.log(country);//"Nigeria"
console.log(job);//Developer"
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case44.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 118;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}

TEST_F(LspGetSafeDeleteInfoTest, GetSafeDeleteInfoCase45)
{
    const char *source = R"(
PersistentStorage.PersistProp('aProp', 47);

@Entry
@Component
struct Index {
  @State message: string = 'Hello World'
  @StorageLink('aProp') aProp: number = 48

  build() {
    Row() {
      Column() {
        Text(this.message)
        Text(this.aProp)
          .onClick(() => {
            this.aProp += 1;
          })
      }
    }
  }
}
)";
    Initializer initializer = Initializer();
    es2panda_Context *ctx =
        initializer.CreateContext("get-safe-delete-info-case45.ets", ES2PANDA_STATE_CHECKED, source);
    LSPAPI const *lspApi = GetImpl();
    size_t const offset = 301;
    bool result = lspApi->nodeIsEligibleForSafeDelete(ctx, offset);
    ASSERT_EQ(result, true);
    auto declInfo = lspApi->getDeclInfo(ctx, offset);
    result = lspApi->getSafeDeleteInfo(ctx, &declInfo);
    ASSERT_EQ(result, true);
    initializer.DestroyContext(ctx);
}
}  // namespace
