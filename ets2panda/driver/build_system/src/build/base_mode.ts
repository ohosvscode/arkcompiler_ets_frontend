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

import { arkts, arktsGlobal } from 'libarkts/arkoala-arkts/libarkts/build/src/es2panda';

import {
  ABC_SUFFIX,
  ARKTSCONFIG_JSON_FILE,
  DETS_SUFFIX,
  ETS_SUFFIX,
  LINKER_INPUT_FILE,
  MERGED_ABC_FILE,
} from '../pre_define';
import {
  changeFileExtension,
  ensurePathExists
} from '../utils';
import { BuildConfigType } from '../init/process_build_config';
import {
  PluginDriver,
  PluginHook
} from '../plugins/plugins_driver';

interface ArkTSConfigObject {
  compilerOptions: {
    package: string,
    baseUrl: string,
    paths: Record<string, string[]>;
  }
};

interface CompileFileInfo {
  filePath: string,
  dependentFiles: string[],
  abcFilePath: string,
  arktsConfigFile: string,
  moduleInfo: ModuleInfo,
};

interface ModuleInfo {
  isMainModule: boolean,
  packageName: string,
  moduleRootPath: string,
  moduleType: string,
  sourceRoots: string[],
  entryFile: string,
  arktsConfigFile: string,
  declgenStaticDeclEtsOutPath: string | undefined,
  declgenDtsOutPath: string | undefined,
  declgenTsOutPath: string | undefined,
  compileFileInfos: CompileFileInfo[]
}

interface DependentModule {
  packageName: string,
  moduleName: string,
  moduleType: string,
  modulePath: string,
  sourceRoots: string[],
  entryFile: string,
  declgenDtsOutPath: string | undefined,
  declgenTsOutPath: string | undefined,
}

/*
 * Base class for build mode
 * 
 * run() -> genereate 2.0 declaration files + compile 2.0 code
 * generateDeclaration() -> generate 1.0 declaration files & 1.0 glue code for interop
 * 
 * FUTURE: split run and generateDeclaration into 2 different subclasses
 */
export abstract class BaseMode {
  buildConfig: Record<string, BuildConfigType>;
  entryFiles: Set<string>;
  outputDir: string;
  cacheDir: string;
  pandaSdkPath: string;
  buildSdkPath: string;
  packageName: string;
  moduleType: string;
  sourceRoots: string[];
  moduleRootPath: string;
  dependentModuleList: DependentModule[];
  enableDeclgenEts2Ts: boolean;
  declgenStaticDeclEtsOutPath: string | undefined;
  moduleInfos: Map<string, ModuleInfo>;
  mergedAbcFile: string;
  abcLinkerCmd: string[];

  constructor(buildConfig: Record<string, BuildConfigType>) {
    this.buildConfig = buildConfig;
    this.entryFiles = new Set<string>(buildConfig.compileFiles as string[]);
    this.outputDir = buildConfig.loaderOutPath as string;
    this.cacheDir = buildConfig.cachePath as string;
    this.pandaSdkPath = buildConfig.pandaSdkPath as string;
    this.buildSdkPath = buildConfig.buildSdkPath as string;
    this.packageName = buildConfig.packageName as string;
    this.moduleType = buildConfig.moduleType as string;
    this.sourceRoots = buildConfig.sourceRoots as string[];
    this.moduleRootPath = buildConfig.moduleRootPath as string;
    this.dependentModuleList = buildConfig.dependentModuleList as DependentModule[];

    this.enableDeclgenEts2Ts = buildConfig.enableDeclgenEts2Ts as boolean;
    this.declgenStaticDeclEtsOutPath = buildConfig.declgenStaticDeclEtsOutPath? buildConfig.declgenStaticDeclEtsOutPath as string : undefined;

    this.moduleInfos = new Map<string, ModuleInfo>();
    this.mergedAbcFile = path.resolve(this.outputDir, MERGED_ABC_FILE);
    this.abcLinkerCmd = ['"' + this.buildConfig.abcLinkerPath + '"'];
  }

  public declgenForInterop(fileInfo: CompileFileInfo): void {
    const source = fs.readFileSync(fileInfo.filePath, 'utf8');
    if (
      fileInfo.moduleInfo.declgenDtsOutPath &&
      fileInfo.moduleInfo.declgenTsOutPath &&
      (fileInfo.moduleInfo.moduleType === 'har' || fileInfo.moduleInfo.moduleType ==='shared')
    ) {
      let filePathFromModuleRoot: string = path.relative(fileInfo.moduleInfo.moduleRootPath, fileInfo.filePath);
      let dtsOutputPath: string = changeFileExtension(
        path.join(fileInfo.moduleInfo.declgenDtsOutPath, fileInfo.moduleInfo.packageName, filePathFromModuleRoot),
        DETS_SUFFIX
      );
      let tsOutputPath: string = changeFileExtension(
        path.join(fileInfo.moduleInfo.declgenTsOutPath, fileInfo.moduleInfo.packageName, filePathFromModuleRoot),
        ETS_SUFFIX
      );
      ensurePathExists(dtsOutputPath);
      ensurePathExists(tsOutputPath);
      arktsGlobal.config = arkts.createConfig([
          '_',
          '--extension',
          'sts',
          '--arktsconfig',
          fileInfo.arktsConfigFile,
          fileInfo.filePath
      ]);
      arktsGlobal.context = arkts.createContextFromString(arktsGlobal.config, source, fileInfo.filePath);
      arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_CHECKED);
      arkts.generateTsDeclarationsFromContext(
        arktsGlobal.context,
        dtsOutputPath,
        "",
        tsOutputPath,
        false
      ); // Generate 1.0 declaration files & 1.0 glue code
      arkts.destroyConfig(arktsGlobal.config);
      console.log("declaration files generated");
    } else if (fileInfo.moduleInfo.declgenDtsOutPath || fileInfo.moduleInfo.declgenTsOutPath) {
      throw new Error('declgenDtsOutPath and declgenTsOutPath must be defined together');
    }
  }

  public compile(fileInfo: CompileFileInfo): void {
    ensurePathExists(fileInfo.abcFilePath);

    let ets2pandaCmd: string[] = [
      '_',
      '--extension',
      'sts',
      '--arktsconfig',
      fileInfo.arktsConfigFile,
      '--output',
      fileInfo.abcFilePath,
    ];

    ets2pandaCmd.push(fileInfo.filePath);
    console.log("ets2pandaCmd: ", ets2pandaCmd);
    try {
      arktsGlobal.config = arkts.createConfig(ets2pandaCmd);
      const source = fs.readFileSync(fileInfo.filePath).toString();
      arktsGlobal.context = arkts.createContextFromString(arktsGlobal.config, source, fileInfo.filePath);

      arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_PARSED);
      console.log('parsed');
      PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);

      arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_CHECKED);
      if (
        fileInfo.moduleInfo.declgenStaticDeclEtsOutPath &&
        fileInfo.moduleInfo.isMainModule &&
        (fileInfo.moduleInfo.moduleType === 'har' || fileInfo.moduleInfo.moduleType ==='shared')
      ) {
        let filePathFromModuleRoot: string = path.relative(fileInfo.moduleInfo.moduleRootPath, fileInfo.filePath);
        let staticDeclEtsOutputPath = changeFileExtension(
          path.join(fileInfo.moduleInfo.declgenStaticDeclEtsOutPath, fileInfo.moduleInfo.packageName, filePathFromModuleRoot),
          ETS_SUFFIX
        );
        ensurePathExists(staticDeclEtsOutputPath);
        arkts.generateTsDeclarationsFromContext(
          arktsGlobal.context,
          "",
          staticDeclEtsOutputPath,
          "",
          false
        ); // Generate 2.0 declaration files
      }
      PluginDriver.getInstance().runPluginHook(PluginHook.CHECKED);

      arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_BIN_GENERATED);
      console.log('bin generated');
    } catch (error) {
      if (error instanceof Error) {
        console.error(`compile abc files failed. Error: ${error.message}`);
      }
    } finally {
      PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN);
      arkts.destroyConfig(arktsGlobal.config);
    }
  }

  public mergeAbcFiles(): void {
    let linkerInputFile: string = path.join(this.cacheDir, LINKER_INPUT_FILE);
    let linkerInputContent: string = '';
    this.moduleInfos.forEach((moduleInfo) => {
      moduleInfo.compileFileInfos.forEach((fileInfo) => {
        linkerInputContent += fileInfo.abcFilePath + os.EOL;
      });
    });
    fs.writeFileSync(linkerInputFile, linkerInputContent);

    this.abcLinkerCmd.push('--output');
    this.abcLinkerCmd.push('"' + this.mergedAbcFile + '"');
    this.abcLinkerCmd.push('--');
    this.abcLinkerCmd.push('@' + '"' + linkerInputFile + '"');

    let abcLinkerCmdStr: string = this.abcLinkerCmd.join(' ');
    console.log(abcLinkerCmdStr);

    ensurePathExists(this.mergedAbcFile);
    try {
      child_process.execSync(abcLinkerCmdStr).toString();
    } catch(error) {
      if (error instanceof Error) {
        console.error(`Link abc files failed. Error: ${error.message}`);
      }
    }
  }

  private writeArkTSConfigFile(packageName: string, moduleRootPath: string, sourceRoots: string[],
    arktsConfigFile: string, pathSection: Record<string, string[]>): void {
    if (!this.sourceRoots || this.sourceRoots.length == 0) {
      console.error("ERROR: SourceRoots not set from hvigor"); // Replace with hivgor throw to stop build process
      return;
    }
    let baseUrl: string = path.resolve(moduleRootPath, sourceRoots[0]);
    pathSection[packageName] = [baseUrl];
    let arktsConfig: ArkTSConfigObject = {
      compilerOptions: {
        package: packageName,
        baseUrl: baseUrl,
        paths: pathSection
      }
    };

    ensurePathExists(arktsConfigFile);
    fs.writeFileSync(arktsConfigFile, JSON.stringify(arktsConfig, null, 2), 'utf-8');
    let moduleInfo: ModuleInfo | undefined = this.moduleInfos.get(moduleRootPath);
    moduleInfo ? (moduleInfo.arktsConfigFile = arktsConfigFile) :
      console.error(`ERROR: Unrecognized ModuleRootPath: ${moduleRootPath}`);
  }

  private generateArkTSConfigForModules(): void {
    let pathSection: Record<string, string[]> = {};
    let es2pandLibPath: string = path.resolve(this.pandaSdkPath, 'ets');
    let systemSdkPath: string = path.resolve(this.buildSdkPath, 'local', 'sdk');
    pathSection['std'] = [path.resolve(es2pandLibPath, 'stdlib', 'std')];
    pathSection['escompat'] = [path.resolve(es2pandLibPath, 'stdlib', 'escompat')];
    // TODO: read all sdk path from a config file (400+)
    pathSection['@ohos.hilog'] = [path.resolve(systemSdkPath, '@ohos.hilog')];

    this.moduleInfos.forEach((moduleInfo: ModuleInfo, moduleRootPath: string) => {
      pathSection[moduleInfo.packageName] = [
        path.resolve(moduleRootPath),
        path.resolve(moduleRootPath, moduleInfo.sourceRoots[0])
      ]
    });

    this.moduleInfos.forEach((moduleInfo: ModuleInfo, moduleRootPath: string)=> {
      this.writeArkTSConfigFile(moduleInfo.packageName, moduleRootPath, moduleInfo.sourceRoots,
        moduleInfo.arktsConfigFile, pathSection);
    });
  }

  private collectModuleInfos(): void {
    let mainModuleInfo: ModuleInfo = {
      isMainModule: true,
      packageName: this.packageName,
      moduleRootPath: this.moduleRootPath,
      moduleType: this.moduleType,
      sourceRoots: this.sourceRoots,
      entryFile: '',
      arktsConfigFile: path.join(this.cacheDir, this.packageName, ARKTSCONFIG_JSON_FILE),
      declgenStaticDeclEtsOutPath: this.declgenStaticDeclEtsOutPath,
      declgenDtsOutPath: undefined,
      declgenTsOutPath: undefined,
      compileFileInfos: []
    }
    this.moduleInfos.set(this.moduleRootPath, mainModuleInfo);
    this.dependentModuleList.forEach((module: DependentModule) => {
      if (!module.packageName || !module.modulePath || !module.sourceRoots || !module.entryFile) {
        console.error("ERROR: dependent module info from hvigor is not correct");
      }
      let moduleInfo: ModuleInfo = {
        isMainModule: false,
        packageName: module.packageName,
        moduleRootPath: module.modulePath,
        moduleType: module.moduleType,
        sourceRoots: module.sourceRoots,
        entryFile: module.entryFile,
        arktsConfigFile: path.join(this.cacheDir, module.packageName, ARKTSCONFIG_JSON_FILE),
        declgenStaticDeclEtsOutPath: undefined,
        declgenDtsOutPath: module.declgenDtsOutPath ? module.declgenDtsOutPath : undefined,
        declgenTsOutPath: module.declgenTsOutPath? module.declgenTsOutPath : undefined,
        compileFileInfos: []
      }
      this.moduleInfos.set(module.modulePath, moduleInfo);
    });
  }

  private collectEntryFiles(): void {
    this.entryFiles.forEach((file: string) => {
      for (const [modulePath, moduleInfo] of this.moduleInfos) {
        if (file.startsWith(modulePath)) {
          let filePathFromModuleRoot: string = path.relative(modulePath, file);
          let filePathInCache: string = path.join(this.cacheDir, moduleInfo.packageName, filePathFromModuleRoot);
          let abcFilePath: string = path.resolve(changeFileExtension(filePathInCache, ABC_SUFFIX));

          let compileFileInfo: CompileFileInfo = {
            filePath: file,
            dependentFiles: [],
            abcFilePath: abcFilePath,
            arktsConfigFile: moduleInfo.arktsConfigFile,
            moduleInfo: moduleInfo,
          };
          moduleInfo.compileFileInfos.push(compileFileInfo);
          return;
        }
      }
      console.error(`ERROR: File "${file}" does not belong to any module in moduleInfos.`);
    });
  }

  private generateModuleInfos(): void {
    if (!this.packageName || !this.moduleRootPath || !this.sourceRoots) {
      console.error("ERROR: main module info from hvigor is not correct");
    }

    this.collectModuleInfos();

    this.collectEntryFiles();
  }

  /*
   * generate 1.0 declaration files & 1.0 glue code for interop
   *
   * @param {void}
   * @return {void}
   * */
  public async generateDeclaration(): Promise<void> {
    this.generateModuleInfos();
    this.generateArkTSConfigForModules();
    console.log("generateDeclaration");
    const declgenPromises: Promise<void>[] = [];
    this.moduleInfos.forEach((moduleInfo) => {
      moduleInfo.compileFileInfos.forEach((fileInfo) => {
        declgenPromises.push(new Promise<void>((resolve) => {
          this.declgenForInterop(fileInfo);
          resolve();
        }));
      });
    });
    await Promise.all(declgenPromises);
  }

  /*
   * generate 2.0 declaration files + compile 2.0 code
   *
   * @param {void}
   * @return {Promise<void>}
   * */
  public async run(): Promise<void> {
    this.generateModuleInfos();
    this.generateArkTSConfigForModules();

    const compilePromises: Promise<void>[] = [];
    this.moduleInfos.forEach((moduleInfo) => {
      moduleInfo.compileFileInfos.forEach((fileInfo) => {
        compilePromises.push(new Promise<void>((resolve) => {
          this.compile(fileInfo);
          resolve();
        }));
      });
    });
    await Promise.all(compilePromises);

    this.mergeAbcFiles();
  }
}