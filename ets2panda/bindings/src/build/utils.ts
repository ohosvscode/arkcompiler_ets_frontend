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

import * as fs from 'fs';
import * as os from 'os';
import * as path from 'path';
import { DECL_ETS_SUFFIX } from './pre_define';
import { KNativePointer } from '../InteropTypes';
import { AstInfo } from '../types';
import { global } from '../global';
import {
  LspSymbolReferenceMaps,
  LspDefinitionData,
  LspReferenceData,
} from '../lspNode';

const WINDOWS: string = 'Windows_NT';
const LINUX: string = 'Linux';
const MAC: string = 'Darwin';

export function isWindows(): boolean {
  return os.type() === WINDOWS;
}

export function isLinux(): boolean {
  return os.type() === LINUX;
}

export function isMac(): boolean {
  return os.type() === MAC;
}

export function changeFileExtension(file: string, targetExt: string, originExt = ''): string {
  let currentExt = originExt.length === 0 ? path.extname(file) : originExt;
  let fileWithoutExt = file.substring(0, file.lastIndexOf(currentExt));
  return fileWithoutExt + targetExt;
}

export function changeDeclgenFileExtension(file: string, targetExt: string): string {
  if (file.endsWith(DECL_ETS_SUFFIX)) {
      return changeFileExtension(file, targetExt, DECL_ETS_SUFFIX);
  }
  return changeFileExtension(file, targetExt);
}

export function ensurePathExists(filePath: string): void {
  try {
    const dirPath: string = path.dirname(filePath);
    if (!fs.existsSync(dirPath)) {
      fs.mkdirSync(dirPath, { recursive: true });
    }
  } catch (error) {
    if (error instanceof Error) {
      console.error(`Error: ${error.message}`);
    }
  }
}

export function getModuleNameAndPath(filePath: string, projectPath: string): [string, string] {
  let moduleName: string = '';
  let moduleRootPath: string = '';
  if (filePath.indexOf(projectPath) >= 0) {
    const relativePath = path.relative(projectPath, filePath);
    moduleName = relativePath.split(path.sep)[0];
    moduleRootPath = path.join(projectPath, moduleName);
  }
  return [moduleName, moduleRootPath];
}

export function setSymbolRelationMaps(
  declLocalCtx: KNativePointer, 
  srclocalCtx: KNativePointer, 
  srcFilePath: string, 
  declFilePath: string, 
  relationInfoMap: Map<string, Map<number, AstInfo>>
): Map<string, Map<number, AstInfo>> {
  if (declFilePath === null || declFilePath === undefined || declFilePath === '') {
    return relationInfoMap;
  }
  let ptrPoint = global.es2panda._getSymbolRefMapForDeclAndSrc(declLocalCtx, srclocalCtx);
  let refs = new LspSymbolReferenceMaps(ptrPoint);
  refs.referenceMapList.forEach((itemInfo) => {
    let sourceStart: number = itemInfo.source.start;
    let sourcelength: number = itemInfo.source.length;
    let declarationStart: number = itemInfo.declaration.start;
    if (relationInfoMap.has(declFilePath)) {
      let relationMap = relationInfoMap.get(declFilePath);
      if (relationMap) {
        let astInfo: AstInfo = {
          offset: sourceStart,
          length: sourcelength,
          filePath: srcFilePath,
        };
        relationMap.set(declarationStart, astInfo);
      }
    } else {
      let relationMap: Map<number, AstInfo> = new Map<number, AstInfo>();
      let astInfo: AstInfo = {
        offset: sourceStart,
        length: sourcelength,
        filePath: srcFilePath,
      };
      relationMap.set(declarationStart, astInfo);
      relationInfoMap.set(declFilePath, relationMap);
    }
  });
  return relationInfoMap;
}

export function getRelationAstInfo(
  lspPositionData: LspDefinitionData | LspReferenceData,
  relationInfoMap: Map<string, Map<number, AstInfo>>
): AstInfo {
  let astInfo: AstInfo | undefined;
  const filePath = lspPositionData.fileName.toString();
  const fileOffset = lspPositionData.start;
  if (relationInfoMap.has(filePath)) {
    const relationMap = relationInfoMap.get(filePath);
    if (relationMap && relationMap.has(fileOffset)) {
      astInfo = relationMap.get(fileOffset);
    }
  }
  if (astInfo && astInfo.filePath) {
    return astInfo;
  }
  astInfo = {
    offset: lspPositionData.start,
    length: lspPositionData.length,
    filePath: String(lspPositionData.fileName),
  };
  return astInfo;
}
