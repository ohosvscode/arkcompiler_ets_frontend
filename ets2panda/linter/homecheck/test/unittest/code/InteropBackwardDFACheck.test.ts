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
import { InteropBackwardDFACheck } from '../../../src/checker/migration/InteropBackwardDFACheck';
import { Rule } from '../../../src/Index';
import { CheckEntry } from '../../../src/utils/common/CheckEntry';
import path from 'path';

let realPath: string = '';
let checkEntry: CheckEntry;

beforeAll(async () => {
    const rule: Rule = new Rule('');
    checkEntry = await testCaseCheck('./test/unittest/sample/InteropBackwardDFACheck', rule, CHECK_MODE.PROJECT2CHECK, InteropBackwardDFACheck);
    realPath = checkEntry.scene.getRealProjectDir();
})


describe('InteropBackwardDFATest', () => {
    test('case 01', async () => {
        const detectFile: string = path.join(realPath, '1.0import1.2', 'interop-dynamic-Object-builtin-methods', 'ets', 'file1.ets');
        let detectFileReports = checkEntry.projectCheck.issues.filter((issue) => (issue.defect.mergeKey.startsWith(detectFile)));
        expect(detectFileReports.length).toBe(9);
    });

    test('case 02', async () => {
        const detectFile: string = path.join(realPath, '1.0import1.2', 'interop-dynamic-Reflect-builtin-methods', 'ets', 'file2.ets');
        let detectFileReports = checkEntry.projectCheck.issues.filter((issue) => (issue.defect.mergeKey.startsWith(detectFile)));
        expect(detectFileReports.length).toBe(8);
    });

    test('case 03', async () => {
        const detectFile: string = path.join(realPath, '1.0import1.2', 'interop-static-Object-builtin-methods', 'ets', 'file1.ets');
        let detectFileReports = checkEntry.projectCheck.issues.filter((issue) => (issue.defect.mergeKey.startsWith(detectFile)));
        expect(detectFileReports.length).toBe(4);
    });

    test('case 04', async () => {
        const detectFile: string = path.join(realPath, '1.0import1.2', 'interop-static-Reflect-builtin-methods', 'ets', 'file1.ets');
        let detectFileReports = checkEntry.projectCheck.issues.filter((issue) => (issue.defect.mergeKey.startsWith(detectFile)));
        expect(detectFileReports.length).toBe(3);
    });

    test('case 05', async () => {
        const detectFile: string = path.join(realPath, '1.2import1.0', 'interop-dynamic-Object-builtin-methods', 'ets', 'file1.ets');
        let detectFileReports = checkEntry.projectCheck.issues.filter((issue) => (issue.defect.mergeKey.startsWith(detectFile)));
        expect(detectFileReports.length).toBe(9);
    });

    test('case 06', async () => {
        const detectFile: string = path.join(realPath, '1.2import1.0', 'interop-dynamic-Reflect-builtin-methods', 'ets', 'file2.ets');
        let detectFileReports = checkEntry.projectCheck.issues.filter((issue) => (issue.defect.mergeKey.startsWith(detectFile)));
        expect(detectFileReports.length).toBe(8);
    });

    test('case 07', async () => {
        const detectFile: string = path.join(realPath, '1.2importts', 'interop-static-Object-builtin-methods', 'ets', 'file1.ts');
        let detectFileReports = checkEntry.projectCheck.issues.filter((issue) => (issue.defect.mergeKey.startsWith(detectFile)));
        expect(detectFileReports.length).toBe(9);
    });

    test('case 08', async () => {
        const detectFile: string = path.join(realPath, '1.2importts', 'interop-static-Reflect-builtin-methods', 'ets', 'file1.ts');
        let detectFileReports = checkEntry.projectCheck.issues.filter((issue) => (issue.defect.mergeKey.startsWith(detectFile)));
        expect(detectFileReports.length).toBe(9);
    });

    test('case 09', async () => {
        const detectFile: string = path.join(realPath, '1.2importjs', 'interop-dynamic-Object-builtin-methods', 'ets', 'file1.js');
        let detectFileReports = checkEntry.projectCheck.issues.filter((issue) => (issue.defect.mergeKey.startsWith(detectFile)));
        expect(detectFileReports.length).toBe(9);
    });

    test('case 10', async () => {
        const detectFile: string = path.join(realPath, '1.2importjs', 'interop-dynamic-Reflect-builtin-methods', 'ets', 'file1.js');
        let detectFileReports = checkEntry.projectCheck.issues.filter((issue) => (issue.defect.mergeKey.startsWith(detectFile)));
        expect(detectFileReports.length).toBe(9);
    });
})