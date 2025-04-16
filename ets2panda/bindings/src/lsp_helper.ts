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

import { LspDriverHelper } from "./driver_helper"
import { global } from "./global"
import { LspDefinitionData, LspDiagsNode, LspReferences, LspQuickInfo, LspDocumentHighlightsReferences, LspCompletionInfo, LspReferenceLocationList, LspLineAndCharacter, LspReferenceData } from "./lspNode"
import { unpackString } from "./private"
import { Es2pandaContextState } from "./generated/Es2pandaEnums"
import { BuildConfig, Config } from './types'
import { PluginDriver, PluginHook } from './ui_plugins_driver'

import * as fs from "fs"
import * as path from 'path'
import { KNativePointer } from "./InteropTypes"

interface FileContextEntry {
  ctx: KNativePointer;
  version: number;
}

type ContextDependencyGraph = Map<string, Set<string>>

function initBuildEnv(): void {
  const currentPath: string | undefined = process.env.PATH;
  let pandaLibPath: string = path.resolve(__dirname, '../../ets2panda/lib');
  process.env.PATH = `${currentPath}${path.delimiter}${pandaLibPath}`;
}

export class Lsp {
  private pandaLibPath: string
  private fileNameToArktsconfig: any // Map<fileName, arktsconfig.json>
  private moduleToBuildConfig: any // Map<moduleName, build_config.json>
  private getFileContent: (filePath: string) => string
  private getFileVersion: (filePath: string) => number

  private contextMap = new Map<string, FileContextEntry>()
  private depGraph: ContextDependencyGraph = new Map()
  private lspDriverHelper = new LspDriverHelper()
  private globalCfg: Config

  constructor(
    projectPath: string,
    getContentCallback?: (filePath: string) => string,
    getVersionCallback?: (filePath: string) => number
  ) {
    initBuildEnv()
    this.pandaLibPath = path.resolve(__dirname, '../../ets2panda/lib');
    let compileFileInfoPath = path.join(projectPath, '.idea', '.deveco', 'lsp_compileFileInfos.json')
    this.fileNameToArktsconfig = JSON.parse(fs.readFileSync(compileFileInfoPath, 'utf-8'))
    let buildConfigPath = path.join(projectPath, '.idea', '.deveco', 'lsp_build_config.json')
    this.moduleToBuildConfig = JSON.parse(fs.readFileSync(buildConfigPath, 'utf-8'))
    this.getFileContent = getContentCallback || ((path) => fs.readFileSync(path, 'utf8'))
    this.getFileVersion = getVersionCallback || ((path) => fs.statSync(path).mtimeMs)

    const rootArktsconfigPath = this.fileNameToArktsconfig[0] // TODO
    const cmd = ['-', '--extension', 'ets', '--arktsconfig', rootArktsconfigPath]
    this.globalCfg = this.lspDriverHelper.createCfg(cmd, rootArktsconfigPath, this.pandaLibPath)
  }

  public initializeAllContexts(entryFile: string): void {
    const visited = new Set<string>()
    const stack = [path.resolve(entryFile)]

    while (stack.length > 0) {
      const file = stack.pop()!
      const absPath = path.resolve(file)
      if (visited.has(absPath)) continue
      visited.add(absPath)

      const ctx = this.createAndCacheContext(absPath)

      const importedFiles: string[] = global.es2panda._getImportPaths(ctx) || [] // TODO
      for (const imported of importedFiles) {
        const absImported = path.resolve(imported)
        if (!this.depGraph.has(absImported)) {
          this.depGraph.set(absImported, new Set())
        }
        this.depGraph.get(absImported)!.add(absPath)
        stack.push(absImported)
      }
    }
  }

  public invalidateWithDependents(filePath: string): void {
    const queue = [path.resolve(filePath)]
    const visited = new Set<string>()

    while (queue.length > 0) {
      const file = queue.pop()!
      if (visited.has(file)) continue
      visited.add(file)

      const entry = this.contextMap.get(file)
      if (entry) {
        this.lspDriverHelper.destroyContext(entry.ctx)
        this.contextMap.delete(file)
      }

      const dependents = this.depGraph.get(file)
      if (dependents) {
        queue.push(...dependents)
        this.depGraph.delete(file)
      }
    }
  }

  private getOrCreateContext(filePath: string): KNativePointer {
    const absPath = path.resolve(filePath)
    const version = this.getFileVersion(absPath)
    const entry = this.contextMap.get(absPath)

    if (entry && entry.version === version) {
      return entry.ctx
    }

    return this.createAndCacheContext(absPath)
  }

  private createAndCacheContext(filePath: string): KNativePointer {
    const version = this.getFileVersion(filePath)
    const source = this.getFileContent(filePath).replace(/\r\n/g, '\n')
    const ctx = this.lspDriverHelper.createCtx(source, filePath, this.globalCfg)

    const pluginCtx = PluginDriver.getInstance().getPluginContext()
    pluginCtx.setContextPtr(ctx)
    this.lspDriverHelper.proceedToState(ctx, Es2pandaContextState.ES2PANDA_STATE_PARSED)
    PluginDriver.getInstance().runPluginHook(PluginHook.PARSED)
    this.lspDriverHelper.proceedToState(ctx, Es2pandaContextState.ES2PANDA_STATE_CHECKED)
    PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN)

    this.contextMap.set(filePath, { ctx, version })
    return ctx
  }

  private withContext<T>(filePath: string, run: (ctx: KNativePointer) => T): T {
    const ctx = this.getOrCreateContext(filePath)
    return run(ctx)
  }

  dispose(): void {
    for (const { ctx } of this.contextMap.values()) {
      this.lspDriverHelper.destroyContext(ctx)
    }
    this.lspDriverHelper.destroyConfig(this.globalCfg)
    this.contextMap.clear()
    this.depGraph.clear()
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

  // getCompletionAtPosition(filename: string, offset: number): LspCompletionInfo {
  //   return this.withContext(filename, ctx => new LspCompletionInfo(global.es2panda._getCompletionAtPosition(ctx, offset)))
  // }

  getImplementationAtPosition(filename: string, offset: number): LspDefinitionData {
    return this.withContext(filename, ctx => new LspDefinitionData(global.es2panda._getImplementationAtPosition(ctx, offset)))
  }

  getFileReferences(filename: String): LspReferenceData[] {
    let lspDriverHelper = new LspDriverHelper()
    let filePath = path.resolve(filename.valueOf())
    let arktsconfig = this.fileNameToArktsconfig[filePath]
    let ets2pandaCmd = ['-', '--extension', 'ets', '--arktsconfig', arktsconfig]
    let localCfg = lspDriverHelper.createCfg(ets2pandaCmd, filePath, this.pandaLibPath)
    const source = fs.readFileSync(filePath, 'utf8').toString().replace(/\r\n/g, '\n');
    let localCtx = lspDriverHelper.createCtx(source, filePath, localCfg)
    PluginDriver.getInstance().getPluginContext().setContextPtr(localCtx)
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_PARSED)
    PluginDriver.getInstance().runPluginHook(PluginHook.PARSED)
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_CHECKED)
    let isPackageModule = global.es2panda._isPackageModule(localCtx)
    PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN)
    lspDriverHelper.destroyContext(localCtx);
    lspDriverHelper.destroyConfig(localCfg);
    let result: LspReferenceData[] = []
    let moduleName = path.basename(path.dirname(arktsconfig))
    let buildConfig: BuildConfig = this.moduleToBuildConfig[moduleName]
    for (let i = 0; i < buildConfig.compileFiles.length; i++) {
      let filePath = path.resolve(buildConfig.compileFiles[i])
      let arktsconfig = this.fileNameToArktsconfig[filePath]
      let ets2pandaCmd = ['-', '--extension', 'ets', '--arktsconfig', arktsconfig]
      let localCfg = lspDriverHelper.createCfg(ets2pandaCmd, filePath, this.pandaLibPath)
      const source = fs.readFileSync(filePath, 'utf8').toString().replace(/\r\n/g, '\n');
      let localCtx = lspDriverHelper.createCtx(source, filePath, localCfg)
      PluginDriver.getInstance().getPluginContext().setContextPtr(localCtx)
      lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_PARSED)
      PluginDriver.getInstance().runPluginHook(PluginHook.PARSED)
      lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_CHECKED)
      let ptr = global.es2panda._getFileReferences(filePath, localCtx, isPackageModule)
      let refs = new LspReferences(ptr)
      PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN)
      lspDriverHelper.destroyContext(localCtx)
      lspDriverHelper.destroyConfig(localCfg)
      for (let j = 0; j < refs.referenceInfos.length; j++) {
        if (refs.referenceInfos[j].fileName !== '') {
          result.push(refs.referenceInfos[j])
        }
      }
    }
    return result
  }

  getReferencesAtPosition(filename: String, offset: number): LspReferenceData[] {
    let lspDriverHelper = new LspDriverHelper()
    let filePath = path.resolve(filename.valueOf())
    let arktsconfig = this.fileNameToArktsconfig[filePath]
    let ets2pandaCmd = ['-', '--extension', 'ets', '--arktsconfig', arktsconfig]
    let localCfg = lspDriverHelper.createCfg(ets2pandaCmd, filePath, this.pandaLibPath)
    const source = fs.readFileSync(filePath, 'utf8').toString().replace(/\r\n/g, '\n');
    let localCtx = lspDriverHelper.createCtx(source, filePath, localCfg)
    PluginDriver.getInstance().getPluginContext().setContextPtr(localCtx)
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_PARSED)
    PluginDriver.getInstance().runPluginHook(PluginHook.PARSED)
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_CHECKED)
    let declInfo = global.es2panda._getDeclInfo(localCtx, offset)
    PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN)
    lspDriverHelper.destroyContext(localCtx)
    lspDriverHelper.destroyConfig(localCfg)
    let result: LspReferenceData[] = []
    let moduleName = path.basename(path.dirname(arktsconfig))
    let buildConfig: BuildConfig = this.moduleToBuildConfig[moduleName]
    for (let i = 0; i < buildConfig.compileFiles.length; i++) {
      let filePath = path.resolve(buildConfig.compileFiles[i])
      let arktsconfig = this.fileNameToArktsconfig[filePath]
      let ets2pandaCmd = ['-', '--extension', 'ets', '--arktsconfig', arktsconfig]
      let localCfg = lspDriverHelper.createCfg(ets2pandaCmd, filePath, this.pandaLibPath)
      const source = fs.readFileSync(filePath, 'utf8').toString().replace(/\r\n/g, '\n');
      let localCtx = lspDriverHelper.createCtx(source, filePath, localCfg)
      PluginDriver.getInstance().getPluginContext().setContextPtr(localCtx)
      lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_PARSED)
      PluginDriver.getInstance().runPluginHook(PluginHook.PARSED)
      lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_CHECKED)
      let ptr = global.es2panda._getReferencesAtPosition(localCtx, declInfo)
      PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN)
      lspDriverHelper.destroyContext(localCtx)
      lspDriverHelper.destroyConfig(localCfg)
      let refs = new LspReferences(ptr)
      result.push(...refs.referenceInfos)
    }
    return Array.from(new Set(result));
  }

  getCompletionAtPosition(filename: String, offset: number): LspCompletionInfo {
    let lspDriverHelper = new LspDriverHelper()
    let filePath = path.resolve(filename.valueOf())
    let arktsconfig = this.fileNameToArktsconfig[filePath]
    let ets2pandaCmd = ['-', '--extension', 'ets', '--arktsconfig', arktsconfig]
    let localCfg = lspDriverHelper.createCfg(ets2pandaCmd, filePath, this.pandaLibPath)
    let source = this.getFileContent(filePath).replace(/\r\n/g, '\n');
    // This is a temporary solution to support "obj." with wildcard for better solution in internal issue.
    if (source[offset - 1] === '.') {
      const wildcard = "_WILDCARD";
      if (offset < source.length + 1) {
        source = source.slice(0, offset) + wildcard + source.slice(offset);
      } else {
        source += wildcard;
      }
      offset += wildcard.length;
    }
    let localCtx = lspDriverHelper.createCtx(source, filePath, localCfg)
    PluginDriver.getInstance().getPluginContext().setContextPtr(localCtx)
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_PARSED)
    PluginDriver.getInstance().runPluginHook(PluginHook.PARSED)
    lspDriverHelper.proceedToState(localCtx, Es2pandaContextState.ES2PANDA_STATE_CHECKED)
    let ptr = global.es2panda._getCompletionAtPosition(localCtx, offset)
    PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN)
    lspDriverHelper.destroyContext(localCtx)
    lspDriverHelper.destroyConfig(localCfg)
    return new LspCompletionInfo(ptr)
  }
}
