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
import { ObservedDecoratorCheck } from '../../../src/checker/migration/ObservedDecoratorCheck';
import { Rule } from '../../../src/Index';
import { CheckEntry } from '../../../src/utils/common/CheckEntry';
import {RuleFix} from "../../../out/model/Fix";
import {File2Check} from "../../../src/model/File2Check";

let realPath: string = '';
let checkEntry: CheckEntry;

beforeAll(async () => {
    const rule: Rule = new Rule('@migration/arkui-data-observation');
    checkEntry = await testCaseCheck('./test/unittest/sample/ObservedDecoratorCheck', rule, CHECK_MODE.FILE2CHECK, ObservedDecoratorCheck);
    realPath = checkEntry.scene.getRealProjectDir();
})

function normalizeLineEndings(str: string): string {
    return str.replace(/\r\n/g, '\n').replace(/\r/g, '\n');
}

function compareReports(detectFileReport: File2Check,
                        expectReportList: string[],
                        expectDesList: string[],
                        expectFixList: any[],
                        expectClassSig?: string[]): void {
    detectFileReport?.issues.forEach((issue, index) => {
        assert.include(issue.defect.fixKey, expectReportList[index]);
        assert.equal(issue.defect.description, expectDesList[index]);
        if (expectFixList[index] === undefined) {
            assert.isUndefined(issue.fix);
        } else {
            assert.equal((issue.fix as RuleFix).range[0], expectFixList[index].range[0]);
            assert.equal((issue.fix as RuleFix).range[1], expectFixList[index].range[1]);
            assert.equal(normalizeLineEndings((issue.fix as RuleFix).text), normalizeLineEndings(expectFixList[index].text));
        }
    });
}

describe('ObservedDecoratorTest', () => {
    const fixTextA = `@Observed
class ClassA implements InterfaceA {}
`;
    const fixTextB = `@Observed
class ClassB extends ClassA {}
`;
    const fixTextC = `@Observed
class ClassC extends ClassB {}
`;
    const classARuleFix = {range: [649, 688], text: fixTextA};
    const classBRuleFix = {range: [688, 720], text: fixTextB};
    const classCRuleFix = {range: [720, 752], text: fixTextC};
    const aKey = '17%1%';
    const bKey = '18%1%';
    const cKey = '19%1%';

    test('case1: right op is class instance', () => {
        const detectFile: string = path.join(realPath, 'ets', 'Class.ets');
        const expectDesObj = 'The class is used by state property in [26, 3], but it\'s not be annotated by @Observed';
        const expectDesObj1 = 'The class is used by state property in [27, 3], but it\'s not be annotated by @Observed';
        const expectDesObj2 = 'The class is used by state property in [28, 3], but it\'s not be annotated by @Observed';
        const expectReportList: string[] = [
            aKey,
            bKey, aKey,
            cKey, bKey, aKey
        ];
        const expectDesList: string[] = [
            expectDesObj,
            expectDesObj1, expectDesObj1,
            expectDesObj2, expectDesObj2, expectDesObj2
        ];
        const expectFixList = [
            classARuleFix,
            classBRuleFix, classARuleFix,
            classCRuleFix, classBRuleFix, classARuleFix
        ];
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');
        assert.equal(detectFileReport?.issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        compareReports(detectFileReport!, expectReportList, expectDesList, expectFixList);
    });

    test('case2: right op is condition expr', () => {
        const detectFile: string = path.join(realPath, 'ets', 'ClassCond.ets');
        const expectDesObj = 'The class is used by state property in [27, 3], but it\'s not be annotated by @Observed';
        const expectDesObj1 = 'The class is used by state property in [28, 3], but it\'s not be annotated by @Observed';
        const expectDesObj2 = 'The class is used by state property in [29, 3], but it\'s not be annotated by @Observed';
        const expectDesObj3 = 'The class is used by state property in [30, 3], but it\'s not be annotated by @Observed';
        const expectDesObj4 = 'The class is used by state property in [31, 3], but it\'s not be annotated by @Observed';
        const expectReportList = [
            aKey, cKey, bKey,
            bKey, aKey,
            bKey, aKey, cKey,
            bKey, aKey,
            bKey, aKey
        ];
        const expectDesList: string[] = [
            expectDesObj, expectDesObj, expectDesObj,
            expectDesObj1, expectDesObj1,
            expectDesObj2, expectDesObj2, expectDesObj2,
            expectDesObj3, expectDesObj3,
            expectDesObj4, expectDesObj4
        ];
        const expectFixList = [
            classARuleFix, classCRuleFix, classBRuleFix,
            classBRuleFix, classARuleFix,
            classBRuleFix, classARuleFix, classCRuleFix,
            classBRuleFix, classARuleFix,
            classBRuleFix, classARuleFix,];
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');
        assert.equal(detectFileReport?.issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        compareReports(detectFileReport!, expectReportList, expectDesList, expectFixList);
    });

    test('case3: right op is object literal', () => {
        const detectFile: string = path.join(realPath, 'ets', 'ClassObjectLiteral.ets');
        const expectDesObj = 'The class is used by state property in [26, 3], but it\'s not be annotated by @Observed';
        const expectDesObj1 = 'The class is used by state property in [27, 3], but it\'s not be annotated by @Observed';
        const expectReportList = [
            aKey,
            bKey, aKey
        ];
        const expectDesList: string[] = [
            expectDesObj,
            expectDesObj1, expectDesObj1
        ];
        const expectFixList = [
            classARuleFix,
            classBRuleFix, classARuleFix
        ];
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');
        assert.equal(detectFileReport?.issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        compareReports(detectFileReport!, expectReportList, expectDesList, expectFixList);
    });

    test('case4: right op is return by function', () => {
        const detectFile: string = path.join(realPath, 'ets', 'ClassReturnByFunc.ets');
        const expectDesObj = 'The class is used by state property in [25, 3], but it\'s not be annotated by @Observed';
        const expectDesObj1 = 'The class is used by state property in [26, 3], but it\'s not be annotated by @Observed';
        const expectDesObj2 = 'The class is used by state property in [27, 3], but it\'s not be annotated by @Observed';
        const expectDesObj3 = 'The class is used by state property in [28, 3], but it\'s not be annotated by @Observed';
        const expectDesObj4 = 'The class is used by state property in [29, 3], but it\'s not be annotated by @Observed';
        const expectReportList = [
            aKey, cKey, bKey,
            aKey, bKey,
            bKey, aKey,
            aKey, cKey, bKey,
            bKey, aKey
        ];
        const expectDesList: string[] = [
            expectDesObj, expectDesObj, expectDesObj,
            expectDesObj1, expectDesObj1,
            expectDesObj2, expectDesObj2,
            expectDesObj3, expectDesObj3, expectDesObj3,
            expectDesObj4, expectDesObj4
        ];
        const expectFixList = [
            classARuleFix, classCRuleFix, classBRuleFix,
            classARuleFix, classBRuleFix,
            classBRuleFix, classARuleFix,
            classARuleFix, classCRuleFix, classBRuleFix,
            classBRuleFix, classARuleFix
        ];
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');
        assert.equal(detectFileReport?.issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        compareReports(detectFileReport!, expectReportList, expectDesList, expectFixList);
    });

    test('case5: interface right op is class instance', () => {
        const detectFile: string = path.join(realPath, 'ets', 'InterfaceClass.ets');
        const expectDesObj = 'The class is used by state property in [26, 3], but it\'s not be annotated by @Observed';
        const expectDesObj1 = 'The class is used by state property in [27, 3], but it\'s not be annotated by @Observed';
        const expectReportList = [
            aKey,
            bKey, aKey
        ];
        const expectDesList: string[] = [
            expectDesObj,
            expectDesObj1, expectDesObj1
        ];
        const expectFixList = [
            classARuleFix,
            classBRuleFix, classARuleFix
        ];
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');
        assert.equal(detectFileReport?.issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        compareReports(detectFileReport!, expectReportList, expectDesList, expectFixList);
    });

    test('case6: interface right op is condition expr', () => {
        const detectFile: string = path.join(realPath, 'ets', 'InterfaceCond.ets');
        const expectDesObj = 'The class is used by state property in [27, 3], but it\'s not be annotated by @Observed';
        const expectDesObj1 = 'The class is used by state property in [28, 3], but it\'s not be annotated by @Observed';
        const expectDesObj2 = 'The class is used by state property in [29, 3], but it\'s not be annotated by @Observed';
        const expectReportList = [
            aKey,
            bKey, aKey,
            bKey, aKey, cKey
        ];
        const expectDesList: string[] = [
            expectDesObj,
            expectDesObj1, expectDesObj1,
            expectDesObj2, expectDesObj2, expectDesObj2
        ];
        const expectFixList = [
            classARuleFix,
            classBRuleFix, classARuleFix,
            classBRuleFix, classARuleFix, classCRuleFix
        ];
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');
        assert.equal(detectFileReport?.issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        compareReports(detectFileReport!, expectReportList, expectDesList, expectFixList);
    });

    test('case7: interface right op is object literal', () => {
        const detectFile: string = path.join(realPath, 'ets', 'InterfaceObjectLiteral.ets');
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');
        assert.equal(detectFileReport?.issues.length, 0, 'The number of reported line is different from the expected number of line.');
    });

    test('case8: right op is return by function', () => {
        const detectFile: string = path.join(realPath, 'ets', 'InterfaceReturnByFunc.ets');
        const expectDesObj = 'The class is used by state property in [25, 3], but it\'s not be annotated by @Observed';
        const expectReportList = [cKey, bKey, aKey];
        const expectDesList: string[] = [expectDesObj, expectDesObj, expectDesObj];
        const expectFixList = [classCRuleFix, classBRuleFix, classARuleFix];
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');
        assert.equal(detectFileReport?.issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        compareReports(detectFileReport!, expectReportList, expectDesList, expectFixList);
    });

    test('case9: import class', () => {
        const detectFile: string = path.join(realPath, 'ets', 'CrossFileImport.ets');
        const expectDesObj = 'The class is used by state property in [24, 3], but it\'s not be annotated by @Observed';
        const expectDesObj1 = 'The class is used by state property in [25, 3], but it\'s not be annotated by @Observed';
        const expectDesObj2 = 'The class is used by state property in [26, 3], but it\'s not be annotated by @Observed';
        const expectDesObj3 = 'The class is used by state property in [27, 3], but it\'s not be annotated by @Observed';
        const expectDesObj4 = 'The class is used by state property in [28, 3], but it\'s not be annotated by @Observed';
        const expectDesObj5 = 'The class is used by state property in [29, 3], but it\'s not be annotated by @Observed';
        const expectDesObj6 = 'The class is used by state property in [30, 3], but it\'s not be annotated by @Observed';
        const fixTextAA = `@Observed
export class ClassAA implements InterfaceAA {}
`;
        const fixTextBB = `@Observed
export class ClassBB extends ClassAA {}
`;
        const fixTextCC = `@Observed
export class ClassCC extends ClassBB {}
`;
        const classAARuleFix = {range: [657, 705], text: fixTextAA};
        const classBBRuleFix = {range: [705, 746], text: fixTextBB};
        const classCCRuleFix = {range: [746, 787], text: fixTextCC};

        const expectReportList = [
            aKey,
            cKey, bKey, aKey,
            cKey, bKey, aKey,
            bKey, aKey,
            aKey,
            aKey,
            cKey, bKey, aKey,
        ];
        const expectDesList: string[] = [
            expectDesObj,
            expectDesObj1, expectDesObj1, expectDesObj1,
            expectDesObj2, expectDesObj2, expectDesObj2,
            expectDesObj3, expectDesObj3,
            expectDesObj4,
            expectDesObj5,
            expectDesObj6, expectDesObj6, expectDesObj6
        ];
        const expectFixList = [
            classAARuleFix,
            classCCRuleFix, classBBRuleFix, classAARuleFix,
            classCCRuleFix, classBBRuleFix, classAARuleFix,
            classBBRuleFix, classAARuleFix,
            classAARuleFix,
            classAARuleFix,
            classCCRuleFix, classBBRuleFix, classAARuleFix,
        ];
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');
        assert.equal(detectFileReport?.issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        compareReports(detectFileReport!, expectReportList, expectDesList, expectFixList);
    });

    test('case10: can not find all targets', () => {
        const detectFile: string = path.join(realPath, 'ets', 'CannotFindAll.ets');
        const expectDes = 'can not find all classes, check this field';
        const classBRuleFix = {range: [624, 656], text: fixTextB};
        const bKey = '16%1%';
        const expectReportList: string[] = ['23%3', bKey, bKey, '27%3', '28%3', '29%3'];
        const expectDesList: string[] = [
            expectDes,
            'The class is used by state property in [24, 3], but it\'s not be annotated by @Observed',
            'The class is used by state property in [26, 3], but it\'s not be annotated by @Observed',
            expectDes, expectDes, expectDes];
        const expectFixList = [undefined, classBRuleFix, classBRuleFix, undefined, undefined, undefined];
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');
        assert.equal(detectFileReport?.issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        compareReports(detectFileReport!, expectReportList, expectDesList, expectFixList);
    });

    test('case11: some class already with observed decorator', () => {
        const detectFile: string = path.join(realPath, 'ets', 'ClassWithObserved.ets');
        const expectDesObj = 'used by state property \'obj\' defined in line 28, column 3';
        const expectReportList = ['19%1%1%@migration/arkui-data-observation-2'];
        const expectDesList: string[] = [expectDesObj];
        const expectFixList = [{range: [699, 731], text: fixTextB}];
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');
        assert.equal(detectFileReport?.issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        compareReports(detectFileReport!, expectReportList, expectDesList, expectFixList);
    });
})