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
'use static'

import { TextStyle } from './sdk/declarations/styled_string'
import { TextMetrics, CanvasPattern} from './sdk/declarations/canvas'
import { LengthMetrics } from '@kit.ArkUI';

@Entry
@Component
struct Index {
  fontStyleAttr1: TextStyle = new TextStyle({fontColor: Color.Blue}); // Error(2)
  fontStyleAttr2: TextStyle; // Error

  @State styleList: Array<TextStyle> = new Array(); // Error
  aboutToAppear() {
    for (let i = 15; i < 50; i++)
      this.styleList.push(new TextStyle({})); // Error
  }

  fontStyleAttr1: TextStyle = new TextStyle({ fontColor: Color.Blue });
  fontStyleAttr2: TextStyle;
  textStyleAttrs: TextStyle = // Error-作为类型
    new TextStyle({ fontWeight: FontWeight.Bolder, fontSize: LengthMetrics.vp(24), fontStyle: FontStyle.Italic });// Error-实例化
  @State styleList: Array<TextStyle> = new Array(); // Error-作为泛型-报错类型错误
  private settings: RenderingContextSettings = new RenderingContextSettings(true)
  private context: CanvasRenderingContext2D = new CanvasRenderingContext2D(this.settings)
  private metrics: TextMetrics = this.context.measureText("Hello World!") // Error-作为类型-未识别
  private settings: RenderingContextSettings = new RenderingContextSettings(true)
  private context: CanvasRenderingContext2D = new CanvasRenderingContext2D(this.settings)
  private pattern: CanvasPattern | undefined = undefined // Error-作为联合类型-未识别
  private pattern2: CanvasPattern = this.context // Error-作为类型-报错类型错误
  // private pattern2: CanvasPattern = this.context // Pass-注释代码作为类型
  aboutToAppear() {
    for (let i = 15; i < 50; i++)
      this.styleList.push(new TextStyle({}));// Error-实例化作为参数-未识别
  }
  build() {
    List() {
      ForEach(this.styleList, (item: TextStyle) => {  // Error
        ListItem() {
          Text("Hello World")
            .fontSize(item.fontSize)
        }
      })
    }
  }
}

class TextStyleDemo2 extends TextStyle { // Error
  constructor() {
    super();
  }

  build() {
    Flex({ direction: FlexDirection.Column, alignItems: ItemAlign.Center, justifyContent: FlexAlign.Center }) {
      Canvas(this.context)
        .width('100%')
        .height('100%')
        .backgroundColor('#ffff00')
        .onReady(() =>{
          let pattern = this.context.createPattern(new ImageBitmap("common/images/icon.jpg"), 'repeat') // Error-类型推断-未识别
          if (pattern) {
            this.context.fillStyle = pattern
          }
          this.context.fillRect(0, 0, 200, 200)
        })
    }
    .width('100%')
    .height('100%')
  }
}

//类-继承
class TextStyleDemo3 extends TextStyle { // Error-继承-未识别
  constructor() {
    super();
  }

  build() {
    List() {
      ForEach(this.styleList, (item: TextStyle) => {  // Error-作为参数类型-未识别
        ListItem() {
          Text("Hello World")
            .fontSize(item.fontSize)
        }
      })
    }
  }
}
