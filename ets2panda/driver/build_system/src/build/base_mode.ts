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

import childProcess from 'child_process';
import * as path from 'path';
import * as fs from 'fs';

import { arkts, arktsGlobal } from 'libarkts/arkoala-arkts/libarkts/build/src/es2panda'

import {
  ABC_SUFFIX,
  ARKTSCONFIG_JSON_FILE,
  ETS_SUFFIX,
  MERGED_ABC_FILE
} from '../pre_define';

import {
  changeFileExtension
} from '../utils'

interface ArkTSConfigObject {
  compilerOptions: {
    baseUrl: string,
    paths: Record<string, string[]>;
    // TODO: add dynamic import path
  }
}

interface CompileFileInfo {
  filePath: string,
  dependentFiles: string[],
  outputPath: string
}

export abstract class BaseMode {
  buildConfig: Record<string, any>
  entryFiles: Set<string>
  compileFiles: Map<string, CompileFileInfo>;
  outputDir: string
  arktsConfigJsonFile: string
  mergedAbcFile: string
  depAnalzerCmd: string[]
  ets2pandaCmd: string[]
  abcLinkerCmd: string[]

  constructor(buildConfig: Record<string, any>) {
    this.buildConfig = buildConfig;
    this.entryFiles = new Set<string>(buildConfig.entryFiles);
    this.compileFiles = new Map<string, CompileFileInfo>;
    this.outputDir = buildConfig.outputDir;
    this.arktsConfigJsonFile = path.resolve(this.outputDir, ARKTSCONFIG_JSON_FILE);
    this.mergedAbcFile = path.resolve(this.outputDir, MERGED_ABC_FILE);
    this.depAnalzerCmd = ['"' + this.buildConfig.depAnalyzerPath + '"'];
    this.ets2pandaCmd = ['"' + this.buildConfig.ets2pandaPath + '"'];
    this.abcLinkerCmd = ['"' + this.buildConfig.abcLinkerPath + '"'];
  }

  public generateArkTSBuildConfig(dependentFiles: string[]) {
    let es2pandLibPath = path.resolve(__dirname, '..', '..', 'node_modules', 'libarkts', 'arkoala-arkts', 'node_modules', '@panda', 'sdk', 'ets');
    let arktsConfig: ArkTSConfigObject = {
      compilerOptions: {
        baseUrl: path.resolve(__dirname, '..', '..'), // the sdk dir
        paths: {
          "std": [path.resolve(es2pandLibPath, 'stdlib', 'std')],
          "escompat": [path.resolve(es2pandLibPath, 'stdlib', 'escompat')]
        }
      }
    }

    dependentFiles.forEach(file => {
      // TODO: check what if we have files that share a same file name but different file path?
      arktsConfig.compilerOptions.paths[path.basename(file)] = [file];
    })

    // TODO: might need a different config file path for each file for concurrency
    fs.writeFileSync(this.arktsConfigJsonFile, JSON.stringify(arktsConfig, null, 2), 'utf-8');
  }

  public compile(fileInfo: CompileFileInfo) {
    let cmd: string[] = [...this.ets2pandaCmd];
    cmd.push('--arktsconfig');
    cmd.push('"' + this.arktsConfigJsonFile + '"');
    cmd.push(fileInfo.filePath);

    if (!this.entryFiles.has(fileInfo.filePath)) {
      // TODO: should each entry file has global record? if yes, how to merge them in abc linker?
      cmd.push('--ets-module');
    }

    // call ets2panda
    const source = fs.readFileSync(fileInfo.filePath).toString()
    arktsGlobal.config = arkts.createConfig([
        '_',
        '--arktsconfig',
        this.arktsConfigJsonFile,
        fileInfo.filePath
    ])
    arktsGlobal.context = arkts.createContextFromString(arktsGlobal.config, source, fileInfo.filePath)

    arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_PARSED);
    console.log("parsed")

    let ast = arkts.unpackNode(arkts.getAstFromContext())
    console.log(ast)

    arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_BIN_GENERATED);
    console.log("bin generated")

    // invoke plugins
  }

  public mergeAbcFiles() {
    // call static linker
  }

  public run() {
    this.collectCompileFiles();

    this.compileFiles.forEach((fileInfo: CompileFileInfo, file: string) => {
      this.generateArkTSBuildConfig(fileInfo.dependentFiles);
      this.compile(fileInfo);
    })

    this.mergeAbcFiles();
  }

  private collectCompileFiles() {
    // TODO: get dependent file from depAnalyzer
    this.entryFiles.forEach(file => {
      let fileInfo: CompileFileInfo = {
        filePath: file,
        dependentFiles: [],
        outputPath: changeFileExtension(path.resolve(this.outputDir, file), ETS_SUFFIX, ABC_SUFFIX)
      }
      this.compileFiles.set(file, fileInfo)
    })
  }
}