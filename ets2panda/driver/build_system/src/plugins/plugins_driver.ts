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

import {
  Logger,
  LogData,
  LogDataFactory
} from '../logger';
import { ApiCheckConfig, BuildConfig, ConfigPermission, SdkConfig, SyscapConfig } from '../types';
import { ErrorCode } from '../error_code';
import { FileManager } from './FileManager';
import { initKoalaPlugins } from '../init/init_koala_modules';
import { MESSAGE_CONFIG_COLOR_RED, MESSAGE_CONFIG_COLOR_RESET, RUNTIME_OS_OH, STAGE_COMPILE_MODE } from '../pre_define';
import fs from 'fs';
import path from 'path'

export enum PluginHook {
  NEW = 'afterNew',
  PARSED = 'parsed',
  SCOPE_INITED = 'scopeInited',
  CHECKED = 'checked',
  LOWERED = 'lowered',
  ASM_GENERATED = 'asmGenerated',
  BIN_GENERATED = 'binGenerated',
  CLEAN = 'clean',
};

type PluginHandlerFunction = () => void;

type PluginHandlerObject = {
  order: 'pre' | 'post' | undefined
  handler: PluginHandlerFunction
};

type PluginHandler = PluginHandlerFunction | PluginHandlerObject;

interface Plugins {
  name: string,
  afterNew?: PluginHandler,
  parsed?: PluginHandler,
  scopeInited?: PluginHandler,
  checked?: PluginHandler,
  lowered?: PluginHandler,
  asmGenerated?: PluginHandler,
  binGenerated?: PluginHandler,
  clean?: PluginHandler,
}

type PluginExecutor = {
  name: string
  handler: PluginHandler
};

type PluginInitFunction = () => Plugins;

type RawPlugins = {
  name: string,
  init: PluginInitFunction | undefined
};

class PluginContext {
  private ast: object | undefined;
  private program: object | undefined;
  private projectConfig: object | undefined;
  private fileManager: FileManager | undefined;
  private contextPtr: number | undefined;
  private apiCheckConfig: BuildConfig | undefined;

  constructor() {
    this.ast = undefined;
    this.program = undefined;
    this.projectConfig = undefined;
    this.fileManager = undefined;
    this.contextPtr = undefined;
    this.apiCheckConfig = undefined;
  }

  public setArkTSAst(ast: object): void {
    this.ast = ast;
  }

  public getArkTSAst(): object | undefined {
    return this.ast;
  }

  public setArkTSProgram(program: object): void {
    this.program = program;
  }

  public getArkTSProgram(): object | undefined {
    return this.program;
  }

  public setProjectConfig(projectConfig: object): void {
    this.projectConfig = projectConfig;
  }

  public getProjectConfig(): object | undefined {
    return this.projectConfig;
  }

  public setFileManager(projectConfig: BuildConfig): void {
    if (!this.fileManager) {
      FileManager.init(projectConfig);
      this.fileManager = FileManager.getInstance();
    }
  }

  public getFileManager(): FileManager | undefined{
    return this.fileManager;
  }

  public setContextPtr(ptr: number): void {
    this.contextPtr = ptr;
  }

  public getContextPtr(): number | undefined {
      return this.contextPtr;
  }

  public setApiCheckConfig(apiCheckConfig: BuildConfig): void {
    this.apiCheckConfig = {
      ...this.initApiCheckConfig(),
      ...apiCheckConfig
    };
    this.readPermissions();
    this.readCardPageSet();
    this.readSystemModules();
    this.readSyscapInfo();
    this.projectConfig = {
      ...this.projectConfig,
      ...this.apiCheckConfig
    };
  }

  private initApiCheckConfig(): ApiCheckConfig {
    return {
      aceModuleJsonPath: '',
      sdkConfigPaths: '',
      compileMode: '',
      permissions: {
        requestPermissions: [],
        definePermissions: []
      },
      projectPath: '',
      aceProfilePath: '',
      cardPageSet: [],
      systemModules: [],
      allModulesPaths: [],
      sdkConfigs: [],
      externalSdkPaths: [],
      sdkConfigPrefix: '',
      deviceTypes: [],
      deviceTypesMessage: '',
      runtimeOS: '',
      syscapIntersectionSet: new Set([]),
      syscapUnionSet: new Set([]),
      permissionsArray: []
    };
  }

  private readPermissions(): void {
    if (!this.apiCheckConfig) {
      return;
    }
    const permissions: ConfigPermission = this.apiCheckConfig.permissions;
    const requestPermissions = permissions.requestPermissions
      ? this.getPermissionFromConfig(permissions.requestPermissions)
      : [];

    const definePermissions = permissions.definePermissions
      ? this.getPermissionFromConfig(permissions.definePermissions)
      : [];

    this.apiCheckConfig.permissionsArray = [
      ...requestPermissions,
      ...definePermissions
    ];
  }

  private getPermissionFromConfig(array: Array<{ name: string }>): string[] {
    return array.map((item: { name: string }) => {
      return String(item.name);
    });
  }

  private readCardPageSet(): void {
    if (!this.apiCheckConfig) {
      return;
    }
    if (this.apiCheckConfig.aceModuleJsonPath && fs.existsSync(this.apiCheckConfig.aceModuleJsonPath)) {
      this.apiCheckConfig.compileMode = STAGE_COMPILE_MODE;
      const moduleJson: any = JSON.parse(fs.readFileSync(this.apiCheckConfig.aceModuleJsonPath).toString());
      const extensionAbilities: any = moduleJson?.module?.extensionAbilities;
      if (extensionAbilities && extensionAbilities.length > 0) {
        this.setCardPages(extensionAbilities);
      }
    }
  }

  private setCardPages(extensionAbilities: any): void {
    if (extensionAbilities && extensionAbilities.length > 0) {
      extensionAbilities.forEach((extensionAbility: any) => {
        if (extensionAbility.type === 'form' && extensionAbility.metadata) {
          extensionAbility.metadata.forEach((metadata: any) => {
            if (metadata.resource) {
              this.readCardResource(metadata.resource);
            }
          });
        }
      });
    }
  }

  private readCardResource(resource: string): void {
    if (!this.apiCheckConfig) {
      return;
    }
    const cardJsonFileName: string = `${resource.replace(/\$profile\:/, '')}.json`;
    const modulePagePath: string = path.resolve(this.apiCheckConfig.aceProfilePath, cardJsonFileName);
    if (fs.existsSync(modulePagePath)) {
      const cardConfig: any = JSON.parse(fs.readFileSync(modulePagePath, 'utf-8'));
      if (cardConfig.forms) {
        cardConfig.forms.forEach((form: any) => {
          this.readCardForm(form);
        });
      }
    }
  }

  private readCardForm(form: any): void {
    if (!this.apiCheckConfig) {
      return;
    }
    if ((form.type && form.type === 'eTS') || (form.uiSyntax && form.uiSyntax === 'arkts')) {
      const cardPath = path.resolve(this.apiCheckConfig.projectPath, '..', form.src);
      if (cardPath && fs.existsSync(cardPath) && !this.apiCheckConfig.cardPageSet.includes(cardPath)) {
        this.apiCheckConfig.cardPageSet.push(cardPath);
      }
    }
  }

  private readSystemModules(): void {
    if (!this.apiCheckConfig) {
      return;
    }
    const apiDirPath = path.resolve(this.apiCheckConfig.buildSdkPath, './api');
    const arktsDirPath = path.resolve(this.apiCheckConfig.buildSdkPath, './arkts');
    const kitsDirPath = path.resolve(this.apiCheckConfig.buildSdkPath, './kits');
    const systemModulePathArray = [apiDirPath, arktsDirPath, kitsDirPath];

    systemModulePathArray.forEach(systemModulesPath => {
      if (fs.existsSync(systemModulesPath) && this.apiCheckConfig) {
        const modulePaths: string[] = [];
        this.readFile(systemModulesPath, modulePaths);
        this.apiCheckConfig.systemModules.push(...fs.readdirSync(systemModulesPath));
        modulePaths.filter(filePath => {
          const dirName = path.dirname(filePath);
          return !(dirName === apiDirPath || dirName === arktsDirPath || dirName === kitsDirPath);
        }).map((filePath: string) => {
          return filePath
            .replace(apiDirPath, '')
            .replace(arktsDirPath, '')
            .replace(kitsDirPath, '')
            .replace(/(^\\)|(.d.e?ts$)/g, '')
            .replace(/\\/g, '/');
        });
        this.apiCheckConfig.allModulesPaths.push(...modulePaths);
      }
    });
    const defaultSdkConfigs: SdkConfig[] = [
      {
        'apiPath': systemModulePathArray,
        'prefix': '@ohos'
      }, {
        'apiPath': systemModulePathArray,
        'prefix': '@system'
      }, {
        'apiPath': systemModulePathArray,
        'prefix': '@arkts'
      }
    ];
    const externalApiPathStr = this.apiCheckConfig.sdkConfigPaths || '';
    const externalApiPaths = externalApiPathStr.split(path.delimiter);
    this.apiCheckConfig.externalSdkPaths = [...externalApiPaths];
    const extendSdkConfigs: SdkConfig[] = [];
    this.collectExternalModules(externalApiPaths, extendSdkConfigs);
    this.apiCheckConfig.sdkConfigs = [...defaultSdkConfigs, ...extendSdkConfigs];
  }

  private collectExternalModules(sdkPaths: string[], extendSdkConfigs: SdkConfig[]): void {
    if (!this.apiCheckConfig) {
      return;
    }
    for (let i = 0; i < sdkPaths.length; i++) {
      const sdkPath = sdkPaths[i];
      const sdkConfigPath = path.resolve(sdkPath, 'sdkConfig.json');
      if (!fs.existsSync(sdkConfigPath)) {
        continue;
      }
      const sdkConfig: SdkConfig = JSON.parse(fs.readFileSync(sdkConfigPath, 'utf-8'));
      if (!sdkConfig.apiPath) {
        continue;
      }
      let externalApiPathArray: string[] = [];
      if (Array.isArray(sdkConfig.apiPath)) {
        externalApiPathArray = sdkConfig.apiPath;
      } else {
        externalApiPathArray.push(sdkConfig.apiPath);
      }
      const resolveApiPathArray: string[] = [];
      externalApiPathArray.forEach((element: string) => {
        const resolvePath: string = path.resolve(sdkPath, element);
        resolveApiPathArray.push(resolvePath);
        if (fs.existsSync(resolvePath) && this.apiCheckConfig) {
          const extrenalModulePaths: string[] = [];
          this.apiCheckConfig.systemModules.push(...fs.readdirSync(resolvePath));
          this.readFile(resolvePath, extrenalModulePaths);
          this.apiCheckConfig.allModulesPaths.push(...extrenalModulePaths);
        }
      });
      this.apiCheckConfig.sdkConfigPrefix += `|${sdkConfig.prefix.replace(/^@/, '')}`;
      sdkConfig.apiPath = resolveApiPathArray;
      extendSdkConfigs.push(sdkConfig);
    }
  }

  private readFile(dir: string, utFiles: string[]): void {
    try {
      const files: string[] = fs.readdirSync(dir);
      files.forEach((element) => {
        const filePath: string = path.join(dir, element);
        const status: fs.Stats = fs.statSync(filePath);
        if (status.isDirectory()) {
          this.readFile(filePath, utFiles);
        } else {
          utFiles.push(filePath);
        }
      });
    } catch (e) {
      console.error(MESSAGE_CONFIG_COLOR_RED, 'ArkTS ERROR: ' + e, MESSAGE_CONFIG_COLOR_RESET);
    }
  }

  private readSyscapInfo(): void {
    if (!this.apiCheckConfig) {
      return;
    }
    this.apiCheckConfig.deviceTypesMessage = this.apiCheckConfig.deviceTypes.join(',');
    const deviceDir: string = path.resolve(__dirname, '../../../../../api/device-define/');
    const deviceInfoMap: Map<string, string[]> = new Map();
    const syscaps: Array<string[]> = [];
    let allSyscaps: string[] = [];
    this.apiCheckConfig.deviceTypes.forEach((deviceType: string) => {
      this.collectOhSyscapInfos(deviceType, deviceDir, deviceInfoMap);
    });
    if (this.apiCheckConfig.runtimeOS !== RUNTIME_OS_OH) {
      this.collectExternalSyscapInfos(this.apiCheckConfig.externalSdkPaths, this.apiCheckConfig.deviceTypes,
        deviceInfoMap);
    }
    deviceInfoMap.forEach((value: string[]) => {
      syscaps.push(value);
      allSyscaps = allSyscaps.concat(value);
    });
    const intersectNoRepeatTwice = (arrs: Array<string[]>) => {
      return arrs.reduce(function (prev: string[], cur: string[]) {
        return Array.from(new Set(cur.filter((item: string) => {
          return prev.includes(item);
        })));
      });
    };
    let syscapIntersection: string[] = [];
    if (this.apiCheckConfig.deviceTypes.length === 1 || syscaps.length === 1) {
      syscapIntersection = syscaps[0];
    } else if (syscaps.length > 1) {
      syscapIntersection = intersectNoRepeatTwice(syscaps);
    }
    this.apiCheckConfig.syscapIntersectionSet = new Set(syscapIntersection);
    this.apiCheckConfig.syscapUnionSet = new Set(allSyscaps);
  }

  private collectOhSyscapInfos(deviceType: string, deviceDir: string, deviceInfoMap: Map<string, string[]>) {
    let syscapFilePath: string = '';
    if (deviceType === 'phone') {
      syscapFilePath = path.resolve(deviceDir, 'default.json');
    } else {
      syscapFilePath = path.resolve(deviceDir, deviceType + '.json');
    }
    if (fs.existsSync(syscapFilePath)) {
      const content: SyscapConfig = JSON.parse(fs.readFileSync(syscapFilePath, 'utf-8'));
      if (deviceInfoMap.get(deviceType)) {
        deviceInfoMap.set(deviceType, (deviceInfoMap.get(deviceType) as string[]).concat(content.SysCaps));
      } else {
        deviceInfoMap.set(deviceType, content.SysCaps);
      }
    }
  }

  private collectExternalSyscapInfos(
    externalApiPaths: string[],
    deviceTypes: string[],
    deviceInfoMap: Map<string, string[]>
  ) {
    const externalDeviceDirs: string[] = [];
    externalApiPaths.forEach((externalApiPath: string) => {
      const externalDeviceDir: string = path.resolve(externalApiPath, './api/device-define');
      if (fs.existsSync(externalDeviceDir)) {
        externalDeviceDirs.push(externalDeviceDir);
      }
    });
    externalDeviceDirs.forEach((externalDeviceDir: string) => {
      deviceTypes.forEach((deviceType: string) => {
        let syscapFilePath: string = '';
        const files: string[] = fs.readdirSync(externalDeviceDir);
        files.forEach((fileName: string) => {
          if (fileName.startsWith(deviceType)) {
            syscapFilePath = path.resolve(externalDeviceDir, fileName);
            if (fs.existsSync(syscapFilePath)) {
              const content: SyscapConfig = JSON.parse(fs.readFileSync(syscapFilePath, 'utf-8'));
              if (deviceInfoMap.get(deviceType)) {
                deviceInfoMap.set(deviceType, (deviceInfoMap.get(deviceType) as string[]).concat(content.SysCaps));
              } else {
                deviceInfoMap.set(deviceType, content.SysCaps);
              }
            }
          }
        });
      });
    });
  }
}

export class PluginDriver {
  private static instance: PluginDriver | undefined;
  private sortedPlugins: Map<PluginHook, PluginExecutor[] | undefined>;
  private allPlugins: Map<string, Plugins>;
  private context: PluginContext;
  private logger: Logger = Logger.getInstance();

  constructor() {
    this.sortedPlugins = new Map<PluginHook, PluginExecutor[] | undefined>();
    this.allPlugins = new Map<string, Plugins>();
    this.context = new PluginContext();
  }

  public static getInstance(): PluginDriver {
    if (!this.instance) {
      this.instance = new PluginDriver();
    }
    return this.instance;
  }

  public static destroyInstance(): void {
    PluginDriver.instance = undefined;
  }

  public initPlugins(projectConfig: BuildConfig): void {
    if (!projectConfig || !projectConfig.plugins) {
      return;
    }

    initKoalaPlugins(projectConfig)

    const pluginResults: RawPlugins[] = Object.entries(projectConfig.plugins).map(([key, value]) => {
      try {
        let pluginObject = require(value as string);
        let initFunction = Object.values(pluginObject)[0] as PluginInitFunction;
        if (typeof initFunction !== 'function') {
          throw ('Failed to load plugin: plugin in wrong format');
        }
        this.logger.printInfo(`Loaded plugin: ', ${key}, ${pluginObject}`);

        return {
          name: key,
          init: initFunction
        };
      } catch (error) {
        const logData: LogData = LogDataFactory.newInstance(
          ErrorCode.BUILDSYSTEM_LOAD_PLUGIN_FAIL,
          'Failed to load plugin.',
          error as string
        );
        this.logger.printError(logData);
        return {
          name: key,
          init: undefined
        };
      }
    });

    pluginResults.forEach((plugin: RawPlugins) => {
      if (plugin.init !== undefined) {
        this.allPlugins.set(plugin.name, plugin.init());
      }
    });

    this.context.setProjectConfig(projectConfig);
    this.context.setFileManager(projectConfig);
  }

  private getPlugins(hook: PluginHook) : PluginExecutor[] | undefined {
    if (!this.sortedPlugins.has(hook)) {
      const sortedPlugins: PluginExecutor[] = this.getSortedPlugins(hook);
      if (sortedPlugins.length === 0) {
        this.sortedPlugins.set(hook, undefined);
      } else {
        this.sortedPlugins.set(hook, sortedPlugins);
      }
    }

    return this.sortedPlugins.get(hook);
  }

  private getSortedPlugins(hook: PluginHook): PluginExecutor[] {
    let pre: PluginExecutor[] = [];
    let normal: PluginExecutor[] = [];
    let post: PluginExecutor[] = [];

    this.allPlugins.forEach((pluginObject: Plugins, name: string) => {
      if (!(pluginObject[hook])) {
        return;
      }

      let pluginName: string = pluginObject.name;
      let handler: PluginHandler = pluginObject[hook];
      let order: string | undefined = typeof handler === 'object' ? handler.order : undefined;

      let rawPluginHook: PluginExecutor = {
        name: pluginName,
        handler: typeof handler === 'object' ? handler.handler : handler
      };

      if (order === 'pre') {
        pre.push(rawPluginHook);
      } else if (order === 'post') {
        post.push(rawPluginHook);
      } else {
        normal.push(rawPluginHook);
      }
    });

    return [...pre, ...normal, ...post];
  }

  public runPluginHook(hook: PluginHook): void {
    let plugins: PluginExecutor[] | undefined = this.getPlugins(hook);
    if (!plugins) {
      return;
    }
    plugins.forEach((executor: PluginExecutor) => {
      this.logger.printInfo(`executing plugin: ${executor.name}`);
      return (executor.handler as Function).apply(this.context);
    });
  }

  public getPluginContext(): PluginContext {
    return this.context;
  }
}