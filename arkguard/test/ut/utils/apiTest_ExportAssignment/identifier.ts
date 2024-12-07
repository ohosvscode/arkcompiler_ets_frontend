/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

class Car {
  private brand1: string;
  public model2: string;

  constructor(brand1: string, model2: string) {
      this.brand1 = brand1;
      this.model2 = model2;
  }

  getDetails(): string {
      return `Car Details: ${this.brand1} ${this.model2}`;
  }
}

export default Car;