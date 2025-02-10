/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

import { BuildConfigType } from './init/process_build_config';
import { TS_DRIVER } from './pre_define';

export class Logger {
  private static instance: Logger | undefined;
  private logger: Object;
  private throwArkTsCompilerError: Function;

  private constructor(projectConfig: Record<string, BuildConfigType>) {
    let getLogger = projectConfig.getLogger as Function;
    this.logger = getLogger(TS_DRIVER);
    this.throwArkTsCompilerError = projectConfig.throwArkTsCompilerError as Function;
  }

  public static getInstance(projectConfig?: Record<string, BuildConfigType>): Logger {
    if (!Logger.instance) {
      if (!projectConfig) {
        throw new Error('projectConfig is required for the first instantiation.');
      }
      Logger.instance = new Logger(projectConfig);
    }
    return Logger.instance;
  }

  public static destroyInstance(): void {
    Logger.instance = undefined;
  }

  public info(...args: unknown[]): void {
    (this.logger as any)?.info(...args);
  }

  public warn(...args: unknown[]): void {
    (this.logger as any)?.warn(...args);
  }

  public error(...args: unknown[]): void {
    (this.logger as any)?.error(...args);
  }

  public debug(...args: unknown[]): void {
    (this.logger as any)?.debug(...args);
  }

  public printError(error: string): void {
    this.error(error);
    // invoke hvigor's logger
  }

  public printErrorAndExit(error: string): void {
    this.error(error);
    this.throwArkTsCompilerError(error);
  }
}

