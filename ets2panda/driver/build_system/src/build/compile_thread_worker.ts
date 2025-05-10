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
import { CompileFileInfo } from '../types';
import * as fs from 'fs';
import * as path from 'path';
import { ensurePathExists } from '../utils';
import { KOALA_WRAPPER_PATH_FROM_SDK } from '../pre_define';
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

const { workerId } = workerData;

function compileAbc(jobInfo: any) {
  // console.log(jobInfo);
  Logger.getInstance(jobInfo.buildConfig);
  PluginDriver.getInstance().initPlugins(jobInfo.buildConfig);
  const koalaWrapperPath = path.resolve(jobInfo.buildConfig.buildSdkPath, KOALA_WRAPPER_PATH_FROM_SDK);
  let { arkts, arktsGlobal } = require(koalaWrapperPath);
  const isDebug = jobInfo.buildConfig.buildMode === BUILD_MODE.DEBUG;

  let errorStatus = false;
  try {
    let fileInfo = jobInfo.compileFileInfo;
    ensurePathExists(fileInfo.abcFilePath);
    // const source = fs.readFileSync(fileInfo.filePath).toString();
    console.log("compileFile 0");

    const ets2pandaCmd = [
      '_', '--extension', 'ets',
      '--arktsconfig', fileInfo.arktsConfigFile,
      '--output', fileInfo.abcFilePath,
    ];
    if (isDebug) {
      ets2pandaCmd.push('--debug-info');
    }

    console.log("compileFile 0.1");
    ets2pandaCmd.push(fileInfo.filePath);
    console.log(ets2pandaCmd.join(' '));
    fs.appendFileSync("./test.log", "compileFile 0.1\n");
    fs.appendFileSync("./test.log", ets2pandaCmd.join(' ') + "\n");

    // arktsGlobal.filePath = fileInfo.filePath;
    // arktsGlobal.config = arkts.Config.create(ets2pandaCmd).peer;
    let config = arkts.Config.create(ets2pandaCmd).peer;
    // arktsGlobal.compilerContext = arkts.Context.createFromString(source);
    // arktsGlobal.compilerContext = arkts.CreateCacheContextFromFile(arktsGlobal.config, fileInfo.filePath, jobInfo.globalContextPtr, false);
    // arktsGlobal.compilerContext = 
    let context = arkts.Context.createCacheContextFromFile(config, fileInfo.filePath, jobInfo.globalContextPtr, false).peer;
    console.log("compileFile 1");

    PluginDriver.getInstance().getPluginContext().setArkTSProgram(context.program);
    console.log("compileFile 2");

    arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_PARSED, context);
    console.log("compileFile 3");
    // PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);
    console.log("compileFile 4");

    arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_CHECKED, context);
    console.log("compileFile 5");
    // PluginDriver.getInstance().runPluginHook(PluginHook.CHECKED);
    console.log("compileFile 6");

    arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_BIN_GENERATED, context);
    console.log("compileFile 7");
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
    if (!errorStatus) {
      // when error occur,wrapper will destroy context.
      // arktsGlobal.es2panda._DestroyContext(arktsGlobal.compilerContext.peer);
    }
    // PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN);
    // arkts.destroyConfig(arktsGlobal.config);
  }
}

function compileExternalProgram(jobInfo: any) {
  console.log(jobInfo);
  Logger.getInstance(jobInfo.buildConfig);
  PluginDriver.getInstance().initPlugins(jobInfo.buildConfig);
  const koalaWrapperPath = path.resolve(jobInfo.buildConfig.buildSdkPath, KOALA_WRAPPER_PATH_FROM_SDK);
  let { arkts, arktsGlobal } = require(koalaWrapperPath);
  const isDebug = jobInfo.buildConfig.buildMode === BUILD_MODE.DEBUG;

  let errorStatus = false;
  try {
    let fileInfo = jobInfo.compileFileInfo;
    ensurePathExists(fileInfo.abcFilePath);
    // const source = fs.readFileSync(fileInfo.filePath).toString();
    console.log("compileExternalProgram 0");

    const ets2pandaCmd = [
      '_', '--extension', 'ets',
      '--arktsconfig', fileInfo.arktsConfigFile,
      '--output', fileInfo.abcFilePath,
    ];
    if (isDebug) {
      ets2pandaCmd.push('--debug-info');
    }

    console.log("compileExternalProgram 0.1");
    ets2pandaCmd.push(fileInfo.filePath);
    console.log(ets2pandaCmd.join(' '));
    fs.appendFileSync("./test.log", "compileExternalProgram 0.1\n");
    fs.appendFileSync("./test.log", ets2pandaCmd.join(' ') + "\n");
    

    // arktsGlobal.filePath = fileInfo.filePath;
    // arktsGlobal.config = arkts.Config.create(ets2pandaCmd).peer;
    let config = arkts.Config.create(ets2pandaCmd).peer;
    console.log("compileExternalProgram 0.2");
    fs.appendFileSync("./test.log", "compileExternalProgram 0.2\n");

    // arktsGlobal.compilerContext = arkts.Context.createFromString(source);
    // arktsGlobal.compilerContext = arkts.CreateCacheContextFromFile(arktsGlobal.config, fileInfo.filePath, jobInfo.globalContextPtr, true);
    // arktsGlobal.compilerContext = arkts.Context.createCacheContextFromFile(arktsGlobal.config, fileInfo.filePath, jobInfo.globalContextPtr, true);
    let context = arkts.Context.createCacheContextFromFile(config, fileInfo.filePath, jobInfo.globalContextPtr, true).peer;
    
    console.log("compileExternalProgram 1");
    fs.appendFileSync("./test.log", "compileExternalProgram 1\n");

    PluginDriver.getInstance().getPluginContext().setArkTSProgram(context.program);
    console.log("compileExternalProgram 2");

    arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_PARSED, context);
    console.log("compileExternalProgram 3");
    fs.appendFileSync("./test.log", "compileExternalProgram 2\n");
    // PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);
    console.log("compileExternalProgram 4");

    arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_CHECKED, context);
    console.log("compileExternalProgram 5");
    fs.appendFileSync("./test.log", "compileExternalProgram 5\n");
    // PluginDriver.getInstance().runPluginHook(PluginHook.CHECKED);
    console.log("compileExternalProgram 6");

    arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_LOWERED, context);
    console.log("compileExternalProgram 7");
  } catch (error) {
    console.log(error)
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
    if (!errorStatus) {
      // when error occur,wrapper will destroy context.
      // arktsGlobal.es2panda._DestroyContext(arktsGlobal.compilerContext.peer);
    }
    // PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN);
    // arkts.destroyConfig(arktsGlobal.config);

  }
}

function requestTask() {
  parentPort?.postMessage({ type: 'REQUEST_TASK', workerId });
  parentPort?.once('message', (msg) => {
    if (msg.type === 'ASSIGN_TASK') {
      const job = msg.jobInfo;
      // console.log(`Worker ${workerId} processing Job ${job.id}`);
      if (job.isCompileAbc) {
        compileAbc(job);
      } else {
        compileExternalProgram(job);
      }

      setTimeout(() => {
        console.log(`Worker ${workerId} finished Job ${job.id}`);
        parentPort?.postMessage({ 
          type: 'TASK_DONE', 
          jobId: job.id,
          workerId,
        });
        requestTask();}, Math.random() * 1000 + 500);
    } else if (msg.type === 'NO_TASK') {
      setTimeout(requestTask, 1000);
    } else if (msg.type === 'EXIT') {
      console.log(`Worker ${workerId} exiting...`);
      process.exit(0);
    }
  });
}

requestTask();