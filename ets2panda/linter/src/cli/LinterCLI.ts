/*
 * Copyright (c) 2022-2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

import { MigrationTool } from 'homecheck';
import * as fs from 'node:fs';
import * as os from 'node:os';
import * as path from 'node:path';
import * as readlineSync from 'readline-sync';
import * as readline from 'node:readline';
import type { CommandLineOptions } from '../lib/CommandLineOptions';
import { getHomeCheckConfigInfo, transferIssues2ProblemInfo } from '../lib/HomeCheck';
import { lint } from '../lib/LinterRunner';
import { Logger } from '../lib/Logger';
import type { ProblemInfo } from '../lib/ProblemInfo';
import * as statistic from '../lib/statistics/scan/ProblemStatisticsCommonFunction';
import type { ScanTaskRelatedInfo } from '../lib/statistics/scan/ScanTaskRelatedInfo';
import { StatisticsReportInPutInfo } from '../lib/statistics/scan/StatisticsReportInPutInfo';
import { TimeRecorder } from '../lib/statistics/scan/TimeRecorder';
import { logStatistics } from '../lib/statistics/StatisticsLogger';
import { compileLintOptions, getEtsLoaderPath } from '../lib/ts-compiler/Compiler';
import { processSyncErr, processSyncOut } from '../lib/utils/functions/ProcessWrite';
import { parseCommandLine } from './CommandLineParser';
import { getwholeRules } from '../lib/utils/functions/ConfiguredRulesProcess';

export function run(): void {
  const commandLineArgs = process.argv.slice(2);
  if (commandLineArgs.length === 0) {
    Logger.info('Command line error: no arguments');
    process.exit(-1);
  }

  const cmdOptions = parseCommandLine(commandLineArgs);
  if (cmdOptions.linterOptions.migratorMode && cmdOptions.linterOptions.autofixCheck) {
    const shouldRun = readlineSync.question('Do you want to run the linter and apply migration? (y/n): ').toLowerCase();
    if (shouldRun !== 'y') {
      console.log('Linting canceled by user.');
      process.exit(0);
    }
  }

  if (cmdOptions.devecoPluginModeDeprecated) {
    runIdeModeDeprecated(cmdOptions);
  } else if (cmdOptions.linterOptions.ideInteractive) {
    runIdeInteractiveMode(cmdOptions);
  } else {
    const compileOptions = compileLintOptions(cmdOptions);
    const result = lint(compileOptions, new TimeRecorder());
    logStatistics(result.projectStats);
    process.exit(result.hasErrors ? 1 : 0);
  }
}

// async function runIdeInteractiveMode(cmdOptions: CommandLineOptions): Promise<void> {
//   cmdOptions.followSdkSettings = true;
//   cmdOptions.disableStrictDiagnostics = true;
//   const timeRecorder = new TimeRecorder();
//   const scanTaskRelatedInfo = {} as ScanTaskRelatedInfo;
//   const compileOptions = compileLintOptions(cmdOptions);
//   scanTaskRelatedInfo.cmdOptions = cmdOptions;
//   scanTaskRelatedInfo.timeRecorder = timeRecorder;
//   scanTaskRelatedInfo.compileOptions = compileOptions;
//   await executeScanTask(scanTaskRelatedInfo);

//   const statisticsReportInPutInfo = scanTaskRelatedInfo.statisticsReportInPutInfo;
//   statisticsReportInPutInfo.statisticsReportName = 'scan-problems-statistics.json';
//   statisticsReportInPutInfo.totalProblemNumbers = getTotalProblemNumbers(scanTaskRelatedInfo.mergedProblems);
//   statisticsReportInPutInfo.cmdOptions = cmdOptions;
//   statisticsReportInPutInfo.timeRecorder = timeRecorder;

//   if (!cmdOptions.linterOptions.migratorMode && statisticsReportInPutInfo.cmdOptions.linterOptions.projectFolderList) {
//     await statistic.generateScanProbelemStatisticsReport(statisticsReportInPutInfo);
//   }
  

//   // 从 HomeCheck.ts 中已经塞进来的禁用子规则列表（full 形态：@migration/xxx-yyy）
//   const disabledLeavesArr: string[] = (cmdOptions as any).__disabledHomecheckLeaves || [];
//   const disabledFull = new Set(disabledLeavesArr);                                   // 例：@migration/arkts-xxx-yyy
//   const disabledShort = new Set(disabledLeavesArr.map(id => id.split('/').pop()!));  // 例：arkts-xxx-yyy

//   // 提取单条问题的规则标识（尽量拿到 fullId；拿不到则回退到短码）
//   function shouldKeepProblem(p: any /* ProblemInfo */): boolean {
//     const desc: string = p.rule ?? '';

//     // 短码：描述中常见 "(arkts-xxx-yyy)"
//     const mShort = desc.match(/\(([a-z0-9-]+)\)/i);
//     const short = mShort?.[1];

//     // fullId 优先：autofixTitle（有些命中会带 ruleId），否则尝试从描述里直接截取
//     let full: string | undefined = typeof p.autofixTitle === 'string' ? p.autofixTitle : undefined;
//     if (!full) {
//       const mFull = desc.match(/@migration\/[a-z0-9-]+/i);
//       full = mFull?.[0];
//     }

//     // 命中禁用子规则则剔除
//     if (short && disabledShort.has(short)) return false;
//     if (full && disabledFull.has(full)) return false;

//     // 兜底：描述里如果包含任何禁用 fullId，也剔除
//     for (const f of disabledFull) {
//       if (desc.includes(f)) return false;
//     }
//     return true;
//   }

//   const mergedProblems = scanTaskRelatedInfo.mergedProblems;
//   const filtered = new Map<string, any[] /* ProblemInfo[] */>();

//   for (const [file, probs] of mergedProblems) {
//     const keep = probs.filter(shouldKeepProblem);
//     if (keep.length) filtered.set(file, keep);
//   }

//   // 后续输出用 filtered
//   const reportData = Object.fromEntries(filtered);
//   const reportName: string = 'scan-report.json';
//   await statistic.generateReportFile(reportName, reportData, cmdOptions.outputFilePath);

//   for (const [filePath, problems] of filtered) {
//     const reportLine = JSON.stringify({ filePath, problems }) + '\n';
//     await processSyncOut(reportLine);
//   }

  
//   await processSyncErr('{"content":"report finish","messageType":1,"indictor":1}\n');
//   process.exit(0);
// }
async function runIdeInteractiveMode(cmdOptions: CommandLineOptions): Promise<void> {
  cmdOptions.followSdkSettings = true;
  cmdOptions.disableStrictDiagnostics = true;

  const timeRecorder = new TimeRecorder();
  const scanTaskRelatedInfo = {} as ScanTaskRelatedInfo;
  const compileOptions = compileLintOptions(cmdOptions);

  scanTaskRelatedInfo.cmdOptions = cmdOptions;
  scanTaskRelatedInfo.timeRecorder = timeRecorder;
  scanTaskRelatedInfo.compileOptions = compileOptions;

  await executeScanTask(scanTaskRelatedInfo);

  // ============== 最终过滤（仅依据描述里的短码） ==============
  const mergedProblems = scanTaskRelatedInfo.mergedProblems;

  // 从 HomeCheck 阶段塞进来的“被禁用子规则（值为0）”
  const disabledLeavesArr: string[] = (cmdOptions as any).__disabledHomecheckLeaves || [];

  // 统一为短码集合：@migration/xxx-yyy -> xxx-yyy（小写）
  const disabledShort = new Set(
    disabledLeavesArr
      .map(id => id.split('/').pop())
      .filter(Boolean)
      .map(s => (s as string).toLowerCase())
  );

  // 从描述里提取 (xxx-yyy) 的短码
  const pickShortFromDesc = (desc?: string): string | null => {
    if (!desc) return null;
    const m = desc.match(/\(([a-z0-9-]+)\)/i);
    return m ? m[1].toLowerCase() : null;
  };

  // 依据短码过滤；提取不到短码则保留，避免误删
  const filtered = new Map<string, ProblemInfo[]>();
  for (const [file, probs] of mergedProblems) {
    const keep = probs.filter((p: ProblemInfo) => {
      const short = pickShortFromDesc(p.rule);
      if (!short) return true;
      return !disabledShort.has(short);
    });
    if (keep.length) filtered.set(file, keep);
  }

  // ============== 统计与输出都使用过滤后的结果 ==============
  const statisticsReportInPutInfo = scanTaskRelatedInfo.statisticsReportInPutInfo;
  statisticsReportInPutInfo.statisticsReportName = 'scan-problems-statistics.json';
  statisticsReportInPutInfo.totalProblemNumbers = getTotalProblemNumbers(filtered);
  statisticsReportInPutInfo.cmdOptions = cmdOptions;
  statisticsReportInPutInfo.timeRecorder = timeRecorder;
  statisticsReportInPutInfo.wholeRules = getwholeRules();

  if (!cmdOptions.linterOptions.migratorMode &&
      statisticsReportInPutInfo.cmdOptions.linterOptions.projectFolderList) {
    await statistic.generateScanProbelemStatisticsReport(statisticsReportInPutInfo);
  }

  const reportData = Object.fromEntries(filtered);
  const reportName = 'scan-report.json';
  await statistic.generateReportFile(reportName, reportData, cmdOptions.outputFilePath);

  for (const [filePath, problems] of filtered) {
    const reportLine = JSON.stringify({ filePath, problems }) + '\n';
    await processSyncOut(reportLine);
  }

  await processSyncErr('{"content":"report finish","messageType":1,"indictor":1}\n');
  process.exit(0);
}

function getTotalProblemNumbers(mergedProblems: Map<string, ProblemInfo[]>): number {
  let totalProblemNumbers: number = 0;
  for (const problems of mergedProblems.values()) {
    totalProblemNumbers += problems.length;
  }
  return totalProblemNumbers;
}

async function executeScanTask(scanTaskRelatedInfo: ScanTaskRelatedInfo): Promise<void> {
  const cmdOptions = scanTaskRelatedInfo.cmdOptions;
  scanTaskRelatedInfo.statisticsReportInPutInfo = new StatisticsReportInPutInfo();
  scanTaskRelatedInfo.statisticsReportInPutInfo.ruleToNumbersMap = new Map();
  scanTaskRelatedInfo.statisticsReportInPutInfo.ruleToAutoFixedNumbersMap = new Map();
  scanTaskRelatedInfo.mergedProblems = new Map<string, ProblemInfo[]>();
  if (cmdOptions.linterOptions.arkts2 && cmdOptions.homecheck) {
    await executeHomeCheckTask(scanTaskRelatedInfo);
  }

  if (!cmdOptions.skipLinter) {
    executeLintTask(scanTaskRelatedInfo);
  }
}

async function executeHomeCheckTask(scanTaskRelatedInfo: ScanTaskRelatedInfo): Promise<void> {
  const cmdOptions = scanTaskRelatedInfo.cmdOptions;
  const { ruleConfigInfo, projectConfigInfo } = getHomeCheckConfigInfo(cmdOptions);
  let migrationTool: MigrationTool | null = new MigrationTool(ruleConfigInfo, projectConfigInfo);
  await migrationTool.buildCheckEntry();
  scanTaskRelatedInfo.timeRecorder.startScan();
  scanTaskRelatedInfo.timeRecorder.setHomeCheckCountStatus(true);
  const result = await migrationTool.start();
  migrationTool = null;
  scanTaskRelatedInfo.homeCheckResult = transferIssues2ProblemInfo(result);
  for (const [filePath, problems] of scanTaskRelatedInfo.homeCheckResult) {
    if (
      !scanTaskRelatedInfo.cmdOptions.scanWholeProjectInHomecheck &&
      !scanTaskRelatedInfo.cmdOptions.inputFiles.includes(filePath)
    ) {
      continue;
    }
    if (!scanTaskRelatedInfo.mergedProblems.has(filePath)) {
      scanTaskRelatedInfo.mergedProblems.set(filePath, []);
    }
    statistic.accumulateRuleNumbers(
      problems,
      scanTaskRelatedInfo.statisticsReportInPutInfo.ruleToNumbersMap,
      scanTaskRelatedInfo.statisticsReportInPutInfo.ruleToAutoFixedNumbersMap
    );
    scanTaskRelatedInfo.statisticsReportInPutInfo.arkOnePointOneProblemNumbers +=
      statistic.getArktsOnePointOneProlemNumbers(problems);
    scanTaskRelatedInfo.mergedProblems.get(filePath)!.push(...problems);
  }
}

function executeLintTask(scanTaskRelatedInfo: ScanTaskRelatedInfo): void {
  const cmdOptions = scanTaskRelatedInfo.cmdOptions;
  const compileOptions = scanTaskRelatedInfo.compileOptions;
  const homeCheckResult = scanTaskRelatedInfo.homeCheckResult;
  if (!scanTaskRelatedInfo.timeRecorder.getHomeCheckCountStatus()) {
    scanTaskRelatedInfo.timeRecorder.startScan();
  }
  const result = lint(
    compileOptions,
    scanTaskRelatedInfo.timeRecorder,
    getEtsLoaderPath(compileOptions),
    homeCheckResult
  );
  for (const [filePath, problems] of result.problemsInfos) {
    statistic.accumulateRuleNumbers(
      problems,
      scanTaskRelatedInfo.statisticsReportInPutInfo.ruleToNumbersMap,
      scanTaskRelatedInfo.statisticsReportInPutInfo.ruleToAutoFixedNumbersMap
    );
    scanTaskRelatedInfo.statisticsReportInPutInfo.arkOnePointOneProblemNumbers +=
      statistic.getArktsOnePointOneProlemNumbers(problems);
    mergeLintProblems(filePath, problems, scanTaskRelatedInfo.mergedProblems, cmdOptions);
  }
}

function mergeLintProblems(
  filePath: string,
  problems: ProblemInfo[],
  mergedProblems: Map<string, ProblemInfo[]>,
  cmdOptions: CommandLineOptions
): void {
  if (!mergedProblems.has(filePath)) {
    mergedProblems.set(filePath, []);
  }
  let filteredProblems = problems;
  mergedProblems.get(filePath)!.push(...filteredProblems);

  if (cmdOptions.scanWholeProjectInHomecheck) {
    for (const file of mergedProblems.keys()) {
      if (cmdOptions.inputFiles.includes(file)) {
        continue;
      }
      const totalProblems = mergedProblems.get(file);
      if (totalProblems === undefined) {
        continue;
      }
      filteredProblems = totalProblems.filter((problem) => {
        return problem.rule.includes('s2d');
      });
      if (filteredProblems.length > 0) {
        mergedProblems.set(file, filteredProblems);
      } else {
        mergedProblems.delete(file);
      }
    }
  }
}

function getTempFileName(): string {
  return path.join(os.tmpdir(), Math.floor(Math.random() * 10000000).toString() + '_linter_tmp_file.ts');
}

function showJSONMessage(problems: ProblemInfo[][]): void {
  const jsonMessage = problems[0].map((x) => {
    return {
      line: x.line,
      column: x.column,
      start: x.start,
      end: x.end,
      type: x.type,
      suggest: x.suggest,
      rule: x.rule,
      severity: x.severity,
      autofix: x.autofix
    };
  });
  Logger.info(`{"linter messages":${JSON.stringify(jsonMessage)}}`);
}

function runIdeModeDeprecated(cmdOptions: CommandLineOptions): void {
  const tmpFileName = getTempFileName();
  // read data from stdin
  const writeStream = fs.createWriteStream(tmpFileName, { flags: 'w' });
  const rl = readline.createInterface({
    input: process.stdin,
    output: writeStream,
    terminal: false
  });

  rl.on('line', (line: string) => {
    fs.appendFileSync(tmpFileName, line + '\n');
  });
  rl.once('close', () => {
    // end of input
    writeStream.close();
    cmdOptions.inputFiles = [tmpFileName];
    if (cmdOptions.parsedConfigFile) {
      cmdOptions.parsedConfigFile.fileNames.push(tmpFileName);
    }
    const compileOptions = compileLintOptions(cmdOptions);
    const result = lint(compileOptions, new TimeRecorder());
    const problems = Array.from(result.problemsInfos.values());
    if (problems.length === 1) {
      showJSONMessage(problems);
    } else {
      Logger.error('Unexpected error: could not lint file');
    }
    fs.unlinkSync(tmpFileName);
  });
}
