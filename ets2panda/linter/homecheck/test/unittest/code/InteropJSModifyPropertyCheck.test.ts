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

import { beforeAll, describe, test, expect } from 'vitest';
import { CHECK_MODE, testCaseCheck } from './common/testCommon';
import { InteropJSModifyPropertyCheck } from '../../../src/checker/migration/InteropJSModifyPropertyCheck';
import { Rule } from '../../../src/Index';
import { CheckEntry } from '../../../src/utils/common/CheckEntry';
import path from 'path';

let realPath: string = '';
let checkEntry: CheckEntry;

beforeAll(async () => {
    const rule: Rule = new Rule('');
    checkEntry = await testCaseCheck('./test/unittest/sample/InteropJSModifyPropertyCheck', rule, CHECK_MODE.PROJECT2CHECK, InteropJSModifyPropertyCheck);
    realPath = checkEntry.scene.getRealProjectDir();
})

describe('InteropJSModifyPropertyTest', () => {
    test('case 01', async () => {
        const detectFile: string = path.join(realPath, 'ets', 'normal.js');
        let detectFileReports = checkEntry.projectCheck.issues.filter((issue) => (issue.defect.mergeKey.startsWith(detectFile)));
        expect(detectFileReports.length).toBe(4);
    });

    test('case 02', async () => {
        const detectFile: string = path.join(realPath, 'ets', 'interprocedual.js');
        let detectFileReports = checkEntry.projectCheck.issues.filter((issue) => (issue.defect.mergeKey.startsWith(detectFile)));
        expect(detectFileReports.length).toBe(4);
    });

    test('case 03', async () => {
        const detectFile: string = path.join(realPath, 'ets', 'cycle.js');
        let detectFileReports = checkEntry.projectCheck.issues.filter((issue) => (issue.defect.mergeKey.startsWith(detectFile)));
        expect(detectFileReports.length).toBe(4);
    });

    test('case 04', async () => {
        const detectFile: string = path.join(realPath, 'ets', 'exceed_limit.js');
        let detectFileReports = checkEntry.projectCheck.issues.filter((issue) => (issue.defect.mergeKey.startsWith(detectFile)));
        expect(detectFileReports.length).toBe(8);
    });

    test('case 05', async () => {
        const detectFile: string = path.join(realPath, 'ets', 'cycle2.js');
        let detectFileReports = checkEntry.projectCheck.issues.filter((issue) => (issue.defect.mergeKey.startsWith(detectFile)));
        expect(detectFileReports.length).toBe(4);
    });

    test('case 06', async () => {
        const detectFile: string = path.join(realPath, 'ets', 'jstype.js');
        let detectFileReports = checkEntry.projectCheck.issues.filter((issue) => (issue.defect.mergeKey.startsWith(detectFile)));
        expect(detectFileReports.length).toBe(0);
    });
})