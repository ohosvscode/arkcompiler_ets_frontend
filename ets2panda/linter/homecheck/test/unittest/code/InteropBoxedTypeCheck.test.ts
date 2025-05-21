/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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
import { IssueReport, Rule } from '../../../src/Index';
import { CheckEntry } from '../../../src/utils/common/CheckEntry';
import { InteropBoxedTypeCheck } from "../../../src/checker/migration/InteropBoxedTypeCheck";
import { File2Check } from "../../../src/model/File2Check";

let realPath: string = '';
let checkEntry: CheckEntry;

beforeAll(async () => {
    const rule: Rule = new Rule('');
    checkEntry = await testCaseCheck('./test/unittest/sample/InteropBoxedTypeCheck', rule, CHECK_MODE.FILE2CHECK, InteropBoxedTypeCheck);
    realPath = checkEntry.scene.getRealProjectDir();
})

function getIssuesWithRuleID(fileCheck: File2Check, ruleId: string): IssueReport[] {
    let matchedIssues: IssueReport[] = [];
    const issues: IssueReport[] = fileCheck.issues;
    issues.forEach(issue => {
        if (issue.defect.ruleId === ruleId) {
            matchedIssues.push(issue);
        }
    });
    return matchedIssues;
}

describe('InteropBoxedTypeCheck', () => {
    test('case1: ArkTS1.2 import TS Class and Namesapce', () => {
        const ruleId = '@migration/interop-typeof-boxed-types-arkts2-import-ts-check';
        const expectReportList = [`18%10%10%${ruleId}`, `19%5%5%${ruleId}`, `27%10%10%${ruleId}`, `28%5%5%${ruleId}`, `29%5%5%${ruleId}`];
        const expectDesc = 'Could not import object with boxed type from typescript(interop-typeof-boxed-types)';
        const detectFile: string = path.join(realPath, 'baseArkTS2.ets');
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');

        const issues: IssueReport[] = getIssuesWithRuleID(detectFileReport!, ruleId);
        assert.equal(issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        issues.forEach((issue, index) => {
            assert.equal(issue.defect.fixKey, expectReportList[index]);
            assert.equal(issue.defect.description, expectDesc);
        });
    });

    test('case2: ArkTS1.2 import ArkTS1.1 Method', () => {
        const ruleId = '@migration/interop-typeof-boxed-types-arkts2-import-arkts1-check';
        const expectReportList = [`22%10%10%${ruleId}`, `23%5%5%${ruleId}`, `24%5%5%${ruleId}`];
        const expectDesc = 'Could not import object with boxed type from arkts1.1(interop-typeof-boxed-types)';
        const detectFile: string = path.join(realPath, 'baseArkTS2.ets');
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');

        const issues: IssueReport[] = getIssuesWithRuleID(detectFileReport!, ruleId);
        assert.equal(issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        issues.forEach((issue, index) => {
            assert.equal(issue.defect.fixKey, expectReportList[index]);
            assert.equal(issue.defect.description, expectDesc);
        });
    });

    test('case3: ArkTS1.2 import JS Method', () => {
        const ruleId = '@migration/interop-typeof-boxed-types-arkts2-import-js-check';
        const expectReportList = [`32%8%8%${ruleId}`];
        const expectDesc = 'Could not import object with boxed type from javascript(interop-typeof-boxed-types)';
        const detectFile: string = path.join(realPath, 'baseArkTS2.ets');
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');

        const issues: IssueReport[] = getIssuesWithRuleID(detectFileReport!, ruleId);
        assert.equal(issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        issues.forEach((issue, index) => {
            assert.equal(issue.defect.fixKey, expectReportList[index]);
            assert.equal(issue.defect.description, expectDesc);
        });
    });

    test('case4: ArkTS1.1 import ArkTS1.2 Local', () => {
        const ruleId = '@migration/interop-typeof-boxed-types-arkts1-import-arkts2-check';
        const expectReportList = [`16%10%10%${ruleId}`, `16%13%13%${ruleId}`];
        const expectDesc = 'Could not import object with boxed type from arkts1.2(interop-typeof-boxed-types)';
        const detectFile: string = path.join(realPath, 'baseArkTS1.ets');
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');

        const issues: IssueReport[] = getIssuesWithRuleID(detectFileReport!, ruleId);
        assert.equal(issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        issues.forEach((issue, index) => {
            assert.equal(issue.defect.fixKey, expectReportList[index]);
            assert.equal(issue.defect.description, expectDesc);
        });
    });
});