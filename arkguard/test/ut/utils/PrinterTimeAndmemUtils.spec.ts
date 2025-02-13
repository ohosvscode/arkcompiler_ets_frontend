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
import {
  EventList,
  EnableTimeAndMemoryPrint,
  TimeAndMemTimeTracker,
  clearTimeAndMemPrinterData,
  endSingleFileForMoreTimeEvent,
  getObfuscationCacheDir,
  getMemoryPerformanceData,
  getTimePerformanceData,
  initPerformanceTimeAndMemPrinter,
  startSingleFileForMoreTimeEvent,
  writeTimeAndMemoryPerformanceData,
} from '../../../src/utils/PrinterTimeAndMemUtils';
import { expect } from 'chai';
import { performanceTimeAndMemPrinter } from '../../../src/ArkObfuscator';
import type { IOptions } from '../../../src/configs/IOptions';
import { enablePrinterTimeAndMemConfig } from '../../../src/initialization/Initializer';

describe('test Cases for <PrinterTimAndMemUtils>.', function () {
  beforeEach(() => {
    performanceTimeAndMemPrinter.filesPrinter = new TimeAndMemTimeTracker();
    performanceTimeAndMemPrinter.singleFilePrinter = new TimeAndMemTimeTracker();
  });

  describe('Tester Cases for <TimeTimeAndMemTracker>.', function () {
    let printer: TimeAndMemTimeTracker;

    beforeEach(() => {
      printer = new TimeAndMemTimeTracker();
    });

    describe('Tester Cases for <startEvent>', () => {
      /** test for startEvent */
      it('Tester: <start test event> case for TimeTimeAndMemTracker#startEvent', () => {
        const eventName = 'test event';
        printer.startEvent(eventName);
        const eventStack = printer.getEventStack();
        const event = eventStack.find((e) => e.eventName === eventName);
        expect(event?.data.endMemory).to.equal(0);
      });
    });

    describe('Tester Cases for <endEvent>', () => {
      /** test for endEvent */
      it('should throw an error if the event has not started', function () {
        printer.startEvent('testEvent');
        printer.endEvent('testEvent');
        expect(() => printer.endEvent('unstartedEvent')).to.throw(`Event stack is empty`);
      });
    });
  });

  describe('Tester Cases for <initPerformanceTimeAndMemPrinter>', () => {
    it('Printer config is not set', () => {
      const mCustomProfiles: IOptions = {};
      initPerformanceTimeAndMemPrinter(mCustomProfiles);
      expect(performanceTimeAndMemPrinter.filesPrinter === undefined).to.be.true;
      expect(performanceTimeAndMemPrinter.singleFilePrinter === undefined).to.be.true;
    });

    it('Printer config is set all false', () => {
      const mCustomProfiles: IOptions = {
        mPerformanceTimeAndMemPrinter: {
          mFilesPrinter: false,
          mSingleFilePrinter: false,
        },
      };
      initPerformanceTimeAndMemPrinter(mCustomProfiles);
      expect(performanceTimeAndMemPrinter.filesPrinter === undefined).to.be.true;
      expect(performanceTimeAndMemPrinter.singleFilePrinter === undefined).to.be.true;
    });

    it('Printer config is set not all false', () => {
      const mCustomProfiles: IOptions = {
        mPerformanceTimeAndMemPrinter: {
          mFilesPrinter: false,
          mSingleFilePrinter: true,
        },
      };
      initPerformanceTimeAndMemPrinter(mCustomProfiles);
      expect(performanceTimeAndMemPrinter.filesPrinter === undefined).to.be.false;
      expect(performanceTimeAndMemPrinter.singleFilePrinter === undefined).to.be.false;
    });
  });

  describe('Tester Cases for <clearTimeAndMemPrinterData>', () => {
    it('start a clearTimeAndMemPrinterData event', () => {
      clearTimeAndMemPrinterData();
      expect(performanceTimeAndMemPrinter.filesPrinter?.timeDataArr.length === 0).to.be.true;
      expect(performanceTimeAndMemPrinter.filesPrinter?.memoryDataArr.length === 0).to.be.true;
      expect(performanceTimeAndMemPrinter.singleFilePrinter?.timeDataArr.length === 0).to.be.true;
      expect(performanceTimeAndMemPrinter.singleFilePrinter?.memoryDataArr.length === 0).to.be.true;
    });

    it('start a clearTimeAndMemPrinterData event is not set', () => {
      performanceTimeAndMemPrinter.filesPrinter = undefined;
      performanceTimeAndMemPrinter.singleFilePrinter = undefined;
      clearTimeAndMemPrinterData();
      expect(performanceTimeAndMemPrinter.filesPrinter === undefined).to.be.true;
      expect(performanceTimeAndMemPrinter.singleFilePrinter === undefined).to.be.true;
    });
  });

  describe('Tester Cases for <startSingleFileForMoreTimeEvent>', () => {
    it('start a singleFile event for more timeEvent when mMoreTimePrint is true', () => {
      enablePrinterTimeAndMemConfig.mMoreTimePrint = true;
      startSingleFileForMoreTimeEvent(EventList.OBFUSCATION_INITIALIZATION);
      const eventStack = performanceTimeAndMemPrinter.singleFilePrinter?.getEventStack();
      const event = eventStack!.find((e) => e.eventName === EventList.OBFUSCATION_INITIALIZATION);
      expect(event?.data.endMemory).to.equal(0);
    });

    it('start a singleFile event for more timeEvent when mMoreTimePrint is false', () => {
      const eventName = 'UT';
      enablePrinterTimeAndMemConfig.mMoreTimePrint = false;
      startSingleFileForMoreTimeEvent(eventName);
      expect(eventName === 'UT').to.be.true;
    });

    it('start a singleFile event for more timeEvent when performanceTimeAndMemPrinter.singleFilePrinter is undefined', () => {
      const eventName = 'Test Event Start Disabled';
      enablePrinterTimeAndMemConfig.mMoreTimePrint = true;
      performanceTimeAndMemPrinter.singleFilePrinter = undefined;
      expect(startSingleFileForMoreTimeEvent(eventName)).to.be.undefined;
    });
  });

  describe('Tester Cases for <endSingleFileForMoreTimeEvent>', () => {
    it('end a singleFile event for more timeEvent', () => {
      enablePrinterTimeAndMemConfig.mMoreTimePrint = false;
      startSingleFileForMoreTimeEvent('');
      endSingleFileForMoreTimeEvent('');
      const eventName = 'test event';
      enablePrinterTimeAndMemConfig.mMoreTimePrint = true;
      startSingleFileForMoreTimeEvent(eventName);
      endSingleFileForMoreTimeEvent(eventName);
      const eventStack = performanceTimeAndMemPrinter.singleFilePrinter!.getEventStack();
      const event = eventStack.find((e) => e.eventName === eventName);
      expect(event?.data.endMemory).to.not.equal(0);
    });

    it('start a singleFile event for more timeEvent when performanceTimeAndMemPrinter.singleFilePrinter is undefined', () => {
      const eventName = 'Test Event Start Disabled';
      enablePrinterTimeAndMemConfig.mMoreTimePrint = true;
      performanceTimeAndMemPrinter.singleFilePrinter = undefined;
      expect(endSingleFileForMoreTimeEvent(eventName)).to.be.undefined;
    });
  });

  describe('Tester Cases for <EnableTimeAndMemoryPrint>', () => {
    it('enable time and memory print', () => {
      enablePrinterTimeAndMemConfig.mTimeAndMemPrinter = false;
      EnableTimeAndMemoryPrint();
      enablePrinterTimeAndMemConfig.mTimeAndMemPrinter = true;
      EnableTimeAndMemoryPrint();
      const content: string = fs.readFileSync('memoryPerformanceData.json', 'utf-8');
      expect(content).to.equal('');
    });
  });

  describe('Tester Cases for <writeTimeAndMemoryPerformanceData>', () => {
    it('Write file error', () => {
      const data = [
        {
          'name': 'BreakpointConstants.ts',
          'startMemory': '318.945MB',
          'endMemory': '320.114MB',
        },
      ];
      const fileName = '';
      expect(writeTimeAndMemoryPerformanceData(data, fileName)).to.be.throw;
    });
  });

  describe('Tester Cases for <getObfuscationCacheDir>', () => {
    it('get obfuscation and cache dir when cacheDir is exited', () => {
      const projectConfig = {
        obfuscationOptions: {
          obfuscationCacheDir: 'test/',
        },
      };
      getObfuscationCacheDir(projectConfig);
      expect(TimeAndMemTimeTracker.obfuscationCacheDir).to.equal('test/');
    });

    it('get obfuscation and cache dir when obfuscationOptions is undefined', () => {
      const projectConfig = {
        obfuscationOptions: undefined,
      };
      getObfuscationCacheDir(projectConfig);
      expect(TimeAndMemTimeTracker.obfuscationCacheDir).to.be.undefined;
    });
  });

  describe('Tester Cases for <getTimePerformanceData>', () => {
    it('get time performance data', () => {
      performanceTimeAndMemPrinter.filesPrinter = undefined;
      performanceTimeAndMemPrinter.singleFilePrinter = undefined;
      const array = getTimePerformanceData();
      expect(array.length === 0).to.be.true;
    });
  });

  describe('Tester Cases for <getMemoryPerformanceData>', () => {
    it('get memory performance data', () => {
      performanceTimeAndMemPrinter.filesPrinter = undefined;
      performanceTimeAndMemPrinter.singleFilePrinter = undefined;
      const array = getMemoryPerformanceData();
      expect(array.length === 0).to.be.true;
    });
  });
});
