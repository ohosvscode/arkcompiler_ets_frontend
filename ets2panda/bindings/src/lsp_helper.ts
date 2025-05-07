/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

import { LspDriverHelper } from './driver_helper';
import { global } from './global';
import {
  LspDefinitionData,
  LspDiagsNode,
  LspReferences,
  LspQuickInfo,
  LspDocumentHighlightsReferences,
  LspCompletionInfo,
  LspReferenceLocationList,
  LspLineAndCharacter,
  LspReferenceData
} from './lspNode';
import { unpackString } from './private';
import { Es2pandaContextState } from './generated/Es2pandaEnums';
import { BuildConfig, Config } from './types';
import { PluginDriver, PluginHook } from './ui_plugins_driver';
import { ModuleDescriptor } from './buildConfigGenerate';
import { generateArkTsConfigByModules } from './arktsConfigGenerate';

import * as fs from 'fs';
import * as path from 'path';
import { KNativePointer } from './InteropTypes';
import { Worker as ThreadWorker } from 'worker_threads';
import { ensurePathExists, isMac } from './utils';
import * as child_process from 'child_process';
import { DECL_ETS_SUFFIX } from './preDefine';
import * as crypto from 'crypto';

function initBuildEnv(): void {
  const currentPath: string | undefined = process.env.PATH;
  let pandaLibPath: string = path.resolve(__dirname, '../../ets2panda/lib');
  process.env.PATH = `${currentPath}${path.delimiter}${pandaLibPath}`;
}

export class Lsp {
  private pandaLibPath: string;
  private projectPath: string;
  private fileNameToArktsconfig: Record<string, string>; // Map<fileName, arktsconfig.json>
  private moduleToBuildConfig: Record<string, BuildConfig>; // Map<moduleName, build_config.json>
  private getFileContent: (filePath: string) => string;
  private globalContextPtr!: KNativePointer;
  private globalConfig!: Config;
  private globalLspDriverHelper!: LspDriverHelper;
  private files: string[];

  constructor(projectPath: string, getContentCallback?: (filePath: string) => string) {
    initBuildEnv();
    this.projectPath = projectPath;
    this.pandaLibPath = path.resolve(__dirname, '../../ets2panda/lib');
    this.projectPath = projectPath;
    let compileFileInfoPath = path.join(projectPath, '.idea', '.deveco', 'lsp_compileFileInfos.json');
    this.fileNameToArktsconfig = JSON.parse(fs.readFileSync(compileFileInfoPath, 'utf-8'));
    let buildConfigPath = path.join(projectPath, '.idea', '.deveco', 'lsp_build_config.json');
    this.moduleToBuildConfig = JSON.parse(fs.readFileSync(buildConfigPath, 'utf-8'));
    this.getFileContent = getContentCallback || ((path) => fs.readFileSync(path, 'utf8'));
    this.files = [];
  }

  dispose() {
    this.globalLspDriverHelper.destroyGlobalContext(this.globalContextPtr);
    this.globalLspDriverHelper.destroyConfig(this.globalConfig);
    this.globalLspDriverHelper.memFinalize();
  }

  getDefinitionAtPosition(filename: String, offset: number): LspDefinitionData {
    let lspDriverHelper = new LspDriverHelper();
    let filePath = path.resolve(filename.valueOf());
    let arktsconfig = this.fileNameToArktsconfig[filePath];
    let ets2pandaCmd = ['-', '--extension', 'ets', '--arktsconfig', arktsconfig];
    let localCfg = lspDriverHelper.createCfg(ets2pandaCmd, filePath, this.pandaLibPath);
    const source = this.getFileContent(filePath)//.replace(/\r\n/g, '\n');
    let localCtx = lspDriverHelper.createCtx(source, filePath, localCfg, this.globalContextPtr);
    PluginDriver.getInstance().getPluginContext().setContextPtr(localCtx);
    let a = Date.now();
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_PARSED);
    let b = Date.now();
    PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);
    let c = Date.now();
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_CHECKED);
    let d = Date.now();
    let ptr = global.es2panda._getDefinitionAtPosition(localCtx, offset);
    let e = Date.now();
    console.log('PARSED ', b - a, 'ms');
    console.log('UI-PARSED ', c - b, 'ms');
    console.log('CHECKED ', d - c, 'ms');
    console.log('LSAPI ', e - d, 'ms');
    // PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN);
    // lspDriverHelper.destroyContext(localCtx);
    // lspDriverHelper.destroyConfig(localCfg);
    return new LspDefinitionData(ptr);
  }

  getSemanticDiagnostics(filename: String): LspDiagsNode {
    let lspDriverHelper = new LspDriverHelper();
    let filePath = path.resolve(filename.valueOf());
    let arktsconfig = this.fileNameToArktsconfig[filePath];
    let ets2pandaCmd = ['-', '--extension', 'ets', '--arktsconfig', arktsconfig];
    let pandaLibPath: string = path.resolve(__dirname, '../../ets2panda/lib');
    let localCfg = lspDriverHelper.createCfg(ets2pandaCmd, filePath, pandaLibPath);
    const source = this.getFileContent(filePath).replace(/\r\n/g, '\n');
    let localCtx = lspDriverHelper.createCtx(source, filePath, localCfg, this.globalContextPtr);
    PluginDriver.getInstance().getPluginContext().setContextPtr(localCtx);
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_PARSED);
    PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_CHECKED);
    let ptr = global.es2panda._getSemanticDiagnostics(localCtx);
    PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN);
    lspDriverHelper.destroyContext(localCtx);
    lspDriverHelper.destroyConfig(localCfg);
    return new LspDiagsNode(ptr);
  }

  getCurrentTokenValue(filename: String, offset: number): string {
    let lspDriverHelper = new LspDriverHelper();
    let filePath = path.resolve(filename.valueOf());
    let arktsconfig = this.fileNameToArktsconfig[filePath];
    let ets2pandaCmd = ['-', '--extension', 'ets', '--arktsconfig', arktsconfig];
    let localCfg = lspDriverHelper.createCfg(ets2pandaCmd, filePath, this.pandaLibPath);
    const source = this.getFileContent(filePath).replace(/\r\n/g, '\n');
    let localCtx = lspDriverHelper.createCtx(source, filePath, localCfg, this.globalContextPtr);
    PluginDriver.getInstance().getPluginContext().setContextPtr(localCtx);
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_PARSED);
    PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_CHECKED);
    let ptr = global.es2panda._getCurrentTokenValue(localCtx, offset);
    PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN);
    lspDriverHelper.destroyContext(localCtx);
    lspDriverHelper.destroyConfig(localCfg);
    return unpackString(ptr);
  }

  getImplementationAtPosition(filename: String, offset: number): LspDefinitionData {
    let lspDriverHelper = new LspDriverHelper();
    let filePath = path.resolve(filename.valueOf());
    let arktsconfig = this.fileNameToArktsconfig[filePath];
    let ets2pandaCmd = ['-', '--extension', 'ets', '--arktsconfig', arktsconfig];
    let localCfg = lspDriverHelper.createCfg(ets2pandaCmd, filePath, this.pandaLibPath);
    const source = this.getFileContent(filePath).replace(/\r\n/g, '\n');
    let localCtx = lspDriverHelper.createCtx(source, filePath, localCfg, this.globalContextPtr);
    PluginDriver.getInstance().getPluginContext().setContextPtr(localCtx);
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_PARSED);
    PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_CHECKED);
    let ptr = global.es2panda._getImplementationAtPosition(localCtx, offset);
    PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN);
    lspDriverHelper.destroyContext(localCtx);
    lspDriverHelper.destroyConfig(localCfg);
    return new LspDefinitionData(ptr);
  }

  getFileReferences(filename: String): LspReferenceData[] {
    let lspDriverHelper = new LspDriverHelper();
    let searchFilePath = path.resolve(filename.valueOf());
    let arktsconfig = this.fileNameToArktsconfig[searchFilePath];
    let ets2pandaCmd = ['-', '--extension', 'ets', '--arktsconfig', arktsconfig];
    let localCfg = lspDriverHelper.createCfg(ets2pandaCmd, searchFilePath, this.pandaLibPath);
    const source = this.getFileContent(searchFilePath).replace(/\r\n/g, '\n');
    let localCtx = lspDriverHelper.createCtx(source, searchFilePath, localCfg, this.globalContextPtr);
    PluginDriver.getInstance().getPluginContext().setContextPtr(localCtx);
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_PARSED);
    PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_CHECKED);
    let isPackageModule = global.es2panda._isPackageModule(localCtx);
    PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN);
    lspDriverHelper.destroyContext(localCtx);
    lspDriverHelper.destroyConfig(localCfg);
    let result: LspReferenceData[] = [];
    let moduleName = path.basename(path.dirname(arktsconfig));
    let buildConfig: BuildConfig = this.moduleToBuildConfig[moduleName];
    for (let i = 0; i < buildConfig.compileFiles.length; i++) {
      let filePath = path.resolve(buildConfig.compileFiles[i]);
      let arktsconfig = this.fileNameToArktsconfig[filePath];
      let ets2pandaCmd = ['-', '--extension', 'ets', '--arktsconfig', arktsconfig];
      let localCfg = lspDriverHelper.createCfg(ets2pandaCmd, filePath, this.pandaLibPath);
      const source = fs.readFileSync(filePath, 'utf8').toString().replace(/\r\n/g, '\n');
      let localCtx = lspDriverHelper.createCtx(source, filePath, localCfg, this.globalContextPtr);
      PluginDriver.getInstance().getPluginContext().setContextPtr(localCtx);
      lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_PARSED);
      PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);
      lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_CHECKED);
      let ptr = global.es2panda._getFileReferences(searchFilePath, localCtx, isPackageModule);
      let refs = new LspReferences(ptr);
      PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN);
      lspDriverHelper.destroyContext(localCtx);
      lspDriverHelper.destroyConfig(localCfg);
      for (let j = 0; j < refs.referenceInfos.length; j++) {
        if (refs.referenceInfos[j].fileName !== '') {
          result.push(refs.referenceInfos[j]);
        }
      }
    }
    return result;
  }

  getReferencesAtPosition(filename: String, offset: number): LspReferenceData[] {
    let lspDriverHelper = new LspDriverHelper();
    let filePath = path.resolve(filename.valueOf());
    let arktsconfig = this.fileNameToArktsconfig[filePath];
    let ets2pandaCmd = ['-', '--extension', 'ets', '--arktsconfig', arktsconfig];
    let localCfg = lspDriverHelper.createCfg(ets2pandaCmd, filePath, this.pandaLibPath);
    const source = this.getFileContent(filePath).replace(/\r\n/g, '\n');
    let localCtx = lspDriverHelper.createCtx(source, filePath, localCfg, this.globalContextPtr);
    PluginDriver.getInstance().getPluginContext().setContextPtr(localCtx);
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_PARSED);
    PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_CHECKED);
    let declInfo = global.es2panda._getDeclInfo(localCtx, offset);
    PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN);
    lspDriverHelper.destroyContext(localCtx);
    lspDriverHelper.destroyConfig(localCfg);
    let result: LspReferenceData[] = [];
    let moduleName = path.basename(path.dirname(arktsconfig));
    let buildConfig: BuildConfig = this.moduleToBuildConfig[moduleName];
    for (let i = 0; i < buildConfig.compileFiles.length; i++) {
      let filePath = path.resolve(buildConfig.compileFiles[i]);
      let arktsconfig = this.fileNameToArktsconfig[filePath];
      let ets2pandaCmd = ['-', '--extension', 'ets', '--arktsconfig', arktsconfig];
      let localCfg = lspDriverHelper.createCfg(ets2pandaCmd, filePath, this.pandaLibPath);
      const source = fs.readFileSync(filePath, 'utf8').toString().replace(/\r\n/g, '\n');
      let localCtx = lspDriverHelper.createCtx(source, filePath, localCfg, this.globalContextPtr);
      PluginDriver.getInstance().getPluginContext().setContextPtr(localCtx);
      lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_PARSED);
      PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);
      lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_CHECKED);
      let ptr = global.es2panda._getReferencesAtPosition(localCtx, declInfo);
      PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN);
      lspDriverHelper.destroyContext(localCtx);
      lspDriverHelper.destroyConfig(localCfg);
      let refs = new LspReferences(ptr);
      result.push(...refs.referenceInfos);
    }
    return Array.from(new Set(result));
  }

  getSyntacticDiagnostics(filename: String): LspDiagsNode {
    let lspDriverHelper = new LspDriverHelper();
    let filePath = path.resolve(filename.valueOf());
    let arktsconfig = this.fileNameToArktsconfig[filePath];
    let ets2pandaCmd = ['-', '--extension', 'ets', '--arktsconfig', arktsconfig];
    let localCfg = lspDriverHelper.createCfg(ets2pandaCmd, filePath, this.pandaLibPath);
    const source = this.getFileContent(filePath).replace(/\r\n/g, '\n');
    let localCtx = lspDriverHelper.createCtx(source, filePath, localCfg, this.globalContextPtr);
    PluginDriver.getInstance().getPluginContext().setContextPtr(localCtx);
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_PARSED);
    PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_CHECKED);
    let ptr = global.es2panda._getSyntacticDiagnostics(localCtx);
    PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN);
    lspDriverHelper.destroyContext(localCtx);
    lspDriverHelper.destroyConfig(localCfg);
    return new LspDiagsNode(ptr);
  }

  getSuggestionDiagnostics(filename: String): LspDiagsNode {
    let lspDriverHelper = new LspDriverHelper();
    let filePath = path.resolve(filename.valueOf());
    let arktsconfig = this.fileNameToArktsconfig[filePath];
    let ets2pandaCmd = ['-', '--extension', 'ets', '--arktsconfig', arktsconfig];
    let localCfg = lspDriverHelper.createCfg(ets2pandaCmd, filePath, this.pandaLibPath);
    const source = this.getFileContent(filePath).replace(/\r\n/g, '\n');
    let localCtx = lspDriverHelper.createCtx(source, filePath, localCfg, this.globalContextPtr);
    PluginDriver.getInstance().getPluginContext().setContextPtr(localCtx);
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_PARSED);
    PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_CHECKED);
    let ptr = global.es2panda._getSuggestionDiagnostics(localCtx);
    PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN);
    lspDriverHelper.destroyContext(localCtx);
    lspDriverHelper.destroyConfig(localCfg);
    return new LspDiagsNode(ptr);
  }

  getQuickInfoAtPosition(filename: String, offset: number): LspQuickInfo {
    let lspDriverHelper = new LspDriverHelper();
    let filePath = path.resolve(filename.valueOf());
    let arktsconfig = this.fileNameToArktsconfig[filePath];
    let ets2pandaCmd = ['-', '--extension', 'ets', '--arktsconfig', arktsconfig];
    let localCfg = lspDriverHelper.createCfg(ets2pandaCmd, filePath, this.pandaLibPath);
    const source = this.getFileContent(filePath).replace(/\r\n/g, '\n');
    let localCtx = lspDriverHelper.createCtx(source, filePath, localCfg, this.globalContextPtr);
    PluginDriver.getInstance().getPluginContext().setContextPtr(localCtx);
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_PARSED);
    PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_CHECKED);
    let ptr = global.es2panda._getQuickInfoAtPosition(filename, localCtx, offset);
    PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN);
    lspDriverHelper.destroyContext(localCtx);
    lspDriverHelper.destroyConfig(localCfg);
    return new LspQuickInfo(ptr);
  }

  getDocumentHighlights(filename: String, offset: number): LspDocumentHighlightsReferences {
    let lspDriverHelper = new LspDriverHelper();
    let filePath = path.resolve(filename.valueOf());
    let arktsconfig = this.fileNameToArktsconfig[filePath];
    let ets2pandaCmd = ['-', '--extension', 'ets', '--arktsconfig', arktsconfig];
    let localCfg = lspDriverHelper.createCfg(ets2pandaCmd, filePath, this.pandaLibPath);
    const source = this.getFileContent(filePath).replace(/\r\n/g, '\n');
    let localCtx = lspDriverHelper.createCtx(source, filePath, localCfg, this.globalContextPtr);
    PluginDriver.getInstance().getPluginContext().setContextPtr(localCtx);
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_PARSED);
    PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_CHECKED);
    let ptr = global.es2panda._getDocumentHighlights(localCtx, offset);
    PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN);
    lspDriverHelper.destroyContext(localCtx);
    
    lspDriverHelper.destroyConfig(localCfg);
    return new LspDocumentHighlightsReferences(ptr);
  }

  getCompletionAtPosition(filename: String, offset: number): LspCompletionInfo {
    let lspDriverHelper = new LspDriverHelper();
    let filePath = path.resolve(filename.valueOf());
    let arktsconfig = this.fileNameToArktsconfig[filePath];
    let ets2pandaCmd = ['-', '--extension', 'ets', '--arktsconfig', arktsconfig];
    let localCfg = lspDriverHelper.createCfg(ets2pandaCmd, filePath, this.pandaLibPath);
    let source = this.getFileContent(filePath).replace(/\r\n/g, '\n');
    // This is a temporary solution to support "obj." with wildcard for better solution in internal issue.
    if (source[offset - 1] === '.') {
      const wildcard = '_WILDCARD';
      if (offset < source.length + 1) {
        source = source.slice(0, offset) + wildcard + source.slice(offset);
      } else {
        source += wildcard;
      }
      offset += wildcard.length;
    }
    let localCtx = lspDriverHelper.createCtx(source, filePath, localCfg, this.globalContextPtr);
    PluginDriver.getInstance().getPluginContext().setContextPtr(localCtx);
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_PARSED);
    PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_CHECKED);
    let ptr = global.es2panda._getCompletionAtPosition(localCtx, offset);
    PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN);
    lspDriverHelper.destroyContext(localCtx);
    lspDriverHelper.destroyConfig(localCfg);
    return new LspCompletionInfo(ptr);
  }

  toLineColumnOffset(filename: String, offset: number): LspLineAndCharacter {
    let lspDriverHelper = new LspDriverHelper();
    let filePath = path.resolve(filename.valueOf());
    let arktsconfig = this.fileNameToArktsconfig[filePath];
    let ets2pandaCmd = ['-', '--extension', 'ets', '--arktsconfig', arktsconfig];
    let localCfg = lspDriverHelper.createCfg(ets2pandaCmd, filePath, this.pandaLibPath);
    const source = this.getFileContent(filePath).replace(/\r\n/g, '\n');
    let localCtx = lspDriverHelper.createCtx(source, filePath, localCfg, this.globalContextPtr);
    PluginDriver.getInstance().getPluginContext().setContextPtr(localCtx);
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_PARSED);
    PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_CHECKED);
    let ptr = global.es2panda._toLineColumnOffset(localCtx, offset);
    PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN);
    lspDriverHelper.destroyContext(localCtx);
    lspDriverHelper.destroyConfig(localCfg);
    return new LspLineAndCharacter(ptr);
  }

  private getFileDependencies(output: string) {
    let depAnalyzerCmd: string[] = [];

    let depAnalyzerPath: string = path.resolve(__dirname, '../../ets2panda/bin/dependency_analyzer');
    depAnalyzerCmd.push(depAnalyzerPath);

    let entryFiles: string[] = ['/xxx/xxx/xxx/xxx/xxx/MyApplication/entry/src/main/ets/pages/Index.ets'];
    entryFiles.forEach((file: string) => {
      depAnalyzerCmd.push(file);
    });

    let outputFile: string = output;
    depAnalyzerCmd.push(`--output=${outputFile}`);

    let arktsConfigFile: string = path.resolve('/xxx/xxx/xxx/xxx/xxx/MyApplication/.idea/.deveco/entry/arktsconfig.json');
    depAnalyzerCmd.push(`--arktsconfig=${arktsConfigFile}`);

    let depAnalyzerCmdStr: string = depAnalyzerCmd.join(' ');
    if (isMac()) {
      const loadLibrary = 'DYLD_LIBARARY_PATH=' + '"' + process.env.DYLD_LIBARARY_PATH + '"';
      depAnalyzerCmdStr = loadLibrary + ' ' + depAnalyzerCmdStr;
    }
    ensurePathExists(outputFile);

    try {
      child_process.execSync(depAnalyzerCmdStr).toString();
    } catch (error) {
      console.log(error);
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
      if (cycleFiles.has(file)) {
        depJobList.add(cycleFiles.get(file)!);
      } else {
        depJobList.add('0' + file);
      }
    });

    return depJobList;
  }

  private collectCompileJobs(jobs: Record<string, Job>): void {
    let fileDepsInfoJson: string = path.resolve(this.projectPath, '.idea', '.deveco', 'file_dependencies.json');
    const data = fs.readFileSync(fileDepsInfoJson, 'utf-8');
    let fileDepsInfo: FileDepsInfo = JSON.parse(data) as FileDepsInfo;

    Object.keys(fileDepsInfo.dependants).forEach((file) => {
      if (!(file in fileDepsInfo.dependencies)) {
        fileDepsInfo.dependencies[file] = [];
      }
    });

    let cycleGroups = this.findCircularDependencies(fileDepsInfo.dependencies);

    let cycleFiles: Map<string, string> = new Map<string, string>();
    cycleGroups.forEach((value: string[], key: string) => {
      value.forEach((file) => {
        cycleFiles.set(file, key);
      });
    });

    Object.entries(fileDepsInfo.dependencies).forEach(([key, value]) => {
      let dependencies = this.getJobDependencies(value, cycleFiles);

      let externalProgramJobId = cycleFiles.has(key) ? cycleFiles.get(key)! : '0' + key;
      let fileList: string[] = cycleFiles.has(key) ? cycleGroups.get(cycleFiles.get(key)!)! : [key];
      if (dependencies.has(externalProgramJobId)) {
        dependencies.delete(externalProgramJobId);
      }
      jobs[externalProgramJobId] = {
        id: externalProgramJobId,
        fileList,
        isDeclFile: key.endsWith(DECL_ETS_SUFFIX),
        isInCycle: cycleFiles.has(key),
        isAbcJob: false,
        dependencies: Array.from(dependencies),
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
      jobs[externalProgramJobId].dependants.push(...Array.from(dependants));
    });
  }

  private addJobToQueues(job: Job, queues: Queues) {
    if (queues.externalProgramQueue.some(j => j.id === job.id) ||
      queues.abcQueue.some(j => j.id === job.id)) {
      return;
    }

    if (!job.isAbcJob) {
      queues.externalProgramQueue.push(job);
    } else {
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

  private checkAllTasksDone(queues: Queues, workerPool: WorkerInfo[]): boolean {
    if (queues.externalProgramQueue.length === 0) {
      for (let i = 0; i < workerPool.length; i++) {
        if (!workerPool[i].isIdle) {
          return false;
        }
      }
      return true;
    }
    return false;
  }

  private compileExternalProgram(jobInfo: any) {
    let ets2pandaCmd = ['-', '--extension', 'ets', '--arktsconfig', jobInfo.arktsConfigFile];
    let lspDriverHelper = new LspDriverHelper();
    let config = lspDriverHelper.createCfg(ets2pandaCmd, jobInfo.filePath);
    const source = fs.readFileSync(jobInfo.filePath, 'utf8');
    let context = lspDriverHelper.createCtx(source, jobInfo.filePath, config, jobInfo.globalContextPtr, true);
    PluginDriver.getInstance().getPluginContext().setContextPtr(context);
    lspDriverHelper.proceedToState(context, Es2pandaContextState.ES2PANDA_STATE_PARSED);
    PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);
    lspDriverHelper.proceedToState(context, Es2pandaContextState.ES2PANDA_STATE_LOWERED);
  }

  private invokeWorkers(jobs: Record<string, Job>, queues: Queues, processingJobs: Set<string>, workers: ThreadWorker[]) {
    return new Promise<void>((resolve) => {
      const numWorkers = 4;
      Object.entries(jobs).forEach(([key, job]) => {
        for (let i = 0; i < job.fileList.length; i++) {
          this.files.push(job.fileList[i]);
        }
      });

      let ets2pandaCmd: string[] = [
        '_',
        '--extension',
        'ets',
        '--arktsconfig',
        '/xxx/xxx/xxx/xxx/xxx/MyApplication/.idea/.deveco/entry/arktsconfig.json',
        '/xxx/xxx/xxx/xxx/xxx/MyApplication/entry/src/main/ets/entryability/EntryAbility.ets'
      ];

      this.globalLspDriverHelper = new LspDriverHelper();
      this.globalLspDriverHelper.memInitialize(this.pandaLibPath);
      this.globalConfig = this.globalLspDriverHelper.createCfg(ets2pandaCmd, this.files[0], this.pandaLibPath);
      let a = Date.now();
      this.globalContextPtr = this.globalLspDriverHelper.createGlobalContext(this.globalConfig.peer, this.files, this.files.length);
      let b = Date.now();
      console.log('createGlobalContext time: ', b - a, 'ms');
      const workerPool: WorkerInfo[] = [];
      for (let i = 0; i < numWorkers; i++) {
        const worker = new ThreadWorker(
          path.resolve(__dirname, 'compile_thread_worker.js'),
          { workerData: { workerId: i } }
        );
        workers.push(worker);
        workerPool.push({ worker, isIdle: true });
        this.assignTaskToIdleWorker(workerPool[i], queues, processingJobs);

        worker.on('message', (msg) => {
          if (msg.type === 'TASK_FINISH') {
            const workerInfo = workerPool.find(w => w.worker === worker);
            if (workerInfo) {
              console.log('====workerInfo.isIdle=====')
              workerInfo.isIdle = true;
            }
            console.log('======msg.jobId=====', msg.jobId);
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
            for (let j = 0; j < workerPool.length; j++) {
              if (workerPool[j].isIdle) {
                console.log('=====for======assignTaskToIdleWorker===')
                console.log('workerPool[i].isIdle: ', j, ' ', workerPool[j].isIdle)
                this.assignTaskToIdleWorker(workerPool[j], queues, processingJobs);
              }
            }
          }
          if (this.checkAllTasksDone(queues, workerPool)) {
            console.log("All tasks completed. Exiting...");
            workers.forEach(worker => worker.postMessage({ type: 'EXIT' }));
            resolve()
          }
        });
      }
    });
  }

  private assignTaskToIdleWorker(workerInfo: WorkerInfo, queues: Queues, processingJobs: Set<string>) {
    let job: Job | undefined;
    let jobInfo: JobInfo | undefined;

    if (queues.externalProgramQueue.length > 0) {
      job = queues.externalProgramQueue.shift()!;
      console.log('queues.length: ', queues.externalProgramQueue.length);
      jobInfo = {
        id: job.id,
        isCompileAbc: false,
        filePath: job.fileList[0],
        arktsConfigFile: '/xxx/xxx/xxx/xxx/xxx/MyApplication/.idea/.deveco/entry/arktsconfig.json',
        globalContextPtr: this.globalContextPtr
      };
    }

    if (job) {
      console.log('========ASSIGN_TASK=========', job.id)
      processingJobs.add(job.id);
      workerInfo.worker.postMessage({ type: 'ASSIGN_TASK', jobInfo });
      workerInfo.isIdle = false;
    }
  }

  public async runConcurrent(): Promise<void> {
    const jobs: Record<string, Job> = {};
    const queues: Queues = {
      externalProgramQueue: [],
      abcQueue: [],
    };
    this.initCompileQueues(jobs, queues);

    const processingJobs = new Set<string>();
    const workers: ThreadWorker[] = [];
    await this.invokeWorkers(jobs, queues, processingJobs, workers);
  }
}

interface WorkerInfo {
  worker: ThreadWorker;
  isIdle: boolean;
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
  isCompileAbc: boolean;
  filePath: string;
  arktsConfigFile: string;
  globalContextPtr: KNativePointer;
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
