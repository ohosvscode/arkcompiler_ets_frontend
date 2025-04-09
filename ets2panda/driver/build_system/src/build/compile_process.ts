import { CompileFileInfo } from '../types';
import * as fs from 'fs';
import * as path from 'path';
import { ensurePathExists } from '../utils';
import { KOALA_WRAPPER_PATH_FROM_SDK } from '../pre_define';
import { PluginDriver, PluginHook } from '../plugins/plugins_driver';

process.on('message', async (message: { 
  fileInfo: CompileFileInfo; 
  buildSdkPath: string;
  isDebug: boolean;
}) => {
  if (!process.send) return;

  try {
    const { fileInfo, buildSdkPath, isDebug } = message;
    
    // 执行编译
    ensurePathExists(fileInfo.abcFilePath);
    const koalaWrapperPath = path.resolve(buildSdkPath, KOALA_WRAPPER_PATH_FROM_SDK);
    const { arkts, arktsGlobal } = require(koalaWrapperPath);

    const source = fs.readFileSync(fileInfo.filePath).toString();
    
    let ets2pandaCmd = [
      '_',
      '--extension',
      'ets',
      '--arktsconfig',
      fileInfo.arktsConfigFile,
      '--output',
      fileInfo.abcFilePath,
    ];

    if (isDebug) {
      ets2pandaCmd.push('--debug-info');
    }
    ets2pandaCmd.push(fileInfo.filePath);

    arktsGlobal.filePath = fileInfo.filePath;
    arktsGlobal.config = arkts.Config.create(ets2pandaCmd).peer;
    arktsGlobal.compilerContext = arkts.Context.createFromString(source);
    PluginDriver.getInstance().getPluginContext().setArkTSProgram(arktsGlobal.compilerContext.program);

    arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_PARSED);
    let ast = arkts.EtsScript.fromContext();
    PluginDriver.getInstance().getPluginContext().setArkTSAst(ast);
    PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);

    arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_CHECKED);
    ast = arkts.EtsScript.fromContext();
    PluginDriver.getInstance().getPluginContext().setArkTSAst(ast);
    PluginDriver.getInstance().runPluginHook(PluginHook.CHECKED);

    arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_BIN_GENERATED);

    PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN);
    arkts.destroyConfig(arktsGlobal.config);

    process.send({ success: true, filePath: fileInfo.filePath });
  } catch (error) {
    process.send({ 
      success: false, 
      filePath: message.fileInfo.filePath,
      error: error instanceof Error ? error.message : String(error)
    });
  }
});