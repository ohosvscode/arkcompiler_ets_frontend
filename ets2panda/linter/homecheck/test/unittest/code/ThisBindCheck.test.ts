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

import { assert, beforeAll, describe, test } from 'vitest';
import { CHECK_MODE, testCaseCheck } from './common/testCommon';
import path from 'path';
import { ThisBindCheck } from '../../../src/checker/migration/ThisBindCheck';
import { Rule } from '../../../src/Index';
import { CheckEntry } from '../../../src/utils/common/CheckEntry';

let realPath: string = '';
let checkEntry: CheckEntry;
const ARKTS_RULE_ID = '@migration/arkts-instance-method-bind-this'
const ARKUI_RULE_ID = '@migration/arkui-buildparam-passing';

beforeAll(async () => {
    const rule: Rule = new Rule(ARKTS_RULE_ID);
    checkEntry = await testCaseCheck('./test/unittest/sample/ThisBindCheck', rule, CHECK_MODE.FILE2CHECK, ThisBindCheck);
    realPath = checkEntry.scene.getRealProjectDir();
})

describe('ThisBindTest', () => {
    test('ThisBindTest_001', () => {
        const detectFile: string = path.join(realPath, 'ets', 'Unbound.ets');
        const expectReportList = ['25%22%'];
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');
        assert.equal(detectFileReport?.issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        detectFileReport?.issues.forEach((issue, index) => {
            assert.include(issue.defect.fixKey, expectReportList[index]);
            assert.equal(issue.defect.ruleId, ARKTS_RULE_ID);
            assert.equal(issue.defect.description, `Instance method shall bind the \'this\' by default (arkts-instance-method-bind-this)`);
        });
    });

    test('ThisBindTest_002', () => {
        const detectFile: string = path.join(realPath, 'ets', 'Unbound_AsParameter.ets');
        const expectReportList = ['26%5%'];
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');
        assert.equal(detectFileReport?.issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        detectFileReport?.issues.forEach((issue, index) => {
            assert.include(issue.defect.fixKey, expectReportList[index]);
            assert.equal(issue.defect.ruleId, ARKTS_RULE_ID);
        });
    });

    test('ThisBindTest_003', () => {
        const detectFile: string = path.join(realPath, 'ets', 'Unbound_FuncNotUseThis.ets');
        const detectedFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.equal(detectedFileReport?.issues.length, 0, 'The number of reported line should be 0.');
    });

    test('ThisBindTest_004', () => {
        const detectFile: string = path.join(realPath, 'ets', 'Unbound_ReadProperty.ets');
        const detectedFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.equal(detectedFileReport?.issues.length, 0, 'The number of reported line should be 0.');
    });

    test('ThisBindTest_005', () => {
        const detectFile: string = path.join(realPath, 'ets', 'BoundByAPI.ets');
        const detectedFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.equal(detectedFileReport?.issues.length, 0, 'The number of reported line should be 0.');
    });

    test('ThisBindTest_006', () => {
        const detectFile: string = path.join(realPath, 'ets', 'BoundByArrowFunction.ets');
        const detectedFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.equal(detectedFileReport?.issues.length, 0, 'The number of reported line should be 0.');
    });

    test('ThisBindTest_007', () => {
        const detectFile: string = path.join(realPath, 'ets', 'Closure.ets');
        const expectReportList = ['27%14%'];
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');
        assert.equal(detectFileReport?.issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        detectFileReport?.issues.forEach((issue, index) => {
            assert.include(issue.defect.fixKey, expectReportList[index]);
            assert.equal(issue.defect.ruleId, ARKTS_RULE_ID);
        });
    });

    test('ThisBindTest_008', () => {
        const detectFile: string = path.join(realPath, 'ets', 'GlobalThis.ets');
        const expectReportList = ['25%16%'];
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');
        assert.equal(detectFileReport?.issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        detectFileReport?.issues.forEach((issue, index) => {
            assert.include(issue.defect.fixKey, expectReportList[index]);
            assert.equal(issue.defect.ruleId, ARKTS_RULE_ID);
        });
    });

    test('ThisBindTest_009', () => {
        const detectFile: string = path.join(realPath, 'ets', 'UseInCond.ets');
        const detectedFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.equal(detectedFileReport?.issues.length, 0, 'The number of reported line should be 0.');
    });

    test('ThisBindTest_010', () => {
        const detectFile: string = path.join(realPath, 'ets', 'Container.ets');
        const expectReportList = ['33%18%'];
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');
        assert.equal(detectFileReport?.issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        detectFileReport?.issues.forEach((issue, index) => {
            assert.include(issue.defect.fixKey, expectReportList[index]);
            assert.equal(issue.defect.ruleId, ARKUI_RULE_ID);
        });
    });

    test('ThisBindTest_011', () => {
        const detectFile: string = path.join(realPath, 'ets', 'BoundByNewObject.ets');
        const detectedFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.equal(detectedFileReport?.issues.length, 0, 'The number of reported line should be 0.');
    });

    test('ThisBindTest_012', () => {
        const detectFile: string = path.join(realPath, 'ets', 'BuildParam1.ets');
        const expectReportList = ['29%18%'];
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');
        assert.equal(detectFileReport?.issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        detectFileReport?.issues.forEach((issue, index) => {
            assert.include(issue.defect.fixKey, expectReportList[index]);
            assert.equal(issue.defect.ruleId, ARKUI_RULE_ID);
        });
    });

    test('ThisBindTest_013', () => {
        const detectFile: string = path.join(realPath, 'ets', 'BuildParam2.ets');
        const expectReportList = ['29%18%'];
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');
        assert.equal(detectFileReport?.issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        detectFileReport?.issues.forEach((issue, index) => {
            assert.include(issue.defect.fixKey, expectReportList[index]);
            assert.equal(issue.defect.ruleId, ARKUI_RULE_ID);
        });
    });
})