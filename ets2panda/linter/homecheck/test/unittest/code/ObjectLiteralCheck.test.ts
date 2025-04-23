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

import { assert, beforeAll, describe, test, expect } from 'vitest';
import { CHECK_MODE, testCaseCheck } from './common/testCommon';
import path from 'path';
import { ObjectLiteralCheck } from '../../../src/checker/migration/ObjectLiteralCheck';
import { Rule } from '../../../src/Index';
import { CheckEntry } from '../../../src/utils/common/CheckEntry';

let realPath: string = '';
let checkEntry: CheckEntry;
beforeAll(async () => {
    const rule: Rule = new Rule('@migration/arkts-obj-literal-generate-class-instance');
    checkEntry = await testCaseCheck('./test/unittest/sample/ObjectLiteralCheck', rule, CHECK_MODE.PROJECT2CHECK, ObjectLiteralCheck);
    realPath = checkEntry.scene.getRealProjectDir();
})

describe('ObjectLiteralTest', () => {
    test('ObjectLiteralTest_001', () => {
        const detectFile: string = path.join(realPath, 'ets', 'Base1.ets');
        let detectFileReports = checkEntry.projectCheck.issues.filter((issue) => (issue.defect.mergeKey.startsWith(detectFile))
            && (issue.defect.fixKey.includes('20%16%'))
            && (issue.defect.description === 'Object literal shall generate instance of a specific class (arkts-obj-literal-generate-class-instance)')
        );
        expect(detectFileReports.length).toBe(1);
    });

    test('ObjectLiteralTest_002', () => {
        const detectFile: string = path.join(realPath, 'ets', 'Base2.ets');
        let detectFileReports = checkEntry.projectCheck.issues.filter((issue) => (issue.defect.mergeKey.startsWith(detectFile))
            && (issue.defect.fixKey.includes('20%16%')));
        expect(detectFileReports.length).toBe(1);
    });

    test('ObjectLiteralTest_003', () => {
        const detectFile: string = path.join(realPath, 'ets', 'ReturnValue.ets');
        let detectFileReports = checkEntry.projectCheck.issues.filter((issue) => (issue.defect.mergeKey.startsWith(detectFile))
            && (issue.defect.fixKey.includes('20%16%')));
        expect(detectFileReports.length).toBe(1);
    });

    test('ObjectLiteralTest_004', () => {
        const detectFile: string = path.join(realPath, 'ets', 'Parameter.ets');
        let detectFileReports = checkEntry.projectCheck.issues.filter((issue) => (issue.defect.mergeKey.startsWith(detectFile))
            && (issue.defect.fixKey.includes('21%16%')));
        expect(detectFileReports.length).toBe(1);
    });

    test('ObjectLiteralTest_005', () => {
        const detectFile: string = path.join(realPath, 'ets', 'ExceedDepthLimit.ets');
        let detectFileReports = checkEntry.projectCheck.issues.filter((issue) => (issue.defect.mergeKey.startsWith(detectFile))
            && (issue.defect.fixKey.includes('37%11%')));
        expect(detectFileReports.length).toBe(1);
    });

    test('ObjectLiteralTest_006', () => {
        const detectFile: string = path.join(realPath, 'ets', 'Cond1.ets');
        let detectFileReports = checkEntry.projectCheck.issues.filter((issue) => (issue.defect.mergeKey.startsWith(detectFile))
            && (issue.defect.fixKey.includes('21%16%')));
        expect(detectFileReports.length).toBe(1);
    });

    test('ObjectLiteralTest_007', () => {
        const detectFile: string = path.join(realPath, 'ets', 'Cond2.ets');
        let detectFileReports = checkEntry.projectCheck.issues.filter((issue) => (issue.defect.mergeKey.startsWith(detectFile))
            && (issue.defect.fixKey.includes('21%16%')));
        expect(detectFileReports.length).toBe(1);
    });
})