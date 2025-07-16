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
import path from 'path';
import { RECORD_TYPE } from './types'

export class TimeMemData {
  public startTime: number = 0;
  public endtime: number = 0;
  public time: number = 0;
  public startMem: number = 0;
  public endMem:number = 0;
  public mem: number = 0;
}

export class SingleData {
  public time: number = 0;
  public mem: number = 0;
}

export class CompileSingleData {
  private timeMemMap: Map<string, SingleData>;
  private totalTime: number = 0;
  private startTime: number = 0;
  private startMem: number = 0;
  private file: string = '';
  private recordType: RECORD_TYPE;

  constructor(file: string, recordType?: RECORD_TYPE) {
    this.file = file;
    this.timeMemMap = new Map<string, SingleData>();
    this.recordType = recordType ?? RECORD_TYPE.DEFAULT_TYPE;
  }

  public record(startKey: string, lastEndKey: string = '') {
    if (this.recordType == RECORD_TYPE.DEFAULT_TYPE) {
      return;
    }
    let currentTime = new Date().getTime();
    let currentMem = process.memoryUsage.rss();
    let tmp: SingleData | undefined = this.timeMemMap.get(lastEndKey);
    if (tmp) {
      tmp.time = currentTime - this.startTime;
      tmp.mem = (currentMem > this.startMem) ? (currentMem- this.startMem) : 0; ;
      this.timeMemMap.set(lastEndKey, tmp);
    }

    if (startKey == '') {
      return;
    }

    let tmp1: SingleData | undefined = this.timeMemMap.get(startKey);
    if (tmp1 == undefined) {
      this.startTime = currentTime;
      this.startMem = currentMem;
      let data: SingleData = new SingleData();
      data.time = 0;
      data.mem = 0;
      this.timeMemMap.set(startKey, data);
    }
  }

  writeSumSingle(cachePath: string, deputyName: string = '') {
    if (this.recordType == RECORD_TYPE.DEFAULT_TYPE) {
      return;
    }
    const csvData: string[] = [
      "timeKey, time(ms), mem(M)"
    ];
    this.timeMemMap.forEach((v: SingleData, k: string) => {
      let element = `${k}` +', ' + `${v.time}` + 'ms' + ', ' + `${Math.round(v.mem / 1024 / 1024)}` + 'M' ;
      csvData.push(element);
    });
    let name = path.basename(this.file)
    let currentExt = path.extname(name)
    let fileWithoutExt = name.substring(0, name.lastIndexOf(currentExt));
    let fileName = `${fileWithoutExt}`+ deputyName +'_time_mem.csv';
    let filePath = path.join(cachePath, fileName);
    csvData.forEach(row => {
        fs.appendFileSync(filePath, `${row}\n`);
    });
  }
}


export class RecordTimeMem {
  private static instance: RecordTimeMem | undefined;
  private compileType: string = '';
  private memLow: number = 0;
  private memHigh: number = 0;
  private timeMemMap: Map<string, TimeMemData>;
  private recordType: RECORD_TYPE = RECORD_TYPE.DEFAULT_TYPE;

  public static getInstance(): RecordTimeMem {
      if (!RecordTimeMem.instance) {
        RecordTimeMem.instance = new RecordTimeMem();
      }
      return RecordTimeMem.instance;
  }

  private constructor() {
    this.memLow = process.memoryUsage.rss();
    this.timeMemMap = new Map<string, TimeMemData>();
  }

  public setCompileType(type: string) {
    this.compileType = type;
  }

  public initRecordType(recordType: RECORD_TYPE) {
    this.recordType = recordType;
  }

  public start(timeKey: string) {
    if (this.recordType == RECORD_TYPE.DEFAULT_TYPE) {
      return;
    }
    let currentTime = new Date().getTime();
    let currentMem = process.memoryUsage.rss();
    let tmp: TimeMemData | undefined = this.timeMemMap.get(timeKey);
    if (tmp) {
      tmp.startTime = currentTime;
      tmp.startMem = currentMem;
      this.timeMemMap.set(timeKey, tmp);
    } else {
      let data: TimeMemData = new TimeMemData();
      data.startTime = currentTime;
      data.endMem = currentMem;
      this.timeMemMap.set(timeKey, data);
    }
    this.recordMem();
  }

  public end(timeKey: string) {
    if (this.recordType == RECORD_TYPE.DEFAULT_TYPE) {
      return;
    }
    let currentTime = new Date().getTime();
    let currentMem = process.memoryUsage.rss();
    let tmp: TimeMemData | undefined = this.timeMemMap.get(timeKey);
    if (tmp) {
      tmp.endtime = currentTime;
      tmp.endMem = currentMem;
      tmp.time = tmp.endtime - tmp.startTime;
      tmp.mem = (tmp.endMem > tmp.startMem) ? (tmp.endMem - tmp.startMem) : 0;
      this.timeMemMap.set(timeKey, tmp);
    }
    this.recordMem();
  }


  private recordMem() {
    let rss: number = process.memoryUsage.rss();
    if (rss < this.memLow) {
      this.memLow = rss;
    }
    if (rss > this.memHigh) {
      this.memHigh = rss;
    }
  }

  writeDataCsv(filePath: string, data: any[]) {
    const content = data.map(row => {
        return Object.values(row).join(',');
    }).join('\n');
    fs.writeFile(filePath, content, (err) => {
        if (err) {
            console.error('Error writing file:', err);
        }
    });
  }

  writeSum(cachePath: string) {
    if (this.recordType == RECORD_TYPE.DEFAULT_TYPE) {
      return;
    }
    const csvData: any[] = [];
    csvData.push({ timeKey: `memory low`, time: 'undefined', mem: `${Math.round(this.memLow / 1024 / 1024)}` + 'M' });
    csvData.push({ timeKey: `memory high`, time: 'undefined', mem: `${Math.round(this.memHigh / 1024 / 1024)}` + 'M' });
    csvData.push({ timeKey: `timeKey`, time: `time` + '(ms)', mem: `mem` + '(M)' });
    this.timeMemMap.forEach((v: TimeMemData, k: string) => {
      let element = { timeKey: `${k}`, time: `${v.time}` + 'ms', mem: `${Math.round(v.mem / 1024 / 1024)}` + 'M' };
      csvData.push(element);
    })
    let fileName = `${this.compileType}`+'_time_mem.csv';
    let filePath = path.join(cachePath, fileName);
    this.writeDataCsv(filePath, csvData);
  }
}
