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

import { DriverHelper } from "./driver_helper"
import { global } from "./global"
import { LspDefinitionData, LspDiagsNode } from "./lspNode"
import { unpackString } from "./private"
import { Es2pandaContextState } from "./generated/Es2pandaEnums"

import * as fs from "fs"
import * as path from 'path'
import { KNativePointer, nullptr } from "./InteropTypes"

export class Lsp {
  private fileNameToArktsconfig: any // Map<fileName, arktsconfig.json>
  private moduleToBuildConfig: any // Map<moduleName, build_config.json>
  private driverHelper: DriverHelper
  private context: KNativePointer = nullptr
  private currentFile: string = ''
  private currentModule: string = ''

  constructor(projectPath: string) {
    let compileFileInfoPath = path.join(projectPath, '.idea', '.deveco', 'lsp_compileFileInfos.json')
    this.fileNameToArktsconfig = JSON.parse(fs.readFileSync(compileFileInfoPath, 'utf-8'))
    let buildConfigPath = path.join(projectPath, '.idea', '.deveco', 'lsp_build_config.json')
    this.moduleToBuildConfig = JSON.parse(fs.readFileSync(buildConfigPath, 'utf-8'))
    let mapdata = this.fileNameToArktsconfig as Map<string, string>
    let ets2pandaCmd = ['-', '--extension', 'ets', '--arktsconfig', Object.values(mapdata)[0]]
    this.driverHelper = new DriverHelper(this.currentFile, ets2pandaCmd)
  }

  private updateContext(filename: String): void {
    let filePath = path.resolve(filename.valueOf())
    global.filePath = filePath
    let arktsconfig = this.fileNameToArktsconfig[filePath]
    let moduleName = path.basename(path.dirname(arktsconfig))
    if (moduleName !== this.currentModule) {
      this.currentModule = moduleName
      let ets2pandaCmd = ['-', '--extension', 'ets', '--arktsconfig', arktsconfig, '--editing-mode']
      this.driverHelper = new DriverHelper(filePath, ets2pandaCmd)
    }
    const source = fs.readFileSync(filePath, 'utf8').toString().replace(/\r\n/g, '\n');
    this.context = this.driverHelper.createCtx(source)
    this.driverHelper.proceedToState(Es2pandaContextState.ES2PANDA_STATE_PARSED)
    this.driverHelper.proceedToState(Es2pandaContextState.ES2PANDA_STATE_CHECKED)
  }

  getDefinitionAtPosition(filename: String, offset: number): LspDefinitionData {
    this.updateContext(filename)
    let ptr = global.es2panda._getDefinitionAtPosition(filename, offset)
    return new LspDefinitionData(ptr)
  }

  getSemanticDiagnostics(filename: String): LspDiagsNode {
    this.updateContext(filename)
    let ptr = global.es2panda._getSemanticDiagnostics(filename)
    return new LspDiagsNode(ptr)
  }

  getCurrentTokenValue(filename: String, offset: number) {
    this.updateContext(filename)
    let ptr = global.es2panda._getCurrentTokenValue(filename, offset)
    return unpackString(ptr)
  }
}
