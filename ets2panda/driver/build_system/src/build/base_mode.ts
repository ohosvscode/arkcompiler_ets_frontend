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

import * as os from 'os';
import * as path from 'path';
import * as fs from 'fs';
import * as child_process from 'child_process';
import * as crypto from 'crypto';


import cluster, {
  Cluster,
  Worker,
} from 'cluster';
import {
  Worker as ThreadWorker,
  workerData
} from 'worker_threads';
import {
  ABC_SUFFIX,
  ARKTSCONFIG_JSON_FILE,
  BUILD_MODE,
  DEFAULT_WOKER_NUMS,
  DECL_ETS_SUFFIX,
  LANGUAGE_VERSION,
  LINKER_INPUT_FILE,
  MERGED_ABC_FILE,
  TS_SUFFIX,
} from '../pre_define';
import {
  changeFileExtension,
  ensurePathExists,
  isFileExistSync,
  isMac
} from '../utils';
import {
  PluginDriver,
  PluginHook
} from '../plugins/plugins_driver';
import {
  Logger,
  LogData,
  LogDataFactory
} from '../logger';
import { ErrorCode } from '../error_code';
import {
  ArkTS,
  ArkTSGlobal,
  BuildConfig,
  CompileFileInfo,
  DependentModuleConfig,
  ModuleInfo
} from '../types';
import { ArkTSConfigGenerator } from './generate_arktsconfig';
import { SetupClusterOptions } from '../types';
import { create } from 'domain';
import { emitKeypressEvents } from 'readline';
export abstract class BaseMode {
  buildConfig: BuildConfig;
  entryFiles: Set<string>;
  compileFiles: Map<string, CompileFileInfo>;
  outputDir: string;
  cacheDir: string;
  pandaSdkPath: string;
  buildSdkPath: string;
  packageName: string;
  sourceRoots: string[];
  moduleRootPath: string;
  moduleType: string;
  dependentModuleList: DependentModuleConfig[];
  moduleInfos: Map<string, ModuleInfo>;
  mergedAbcFile: string;
  abcLinkerCmd: string[];
  logger: Logger;
  isDebug: boolean;
  enableDeclgenEts2Ts: boolean;
  declgenV1OutPath: string | undefined;
  declgenBridgeCodePath: string | undefined;
  hasMainModule: boolean;
  abcFiles: Set<string>;
  hasCleanWorker: boolean;

  constructor(buildConfig: BuildConfig) {
    this.buildConfig = buildConfig;
    this.entryFiles = new Set<string>(buildConfig.compileFiles as string[]);
    this.outputDir = buildConfig.loaderOutPath as string;
    this.cacheDir = buildConfig.cachePath as string;
    this.pandaSdkPath = buildConfig.pandaSdkPath as string;
    this.buildSdkPath = buildConfig.buildSdkPath as string;
    this.packageName = buildConfig.packageName as string;
    this.sourceRoots = buildConfig.sourceRoots as string[];
    this.moduleRootPath = buildConfig.moduleRootPath as string;
    this.moduleType = buildConfig.moduleType as string;
    this.dependentModuleList = buildConfig.dependentModuleList;
    this.isDebug = buildConfig.buildMode as string === BUILD_MODE.DEBUG;
    this.hasMainModule = buildConfig.hasMainModule;
    this.abcFiles = new Set<string>();

    this.enableDeclgenEts2Ts = buildConfig.enableDeclgenEts2Ts as boolean;
    this.declgenV1OutPath = buildConfig.declgenV1OutPath as string | undefined;
    this.declgenBridgeCodePath = buildConfig.declgenBridgeCodePath as string | undefined;

    this.moduleInfos = new Map<string, ModuleInfo>();
    this.compileFiles = new Map<string, CompileFileInfo>();
    this.mergedAbcFile = path.resolve(this.outputDir, MERGED_ABC_FILE);
    this.abcLinkerCmd = ['"' + this.buildConfig.abcLinkerPath + '"'];

    this.logger = Logger.getInstance();
    this.hasCleanWorker = false;
  }

  public declgen(fileInfo: CompileFileInfo): void {
    const source = fs.readFileSync(fileInfo.filePath, 'utf8');
    let moduleInfo: ModuleInfo = this.moduleInfos.get(fileInfo.packageName)!;
    let filePathFromModuleRoot: string = path.relative(moduleInfo.moduleRootPath, fileInfo.filePath);
    let declEtsOutputPath: string = changeFileExtension(
      path.join(moduleInfo.declgenV1OutPath as string, moduleInfo.packageName, filePathFromModuleRoot),
      DECL_ETS_SUFFIX
    );
    let etsOutputPath: string = changeFileExtension(
      path.join(moduleInfo.declgenBridgeCodePath as string, moduleInfo.packageName, filePathFromModuleRoot),
      TS_SUFFIX
    );
    ensurePathExists(declEtsOutputPath);
    ensurePathExists(etsOutputPath);
    let arktsGlobal: ArkTSGlobal = this.buildConfig.arktsGlobal;
    let arkts: ArkTS = this.buildConfig.arkts;
    let errorStatus = false;
    try {
      arktsGlobal.filePath = fileInfo.filePath;
      arktsGlobal.config = arkts.Config.create([
        '_',
        '--extension',
        'ets',
        '--arktsconfig',
        fileInfo.arktsConfigFile,
        fileInfo.filePath
      ]).peer;
      arktsGlobal.compilerContext = arkts.Context.createFromString(source);
      PluginDriver.getInstance().getPluginContext().setArkTSProgram(arktsGlobal.compilerContext.program);

      arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_PARSED, true);

      let ast = arkts.EtsScript.fromContext();
      PluginDriver.getInstance().getPluginContext().setArkTSAst(ast);
      PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);

      arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_CHECKED, true);

      ast = arkts.EtsScript.fromContext();
      PluginDriver.getInstance().getPluginContext().setArkTSAst(ast);
      PluginDriver.getInstance().runPluginHook(PluginHook.CHECKED);

      arkts.generateTsDeclarationsFromContext(
        declEtsOutputPath,
        etsOutputPath,
        false
      ); // Generate 1.0 declaration files & 1.0 glue code
      this.logger.printInfo('declaration files generated');
    } catch (error) {
      errorStatus = true;
      if (error instanceof Error) {
        const logData: LogData = LogDataFactory.newInstance(
          ErrorCode.BUILDSYSTEM_DECLGEN_FAIL,
          'Generate declaration files failed.',
          error.message
        );
        this.logger.printError(logData);
      }
    } finally {
      if (!errorStatus) {
        // when error occur,wrapper will destroy context.
        arktsGlobal.es2panda._DestroyContext(arktsGlobal.compilerContext.peer);
      }
      arkts.destroyConfig(arktsGlobal.config);
    }
  }

  public compile(fileInfo: CompileFileInfo): void {
    ensurePathExists(fileInfo.abcFilePath);

    let ets2pandaCmd: string[] = [
      '_',
      '--extension',
      'ets',
      '--arktsconfig',
      fileInfo.arktsConfigFile,
      '--output',
      fileInfo.abcFilePath,
    ];

    if (this.isDebug) {
      ets2pandaCmd.push('--debug-info');
    }
    ets2pandaCmd.push(fileInfo.filePath);
    this.logger.printInfo('ets2pandaCmd: ' + ets2pandaCmd.join(' '));

    let arktsGlobal = this.buildConfig.arktsGlobal;
    let arkts = this.buildConfig.arkts;
    let errorStatus = false;
    try {
      arktsGlobal.filePath = fileInfo.filePath;
      arktsGlobal.config = arkts.Config.create(ets2pandaCmd).peer;
      const source = fs.readFileSync(fileInfo.filePath).toString();
      arktsGlobal.compilerContext = arkts.Context.createFromString(source);
      PluginDriver.getInstance().getPluginContext().setArkTSProgram(arktsGlobal.compilerContext.program);

      arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_PARSED);
      this.logger.printInfo('es2panda proceedToState parsed');
      let ast = arkts.EtsScript.fromContext();
      PluginDriver.getInstance().getPluginContext().setArkTSAst(ast);
      PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);
      this.logger.printInfo('plugin parsed finished');

      arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_CHECKED);
      this.logger.printInfo('es2panda proceedToState checked');
      ast = arkts.EtsScript.fromContext();
      PluginDriver.getInstance().getPluginContext().setArkTSAst(ast);
      PluginDriver.getInstance().runPluginHook(PluginHook.CHECKED);
      this.logger.printInfo('plugin checked finished');

      arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_BIN_GENERATED);
      this.logger.printInfo('es2panda bin generated');
    } catch (error) {
      errorStatus = true;
      if (error instanceof Error) {
        const logData: LogData = LogDataFactory.newInstance(
          ErrorCode.BUILDSYSTEM_COMPILE_ABC_FAIL,
          'Compile abc files failed.',
          error.message
        );
        this.logger.printError(logData);
      }
    } finally {
      if (!errorStatus) {
        // when error occur,wrapper will destroy context.
        arktsGlobal.es2panda._DestroyContext(arktsGlobal.compilerContext.peer);
      }
      PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN);
      arkts.destroyConfig(arktsGlobal.config);
    }
  }

  public mergeAbcFiles(): void {
    let linkerInputFile: string = path.join(this.cacheDir, LINKER_INPUT_FILE);
    let linkerInputContent: string = '';
    this.abcFiles.forEach((abcFile: string) => {
      linkerInputContent += abcFile + os.EOL;
    });
    fs.writeFileSync(linkerInputFile, linkerInputContent);

    this.abcLinkerCmd.push('--output');
    this.abcLinkerCmd.push('"' + this.mergedAbcFile + '"');
    this.abcLinkerCmd.push('--');
    this.abcLinkerCmd.push('@' + '"' + linkerInputFile + '"');

    let abcLinkerCmdStr: string = this.abcLinkerCmd.join(' ');
    if (isMac()) {
      const loadLibrary = 'DYLD_LIBRARY_PATH=' + '"' + process.env.DYLD_LIBRARY_PATH + '"';
      abcLinkerCmdStr = loadLibrary + ' ' + abcLinkerCmdStr;
    }
    this.logger.printInfo(abcLinkerCmdStr);

    ensurePathExists(this.mergedAbcFile);
    try {
      child_process.execSync(abcLinkerCmdStr).toString();
    } catch (error) {
      if (error instanceof Error) {
        const logData: LogData = LogDataFactory.newInstance(
          ErrorCode.BUILDSYSTEM_LINK_ABC_FAIL,
          'Link abc files failed.',
          error.message
        );
        this.logger.printError(logData);
      }
    }
  }

  private getDependentModules(moduleInfo: ModuleInfo): Map<string, ModuleInfo>[] {
    let dynamicDepModules: Map<string, ModuleInfo> = new Map<string, ModuleInfo>();
    let staticDepModules: Map<string, ModuleInfo> = new Map<string, ModuleInfo>();

    if (moduleInfo.isMainModule) {
      this.moduleInfos.forEach((module: ModuleInfo, packageName: string) => {
        if (module.isMainModule) {
          return;
        }
        module.language === LANGUAGE_VERSION.ARKTS_1_2 ?
          staticDepModules.set(packageName, module) : dynamicDepModules.set(packageName, module);
      });
      return [dynamicDepModules, staticDepModules];
    }

    if (moduleInfo.dependencies) {
      moduleInfo.dependencies.forEach((packageName: string) => {
        let depModuleInfo: ModuleInfo | undefined = this.moduleInfos.get(packageName);
        if (!depModuleInfo) {
          const logData: LogData = LogDataFactory.newInstance(
            ErrorCode.BUILDSYSTEM_DEPENDENT_MODULE_INFO_NOT_FOUND,
            `Module ${packageName} not found in moduleInfos`
          );
          this.logger.printErrorAndExit(logData);
        } else {
          depModuleInfo.language === LANGUAGE_VERSION.ARKTS_1_2 ?
            staticDepModules.set(packageName, depModuleInfo) : dynamicDepModules.set(packageName, depModuleInfo);
        }
      });
    }
    return [dynamicDepModules, staticDepModules];
  }

  private generateArkTSConfigForModules(): void {
    this.moduleInfos.forEach((moduleInfo: ModuleInfo, moduleRootPath: string) => {
      ArkTSConfigGenerator.getInstance(this.buildConfig, this.moduleInfos).writeArkTSConfigFile(moduleInfo);
    });
  }

  private collectDepModuleInfos(): void {
    this.moduleInfos.forEach((moduleInfo) => {
      let [dynamicDepModules, staticDepModules] = this.getDependentModules(moduleInfo);
      moduleInfo.dynamicDepModuleInfos = dynamicDepModules;
      moduleInfo.staticDepModuleInfos = staticDepModules;
    });
  }

  private collectModuleInfos(): void {
    if (this.hasMainModule && (!this.packageName || !this.moduleRootPath || !this.sourceRoots)) {
      const logData: LogData = LogDataFactory.newInstance(
        ErrorCode.BUILDSYSTEM_MODULE_INFO_NOT_CORRECT_FAIL,
        'Main module info from hvigor is not correct.'
      );
      this.logger.printError(logData);
    }
    let mainModuleInfo: ModuleInfo = {
      isMainModule: this.hasMainModule,
      packageName: this.packageName,
      moduleRootPath: this.moduleRootPath,
      moduleType: this.moduleType,
      sourceRoots: this.sourceRoots,
      entryFile: '',
      arktsConfigFile: path.resolve(this.cacheDir, this.packageName, ARKTSCONFIG_JSON_FILE),
      dynamicDepModuleInfos: new Map<string, ModuleInfo>(),
      staticDepModuleInfos: new Map<string, ModuleInfo>(),
      compileFileInfos: [],
      declgenV1OutPath: this.declgenV1OutPath,
      declgenBridgeCodePath: this.declgenBridgeCodePath
    };
    this.moduleInfos.set(this.packageName, mainModuleInfo);
    this.dependentModuleList.forEach((module: DependentModuleConfig) => {
      if (!module.packageName || !module.modulePath || !module.sourceRoots || !module.entryFile) {
        const logData: LogData = LogDataFactory.newInstance(
          ErrorCode.BUILDSYSTEM_DEPENDENT_MODULE_INFO_NOT_CORRECT_FAIL,
          'Dependent module info from hvigor is not correct.'
        );
        this.logger.printError(logData);
      }
      let moduleInfo: ModuleInfo = {
        isMainModule: false,
        packageName: module.packageName,
        moduleRootPath: module.modulePath,
        moduleType: module.moduleType,
        sourceRoots: module.sourceRoots,
        entryFile: module.entryFile,
        arktsConfigFile: path.resolve(this.cacheDir, module.packageName, ARKTSCONFIG_JSON_FILE),
        compileFileInfos: [],
        dynamicDepModuleInfos: new Map<string, ModuleInfo>(),
        staticDepModuleInfos: new Map<string, ModuleInfo>(),
        declgenV1OutPath: module.declgenV1OutPath,
        declgenBridgeCodePath: module.declgenBridgeCodePath,
        language: module.language,
        declFilesPath: module.declFilesPath,
        dependencies: module.dependencies
      };
      this.moduleInfos.set(module.packageName, moduleInfo);
    });
    this.collectDepModuleInfos();
  }

  private isFileChanged(etsFilePath: string, abcFilePath: string): boolean {
    if (isFileExistSync(abcFilePath)) {
      const etsFileLastModified: number = fs.statSync(etsFilePath).mtimeMs;
      const abcFileLastModified: number = fs.statSync(abcFilePath).mtimeMs;
      if (etsFileLastModified < abcFileLastModified) {
        return false;
      }
    }
    return true;
  }

  private collectCompileFiles(): void {
    this.entryFiles.forEach((file: string) => {
      for (const [packageName, moduleInfo] of this.moduleInfos) {
        if (!file.startsWith(moduleInfo.moduleRootPath)) {
          continue;
        }
        let filePathFromModuleRoot: string = path.relative(moduleInfo.moduleRootPath, file);
        let filePathInCache: string = path.join(this.cacheDir, moduleInfo.packageName, filePathFromModuleRoot);
        let abcFilePath: string = path.resolve(changeFileExtension(filePathInCache, ABC_SUFFIX));
        this.abcFiles.add(abcFilePath);
        // if (!this.isFileChanged(file, abcFilePath)) {
        //   return;
        // }

        let fileInfo: CompileFileInfo = {
          filePath: file,
          dependentFiles: [],
          abcFilePath: abcFilePath,
          arktsConfigFile: moduleInfo.arktsConfigFile,
          packageName: moduleInfo.packageName
        };
        moduleInfo.compileFileInfos.push(fileInfo);
        this.compileFiles.set(file, fileInfo);
        return;
      }
      const logData: LogData = LogDataFactory.newInstance(
        ErrorCode.BUILDSYSTEM_FILE_NOT_BELONG_TO_ANY_MODULE_FAIL,
        'File does not belong to any module in moduleInfos.',
        '',
        file
      );
      this.logger.printError(logData);
    });
  }

  private generateModuleInfos(): void {
    this.collectModuleInfos();
    this.collectCompileFiles();
    console.log(this.moduleInfos);
  }

  public async generateDeclaration(): Promise<void> {
    this.generateModuleInfos();
    this.generateArkTSConfigForModules();

    const compilePromises: Promise<void>[] = [];
    this.compileFiles.forEach((fileInfo: CompileFileInfo, file: string) => {
      compilePromises.push(new Promise<void>((resolve) => {
        this.declgen(fileInfo);
        resolve();
      }));
    });
    await Promise.all(compilePromises);
  }

  public async run(): Promise<void> {
    this.generateModuleInfos();
    this.generateArkTSConfigForModules();

    const compilePromises: Promise<void>[] = [];
    this.compileFiles.forEach((fileInfo: CompileFileInfo, file: string) => {
      compilePromises.push(new Promise<void>((resolve) => {
        this.compile(fileInfo);
        resolve();
      }));
    });
    await Promise.all(compilePromises);

    this.mergeAbcFiles();
  }

  // -- runParallell code begins --
  private terminateAllWorkers(): void {
    Object.values(cluster.workers || {}).forEach(worker => {
      worker?.kill();
    });
  };

  public async runParallell(): Promise<void> {
    this.generateModuleInfos();
    this.generateArkTSConfigForModules();

    if (!cluster.isPrimary) {
      return;
    }

    try {
      this.setupCluster(cluster, {
        clearExitListeners: true,
        execPath: path.resolve(__dirname, 'compile_worker.js'),
      });
      await this.dispatchTasks();
      this.logger.printInfo('All tasks complete, merging...');
      this.mergeAbcFiles();
    } catch (error) {
      this.logger.printError(LogDataFactory.newInstance(
        ErrorCode.BUILDSYSTEM_COMPILE_ABC_FAIL,
        'Compile abc files failed.'
      ));
    } finally {
      this.terminateAllWorkers();
    }
  }

  private async dispatchTasks(): Promise<void> {
    const numCPUs = os.cpus().length;
    const taskQueue = Array.from(this.compileFiles.values());

    const configuredWorkers = this.buildConfig?.maxWorkers;
    const defaultWorkers = DEFAULT_WOKER_NUMS;

    let effectiveWorkers: number;

    if (configuredWorkers) {
      effectiveWorkers = Math.min(configuredWorkers, numCPUs - 1);
    } else {
      effectiveWorkers = Math.min(defaultWorkers, numCPUs - 1);
    }

    const maxWorkers = Math.min(taskQueue.length, effectiveWorkers);

    const chunkSize = Math.ceil(taskQueue.length / maxWorkers);
    const serializableConfig = this.getSerializableConfig();
    const workerExitPromises: Promise<void>[] = [];

    for (let i = 0; i < maxWorkers; i++) {
      const taskChunk = taskQueue.slice(i * chunkSize, (i + 1) * chunkSize);
      const worker = cluster.fork();

      this.setupWorkerMessageHandler(worker);
      worker.send({ taskList: taskChunk, buildConfig: serializableConfig });

      const exitPromise = new Promise<void>((resolve, reject) => {
        worker.on('exit', (status) => status === 0 ? resolve() : reject());
      });

      workerExitPromises.push(exitPromise);
    }

    await Promise.all(workerExitPromises);
  }

  private setupWorkerMessageHandler(worker: Worker): void {
    worker.on('message', (message: {
      success: boolean;
      filePath?: string;
      error?: string;
    }) => {
      if (message.success) {
        return;
      }
      this.logger.printError(LogDataFactory.newInstance(
        ErrorCode.BUILDSYSTEM_COMPILE_ABC_FAIL,
        'Compile abc files failed in worker.',
        message.error || 'Unknown error',
        message.filePath
      ));
    });
  }

  private getSerializableConfig(): Object {
    const ignoreList = [
      'compileFiles',
      'arkts',
      'dependentModuleList',
    ];
    const jsonStr = JSON.stringify(this.buildConfig, (key, value) => {
      if (typeof value === 'bigint') {
        return undefined;
      }
      //remove useless data from buildConfig
      if (ignoreList.includes(key)) {
        return undefined;
      }
      return value;
    });
    return JSON.parse(jsonStr);
  }
  setupCluster(cluster: Cluster, options: SetupClusterOptions): void {
    const {
      clearExitListeners,
      execPath,
      execArgs = [],
    } = options;
  
    if (clearExitListeners) {
      cluster.removeAllListeners('exit');
    }
  
    cluster.setupPrimary({
      exec: execPath,
      execArgv: execArgs,
    });
  }
  // -- runParallell code ends --


  // -- runConcurrent code begins --
  private getFileDependencies(output: string) {
    let depAnalyzerCmd: string[] = [];

    let depAnalyzerPath: string = path.resolve("/mnt/data/huyunhui/openharmony-ArkTS1.2/out/sdk/clang_x64/arkcompiler/ets_frontend/dependency_analyzer");
    depAnalyzerCmd.push(depAnalyzerPath);
    
    let entryFiles: string[] = ["/mnt/data/huyunhui/openharmony-ArkTS1.2/arkcompiler/ets_frontend/ets2panda/driver/build_system/test/demo_hap/entry/b.ets"];
    entryFiles.forEach((file: string) => {
      depAnalyzerCmd.push(file);
    });

    let outputFile: string = output;
    depAnalyzerCmd.push(`--output=${outputFile}`);

    let arktsConfigFile: string = path.resolve(this.moduleInfos.get("entry")?.arktsConfigFile!);
    depAnalyzerCmd.push(`--arktsconfig=${arktsConfigFile}`);

    let depAnalyzerCmdStr: string = depAnalyzerCmd.join(' ');
    if (isMac()) {
      const loadLibrary = 'DYLD_LIBRARY_PATH=' + '"' + process.env.DYLD_LIBRARY_PATH + '"';
      depAnalyzerCmdStr = loadLibrary + ' ' + depAnalyzerCmdStr;
    }
    this.logger.printInfo(depAnalyzerCmdStr);
    ensurePathExists(outputFile);

    try {
      child_process.execSync(depAnalyzerCmdStr).toString();
    } catch (error) {
      if (error instanceof Error) {
        const logData: LogData = LogDataFactory.newInstance(
          ErrorCode.BUILDSYSTEM_LINK_ABC_FAIL,
          'get files dependencies failed.',
          error.message
        );
        this.logger.printError(logData);
      }
    }
  }

  private findCircularDependencies(files: Record<string, string[]>): Map<string, string[]> {
    const visited = new Set<string>();
    const recursionStack = new Set<string>();
    const cycleGroups = new Map<string, string[]>();
  
    function dfs(nodeId: string, path: string[]): void {
      if (recursionStack.has(nodeId)) {
        const cycleStart = path.indexOf(nodeId);
        const cycleIds = path.slice(cycleStart).concat(nodeId);

        const sortedIds = [...new Set(cycleIds)].sort();
        const cycleHash = createHash(sortedIds.join('|'));

        if (!cycleGroups.has(cycleHash)) {
          cycleGroups.set(cycleHash, sortedIds);
        }
        return;
      }
  
      if (visited.has(nodeId)) return;
  
      visited.add(nodeId);
      recursionStack.add(nodeId);
      path.push(nodeId);
  
      const dependencies = files[nodeId] || [];
      console.log("---------", dependencies);
      for (const depId of dependencies) {
        dfs(depId, [...path]);
      }
  
      recursionStack.delete(nodeId);
    }

    Object.entries(files).forEach(([key, value]) => {
      if (!visited.has(key)) {
        dfs(key, []);
      }
    });

    return cycleGroups;
  }

  private getJobDependencies(fileDeps: string[], cycleFiles: Map<string, string>): Set<string> {
    let depJobList: Set<string> = new Set<string>();
    fileDeps.forEach((file) => {
      if (!cycleFiles.has(file)) {
        depJobList.add('0' + file);
      } else {
        depJobList.add(cycleFiles.get(file)!);
      }
    });

    return depJobList;
  }

  private getJobDependants(fileDeps: string[], cycleFiles: Map<string, string>): Set<string> {
    let depJobList: Set<string> = new Set<string>();
    fileDeps.forEach((file) => {
      depJobList.add('1' + file);
      if (cycleFiles.has(file)) {
        depJobList.add(cycleFiles.get(file)!);
      }
    });

    return depJobList;
  }

  private collectCompileJobs(jobs: Record<string, Job>): void {
    let fileDepsInfoJson: string = path.resolve(this.cacheDir, "file_dependencies.json");
    this.getFileDependencies(fileDepsInfoJson);
    const data = fs.readFileSync(fileDepsInfoJson, 'utf-8');
    let fileDepsInfo: FileDepsInfo = JSON.parse(data) as FileDepsInfo;

    Object.keys(fileDepsInfo.dependants).forEach((file) => {
      if (!(file in fileDepsInfo.dependencies)) {
        fileDepsInfo.dependencies[file] = [];
      }
    });

    console.log("fileDepsInfo: ", fileDepsInfo);
    
    let cycleGroups = this.findCircularDependencies(fileDepsInfo.dependencies);
    console.log("cycle dependents: ", cycleGroups);

    let cycleFiles: Map<string, string> = new Map<string, string>();
    cycleGroups.forEach((value: string[], key: string) => {
      value.forEach((file) => {
        cycleFiles.set(file, key);
      });
    });

    Object.entries(fileDepsInfo.dependencies).forEach(([key, value]) => {
      
      let dependencies = this.getJobDependencies(value, cycleFiles);

      if (!key.endsWith(DECL_ETS_SUFFIX)) {
        let abcJobId: string = '1' + key;
        jobs[abcJobId] = {
          id: abcJobId,
          isDeclFile: false,
          isInCycle: cycleFiles.has(key),
          isAbcJob: true,
          fileList: [key],
          dependencies: Array.from(dependencies),  // 依赖external program
          dependants: []
        };
      }

      let externalProgramJobId = cycleFiles.has(key) ? cycleFiles.get(key)! : '0' + key;
      let fileList: string[] = cycleFiles.has(key) ? cycleGroups.get(cycleFiles.get(key)!)! : [key];
      if (dependencies.has(externalProgramJobId)) {
        dependencies.delete(externalProgramJobId);
      }
      jobs[externalProgramJobId] = {
        id: externalProgramJobId,
        fileList: fileList,
        isDeclFile: key.endsWith(DECL_ETS_SUFFIX),
        isInCycle: cycleFiles.has(key),
        isAbcJob: false,
        dependencies: Array.from(dependencies),  // 依赖external program
        dependants: []
      };
    });


    Object.entries(fileDepsInfo.dependants).forEach(([key, value]) => {
      let abcJobId: string = '1' + key;
      let externalProgramJobId = cycleFiles.has(key) ? cycleFiles.get(key)! : '0' + key;
      let dependants = this.getJobDependants(value, cycleFiles);
      

      if (dependants.has(externalProgramJobId)) {
        dependants.delete(externalProgramJobId);
      }
      // jobs[abcJobId].dependants = Array.from(dependants);
      jobs[externalProgramJobId].dependants.push(...Array.from(dependants));
    });

    console.log("-------- jobs: ", jobs);

  }

  private addJobToQueues(job: Job, queues: Queues) {
    if (queues.externalProgramQueue.some(j => j.id === job.id) ||
      queues.abcQueue.some(j => j.id === job.id)) {
      return;
    }

    if (!job.isAbcJob) {
      console.log("addJobToQueues: adding program job: ", job)
      queues.externalProgramQueue.push(job);
    } else {
      console.log("addJobToQueues: adding abc job: ", job)
      queues.abcQueue.push(job);
    }
  }

  private initCompileQueues(jobs: Record<string, Job>, queues: Queues): void {
    this.collectCompileJobs(jobs);
    Object.values(jobs).forEach(job => {
      if (job.dependencies.length === 0) {
        this.addJobToQueues(job, queues);
      }
    });
  }

  private checkAllTasksDone(jobs: Record<string, Job>, queues: Queues, processingJobs: Set<string>,
    workers: ThreadWorker[], config: number, globalContext: number): void {
    const allJobs = Object.values(jobs);
    const allDone = allJobs.every(job => 
      !queues.externalProgramQueue.some(j => j.id === job.id) &&
      !queues.abcQueue.some(j => j.id === job.id) &&
      !processingJobs.has(job.id)
    );

    if (allDone) {
      console.log("All tasks completed. Exiting...");
      workers.forEach(worker => worker.postMessage({ type: 'EXIT' }));
      // setTimeout(() => process.exit(0), 100);
      this.processAfterCompile(config, globalContext);
    }
  }

  private processAfterCompile(config: number, globalContext: number): void {

    if (this.hasCleanWorker) {
      return;
    }
    this.hasCleanWorker = true;
    let arktsGlobal = this.buildConfig.arktsGlobal;
    let arkts = this.buildConfig.arkts;

    arktsGlobal.es2panda._DestroyGlobalContext(globalContext);
    arkts.destroyConfig(config);
    arktsGlobal.es2panda._MemFinalize();

    this.mergeAbcFiles();
  }

  private invokeWorkers(jobs: Record<string, Job>, queues: Queues, processingJobs: Set<string>, workers: ThreadWorker[]) {
    const numWorkers = 1;

    let arkts = this.buildConfig.arkts;

    let fileInfo = this.compileFiles.values().next().value!;
    let ets2pandaCmd: string[] = [
      '_',
      '--extension',
      'ets',
      '--arktsconfig',
      fileInfo.arktsConfigFile,
      '--output',
      fileInfo.abcFilePath,
    ];

    if (this.isDebug) {
      ets2pandaCmd.push('--debug-info');
    }
    ets2pandaCmd.push(fileInfo.filePath);
    console.log("invokeWorkers 1")

    arkts.MemInitialize();
    console.log("invokeWorkers 2")


    let config = arkts.Config.create(ets2pandaCmd).peer;

    console.log("invokeWorkers 3")

    let files: string[] = [...this.compileFiles.keys()];
    console.log(files);
    let globalContextPtr = arkts.CreateGlobalContext(config, files, files.length);

    for (let i = 0; i < numWorkers; i++) {
      const worker = new ThreadWorker(
        path.resolve(__dirname, 'compile_thread_worker.js'), { workerData: { workerId: i } });

      const serializableConfig = this.getSerializableConfig();

      worker.on('message', (msg) => {
        if (msg.type === 'REQUEST_TASK') {
          let job: Job | undefined;
          let jobInfo: JobInfo | undefined;
          if (queues.externalProgramQueue.length > 0) {
            job = queues.externalProgramQueue.shift()!;
            jobInfo = {
              id: job.id,
              isCompileAbc: false
            };
          } else if (queues.abcQueue.length > 0) {
            job = queues.abcQueue.shift()!;
            jobInfo = {
              id: job.id,
              isCompileAbc: true
            };
          }

          if (job) {
            processingJobs.add(job.id);
            // jobInfo!.compileFileInfo = this.compileFiles.get(job.id);
            jobInfo!.compileFileInfo = this.compileFiles.get(job.fileList[0]);
            jobInfo!.buildConfig = serializableConfig;
            jobInfo!.globalContextPtr = globalContextPtr;

            worker.postMessage({ type: 'ASSIGN_TASK', jobInfo });
          } else {
            worker.postMessage({ type: 'NO_TASK' });
          }
          this.checkAllTasksDone(jobs, queues, processingJobs, workers, config, globalContextPtr);
        } else if (msg.type === 'TASK_DONE') {
          const jobId = msg.jobId;
          processingJobs.delete(jobId);

          const completedJob = jobs[jobId];
          completedJob.dependants.forEach(depJobId => {
            const depJob = jobs[depJobId];
            const depIndex = depJob.dependencies.indexOf(jobId);
            if (depIndex !== -1) {
              depJob.dependencies.splice(depIndex, 1);
                if (depJob.dependencies.length === 0) {
                  this.addJobToQueues(depJob, queues);
                }
            }
          });
          this.checkAllTasksDone(jobs, queues, processingJobs, workers, config, globalContextPtr);
        }
        });

      workers.push(worker);
    }
  }

  public runConcunrent(): void{
    this.generateModuleInfos();
    this.generateArkTSConfigForModules();

    const jobs: Record<string, Job> = {};
    const queues: Queues = {
      externalProgramQueue: [],
      abcQueue: [],
    };
    this.initCompileQueues(jobs, queues);

    const processingJobs = new Set<string>();
    const workers: ThreadWorker[] = [];
    this.invokeWorkers(jobs, queues, processingJobs, workers);
  }
}

interface Job {
  id: string;
  isDeclFile: boolean;
  isInCycle?: boolean;
  fileList: string[];
  dependencies: string[];
  dependants: string[];
  isAbcJob: boolean;
}

interface Queues {
  externalProgramQueue: Job[];
  abcQueue: Job[];
}

interface JobInfo {
  id: string;
  isCompileAbc: boolean;  // change to enum
  compileFileInfo?: CompileFileInfo;
  buildConfig?: Object;
  globalContextPtr?: number;
}

interface FileDepsInfo {
  dependencies: Record<string, string[]>;
  dependants: Record<string, string[]>;
}


function createHash(str: string): string {
  const hash = crypto.createHash('sha256');
  hash.update(str);
  return hash.digest('hex');
}

  // -- runConcurrent code ends --

