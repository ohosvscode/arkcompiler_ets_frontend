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

import * as fs from 'fs'
import { global } from "./global"
import { LspDefinitionData, LspDiagsNode, LspReferences, LspQuickInfo, LspDocumentHighlightsReferences, LspCompletionInfo, LspLineAndCharacter } from "./lspNode"
import { unpackString } from "./private"
import { DriverHelper } from "./driver_helper"
import { PluginDriver, PluginHook } from "./plugin_driver"
import { Es2pandaContextState } from "./generated/Es2pandaEnums"
import { log } from "console"

export class Lsp {
  private arktsConfigFile: string
  pluginDriver: any
  helper: any
  context: any

  constructor(arktsConfigFile: string) {
    this.arktsConfigFile = arktsConfigFile
  }

  private createContex(filename: string): void {
    let ets2pandaCmd: string[] = [
      '_',
      '--extension',
      'ets',
      '--arktsconfig',
      this.arktsConfigFile,
    ];
    this.helper = new DriverHelper(filename, ets2pandaCmd)
    // this.pluginDriver = PluginDriver.getInstance()
    try {
      const source = fs.readFileSync(filename).toString();
      this.context = this.helper.createCtx(source)
      this.helper.proceedToState(Es2pandaContextState.ES2PANDA_STATE_PARSED)
      // this.pluginDriver.runPluginHook(PluginHook.PARSED);
      this.helper.proceedToState(Es2pandaContextState.ES2PANDA_STATE_CHECKED)
      // this.pluginDriver.runPluginHook(PluginHook.CHECKED);
    } catch (error) {
      log(error)
    }
  }

  private finalizeHelper() {
    // this.pluginDriver.runPluginHook(PluginHook.CLEAN);
    this.helper.finalize()
  }

  getDefinitionAtPosition(filename: String, offset: number): LspDefinitionData {
    this.createContex(filename.valueOf())
    let ptr = global.es2panda._getDefinitionAtPosition(this.context, offset)
    this.finalizeHelper()
    return new LspDefinitionData(ptr)
  }

  getSemanticDiagnostics(filename: String): LspDiagsNode {
    this.createContex(filename.valueOf())
    let ptr = global.es2panda._getSemanticDiagnostics(this.context)
    this.finalizeHelper()
    return new LspDiagsNode(ptr)
  }

  getCurrentTokenValue(filename: String, offset: number) {
    this.createContex(filename.valueOf())
    let ptr = global.es2panda._getCurrentTokenValue(this.context, offset)
    this.finalizeHelper()
    return unpackString(ptr)
  }

  getImplementationAtPosition(filename: String, offset: number) {
    this.createContex(filename.valueOf())
    let ptr = global.es2panda._getImplementationAtPosition(this.context, offset)
    this.finalizeHelper()
    return new LspDefinitionData(ptr)
  }

  getFileReferences(filename: String) {
    let ptr = global.es2panda._getFileReferences(filename)
    return new LspReferences(ptr)
  }

  getReferencesAtPosition(filename: String, offset: number) {
    let ptr = global.es2panda._getReferencesAtPosition(filename, offset)
    return new LspReferences(ptr)
  }

  getSyntacticDiagnostics(filename: String): LspDiagsNode {
    this.createContex(filename.valueOf())
    let ptr = global.es2panda._getSemanticDiagnostics(this.context)
    this.finalizeHelper()
    return new LspDiagsNode(ptr)
  }

  getSuggestionDiagnostics(filename: String): LspDiagsNode {
    this.createContex(filename.valueOf())
    let ptr = global.es2panda._getSuggestionDiagnostics(this.context)
    this.finalizeHelper()
    return new LspDiagsNode(ptr)
  }

  getQuickInfoAtPosition(filename: String, offset: number) {
    this.createContex(filename.valueOf())
    let ptr = global.es2panda._getQuickInfoAtPosition(this.context, offset, filename)
    this.finalizeHelper()
    return new LspQuickInfo(ptr)
  }

  getDocumentHighlights(filename: String, offset: number) {
    this.createContex(filename.valueOf())
    let ptr = global.es2panda._getDocumentHighlights(this.context, offset)
    this.finalizeHelper()
    return new LspDocumentHighlightsReferences(ptr)
  }

  getCompletionAtPosition(filename: String, offset: number) {
    this.createContex(filename.valueOf())
    let ptr = global.es2panda._getCompletionAtPosition(this.context, offset)
    this.finalizeHelper()
    return new LspCompletionInfo(ptr)
  }

  toLineColumnOffset(filename: String, offset: number) {
    this.createContex(filename.valueOf())
    let ptr = global.es2panda._toLineColumnOffset(this.context, offset)
    this.finalizeHelper()
    return new LspLineAndCharacter(ptr)
  }
}
