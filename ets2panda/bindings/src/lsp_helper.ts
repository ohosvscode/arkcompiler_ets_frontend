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
  LspReferenceData,
  LspTextSpan,
  LspInlayHint,
  LspInlayHintList,
  TextSpan,
  LspSignatureHelpItems
} from './lspNode';
import { unpackString } from './private';
import { Es2pandaContextState } from './generated/Es2pandaEnums';
import { BuildConfig } from './types';
import { PluginDriver, PluginHook } from './ui_plugins_driver';
import { ModuleDescriptor } from './buildConfigGenerate';
import { generateArkTsConfigByModules } from './arktsConfigGenerate';

import * as fs from 'fs';
import * as path from 'path';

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

  constructor(projectPath: string, getContentCallback?: (filePath: string) => string) {
    initBuildEnv();
    this.pandaLibPath = path.resolve(__dirname, '../../ets2panda/lib');
    this.projectPath = projectPath;
    let compileFileInfoPath = path.join(projectPath, '.idea', '.deveco', 'lsp_compileFileInfos.json');
    this.fileNameToArktsconfig = JSON.parse(fs.readFileSync(compileFileInfoPath, 'utf-8'));
    let buildConfigPath = path.join(projectPath, '.idea', '.deveco', 'lsp_build_config.json');
    this.moduleToBuildConfig = JSON.parse(fs.readFileSync(buildConfigPath, 'utf-8'));
    this.getFileContent = getContentCallback || ((path: string): string => fs.readFileSync(path, 'utf8'));
  }

  updateConfig(buildSdkPath: string, modules?: ModuleDescriptor[]): void {
    generateArkTsConfigByModules(buildSdkPath, this.projectPath, modules);
    let compileFileInfoPath = path.join(this.projectPath, '.idea', '.deveco', 'lsp_compileFileInfos.json');
    this.fileNameToArktsconfig = JSON.parse(fs.readFileSync(compileFileInfoPath, 'utf-8'));
    let buildConfigPath = path.join(this.projectPath, '.idea', '.deveco', 'lsp_build_config.json');
    this.moduleToBuildConfig = JSON.parse(fs.readFileSync(buildConfigPath, 'utf-8'));
  }

  private withContext<T>(filename: string, runner: (ctx: any) => T): T {
    const filePath = path.resolve(filename)
    const arktsconfig = this.fileNameToArktsconfig[filePath]
    const lspDriverHelper = new LspDriverHelper()
    let ets2pandaCmd = ['-', '--extension', 'ets', '--arktsconfig', arktsconfig]
    let localCfg = lspDriverHelper.createCfg(ets2pandaCmd, filePath, this.pandaLibPath)
    const source = fs.readFileSync(filePath, 'utf8').toString().replace(/\r\n/g, '\n');
    const localCtx = lspDriverHelper.createCtx(source, filePath, localCfg)
    PluginDriver.getInstance().getPluginContext().setContextPtr(localCtx)
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_PARSED)
    PluginDriver.getInstance().runPluginHook(PluginHook.PARSED)
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_CHECKED)
    const result = runner(localCtx)
    PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN)
    lspDriverHelper.destroyContext(localCtx)
    lspDriverHelper.destroyConfig(localCfg)
    return result
  }

  getDefinitionAtPosition(filename: string, offset: number): LspDefinitionData {
    return this.withContext(filename, ctx => new LspDefinitionData(global.es2panda._getDefinitionAtPosition(ctx, offset)))
  }

  getSemanticDiagnostics(filename: string): LspDiagsNode {
    return this.withContext(filename, ctx => new LspDiagsNode(global.es2panda._getSemanticDiagnostics(ctx)))

  }

  getSyntacticDiagnostics(filename: string): LspDiagsNode {
    return this.withContext(filename, ctx => new LspDiagsNode(global.es2panda._getSyntacticDiagnostics(ctx)))
  }

  getSuggestionDiagnostics(filename: string): LspDiagsNode {
    return this.withContext(filename, ctx => new LspDiagsNode(global.es2panda._getSuggestionDiagnostics(ctx)))
  }

  getCurrentTokenValue(filename: string, offset: number): string {
    return this.withContext(filename, ctx => unpackString(global.es2panda._getCurrentTokenValue(ctx, offset)))
  }

  getQuickInfoAtPosition(filename: string, offset: number): LspQuickInfo {
    return this.withContext(filename, ctx => new LspQuickInfo(global.es2panda._getQuickInfoAtPosition(filename, ctx, offset)))
  }

  getDocumentHighlights(filename: string, offset: number): LspDocumentHighlightsReferences {
    return this.withContext(filename, ctx => new LspDocumentHighlightsReferences(global.es2panda._getDocumentHighlights(ctx, offset)))
  }

  getCompletionAtPosition(filename: string, offset: number): LspCompletionInfo {
    return this.withContext(filename, ctx => new LspCompletionInfo(global.es2panda._getCompletionAtPosition(ctx, offset)))
  }

  getImplementationAtPosition(filename: string, offset: number): LspDefinitionData {
    return this.withContext(filename, ctx => new LspDefinitionData(global.es2panda._getImplementationAtPosition(ctx, offset)))
  }

  getFileReferences(filename: String): LspReferenceData[] {
    let lspDriverHelper = new LspDriverHelper();
    let searchFilePath = path.resolve(filename.valueOf());
    let arktsconfig = this.fileNameToArktsconfig[searchFilePath];
    let ets2pandaCmd = ['-', '--extension', 'ets', '--arktsconfig', arktsconfig];
    let localCfg = lspDriverHelper.createCfg(ets2pandaCmd, searchFilePath, this.pandaLibPath);
    const source = this.getFileContent(searchFilePath).replace(/\r\n/g, '\n');
    let localCtx = lspDriverHelper.createCtx(source, searchFilePath, localCfg);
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
      let localCtx = lspDriverHelper.createCtx(source, filePath, localCfg);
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
    let localCtx = lspDriverHelper.createCtx(source, filePath, localCfg);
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
      let localCtx = lspDriverHelper.createCtx(source, filePath, localCfg);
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

  toLineColumnOffset(filename: string, offset: number): LspLineAndCharacter {
    return this.withContext(filename, ctx => new LspLineAndCharacter(global.es2panda._toLineColumnOffset(ctx, offset)))
  }

  getSpanOfEnclosingComment(filename: String, offset: number, onlyMultiLine: boolean): LspTextSpan {
    let lspDriverHelper = new LspDriverHelper();
    let filePath = path.resolve(filename.valueOf());
    let arktsconfig = this.fileNameToArktsconfig[filePath];
    let ets2pandaCmd = ['-', '--extension', 'ets', '--arktsconfig', arktsconfig];
    let localCfg = lspDriverHelper.createCfg(ets2pandaCmd, filePath, this.pandaLibPath);
    const source = this.getFileContent(filePath).replace(/\r\n/g, '\n');
    let localCtx = lspDriverHelper.createCtx(source, filePath, localCfg);
    PluginDriver.getInstance().getPluginContext().setContextPtr(localCtx);
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_PARSED);
    PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_CHECKED);
    let ptr = global.es2panda._getSpanOfEnclosingComment(localCtx, offset, onlyMultiLine);
    PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN);
    lspDriverHelper.destroyContext(localCtx);
    lspDriverHelper.destroyConfig(localCfg);
    return new LspTextSpan(ptr);
  }

  provideInlayHints(filename: String, span: TextSpan): LspInlayHint[] {
    let lspDriverHelper = new LspDriverHelper();
    let filePath = path.resolve(filename.valueOf());
    let arktsconfig = this.fileNameToArktsconfig[filePath];
    let ets2pandaCmd = ['-', '--extension', 'ets', '--arktsconfig', arktsconfig];
    let localCfg = lspDriverHelper.createCfg(ets2pandaCmd, filePath, this.pandaLibPath);
    const source = this.getFileContent(filePath).replace(/\r\n/g, '\n');
    let localCtx = lspDriverHelper.createCtx(source, filePath, localCfg);
    PluginDriver.getInstance().getPluginContext().setContextPtr(localCtx);
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_PARSED);
    PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_CHECKED);
    const nativeSpan = global.es2panda._createTextSpan(span.start, span.length);
    let ptr = global.es2panda._getInlayHintList(localCtx, nativeSpan);
    PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN);
    lspDriverHelper.destroyContext(localCtx);
    lspDriverHelper.destroyConfig(localCfg);
    const inlayHintList = new LspInlayHintList(ptr);
    const inlayHints: LspInlayHint[] = [];
    inlayHints.push(...inlayHintList.inlayHints);
    return inlayHints;
  }

  getSignatureHelpItems(filename: String, offset: number): LspSignatureHelpItems {
    let lspDriverHelper = new LspDriverHelper();
    let filePath = path.resolve(filename.valueOf());
    let arktsconfig = this.fileNameToArktsconfig[filePath];
    let ets2pandaCmd = ['-', '--extension', 'ets', '--arktsconfig', arktsconfig];
    let localCfg = lspDriverHelper.createCfg(ets2pandaCmd, filePath, this.pandaLibPath);
    const source = this.getFileContent(filePath).replace(/\r\n/g, '\n');
    let localCtx = lspDriverHelper.createCtx(source, filePath, localCfg);
    PluginDriver.getInstance().getPluginContext().setContextPtr(localCtx);
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_PARSED);
    PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_CHECKED);
    let ptr = global.es2panda._getSignatureHelpItems(localCtx, offset);
    PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN);
    lspDriverHelper.destroyContext(localCtx);
    lspDriverHelper.destroyConfig(localCfg);
    return new LspSignatureHelpItems(ptr);
  }
}
