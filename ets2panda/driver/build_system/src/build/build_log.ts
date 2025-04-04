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

export class BaseData {
  public source: number = 0;
  public program: number = 0;
  public parse: number = 0;
  public ui1: number = 0;
  public checker: number = 0;
  public ui2: number = 0;
  public bin: number = 0;
  public compileFilesSingle: number = 0;
}

export class CompileSingleBaseData extends BaseData {
  public file: string = '';
}

export class CompileSingleData {
  public mem: BaseData = new BaseData();
  public time: CompileSingleBaseData = new CompileSingleBaseData();
}

export class CompileSumBaseData extends BaseData {
  public size: number = 0;
  public generateModuleInfosDecl: number = 0;
  public generateArkTSConfigForModulesDecl: number = 0;
  public compileFilesDecl: number = 0;

  public generateModuleInfosRun: number = 0;
  public generateArkTSConfigForModulesRun: number = 0;
  public compileFilesRun: number = 0;
  public mergeAbcFilesRun: number = 0;

  public total: number = 0;

  public memLow: number = Number.MAX_VALUE;
  public memHigh: number = Number.MIN_VALUE;
}

export class CompileSumData {
  public mem: BaseData = new BaseData();
  public time: CompileSumBaseData = new CompileSumBaseData();
}

export class TimeInfo {
  public logTime1: number = 0;
  public logTime2: number = 0;
  public logTimes: number = 0;
  public logMem1: number = 0;
  public logMem2: number = 0;
  public logMems: number = 0;
}

export class BuildLog {
  public compileSumData: CompileSumData;
  public timeMap: Map<string, TimeInfo>;

  constructor() {
    this.compileSumData = new CompileSumData();
    this.timeMap = new Map();
  }

  start() {
    let currentTime = new Date().getTime();
    let currentMem = process.memoryUsage.rss();
    let info: TimeInfo = new TimeInfo();
    info.logTime1 = currentTime;
    info.logTime2 = currentTime;
    info.logTimes = currentTime;
    info.logMem1 = currentMem;
    info.logMem2 = currentMem;
    info.logMems = currentMem;

    let timeKey = '' + currentTime;
    this.timeMap.set(timeKey, info);
    this.recordMem();
    return timeKey;
  }

  append(src: CompileSingleData, name: string) {
    (this.compileSumData.time as any)[name] += (src.time as any)[name];
    (this.compileSumData.mem as any)[name] += (src.mem as any)[name];
    this.recordMem();
  }

  record(timeKey: string, dst: CompileSingleData | CompileSumData, name: string) {
    let tmp: TimeInfo | undefined = this.timeMap.get(timeKey);
    if (tmp) {
      tmp.logTime2 = new Date().getTime();
      tmp.logMem2 = process.memoryUsage.rss();

      (dst.time as any)[name] = tmp.logTime2 - tmp.logTime1;
      (dst.mem as any)[name] = (tmp.logMem2 > tmp.logMem1) ? (tmp.logMem2 - tmp.logMem1) : 0;

      tmp.logTime1 = tmp.logTime2;
      tmp.logMem1 = tmp.logMem2;
      this.timeMap.set(timeKey, tmp);
    }
    this.recordMem();
  }

  end(timeKey: string, dst: CompileSingleData | CompileSumData, name: string) {
    let tmp: TimeInfo | undefined = this.timeMap.get(timeKey);
    if (tmp) {
      (dst.time as any)[name] += (tmp.logTime1 - tmp.logTimes);
      (dst.mem as any)[name] += (tmp.logMem1 > tmp.logMems) ? (tmp.logMem1 - tmp.logMems) : 0;
    }
    this.recordMem();
  }

  getSumSingle(filePath: string): CompileSingleData {
    let tmp: CompileSingleData = new CompileSingleData();
    tmp.time.file = filePath;
    this.recordMem();
    return tmp;
  }

  recordMem() {
    let rss: number = process.memoryUsage.rss();
    if (rss < this.compileSumData.time.memLow) {
      this.compileSumData.time.memLow = rss;
    }
    if (rss > this.compileSumData.time.memHigh) {
      this.compileSumData.time.memHigh = rss;
    }
  }

  writeSumSingle(logPath: string, res: CompileSingleData) {
    let content =
      `----------------------------------------------------\n` +
      `file:    ${res.time.file}\n` +
      `----------------------time--------------------------\n` +
      `source:  ${res.time.source / 1000} (S)\n` +
      `program: ${res.time.program / 1000} (S)\n` +
      `parse:   ${res.time.parse / 1000} (S)\n` +
      `ui1:     ${res.time.ui1 / 1000} (S)\n` +
      `checker: ${res.time.checker / 1000} (S)\n` +
      `ui2:     ${res.time.ui2 / 1000} (S)\n` +
      `bin:     ${res.time.bin / 1000} (S)\n` +
      `sum:     ${res.time.compileFilesSingle / 1000} (S)\n` +
      `----------------------mem---------------------------\n` +
      `source:  ${Math.round(res.mem.source / 1024 / 1024)} (M)\n` +
      `program: ${Math.round(res.mem.program / 1024 / 1024)} (M)\n` +
      `parse:   ${Math.round(res.mem.parse / 1024 / 1024)} (M)\n` +
      `ui1:     ${Math.round(res.mem.ui1 / 1024 / 1024)} (M)\n` +
      `checker: ${Math.round(res.mem.checker / 1024 / 1024)} (M)\n` +
      `ui2:     ${Math.round(res.mem.ui2 / 1024 / 1024)} (M)\n` +
      `bin:     ${Math.round(res.mem.bin / 1024 / 1024)} (M)\n` +
      `sum:     ${Math.round(res.mem.compileFilesSingle / 1024 / 1024)} (M)\n` +
      `----------------------------------------------------\n\n`;
    fs.appendFileSync(logPath + '_time.log', content, { encoding: 'utf8' });
  }

  writeSum(logPath: string, type: string) {
    let content = `---------------------summary------------------------\n` +
      `   ${new Date()}\n` +
      `----------------------------------------------------\n` +
      `compileFiles size:              ${this.compileSumData.time.size}\n` +
      `memory low:                     ${Math.round(this.compileSumData.time.memLow / 1024 / 1024)} (M)\n` +
      `memory high:                    ${Math.round(this.compileSumData.time.memHigh / 1024 / 1024)} (M)\n`;
    if (type == '' || type == 'decl') {
      content += `---------------------decl---------------------------\n` +
        `generateModuleInfos:            ${this.compileSumData.time.generateModuleInfosDecl / 1000} (S)\n` +
        `generateArkTSConfigForModules:  ${this.compileSumData.time.generateArkTSConfigForModulesDecl / 1000} (S)\n` +
        `compileFiles:                   ${this.compileSumData.time.compileFilesDecl / 1000} (S)\n` +
        `----------------------------------------------------\n\n`;
    }
    if (type == '' || type == 'run') {
      content += `---------------------run----------------------------\n` +
        `generateModuleInfos:            ${this.compileSumData.time.generateModuleInfosRun / 1000} (S)\n` +
        `generateArkTSConfigForModules:  ${this.compileSumData.time.generateArkTSConfigForModulesRun / 1000} (S)\n` +
        `compileFiles:                   ${this.compileSumData.time.compileFilesRun / 1000} (S)\n` +
        `mergeAbcFiles:                  ${this.compileSumData.time.mergeAbcFilesRun / 1000} (S)\n`;

      content += `---------------------compile------------------------\n` +
        `total:                 ${this.compileSumData.time.total}\n` +
        `----------------------time--------------------------\n` +
        `program:               ${this.compileSumData.time.program / 1000} (S)\n` +
        `parse:                 ${this.compileSumData.time.parse / 1000} (S)\n` +
        `ui1:                   ${this.compileSumData.time.ui1 / 1000} (S)\n` +
        `checker:               ${this.compileSumData.time.checker / 1000} (S)\n` +
        `ui2:                   ${this.compileSumData.time.ui2 / 1000} (S)\n` +
        `ui:                    ${(this.compileSumData.time.ui1 + this.compileSumData.time.ui2) / 1000} (S)\n` +
        `bin:                   ${this.compileSumData.time.bin / 1000} (S)\n` +
        `compileFilesSingle:    ${this.compileSumData.time.compileFilesSingle / 1000} (S)\n` +
        `----------------------mem---------------------------\n` +
        `program:               ${Math.round(this.compileSumData.mem.program / 1024 / 1024)} (M)\n` +
        `parse:                 ${Math.round(this.compileSumData.mem.parse / 1024 / 1024)} (M)\n` +
        `ui1:                   ${Math.round(this.compileSumData.mem.ui1 / 1024 / 1024)} (M)\n` +
        `checker:               ${Math.round(this.compileSumData.mem.checker / 1024 / 1024)} (M)\n` +
        `ui2:                   ${Math.round(this.compileSumData.mem.ui2 / 1024 / 1024)} (M)\n` +
        `ui:                    ${Math.round((this.compileSumData.mem.ui1 + this.compileSumData.mem.ui2) / 1024 / 1024)} (M)\n` +
        `bin:                   ${Math.round(this.compileSumData.mem.bin / 1024 / 1024)} (M)\n` +
        `----------------------------------------------------\n\n` +
        `================================================================================================\n\n`;
    }
    fs.appendFileSync(logPath + '_time.log', content, { encoding: 'utf8' });
  }
}