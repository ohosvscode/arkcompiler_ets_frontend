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

import { CompileFileInfo, ModuleInfo } from '../types';
import * as fs from 'fs';
import * as path from 'path';

import {
  changeFileExtension,
  ensurePathExists,
  serializeWithIgnore
} from '../util/utils';
import {
  DECL_ETS_SUFFIX
} from '../pre_define';
import { PluginDriver, PluginHook } from '../plugins/plugins_driver';
import {
  BuildConfig,
  BUILD_MODE,
  OHOS_MODULE_TYPE
} from '../types';
import { DriverHelper, Es2pandaContextState } from '@es2panda/bindings';
import { LogData, LogDataFactory, Logger } from '../logger';
import { ErrorCode } from '../error_code';

process.on('message', async (message: {
  id: number;
  fileInfo: CompileFileInfo;
  buildConfig: BuildConfig;
}) => {
  const id = message.id;
  //@ts-ignore
  const { fileInfo, buildConfig } = message.payload;

  Logger.getInstance(buildConfig);
  PluginDriver.getInstance().initPlugins(buildConfig);
  const isDebug = buildConfig.buildMode === BUILD_MODE.DEBUG;

  let errorStatus = false;
  ensurePathExists(fileInfo.abcFilePath);
  const source = fs.readFileSync(fileInfo.filePath).toString();

  const ets2pandaCmd = [
  '_', '--extension', 'ets',
  '--arktsconfig', fileInfo.arktsConfigFile,
  '--output', fileInfo.abcFilePath,
  ];
  if (isDebug) {
  ets2pandaCmd.push('--debug-info');
  ets2pandaCmd.push('--opt-level=0');
  }
  ets2pandaCmd.push(fileInfo.filePath);
  let helper = new DriverHelper(fileInfo.filePath, ets2pandaCmd)
  try {
    helper.createCtx(source)
    helper.proceedToState(Es2pandaContextState.ES2PANDA_STATE_PARSED)

    PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);

    helper.proceedToState(Es2pandaContextState.ES2PANDA_STATE_CHECKED)

    if (buildConfig.hasMainModule && (buildConfig.byteCodeHar || buildConfig.moduleType === OHOS_MODULE_TYPE.SHARED)) {
      let filePathFromModuleRoot: string = path.relative(buildConfig.moduleRootPath, fileInfo.filePath);
      let declEtsOutputPath: string = changeFileExtension(
        path.join(buildConfig.declgenV2OutPath as string, filePathFromModuleRoot),
        DECL_ETS_SUFFIX
      );
      ensurePathExists(declEtsOutputPath);

    }

    PluginDriver.getInstance().runPluginHook(PluginHook.CHECKED);

    helper.proceedToState(Es2pandaContextState.ES2PANDA_STATE_CHECKED)

    helper.proceedToState(Es2pandaContextState.ES2PANDA_STATE_BIN_GENERATED)
    if (process.send) {
          process.send({ id, success: true });
        }
    // NOTE(nojpg) move finilize or remove catch with plugindriverhook
    helper.finalize()
  } catch (error) {
    if (error instanceof Error) {
      const logData: LogData = LogDataFactory.newInstance(
        ErrorCode.BUILDSYSTEM_COMPILE_ABC_FAIL,
        'Compile abc files failed.',
        error.message,
        fileInfo.filePath
      );
      if (process.send) {
        process.send({
          id,
          success: false,
          error: serializeWithIgnore(logData)
        });
      }
    }
  } finally {
    PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN);
    helper.finalize();
  }
});
