/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

import { FileUtils } from './FileUtils';
import { MergedConfig } from '../initialization/ConfigResolver';
import { ApiExtractor } from '../common/ApiExtractor'
import type { IOptions } from '../configs/IOptions';
import * as crypto from 'crypto';
import * as ts from 'typescript';
import fs from 'fs';
import path from 'path';

// This records the collections related to property obfuscation.
export namespace PropCollections {
  // whether enable property obfuscation
  export let enablePropertyObfuscation: boolean = false;
  // global mangled properties table used by all files in a project
  export let globalMangledTable: Map<string, string> = new Map();
  // used for property cache
  export let historyMangledTable: Map<string, string> = undefined;
  // the white list of property
  export let reservedProperties: Set<string> = new Set();
  export let universalReservedProperties: RegExp[] = [];
  // In incremental compilation, save the globally obfuscated names generated during the last compilation.
  // When generating new variable or property obfuscated names,
  // it is necessary to prevent duplication with the names in this set.
  export let globalMangledNamesInCache: Set<string> = new Set();

  // When the module is compiled, call this function to clear the collections associated with property obfuscation.
  export function clearPropsCollections(): void {
    globalMangledTable.clear();
    historyMangledTable?.clear();
    reservedProperties.clear();
    universalReservedProperties = [];
    globalMangledNamesInCache.clear();
  }
}

// This records the collections related to whitelists
export namespace UnobfuscationCollections {
  // printKeptName: by user configuration, it decides whether to print unobfuscation names and whitelists.
  export let printKeptName: boolean = false;
  // whitelist
  export let reservedSdkApiForProp: Set<string> = new Set();
  export let reservedSdkApiForGlobal: Set<string> = new Set();
  export let reservedSdkApiForLocal: Set<string> = new Set();
  export let reservedStruct: Set<string> = new Set();
  export let reservedLangForProperty: Set<string> = new Set();
  // declare global {}
  // In the above syntax, 'global' is named '__global' in tsc.
  export let reservedLangForTopLevel: Set<string> = new Set(['__global', 'default']); // Will not add new elements anymore
  export let reservedExportName: Set<string> = new Set();
  export let reservedExportNameAndProp: Set<string> = new Set();
  export let reservedStrProp: Set<string> = new Set();
  export let reservedEnum: Set<string> = new Set();

  // The mapping between the unobfuscated names and their reasons.
  export let unobfuscatedPropMap: Map<string, Set<string>> = new Map();
  export let unobfuscatedNamesMap: Map<string, Set<string>> = new Map();

  // The mapping between wildcards and regular expressions
  export let reservedWildcardMap: Map<RegExp, string> = new Map();

  export function clear(): void {
    printKeptName = false;
    reservedSdkApiForProp.clear();
    reservedSdkApiForGlobal.clear();
    reservedSdkApiForLocal.clear();
    reservedStruct.clear();
    reservedLangForProperty.clear();
    reservedExportName.clear();
    reservedExportNameAndProp.clear();
    reservedStrProp.clear();
    reservedEnum.clear();
    unobfuscatedPropMap.clear();
    unobfuscatedNamesMap.clear();
  }
}

export namespace LocalVariableCollections {
  export let reservedConfig: Set<string> = new Set(); // Obtain the name from the user-configured .d.ts file
  export let reservedLangForLocal: Set<string> = new Set(['this', '__global']); // Will not add new elements anymore

  export function clear(): void {
    reservedConfig.clear();
  }
}

export namespace AtKeepCollections {
  export let keepSymbol: KeepInfo = {
    propertyNames: new Set<string>,
    globalNames: new Set<string>
  }

  export let keepAsConsumer: KeepInfo = {
    propertyNames: new Set<string>,
    globalNames: new Set<string>
  }

  export function clear(): void {
    keepSymbol.globalNames.clear();
    keepSymbol.propertyNames.clear();
    keepAsConsumer.globalNames.clear();
    keepAsConsumer.propertyNames.clear();
  }
}

export interface KeepInfo {
  propertyNames: Set<string>;
  globalNames: Set<string>;
}

export function addToSet<T>(targetSet: Set<T>, sourceSet: Set<T>): void {
  sourceSet.forEach(element => targetSet.add(element));
}

export function arrayToSet<T>(array: T[]): Set<T> {
  return new Set(array);
}

export function setToArray<T>(set: Set<T>): T[] {
  return Array.from(set);
}

export function areSetsEqual<T>(set1: Set<T>, set2: Set<T>): boolean {
  if (set1.size !== set2.size) {
    return false;
  }
  for (const item of set1) {
    if (!set2.has(item)) {
      return false;
    }
  }
  return true;
}

export namespace ProjectCollections {
  export const SOURCE_FILE_PATHS: string = 'sourceFilePaths.cache';
  export const TRANSFORMED_PATH: string = 'transformed';
  export const FILE_NAMES_MAP: string = 'transformedFileNamesMap.json';
  export const FILE_WHITE_LISTS: string = 'fileWhiteLists.json';
  export const PROJECT_WHITE_LIST: string = 'projectWhiteList.json';

  /**
   * Informantion of build files
   */
  export interface ModuleInfo {
    content: string,
    /**
     * the path in build cache dir
     */
    buildFilePath: string,
    /**
     * the `originSourceFilePath` relative to project root dir.
     */
    relativeSourceFilePath: string,
    /**
     * the origin source file path will be set with rollup moduleId when obfuscate intermediate js source code,
     * whereas be set with tsc node.fileName when obfuscate intermediate ts source code.
     */
    originSourceFilePath?: string,
    rollupModuleId?: string
  }

  /**
   * We have these structure to stroe project white list and file white lists,
   * project white list is merged by each file white list.
   * 
   * We have keepinfo and reservedinfo in white lists:
   *  KeepInfo: names that we cannot obfuscate.
   *  ReservedInfo: names that we cannot obufscate as.
   * 
   * ProjectWhiteList
   * ├── projectKeepInfo: ProjectKeepInfo
   * │   ├── propertyNames: Set<string>
   * │   └── globalNames: Set<string>
   * └── projectReservedInfo: ProjectReservedInfo
   *     ├── enumProperties: Set<string>
   *     └── propertyParams: Set<string>
 
   * FileWhiteList
   * ├── fileKeepInfo: FileKeepInfo
   * │   ├── keepSymbol?: KeepInfo (optional)
   * │   │   ├── propertyNames: Set<string>
   * │   │   └── globalNames: Set<string>
   * │   ├── keepAsConsumer?: KeepInfo (optional)
   * │   │   ├── propertyNames: Set<string>
   * │   │   └── globalNames: Set<string>
   * │   ├── structProperties: Set<string>
   * │   ├── exportedNames: KeepInfo
   * │   │   ├── propertyNames: Set<string>
   * │   │   └── globalNames: Set<string>
   * │   ├── enumProperties: Set<string>
   * │   └── stringProperties: Set<string>
   * └── fileReservedInfo: FileReservedInfo
   *     ├── enumProperties: Set<string>
   *     └── propertyParams: Set<string>
   */
  export interface FileContent {
    moduleInfo: ModuleInfo;
    previousStageSourceMap?: ts.RawSourceMap;
  }

  export interface FileKeepInfo {
    keepSymbol?: KeepInfo;
    keepAsConsumer?: KeepInfo;
    structProperties: Set<string>;
    exportedNames: KeepInfo;
    enumProperties: Set<string>;
    stringProperties: Set<string>;
  }

  export interface FileReservedInfo {
    enumProperties: Set<string>;
    propertyParams: Set<string>;
  }

  export interface FileWhiteList {
    fileKeepInfo: FileKeepInfo;
    fileReservedInfo: FileReservedInfo;
  }

  export interface ProjectKeepInfo {
    propertyNames: Set<string>;
    globalNames: Set<string>;
  }

  export interface ProjectReservedInfo {
    enumProperties: Set<string>;
    propertyParams: Set<string>;
  }

  export interface ProjectWhiteList {
    projectKeepInfo: ProjectKeepInfo;
    projectReservedInfo: ProjectReservedInfo;
  }

  // the object to manage project white lists.
  // should be initialize in arkObfuscator
  export let projectWhiteListManager: ProjectWhiteListManager | undefined;

  /**
   * This class is used to manage project white lists.
   * Used to collect white list of each file and merge them into project white lists.
   */
  export class ProjectWhiteListManager {

    // if atKeep is enabled
    private enableAtKeep: boolean;

    // if incrementalCache is enabled
    private enableIncrementalCache: boolean = false;

    // obfuscation cache
    private cachePath: string;

    // cache path for file white lists
    private fileWhiteListsCachePath: string;

    // cache path for project white lists
    private projectWhiteListCachePath: string;

    // if it is incremental compliation
    private isIncremental: boolean = false;

    // if we should reObfuscate all files
    private shouldReObfuscate: boolean = false;

    // white list of each file
    private fileWhiteLists: Map<string, FileWhiteList>;

    // temp object to collect whitelist for each file
    public fileWhiteListTemp: FileWhiteList;

    public getEnableAtKeep() : boolean {
      return this.enableAtKeep;
    }

    public getEnableIncrementalCache() : boolean {
      return this.enableIncrementalCache;
    }

    public getCachePath() : string {
      return this.cachePath;
    }

    public getFileWhiteListsCachePath() : string {
      return this.fileWhiteListsCachePath;
    }

    public getProjectWhiteListCachePath() : string {
      return this.projectWhiteListCachePath;
    }

    public getIsIncremental() : boolean {
      return this.isIncremental;
    }

    public getShouldReObfuscate() : boolean {
      return this.shouldReObfuscate;
    }

    public getFileWhiteLists() : Map<string, FileWhiteList> {
      return this.fileWhiteLists;
    }

    constructor(cachePath: string, isIncreMental: boolean, config: IOptions) {
      this.enableAtKeep = config.mNameObfuscation.mEnableAtKeep;
      this.cachePath = cachePath;
      this.fileWhiteListsCachePath = path.join(cachePath, FILE_WHITE_LISTS);
      this.projectWhiteListCachePath = path.join(cachePath, PROJECT_WHITE_LIST);
      this.isIncremental = isIncreMental;
      this.enableIncrementalCache = true;
      // initialize fileWhiteLists
      this.fileWhiteLists = new Map();
      // initialize fileWhiteListTemp
      this.fileWhiteListTemp = this.createFileWhiteList();
    }

    // create one fileWhilteList obj, with keepSymbol & keepAsConsumer if atKeep is enabled
    public createFileWhiteList(): FileWhiteList {
      if (this.enableAtKeep) {
        return {
          fileKeepInfo: {
            keepSymbol: {
              propertyNames: new Set<string>(),
              globalNames: new Set<string>()
            },
            keepAsConsumer: {
              propertyNames: new Set<string>(),
              globalNames: new Set<string>()
            },
            structProperties: new Set<string>,
            exportedNames: {
              propertyNames: new Set<string>(),
              globalNames: new Set<string>()
            },
            enumProperties: new Set<string>,
            stringProperties: new Set<string>
          },
          fileReservedInfo: {
            enumProperties: new Set<string>,
            propertyParams: new Set<string>
          }
        }
      } else {
        return {
          fileKeepInfo: {
            structProperties: new Set<string>,
            exportedNames: {
              propertyNames: new Set<string>(),
              globalNames: new Set<string>()
            },
            enumProperties: new Set<string>,
            stringProperties: new Set<string>
          },
          fileReservedInfo: {
            enumProperties: new Set<string>,
            propertyParams: new Set<string>
          }
        }
      }
    }

    // clear names we collect from transformed source file
    public clearCollectionsOftransformed(): void {
      const fileWhiteListTemp: FileWhiteList = this.fileWhiteListTemp;
      if (fileWhiteListTemp) {
        fileWhiteListTemp.fileKeepInfo.structProperties.clear();
        fileWhiteListTemp.fileKeepInfo.enumProperties.clear();
      }
    }

    // clear names we collect from origin source file
    public clearAllTempCollections(): void {
      const fileWhiteListTemp: FileWhiteList = this.fileWhiteListTemp;
      if (fileWhiteListTemp) {
        fileWhiteListTemp.fileKeepInfo.keepSymbol?.globalNames.clear();
        fileWhiteListTemp.fileKeepInfo.keepSymbol?.propertyNames.clear();
        fileWhiteListTemp.fileKeepInfo.keepAsConsumer?.globalNames.clear();
        fileWhiteListTemp.fileKeepInfo.keepAsConsumer?.propertyNames.clear();
        fileWhiteListTemp.fileKeepInfo.structProperties.clear();
        fileWhiteListTemp.fileKeepInfo.exportedNames.globalNames.clear();
        fileWhiteListTemp.fileKeepInfo.exportedNames.propertyNames.clear();
        fileWhiteListTemp.fileKeepInfo.enumProperties.clear();
        fileWhiteListTemp.fileKeepInfo.stringProperties.clear();
        fileWhiteListTemp.fileReservedInfo.enumProperties.clear();
        fileWhiteListTemp.fileReservedInfo.propertyParams.clear();
      }
    }

    // collect transformed file white lists
    public collectTransformedFileWhiteLists(path: string): void {
      const fileWhiteListTemp : FileWhiteList = this.fileWhiteListTemp;
      const originPath = FileUtils.toUnixPath(path);
      const fileWhiteList: ProjectCollections.FileWhiteList = this.createFileWhiteList();
      addToSet(fileWhiteList.fileKeepInfo.structProperties, fileWhiteListTemp.fileKeepInfo.structProperties);
      addToSet(fileWhiteList.fileKeepInfo.enumProperties, fileWhiteListTemp.fileKeepInfo.enumProperties);
      this.fileWhiteLists.set(originPath, fileWhiteList);
      this.clearCollectionsOftransformed();
    }

    // collect origin file white lists
    public collectOriginFileWhiteLists(path: string): void {
      const fileWhiteListTemp : FileWhiteList = this.fileWhiteListTemp;
      let fileWhiteList: FileWhiteList = this.fileWhiteLists.get(path);
      if (!fileWhiteList) {
        fileWhiteList = this.createFileWhiteList();
        this.fileWhiteLists.set(path, fileWhiteList);
      }   

      // file keep info
      if (this.enableAtKeep) {
        addToSet(fileWhiteList.fileKeepInfo.keepSymbol.propertyNames, fileWhiteListTemp.fileKeepInfo.keepSymbol.propertyNames);
        addToSet(fileWhiteList.fileKeepInfo.keepSymbol.globalNames, fileWhiteListTemp.fileKeepInfo.keepSymbol.globalNames);
        addToSet(fileWhiteList.fileKeepInfo.keepAsConsumer.propertyNames, fileWhiteListTemp.fileKeepInfo.keepAsConsumer.propertyNames);
        addToSet(fileWhiteList.fileKeepInfo.keepAsConsumer.globalNames, fileWhiteListTemp.fileKeepInfo.keepAsConsumer.globalNames);
      }
      addToSet(fileWhiteList.fileKeepInfo.structProperties, fileWhiteListTemp.fileKeepInfo.structProperties);
      addToSet(fileWhiteList.fileKeepInfo.enumProperties, fileWhiteListTemp.fileKeepInfo.enumProperties);
      addToSet(fileWhiteList.fileKeepInfo.exportedNames.propertyNames, fileWhiteListTemp.fileKeepInfo.exportedNames.propertyNames);
      addToSet(fileWhiteList.fileKeepInfo.exportedNames.globalNames, fileWhiteListTemp.fileKeepInfo.exportedNames.globalNames);
      addToSet(fileWhiteList.fileKeepInfo.stringProperties, fileWhiteListTemp.fileKeepInfo.stringProperties);

      // file reserved info
      addToSet(fileWhiteList.fileReservedInfo.enumProperties, fileWhiteListTemp.fileReservedInfo.enumProperties);
      addToSet(fileWhiteList.fileReservedInfo.propertyParams, fileWhiteListTemp.fileReservedInfo.propertyParams);

      this.clearAllTempCollections();
    }

    private readFileWhiteLists(filePath: string): Map<string, FileWhiteList> {
      const fileContent = fs.readFileSync(filePath, 'utf8');
      const parsed: any = JSON.parse(fileContent);

      const map = new Map<string, FileWhiteList>();
      for (const key in parsed) {
        if (parsed.hasOwnProperty(key)) {
          const fileKeepInfo: FileKeepInfo = {
            keepSymbol: parsed[key].fileKeepInfo.keepSymbol
              ? {
                propertyNames: arrayToSet(parsed[key].fileKeepInfo.keepSymbol.propertyNames),
                globalNames: arrayToSet(parsed[key].fileKeepInfo.keepSymbol.globalNames),
              }
              : undefined,
            keepAsConsumer: parsed[key].fileKeepInfo.keepAsConsumer
              ? {
                propertyNames: arrayToSet(parsed[key].fileKeepInfo.keepAsConsumer.propertyNames),
                globalNames: arrayToSet(parsed[key].fileKeepInfo.keepAsConsumer.globalNames),
              }
              : undefined,
            structProperties: arrayToSet(parsed[key].fileKeepInfo.structProperties),
            exportedNames: {
              propertyNames: arrayToSet(parsed[key].fileKeepInfo.exportedNames.propertyNames),
              globalNames: arrayToSet(parsed[key].fileKeepInfo.exportedNames.globalNames),
            },
            enumProperties: arrayToSet(parsed[key].fileKeepInfo.enumProperties),
            stringProperties: arrayToSet(parsed[key].fileKeepInfo.stringProperties),
          };

          const fileReservedInfo: FileReservedInfo = {
            enumProperties: arrayToSet(parsed[key].fileReservedInfo.enumProperties),
            propertyParams: arrayToSet(parsed[key].fileReservedInfo.propertyParams),
          };

          map.set(key, { fileKeepInfo, fileReservedInfo });
        }
      }

      return map;
    }

    private writeFileWhiteLists(filePath: string, fileWhiteLists: Map<string, FileWhiteList>): void {
      const jsonData: any = {};
      for (const [key, value] of fileWhiteLists) {
        jsonData[key] = {
          fileKeepInfo: {
            keepSymbol: value.fileKeepInfo.keepSymbol
              ? {
                propertyNames: setToArray(value.fileKeepInfo.keepSymbol?.propertyNames),
                globalNames: setToArray(value.fileKeepInfo.keepSymbol?.globalNames),
              }
              : undefined,
            keepAsConsumer: value.fileKeepInfo.keepAsConsumer
              ? {
                propertyNames: setToArray(value.fileKeepInfo.keepAsConsumer?.propertyNames),
                globalNames: setToArray(value.fileKeepInfo.keepAsConsumer?.globalNames),
              }
              : undefined,
            structProperties: setToArray(value.fileKeepInfo.structProperties),
            exportedNames: {
              propertyNames: setToArray(value.fileKeepInfo.exportedNames.propertyNames),
              globalNames: setToArray(value.fileKeepInfo.exportedNames.globalNames),
            },
            enumProperties: setToArray(value.fileKeepInfo.enumProperties),
            stringProperties: setToArray(value.fileKeepInfo.stringProperties),
          },
          fileReservedInfo: {
            enumProperties: setToArray(value.fileReservedInfo.enumProperties),
            propertyParams: setToArray(value.fileReservedInfo.propertyParams),
          },
        };
      }

      const jsonString = JSON.stringify(jsonData, null, 2); // 格式化 JSON 字符串，缩进 2 个空格
      fs.writeFileSync(filePath, jsonString, 'utf8');
    }

    private readProjectWhiteList(filePath: string): ProjectWhiteList {
      const fileContent = fs.readFileSync(filePath, 'utf8');
      const parsed: any = JSON.parse(fileContent);

      const projectKeepInfo: ProjectKeepInfo = {
        propertyNames: new Set(parsed.projectKeepInfo.propertyNames),
        globalNames: new Set(parsed.projectKeepInfo.globalNames),
      };

      const projectReservedInfo: ProjectReservedInfo = {
        enumProperties: new Set(parsed.projectReservedInfo.enumProperties),
        propertyParams: new Set(parsed.projectReservedInfo.propertyParams),
      };

      return {
        projectKeepInfo,
        projectReservedInfo,
      };
    }

    private writeProjectWhiteList(filePath: string, projectWhiteList: ProjectWhiteList): void {
      const jsonData: any = {
        projectKeepInfo: {
          propertyNames: Array.from(projectWhiteList.projectKeepInfo.propertyNames),
          globalNames: Array.from(projectWhiteList.projectKeepInfo.globalNames),
        },
        projectReservedInfo: {
          enumProperties: Array.from(projectWhiteList.projectReservedInfo.enumProperties),
          propertyParams: Array.from(projectWhiteList.projectReservedInfo.propertyParams),
        },
      };

      const jsonString = JSON.stringify(jsonData, null, 2);
      fs.writeFileSync(filePath, jsonString, 'utf8');
    }

    public updateFileWhiteLists(deletedFilePath?: Set<string>): void {
      const lastFileWhiteLists: Map<string, FileWhiteList> = this.readFileWhiteLists(this.fileWhiteListsCachePath);

      deletedFilePath?.forEach(path => {
        lastFileWhiteLists.delete(path);
      });
      this.fileWhiteLists.forEach((value, key) => {
        lastFileWhiteLists.set(key, value);
      })
      this.writeFileWhiteLists(this.fileWhiteListsCachePath, lastFileWhiteLists);
      this.fileWhiteLists = lastFileWhiteLists;
    }

    public createProjectWhiteList(fileWhiteLists: Map<string, FileWhiteList>): ProjectWhiteList {
      const projectKeepInfo: ProjectKeepInfo = {
        propertyNames: new Set(),
        globalNames: new Set()
      };

      const projectReservedInfo: ProjectReservedInfo = {
        enumProperties: new Set(),
        propertyParams: new Set()
      };

      const projectWhiteList = {
        projectKeepInfo: projectKeepInfo,
        projectReservedInfo: projectReservedInfo
      };

      fileWhiteLists.forEach((fileWhiteList) => {
        // 1. collect fileKeepInfo
        // collect keepSymbol
        fileWhiteList.fileKeepInfo.keepSymbol?.globalNames.forEach((globalName) => {
          projectWhiteList.projectKeepInfo.globalNames.add(globalName);
        });
        fileWhiteList.fileKeepInfo.keepSymbol?.propertyNames.forEach((propertyName) => {
          projectWhiteList.projectKeepInfo.propertyNames.add(propertyName);
        });

        // collect keepAsConsumer
        fileWhiteList.fileKeepInfo.keepAsConsumer?.globalNames.forEach((globalName) => {
          projectWhiteList.projectKeepInfo.globalNames.add(globalName);
        });
        fileWhiteList.fileKeepInfo.keepSymbol?.propertyNames.forEach((propertyName) => {
          projectWhiteList.projectKeepInfo.propertyNames.add(propertyName);
        });

        // collect structProperties
        fileWhiteList.fileKeepInfo.structProperties.forEach((propertyName) => {
          projectWhiteList.projectKeepInfo.propertyNames.add(propertyName);
        })

        // collect exoportedNames
        fileWhiteList.fileKeepInfo.exportedNames.globalNames.forEach((globalName) => {
          projectWhiteList.projectKeepInfo.globalNames.add(globalName);
        })
        fileWhiteList.fileKeepInfo.exportedNames.propertyNames.forEach((propertyName) => {
          projectWhiteList.projectKeepInfo.propertyNames.add(propertyName);
        })

        // collect enumProperties
        fileWhiteList.fileKeepInfo.enumProperties.forEach((propertyName) => {
          projectWhiteList.projectKeepInfo.propertyNames.add(propertyName);
        })

        // collect stringProperties
        fileWhiteList.fileKeepInfo.stringProperties.forEach((propertyName) => {
          projectWhiteList.projectKeepInfo.propertyNames.add(propertyName);
        })

        // 2. collect fileReservedInfo
        // collect enumProperties
        fileWhiteList.fileReservedInfo.enumProperties.forEach((enumPropertyName) => {
          projectWhiteList.projectReservedInfo.enumProperties.add(enumPropertyName);
        })

        // collect propertyParams
        fileWhiteList.fileReservedInfo.propertyParams.forEach((propertyParam) => {
          projectWhiteList.projectReservedInfo.propertyParams.add(propertyParam);
        })
      })

      return projectWhiteList;
    }

    // determine if the project's white list has been updated.
    private areProjectWhiteListsEqual(whiteList1: ProjectWhiteList, whiteList2: ProjectWhiteList): boolean {
      const projectKeepInfoEqual = areSetsEqual(
        whiteList1.projectKeepInfo.propertyNames,
        whiteList2.projectKeepInfo.propertyNames
      ) && areSetsEqual(
        whiteList1.projectKeepInfo.globalNames,
        whiteList2.projectKeepInfo.globalNames
      );

      const projectReservedInfoEqual = areSetsEqual(
        whiteList1.projectReservedInfo.enumProperties,
        whiteList2.projectReservedInfo.enumProperties
      ) && areSetsEqual(
        whiteList1.projectReservedInfo.propertyParams,
        whiteList2.projectReservedInfo.propertyParams
      );

      return projectKeepInfoEqual && projectReservedInfoEqual;
    }

    // We only scan updated files or newly created files in incremental compliation,
    // so we need to update the UnobfuscationCollections and reserved names use all file white lists.
    // This should be called in incremental compliation after we updated file white list.
    private updateUnobfuscationCollections(): void {
      this.fileWhiteLists.forEach((fileWhiteList) => {
        if (this.enableAtKeep) {
          addToSet(AtKeepCollections.keepSymbol.propertyNames, fileWhiteList.fileKeepInfo.keepSymbol.propertyNames);
          addToSet(AtKeepCollections.keepSymbol.globalNames, fileWhiteList.fileKeepInfo.keepSymbol.globalNames);
          addToSet(AtKeepCollections.keepAsConsumer.propertyNames, fileWhiteList.fileKeepInfo.keepAsConsumer.propertyNames);
          addToSet(AtKeepCollections.keepAsConsumer.globalNames, fileWhiteList.fileKeepInfo.keepAsConsumer.globalNames);
        }
        addToSet(UnobfuscationCollections.reservedStruct, fileWhiteList.fileKeepInfo.structProperties);
        addToSet(UnobfuscationCollections.reservedEnum, fileWhiteList.fileKeepInfo.enumProperties);
        addToSet(UnobfuscationCollections.reservedExportName, fileWhiteList.fileKeepInfo.exportedNames.globalNames);
        addToSet(UnobfuscationCollections.reservedExportNameAndProp, fileWhiteList.fileKeepInfo.exportedNames.propertyNames);
        addToSet(UnobfuscationCollections.reservedStrProp, fileWhiteList.fileKeepInfo.stringProperties);
        addToSet(ApiExtractor.mConstructorPropertySet, fileWhiteList.fileReservedInfo.propertyParams);
        addToSet(ApiExtractor.mEnumMemberSet, fileWhiteList.fileReservedInfo.enumProperties);
      })
    }

    private updateProjectWhiteList(): void {
      const lastProjectWhiteList: ProjectWhiteList = this.readProjectWhiteList(this.projectWhiteListCachePath);
      const newestProjectWhiteList: ProjectWhiteList = this.createProjectWhiteList(this.fileWhiteLists);
      if (this.areProjectWhiteListsEqual(lastProjectWhiteList, newestProjectWhiteList)) {
        return;
      } else {
        this.writeProjectWhiteList(this.projectWhiteListCachePath, newestProjectWhiteList);
        this.shouldReObfuscate = true;
      }
    }

    public createOrUpdateWhiteListCaches(deletedFilePath?: Set<string>): void {
      if (!this.isIncremental) {
        this.writeFileWhiteLists(this.fileWhiteListsCachePath, this.fileWhiteLists);
        const projectWhiteList = this.createProjectWhiteList(this.fileWhiteLists);
        this.writeProjectWhiteList(this.projectWhiteListCachePath, projectWhiteList);
      } else {
        this.updateFileWhiteLists(deletedFilePath);
        this.updateProjectWhiteList();
        this.updateUnobfuscationCollections();
      }
      this.fileWhiteLists.clear();
    }
  }

  /**
   * This class is used to manage sourceFilePath.json file.
   * Will be created when initialize arkObfuscator.
   */
  export class FilePathManager {
    // stores all source files paths
    private sourceFilePaths: Set<string>;

    // files deleted in incremental build
    private deletedSourceFilePaths: Set<string>;

    // files added in incremental build
    private addedSourceFilePaths: Set<string>;

    // cache path of sourceFilePaths.cache file
    private filePathsCache: string;

    public getSourceFilePaths(): Set<string> {
      return this.sourceFilePaths;
    }

    public getDeletedSourceFilePaths(): Set<string> {
      return this.deletedSourceFilePaths;
    }

    public getAddedSourceFilePaths(): Set<string> {
      return this.addedSourceFilePaths;
    }

    public getFilePathsCache(): string {
      return this.filePathsCache;
    }

    constructor(cachePath: string) {
      const filePathsCache = path.join(cachePath, SOURCE_FILE_PATHS);
      this.filePathsCache = filePathsCache;
      this.sourceFilePaths = new Set();
      this.deletedSourceFilePaths = new Set();
      this.addedSourceFilePaths = new Set();
    }

    private setSourceFilePaths(sourceFilePaths: Set<string>): void {
      sourceFilePaths.forEach((filePath) => {
        if (!FileUtils.isReadableFile(filePath) || !ApiExtractor.isParsableFile(filePath)) {
          return;
        }
        this.sourceFilePaths.add(filePath);
      })
    }

    private writeSourceFilePaths(): void {
      const content = Array.from(this.sourceFilePaths).join('\n');
      FileUtils.writeFile(this.filePathsCache, content);
    }

    // Update sourceFilePaths.cache and get deleted file list and added file list
    private updateSourceFilePaths(): void {
      const cacheContent = FileUtils.readFile(this.filePathsCache).split('\n');
      const cacheSet = new Set(cacheContent);

      for (const path of cacheSet) {
        if (!this.sourceFilePaths.has(path)) {
          this.deletedSourceFilePaths.add(path);
        }
      }

      for (const path of this.sourceFilePaths) {
        if (!cacheSet.has(path)) {
          this.addedSourceFilePaths.add(path);
        }
      }

      this.writeSourceFilePaths();
    }

    // Create or update sourceFilePaths.cache
    public createOrUpdateSourceFilePaths(sourceFilePaths: Set<string>): void {
      this.setSourceFilePaths(sourceFilePaths);
      if (this.isIncreMental()) {
        this.updateSourceFilePaths();
      } else {
        this.writeSourceFilePaths();
      }
    }

    public isIncreMental(): boolean {
      return fs.existsSync(this.filePathsCache);
    }
  }

  /**
   * This class is used to manage transfromed file content.
   * Will be created when initialize arkObfuscator.
   */
  export class FileContentManager {
    // path that stores all transfromed file content
    private transformedFilePath: string;

    // path of fileNamesMap
    private fileNamesMapPath: string;

    // stores [originpath -> transformed cache path]
    public fileNamesMap: Map<string, string>;

    // if it is incremental compilation
    private isIncremental: boolean;

    public getTransformedFilePath(): string {
      return this.transformedFilePath;
    }

    public getFileNamesMapPath(): string {
      return this.fileNamesMapPath;
    }

    public getIsIncremental(): boolean {
      return this.isIncremental;
    }

    constructor(cachePath: string, isIncremental: boolean) {
      const transformedFilePath = path.join(cachePath, TRANSFORMED_PATH);
      this.transformedFilePath = transformedFilePath;
      this.fileNamesMapPath = path.join(this.transformedFilePath, FILE_NAMES_MAP);
      this.fileNamesMap = new Map();
      this.isIncremental = isIncremental;
      FileUtils.createDirectory(this.transformedFilePath);
    }

    //generate hash from filePah
    private generatePathHash(filePath: string): string {
      const hash = crypto.createHash('sha256');
      hash.update(filePath);
      return hash.digest('hex');
    }

    // generate new file name for transfromed sourcefiles
    // generated from origin filePath's hash & time stamp
    private generateFileName(filePath: string): string {
      const hash = this.generatePathHash(filePath);
      const baseName = hash.slice(0, 16);
      const timestamp = Date.now().toString();
      return `${baseName}_${timestamp}`;
    }

    // delete a set of files, used in incremental compliation if we have deleted some files
    public deleteFileContent(deletedSourceFilePaths: Set<string>): void {
      deletedSourceFilePaths.forEach((filePath) => {
        this.deleteSingleFile(filePath);
      })
    }

    // delete one single file
    private deleteSingleFile(deletedSourceFilePath: string): void {
      if (this.fileNamesMap.has(deletedSourceFilePath)) {
        const transformedFilePath: string = this.fileNamesMap.get(deletedSourceFilePath);
        this.fileNamesMap.delete(deletedSourceFilePath);
        FileUtils.deleteFile(transformedFilePath);
      }
    }

    public readFileNamesMap(): void {
      const jsonObject = FileUtils.readFileAsJson(this.fileNamesMapPath);
      this.fileNamesMap = new Map<string, string>(Object.entries(jsonObject));
    }

    public writeFileNamesMap(): void {
      const jsonObject = Object.fromEntries(this.fileNamesMap.entries());
      const jsonString = JSON.stringify(jsonObject, null, 2);
      FileUtils.writeFile(this.fileNamesMapPath, jsonString);
      this.fileNamesMap.clear();
    }

    public readFileContent(transformedFilePath: string): FileContent {
      const fileContentJson = FileUtils.readFile(transformedFilePath);
      const fileConstent: FileContent = JSON.parse(fileContentJson);
      return fileConstent;
    }

    private writeFileContent(filePath: string, fileContent: FileContent): void {
      const jsonString = JSON.stringify(fileContent, null, 2);
      FileUtils.writeFile(filePath, jsonString);
    }

    // updte file content for newly created files or updated files
    public updateFileContent(fileContent: FileContent): void {
      const originPath = FileUtils.toUnixPath(fileContent.moduleInfo.originSourceFilePath);
      if (this.isIncremental) {
        this.deleteSingleFile(originPath);
      }
      const fileName = this.generateFileName(originPath);
      const transformedFilePath = path.join(this.transformedFilePath, fileName);
      this.fileNamesMap.set(originPath, transformedFilePath);
      this.writeFileContent(transformedFilePath, fileContent);
    }

    public getSortedFiles(): string[] {
      return (this.fileNamesMap && Array.from(this.fileNamesMap.keys())).sort((a, b) => a.localeCompare(b)) || [];
    }
  }
}