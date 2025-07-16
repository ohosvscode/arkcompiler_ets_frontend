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
import { BuildConfig } from '../types';
import { Logger } from '../logger';
import * as fs from 'fs';
import * as path from 'path';
import { changeFileExtension, ensurePathExists } from '../utils';
import { 
  DECL_ETS_SUFFIX, 
  TS_SUFFIX,
  KOALA_WRAPPER_PATH_FROM_SDK,
  RRCORD_COMPILE_NODE
} from '../pre_define';
import { PluginDriver, PluginHook } from '../plugins/plugins_driver';
import { CompileSingleData } from '../record_time_mem';

process.on('message', (message: {
  taskList: CompileFileInfo[];
  buildConfig: BuildConfig;
  moduleInfos: Array<[string, ModuleInfo]>;
}) => {
  if (!process.send) {
    throw new Error('process.send is undefined. This worker must be run as a forked process.');
  }
  const { taskList, buildConfig, moduleInfos } = message;
  const moduleInfosMap = new Map<string, ModuleInfo>(moduleInfos);

  const logger = Logger.getInstance(buildConfig);
  const pluginDriver = PluginDriver.getInstance();
  pluginDriver.initPlugins(buildConfig);

  const koalaWrapperPath = path.resolve(buildConfig.buildSdkPath, KOALA_WRAPPER_PATH_FROM_SDK);
  let { arkts, arktsGlobal } = require(koalaWrapperPath);
  arktsGlobal.es2panda._SetUpSoPath(buildConfig.pandaSdkPath);

  for (const fileInfo of taskList) {
    let errorStatus = false;
    try {
      let compileSingleData = new CompileSingleData(fileInfo.filePath, buildConfig.recordType);
      compileSingleData.record(RRCORD_COMPILE_NODE.SOURCE_NODE);
      const source = fs.readFileSync(fileInfo.filePath, 'utf8');
      let moduleInfo = moduleInfosMap.get(fileInfo.packageName)!;
      let filePathFromModuleRoot: string = path.relative(moduleInfo.moduleRootPath, fileInfo.filePath);
      let declEtsOutputPath: string = path.join(
        moduleInfo.declgenV1OutPath as string,
        moduleInfo.packageName,
        filePathFromModuleRoot
      );
      declEtsOutputPath = changeFileExtension(declEtsOutputPath, DECL_ETS_SUFFIX);
      let etsOutputPath: string = path.join(
        moduleInfo.declgenBridgeCodePath as string,
        moduleInfo.packageName,
        filePathFromModuleRoot
      );
      etsOutputPath = changeFileExtension(etsOutputPath, TS_SUFFIX);

      ensurePathExists(declEtsOutputPath);
      ensurePathExists(etsOutputPath);

      arktsGlobal.filePath = fileInfo.filePath;
      arktsGlobal.config = arkts.Config.create([
        '_',
        '--extension',
        'ets',
        '--arktsconfig',
        fileInfo.arktsConfigFile,
        fileInfo.filePath
      ]).peer;
      compileSingleData.record(RRCORD_COMPILE_NODE.PROGRAM_NODE, RRCORD_COMPILE_NODE.SOURCE_NODE);
      arktsGlobal.compilerContext = arkts.Context.createFromString(source);
      pluginDriver.getPluginContext().setArkTSProgram(arktsGlobal.compilerContext.program);
      compileSingleData.record(RRCORD_COMPILE_NODE.PARSE_NODE, RRCORD_COMPILE_NODE.PROGRAM_NODE);

      arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_PARSED, arktsGlobal.compilerContext.peer, true);

      let ast = arkts.EtsScript.fromContext();
      compileSingleData.record(RRCORD_COMPILE_NODE.UI1_NODE, RRCORD_COMPILE_NODE.PARSE_NODE);
      pluginDriver.getPluginContext().setArkTSAst(ast);
      pluginDriver.runPluginHook(PluginHook.PARSED);
      compileSingleData.record(RRCORD_COMPILE_NODE.CHECK_NODE, RRCORD_COMPILE_NODE.UI1_NODE);

      arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_CHECKED, arktsGlobal.compilerContext.peer, true);
      compileSingleData.record(RRCORD_COMPILE_NODE.UI2_NODE, RRCORD_COMPILE_NODE.CHECK_NODE);

      ast = arkts.EtsScript.fromContext();
      pluginDriver.getPluginContext().setArkTSAst(ast);
      pluginDriver.runPluginHook(PluginHook.CHECKED);
      compileSingleData.record(RRCORD_COMPILE_NODE.DECLGEN_NODE, RRCORD_COMPILE_NODE.UI2_NODE);

      arkts.generateTsDeclarationsFromContext(
        declEtsOutputPath,
        etsOutputPath,
        false,
        false
      ); // Generate 1.0 declaration files & 1.0 glue code
      logger.printInfo('declaration files generated');
      compileSingleData.record(RRCORD_COMPILE_NODE.END_NODE, RRCORD_COMPILE_NODE.DECLGEN_NODE);
      let filePath = path.join(buildConfig.cachePath, fileInfo.packageName)
      compileSingleData.writeSumSingle(filePath, '_decl');
      process.send({ success: true, filePath: fileInfo.filePath });
    } catch (error) {
      errorStatus = true;
      if (error instanceof Error) {
        process.send({
          success: false,
          isDeclFile: true,
          filePath: fileInfo.filePath,
          error: 'Generate declaration files failed.\n' + error.message
        });
      }
    } finally {
      if (!errorStatus) {
        // when error occur,wrapper will destroy context.
        arktsGlobal.es2panda._DestroyContext(arktsGlobal.compilerContext.peer);
      }
      arkts.destroyConfig(arktsGlobal.config);
    }
  }
  process.exit(0);
});