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

import { parentPort, workerData } from 'worker_threads';
import { JobInfo } from '../types';
import * as path from 'path';
import * as fs from 'fs';
import {
  changeFileExtension,
  ensurePathExists
} from '../util/utils';
import {
  DECL_ETS_SUFFIX
} from '../pre_define';
import { PluginDriver, PluginHook } from '../plugins/plugins_driver';
import { DriverHelper, Es2pandaContextState } from "@es2panda/bindings";
import {
  BuildConfig,
  BUILD_MODE,
  OHOS_MODULE_TYPE
} from '../types';
import {
  LogData,
  LogDataFactory,
  Logger
} from '../logger';
import { ErrorCode } from '../error_code';

const { workerId } = workerData;

function compileAbc(jobInfo: JobInfo): void {
  const source = fs.readFileSync(jobInfo.compileFileInfo.filePath, 'utf8');
  let config = jobInfo.buildConfig as BuildConfig;
  Logger.getInstance(config);
  PluginDriver.getInstance().initPlugins(config);

  const isDebug = config.buildMode === BUILD_MODE.DEBUG;

  let fileInfo = jobInfo.compileFileInfo;
  ensurePathExists(fileInfo.abcFilePath);

  const ets2pandaCmd = [
    '_', '--extension', 'ets',
    '--arktsconfig', fileInfo.arktsConfigFile,
    '--output', fileInfo.abcFilePath,
  ];
  let helper = new DriverHelper(jobInfo.compileFileInfo.filePath, ets2pandaCmd)
  let errorStatus = false;
  try {
    if (isDebug) {
      ets2pandaCmd.push('--debug-info');
      ets2pandaCmd.push('--opt-level=0');
    }
    ets2pandaCmd.push(jobInfo.compileFileInfo.filePath);

    helper.createCtx(source)
    helper.proceedToState(Es2pandaContextState.ES2PANDA_STATE_PARSED)

    PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);

    helper.proceedToState(Es2pandaContextState.ES2PANDA_STATE_CHECKED);

    if (config.hasMainModule && (config.byteCodeHar || config.moduleType === OHOS_MODULE_TYPE.SHARED)) {
      let filePathFromModuleRoot: string = path.relative(config.moduleRootPath, jobInfo.compileFileInfo.filePath);
      let declEtsOutputPath: string = changeFileExtension(
        path.join(config.declgenV2OutPath as string, filePathFromModuleRoot),
        DECL_ETS_SUFFIX
      );
      ensurePathExists(declEtsOutputPath);
    }

    PluginDriver.getInstance().runPluginHook(PluginHook.CHECKED);

    helper.proceedToState(Es2pandaContextState.ES2PANDA_STATE_BIN_GENERATED);
  } catch (error) {
    errorStatus = true;
    if (error instanceof Error) {
      const logData: LogData = LogDataFactory.newInstance(
        ErrorCode.BUILDSYSTEM_COMPILE_ABC_FAIL,
        'Compile abc files failed.',
        error.message
      );
      Logger.getInstance().printError(logData);
    }
  } finally {
    PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN);
    helper.finalize();
  }
}

function compileExternalProgram(jobInfo: JobInfo): void {
  const source = fs.readFileSync(jobInfo.compileFileInfo.filePath, 'utf8');
  let config = jobInfo.buildConfig as BuildConfig;
  Logger.getInstance(config);
  PluginDriver.getInstance().initPlugins(config);
  const isDebug = config.buildMode === BUILD_MODE.DEBUG;

  let fileInfo = jobInfo.compileFileInfo;
  const ets2pandaCmd = ['-', '--extension', 'ets', '--arktsconfig', fileInfo.arktsConfigFile];
  let helper = new DriverHelper(jobInfo.compileFileInfo.filePath, ets2pandaCmd)
  let errorStatus = false;
  try {

    if (isDebug) {
      ets2pandaCmd.push('--debug-info');
      ets2pandaCmd.push('--opt-level=0');
    }
    ets2pandaCmd.push(jobInfo.compileFileInfo.filePath);

    let context = helper.createCtx(source)

    PluginDriver.getInstance().setPluginContext(context);

    helper.proceedToState(Es2pandaContextState.ES2PANDA_STATE_PARSED);

    PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);

    helper.proceedToState(Es2pandaContextState.ES2PANDA_STATE_CHECKED);

    PluginDriver.getInstance().runPluginHook(PluginHook.CHECKED);

    helper.proceedToState(Es2pandaContextState.ES2PANDA_STATE_LOWERED);
  } catch (error) {
    errorStatus = true;
    if (error instanceof Error) {
      const logData: LogData = LogDataFactory.newInstance(
        ErrorCode.BUILDSYSTEM_COMPILE_ABC_FAIL,
        'Compile external program files failed.',
        error.message
      );
      Logger.getInstance().printError(logData);
    }
  } finally {
    PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN);
    helper.finalize();
  }
}

parentPort?.on('message', (msg) => {
  if (msg.type === 'ASSIGN_TASK') {
      const job = msg.jobInfo;

      if (job.isCompileAbc) {
        compileAbc(job);
      } else {
        compileExternalProgram(job);
      }
      
      parentPort?.postMessage({
          type: 'TASK_FINISH',
          jobId: job.id,
          workerId,
      });
  } else if (msg.type === 'EXIT') {
      process.exit(0);
  }
});
