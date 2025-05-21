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
import {IssueReport, Rule} from '../../../src/Index';
import { CheckEntry } from '../../../src/utils/common/CheckEntry';
import {InteropObjectLiteralCheck} from "../../../src/checker/migration/InteropDynamicObjectLiteralsCheck";
import {File2Check} from "../../../src/model/File2Check";

let realPath: string = '';
let checkEntry: CheckEntry;
beforeAll(async () => {
    const rule: Rule = new Rule('@migration/interop-dynamic-object-literals');
    checkEntry = await testCaseCheck('./test/unittest/sample/InteropDynamicObjectLiteralsCheck', rule, CHECK_MODE.PROJECT2CHECK, InteropObjectLiteralCheck);
    realPath = checkEntry.scene.getRealProjectDir();
});


describe('InteropDynamicObjectLiteralsTest', () => {
    test('import class from ts', () => {
        const ruleId = '@migration/interop-dynamic-object-literals';
        const expectReportList = [`23%11%11%${ruleId}`, `39%13%13%${ruleId}`, `50%9%9%${ruleId}`];
        const expectDescPrefix = 'Operator in instanceof expr is declared by class from typescript';
        const expectDescText = `${expectDescPrefix} and has been assign by object literal in Lines`;
        const expectDescPostfix = '(interop-dynamic-object-literals)';
        const expectDescList = [
            `${expectDescText} 22 ${expectDescPostfix}`,
            `${expectDescText} 34 ${expectDescPostfix}`,
            `${expectDescText} 45 ${expectDescPostfix}`]
        let issues = checkEntry.projectCheck.issues.filter((issue) => (issue.defect.description.startsWith(expectDescPrefix)));

        assert.equal(issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        issues.forEach((issue, index) => {
            assert.equal(issue.defect.fixKey, expectReportList[index]);
            assert.equal(issue.defect.description, expectDescList[index]);
        });
    });

    test('import class from arkts1.1', () => {
        const ruleId = '@migration/interop-dynamic-object-literals';
        const expectDescPrefix = 'Operator in instanceof expr is declared by class from arkts1.1';
        const expectDescText = `${expectDescPrefix} and has been assign by object literal in Lines`;
        const expectDescPostfix = '(interop-dynamic-object-literals)';
        const expectReportList = [`29%11%11%${ruleId}`,`63%9%9%${ruleId}`, `77%13%13%${ruleId}`];
        const expectDescList = [
            `${expectDescText} 27 ${expectDescPostfix}`,
            `${expectDescText} 58 ${expectDescPostfix}`,
            `${expectDescText} 71 ${expectDescPostfix}`]
        const expectDesc = 'Can not use instanceof to check object literal with class from arkts1.1 (interop-dynamic-object-literals)';
        let issues = checkEntry.projectCheck.issues.filter((issue) => (issue.defect.description.startsWith(expectDescPrefix)));

        assert.equal(issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        issues.forEach((issue, index) => {
            assert.equal(issue.defect.fixKey, expectReportList[index]);
            assert.equal(issue.defect.description, expectDescList[index]);
        });
    });
})