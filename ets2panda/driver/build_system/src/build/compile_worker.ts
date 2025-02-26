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

import { CompileFileInfo } from '../types';
import * as fs from 'fs';
import * as path from 'path';
import { ensurePathExists } from '../utils';
import { PluginDriver, PluginHook } from '../plugins/plugins_driver';
import {
  BuildConfig,
} from '../types';
import {
  BUILD_MODE
} from '../pre_define';
import {
  LogData,
  LogDataFactory,
  Logger
} from '../logger';
import { ErrorCode } from '../error_code';
import { DriverHelper, Es2pandaContextState } from '@es2panda/bindings';


process.on('message', (message: {
  taskList: CompileFileInfo[];
  buildConfig: BuildConfig;
}) => {
  if (!process.send) {
    throw new Error('process.send is undefined. This worker must be run as a forked process.');
  }
  const { taskList, buildConfig } = message;
  const isDebug = buildConfig.buildMode === BUILD_MODE.DEBUG;

  Logger.getInstance(buildConfig);
  PluginDriver.getInstance().initPlugins(buildConfig);

  for (const fileInfo of taskList) {
    try {
      ensurePathExists(fileInfo.abcFilePath);
      const source = fs.readFileSync(fileInfo.filePath).toString();

      const ets2pandaCmd = [
        '_', '--extension', 'ets',
        '--arktsconfig', fileInfo.arktsConfigFile,
        '--output', fileInfo.abcFilePath,
      ];
      if (isDebug) ets2pandaCmd.push('--debug-info');
      ets2pandaCmd.push(fileInfo.filePath);
      let helper = new DriverHelper(fileInfo.filePath, ets2pandaCmd)
      helper.createCtx(source)
      helper.proceedToState(Es2pandaContextState.ES2PANDA_STATE_PARSED)
      PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);
      helper.proceedToState(Es2pandaContextState.ES2PANDA_STATE_CHECKED)
      PluginDriver.getInstance().runPluginHook(PluginHook.CHECKED);
      helper.proceedToState(Es2pandaContextState.ES2PANDA_STATE_CHECKED)
      // NOTE(nojpg) move finilize or remove catch with plugindriverhook
      helper.finalize()
    } catch (error) {
      if (error instanceof Error) {
        const logData: LogData = LogDataFactory.newInstance(
          ErrorCode.BUILDSYSTEM_COMPILE_ABC_FAIL,
          'Compile abc files failed.',
          error.message
        );
        Logger.getInstance().printError(logData);
      }
      process.send({
        success: false,
        filePath: fileInfo.filePath,
        error: 'Compile abc files failed.'
      });
    } finally {
      PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN);
    }
  }

  process.exit(0);
});
