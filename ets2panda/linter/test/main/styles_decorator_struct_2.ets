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

@Component
struct MyCard1 {
  cardStyle1 = (instance: CommonMethod): void => {
    instance.backgroundColor('#ffffff');
    instance.borderRadius(8);
  };

  build() {
    Column() {
      Text('Card')
    }
    applyStyles.cardStyle1()
  }
}

@Component
struct MyCard2 {
  cardStyle2 = (instance: CommonMethod): void => {
    instance.border({
      color: this.getColor(),
      width: this.getWidth()
    });
  };
  
  private getColor(): Color {
    return Color.Red
  }
  
  private getWidth(): number {
    return 10
  }

  build() {
    Column() {
      Text('Card')
    }
    .cardStyle2()
  }
}

@Component
struct MyButton {
  @BuilderParam
  @Require
  content: () => void;

  NormalStyles = (instance: CommonMethod): void => {
    instance.backgroundColor(Color.Red);
  }

  PressedStyles = (instance: CommonMethod): void => {
    instance.backgroundColor(Color.Green);
  }

  build() {
    Button() {
      this.content
    }
    .stateStyles({
      normal: this.NormalStyles(),
      pressed: this.PressedStyles()
    })
  }
}