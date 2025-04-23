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

import { assert, beforeAll, describe, expect, test } from 'vitest';
import { CHECK_MODE, testCaseCheck } from './common/testCommon';
import path from 'path';
import { CustomBuilderCheck } from '../../../src/checker/migration/CustomBuilderCheck';
import { Rule } from '../../../src/Index';
import { CheckEntry } from '../../../src/utils/common/CheckEntry';
import {RuleFix} from "../../../out/model/Fix";

let realPath: string = '';
let checkEntry: CheckEntry;

beforeAll(async () => {
    const rule: Rule = new Rule('@migration/arkui-custombuilder-passing');
    checkEntry = await testCaseCheck('./test/unittest/sample/CustomBuilderCheck', rule, CHECK_MODE.FILE2CHECK, CustomBuilderCheck);
    realPath = checkEntry.scene.getRealProjectDir();
})

function normalizeLineEndings(str: string): string {
    return str.replace(/\r\n/g, '\n').replace(/\r/g, '\n');
}

describe('CustomBuilderTest', () => {
    test('case1: class method call and assign', () => {
        const fixText = `@Memo () => {
            this.EndSwipeActionBuilder()
          }`;
        const detectFile: string = path.join(realPath, 'ets', 'Base1.ets');
        const expectReportList = ['28%20%20%@migration/arkui-custombuilder-passing'];
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');
        assert.equal(detectFileReport?.issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        detectFileReport?.issues.forEach((issue, index) => {
            assert.equal(issue.defect.fixKey, expectReportList[index]);
            assert.equal((issue.fix as RuleFix).range[0], 820);
            assert.equal((issue.fix as RuleFix).range[1], 848);
            assert.equal(normalizeLineEndings((issue.fix as RuleFix).text), normalizeLineEndings(fixText));
            assert.equal(issue.defect.description, 'The CustomBuilder type parameter only accepts functions annotated with @Builder (arkui-custombuiler-passing)');
        });
    });

    test('case2: function call and assign', () => {
        const fixText = `@Memo () => {
          MyBuilder()
        }`;
        const detectFile: string = path.join(realPath, 'ets', 'Base2.ets');
        const expectReportList = ['29%18%18%@migration/arkui-custombuilder-passing'];
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');
        assert.equal(detectFileReport?.issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        detectFileReport?.issues.forEach((issue, index) => {
            assert.equal(issue.defect.fixKey, expectReportList[index]);
            assert.equal((issue.fix as RuleFix).range[0], 809);
            assert.equal((issue.fix as RuleFix).range[1], 820);
            assert.equal(normalizeLineEndings((issue.fix as RuleFix).text), normalizeLineEndings(fixText));
        });
    });

    test('case3: class method call with lambda and assign', () => {
        const fixText = `@Memo () => {
                    this.EndSwipeActionBuilder()
                }`;
        const detectFile: string = path.join(realPath, 'ets', 'Base3.ets');
        const expectReportList = ['28%26%26%@migration/arkui-custombuilder-passing'];
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');
        assert.equal(detectFileReport?.issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        detectFileReport?.issues.forEach((issue, index) => {
            assert.equal(issue.defect.fixKey, expectReportList[index]);
            assert.equal((issue.fix as RuleFix).range[0], 852);
            assert.equal((issue.fix as RuleFix).range[1], 928);
            assert.equal(normalizeLineEndings((issue.fix as RuleFix).text), normalizeLineEndings(fixText));
        });
    });

    test('case4: call with multiLine and with assign', () => {
        const fixText = `@Memo () => {
          ParamBuilder(
            'Title',
            this.customContent
          )
        }`;
        const detectFile: string = path.join(realPath, 'ets', 'MultiLine1.ets');
        const expectReportList = ['37%18%18%@migration/arkui-custombuilder-passing'];
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');
        assert.equal(detectFileReport?.issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        detectFileReport?.issues.forEach((issue, index) => {
            assert.equal(issue.defect.fixKey, expectReportList[index]);
            assert.equal((issue.fix as RuleFix).range[0], 1009);
            assert.equal((issue.fix as RuleFix).range[1], 1083);
            assert.equal(normalizeLineEndings((issue.fix as RuleFix).text), normalizeLineEndings(fixText));
        });
    });

    test('case5: call as param', () => {
        const fixText = `@Memo () => {
        this.MyBuilder()
      }`;
        const detectFile: string = path.join(realPath, 'ets', 'AsArgument.ets');
        const expectReportList = ['30%31%31%@migration/arkui-custombuilder-passing'];
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');
        assert.equal(detectFileReport?.issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        detectFileReport?.issues.forEach((issue, index) => {
            assert.equal(issue.defect.fixKey, expectReportList[index]);
            assert.equal((issue.fix as RuleFix).range[0], 894);
            assert.equal((issue.fix as RuleFix).range[1], 910);
            assert.equal(normalizeLineEndings((issue.fix as RuleFix).text), normalizeLineEndings(fixText));
        });
    });

    test('case6: call as param with multi line', () => {
        const fixText = `@Memo () => {
        this.ParamBuilder(
          'Title',
          this.customContent
        )
      }`;
        const detectFile: string = path.join(realPath, 'ets', 'AsArgumentMultiLine.ets');
        const expectReportList = ['37%31%31%@migration/arkui-custombuilder-passing'];
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');
        assert.equal(detectFileReport?.issues.length, expectReportList.length, 'The number of reported line is different from the expected number of line.');
        detectFileReport?.issues.forEach((issue, index) => {
            assert.equal(issue.defect.fixKey, expectReportList[index]);
            assert.equal((issue.fix as RuleFix).range[0], 1064);
            assert.equal((issue.fix as RuleFix).range[1], 1137);
            assert.equal(normalizeLineEndings((issue.fix as RuleFix).text), normalizeLineEndings(fixText));
        });
    });

    test('case7: positive lambda function call', () => {
        const detectFile: string = path.join(realPath, 'ets', 'PositiveUsage.ets');
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        // 这里按当前的tsc无法解析，所以并不是因为匹配到正确的写法而是UT正确，而是因为未匹配到任何检测场景而无告警
        assert.isDefined(detectFileReport, 'The file path is error.');
        assert.equal(detectFileReport?.issues.length, 0, 'The number of reported line is different from the expected number of line.');
    });

    test('case8: function call without assign', () => {
        const detectFile: string = path.join(realPath, 'ets', 'NoAssign1.ets');
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');
        assert.equal(detectFileReport?.issues.length, 0, 'The number of reported line is different from the expected number of line.');
    });

    test('case9: call with multiLine and without assign', () => {
        const detectFile: string = path.join(realPath, 'ets', 'NoAssign2.ets');
        const detectFileReport = checkEntry.fileChecks.find((fileCheck) => fileCheck.arkFile.getFilePath() === detectFile);
        assert.isDefined(detectFileReport, 'The file path is error.');
        assert.equal(detectFileReport?.issues.length, 0, 'The number of reported line is different from the expected number of line.');
    });
});