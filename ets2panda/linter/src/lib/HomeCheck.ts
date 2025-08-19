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

// import * as path from 'node:path';
// import type { FileIssues, RuleFix } from 'homecheck';
// import type { CommandLineOptions } from './CommandLineOptions';
// import type { ProblemInfo } from './ProblemInfo';
// import { FaultID } from './Problems';
// import { shouldProcessFile } from './LinterRunner';

// interface RuleConfigInfo {
//   ruleSet: string[];
// }

// interface ProjectConfigInfo {
//   projectName: string | undefined;
//   projectPath: string | undefined;
//   logPath: string;
//   arkCheckPath: string;
//   ohosSdkPath: string;
//   hmsSdkPath: string;
//   reportDir: string;
//   languageTags: Map<string, number>;
//   fileOrFolderToCheck: string[];
// }

// export function getHomeCheckConfigInfo(cmdOptions: CommandLineOptions): {
//   ruleConfigInfo: RuleConfigInfo;
//   projectConfigInfo: ProjectConfigInfo;
// } {
//   let inputFiles = cmdOptions.inputFiles;
//   let fliesTocheck: string[] = inputFiles;
//   if (cmdOptions.scanWholeProjectInHomecheck === true) {
//     fliesTocheck = [];
//   }
//   inputFiles = inputFiles.filter((input) => {
//     return shouldProcessFile(cmdOptions, input);
//   });
//   const languageTags = new Map<string, number>();
//   inputFiles.forEach((file) => {
//     languageTags.set(path.normalize(file), 2);
//   });
//   const ruleConfigInfo = {
//     rules:{"@migration/arkts-obj-literal-generate-class-instance":1,"@migration/arkts-no-ts-like-as":1,"@migration/arkui-data-observation":1},
//     //ruleSet: ['plugin:@migration/all'],
//     ruleSet: [''], 
//     files: ['**/*.ets', '**/*.ts', '**/*.js']
//   };
//   const projectConfigInfo = {
//     projectName: cmdOptions.arktsWholeProjectPath,
//     projectPath: cmdOptions.arktsWholeProjectPath,
//     logPath: cmdOptions.outputFilePath ? path.join(cmdOptions.outputFilePath, 'HomeCheck.log') : './HomeCheck.log',
//     arkCheckPath: './node_modules/homecheck',
//     ohosSdkPath: cmdOptions.sdkDefaultApiPath ? cmdOptions.sdkDefaultApiPath : '',
//     hmsSdkPath: cmdOptions.sdkExternalApiPath ? cmdOptions.sdkExternalApiPath[0] : '',
//     reportDir: './',
//     languageTags: languageTags,
//     fileOrFolderToCheck: fliesTocheck,
//     logLevel: cmdOptions.verbose ? 'DEBUG' : 'INFO',
//     arkAnalyzerLogLevel: cmdOptions.verbose ? 'DEBUG' : 'ERROR'
//   };
//   return { ruleConfigInfo, projectConfigInfo };
// }

import { Logger } from './Logger';
import * as fs from 'node:fs';
import * as path from 'node:path';
import type { FileIssues, RuleFix } from 'homecheck';
import type { CommandLineOptions } from './CommandLineOptions';
import type { ProblemInfo } from './ProblemInfo';
import { FaultID } from './Problems';
import { shouldProcessFile } from './LinterRunner';

// ========== 新增：类型补全 ==========
interface RuleConfigInfo {
  ruleSet?: string[];
  rules?: Record<string, number>;
  files: string[];
}

// ========== 新增：读 JSON/JSONC（去注释） ==========
function stripJsonComments(input: string): string {
  // 简单处理 // 与 /* */ 注释，够用即可（如需更强可换 json5/jsonc-parser）
  return input
  .replace(/\/\*[\s\S]*?\*\//g, '')
  .replace(/(^|\s)\/\/.*$/gm, '');
}

function readJsonc(filePath: string): any {
  const raw = fs.readFileSync(filePath, 'utf8');
  return JSON.parse(stripJsonComments(raw));
}

// ========== 新增：加载 rulebundles（母规则 -> 叶子规则列表） ==========
function loadRuleBundles(bundlesPath?: string): Record<string, string[]> {
  if (!bundlesPath) return {};
  const abs = path.isAbsolute(bundlesPath) ? bundlesPath : path.resolve(process.cwd(), bundlesPath);
  if (!fs.existsSync(abs)) {
    throw new Error(`rulebundles file not found: ${abs}`);
  }
  const obj = readJsonc(abs);
  
  // 兼容两种形态：
  // A) 你现在这份：{ schemaVersion, bundles: [{driver, children[]}, ...] }
  // B) 扁平映射：{ "<motherRule>": ["<leaf1>", "<leaf2>"], ... }
  if (Array.isArray(obj?.bundles)) {
    const map: Record<string, string[]> = {};
    for (const b of obj.bundles) {
      if (typeof b?.driver === 'string' && Array.isArray(b?.children)) {
        map[b.driver] = b.children.filter((x: any) => typeof x === 'string');
      }
    }
    return map;
  }
  
  // B 形态：直接返回
  return obj as Record<string, string[]>;
}

function collectDisabledLeaves(userCfgPath: string): Set<string> {
  const abs = path.isAbsolute(userCfgPath) ? userCfgPath : path.resolve(process.cwd(), userCfgPath);
  const cfg = readJsonc(abs);
  const block: Record<string, unknown> =
    (cfg['plugin:@migration/all'] as any) ?? (cfg['rules'] as any) ?? cfg;

  const disabled = new Set<string>();
  for (const [rule, val] of Object.entries(block)) {
    if (Number(val) === 0) disabled.add(rule);
  }
  return disabled;
}
// ========== 新增：从用户 JSON 里抽取“开启的叶子规则” ==========
function collectEnabledLeaves(userCfgPath: string): Set<string> {
  const abs = path.isAbsolute(userCfgPath) ? userCfgPath : path.resolve(process.cwd(), userCfgPath);
  if (!fs.existsSync(abs)) {
    throw new Error(`homecheck-rule-config not found: ${abs}`);
  }
  const cfg = readJsonc(abs);
  
  // 兼容两种形态：
  // 1) { "plugin:@migration/all": { "<rule>": 0/1, ... } }
  // 2) { "rules": { "<rule>": 0/1, ... } }  // 你前面尝试过的形态
  const block: Record<string, number> =
  cfg['plugin:@migration/all'] ??
  cfg['rules'] ??
  cfg;
  
  const enabled = new Set<string>();
  for (const [rule, v] of Object.entries(block as Record<string, number | boolean>)) {
  const on = (v === 1) || (v === true); // 显式只接受 1/true
  if (on) enabled.add(rule);
}

  return enabled;
}

// ========== 新增：根据“开启的叶子规则”+ bundles 计算最终要喂给 HomeCheck 的 rules ==========
function buildRulesForHomeCheck(
  enabledLeaves: Set<string>,
  bundles: Record<string, string[]>
): Record<string, number> {
  const rules: Record<string, number> = {};

  // 1) 计算所有 bundle 子规则的全集，用来区分“一对一” vs “一对多（bundle 的叶子）”
  const allBundleChildren = new Set<string>();
  for (const children of Object.values(bundles)) {
    for (const c of children) allBundleChildren.add(c);
  }

  // 2) 允许用户直接显式打开“母规则”（少见但兼容）
  const allMothers = new Set(Object.keys(bundles));

  // 3) 先把“一对一（非 bundle 子规则）”直接写入 rules
  for (const leaf of enabledLeaves) {
    if (!allBundleChildren.has(leaf) && !allMothers.has(leaf)) {
      // 既不是某个 bundle 的子规则，也不是母规则名 => 一对一，直接开
      rules[leaf] = 1;
    }
  }

  // 4) 对于每个 bundle：如果它的任意子规则被用户打开，打开“母规则”
  for (const [mother, children] of Object.entries(bundles)) {
    if (children.some((c) => enabledLeaves.has(c)) || enabledLeaves.has(mother)) {
      rules[mother] = 1;
    }
  }

  return rules;
}

// ========== 你已有：ProjectConfigInfo ==========
interface ProjectConfigInfo {
  projectName: string | undefined;
  projectPath: string | undefined;
  logPath: string;
  arkCheckPath: string;
  ohosSdkPath: string;
  hmsSdkPath: string;
  reportDir: string;
  languageTags: Map<string, number>;
  fileOrFolderToCheck: string[];
  logLevel?: 'DEBUG' | 'INFO' | 'ERROR';
  arkAnalyzerLogLevel?: 'DEBUG' | 'ERROR';
}

export function getHomeCheckConfigInfo(cmdOptions: CommandLineOptions): {
  ruleConfigInfo: RuleConfigInfo;
  projectConfigInfo: ProjectConfigInfo;
} {
  let inputFiles = cmdOptions.inputFiles;
  let fliesTocheck: string[] = inputFiles;
  if (cmdOptions.scanWholeProjectInHomecheck === true) {
    fliesTocheck = [];
  }
  inputFiles = inputFiles.filter((input) => {
    return shouldProcessFile(cmdOptions, input);
  });
  
  const languageTags = new Map<string, number>();
  inputFiles.forEach((file) => {
    languageTags.set(path.normalize(file), 2);
  });
  
  // === 关键：根据用户是否传入 homecheck-rule-config 切换两种路径 ===
  let ruleConfigInfo: RuleConfigInfo;
  
  if (cmdOptions.homecheckRuleConfigPath) {
    // 1) 计算启用的叶子规则 + 一对多母规则
    const enabledLeaves = collectEnabledLeaves(cmdOptions.homecheckRuleConfigPath);
    const disabledLeaves = collectDisabledLeaves(cmdOptions.homecheckRuleConfigPath);
    const bundles = cmdOptions.homecheckRuleBundlesPath ? loadRuleBundles(cmdOptions.homecheckRuleBundlesPath) : {};
    const rules = buildRulesForHomeCheck(enabledLeaves, bundles);

    // 2) 只保留合法的 @migration/*，并把值统一成 1
    const sanitizedRules: Record<string, number> = {};
    for (const [k, v] of Object.entries(rules)) {
      if ((v === 1 ) && /^@migration\//.test(k)) {
        sanitizedRules[k] = 1;
      }
    }

    // 3) 最终交给 HomeCheck 的配置（注意：不传 ruleSet）
    ruleConfigInfo = {
      rules: sanitizedRules,
      files: ['**/*.ets', '**/*.ts', '**/*.js']
    };

    // // 4) 输出到文件，便于观测
    // const dumpDir = cmdOptions.outputFilePath ? path.resolve(cmdOptions.outputFilePath) : process.cwd();
    // const dumpPath = path.join(dumpDir, 'effective-homecheck-config.json');
    // const debugPath = path.join(dumpDir, 'effective-homecheck-debug.json');

    // try {
    //   fs.mkdirSync(dumpDir, { recursive: true });

    //   // 仅最终喂给 HomeCheck 的内容
    //   fs.writeFileSync(dumpPath, JSON.stringify(ruleConfigInfo, null, 2), 'utf8');

    //   // 调试辅助：把启用的叶子&触发的母规则也一起记录
    //   const triggeredMothers = Object.entries(bundles)
    //     .filter(([m, leaves]) => leaves.some(l => enabledLeaves.has(l)))
    //     .map(([m]) => m);
    //   const debugDump = {
    //     enabledLeaves: Array.from(enabledLeaves).sort(),
    //     triggeredMotherRules: triggeredMothers.sort(),
    //     rules: sanitizedRules
    //   };
    //   fs.writeFileSync(debugPath, JSON.stringify(debugDump, null, 2), 'utf8');

    //   Logger.info(`[homecheck.ruleConfigInfo] dumped to: ${dumpPath}`);
    //   Logger.info(`[homecheck.ruleConfigInfo] debug info dumped to: ${debugPath}`);
    // } catch (e: any) {
    //   Logger.error(`[homecheck.ruleConfigInfo] failed to write dump files: ${e?.message ?? e}`);
    // }
    (cmdOptions as any).__disabledHomecheckLeaves = Array.from(disabledLeaves);
    (cmdOptions as any).__enabledHomecheckLeaves = Array.from(enabledLeaves);
  } else {
    // 没有传入自定义配置：用全量规则集
    ruleConfigInfo = {
      ruleSet: ['plugin:@migration/all'],
      files: ['**/*.ets', '**/*.ts', '**/*.js']
    };
  }

  
  const projectConfigInfo: ProjectConfigInfo = {
    projectName: cmdOptions.arktsWholeProjectPath,
    projectPath: cmdOptions.arktsWholeProjectPath,
    logPath: cmdOptions.outputFilePath ? path.join(cmdOptions.outputFilePath, 'HomeCheck.log') : './HomeCheck.log',
    arkCheckPath: './node_modules/homecheck',
    ohosSdkPath: cmdOptions.sdkDefaultApiPath ? cmdOptions.sdkDefaultApiPath : '',
    hmsSdkPath: cmdOptions.sdkExternalApiPath ? cmdOptions.sdkExternalApiPath[0] : '',
    reportDir: './',
    languageTags,
    fileOrFolderToCheck: fliesTocheck,
    logLevel: cmdOptions.verbose ? 'DEBUG' : 'INFO',
    arkAnalyzerLogLevel: cmdOptions.verbose ? 'DEBUG' : 'ERROR'
  };
  
  return { ruleConfigInfo, projectConfigInfo };
}

export function transferIssues2ProblemInfo(fileIssuesArray: FileIssues[]): Map<string, ProblemInfo[]> {
  const result = new Map<string, ProblemInfo[]>();
  fileIssuesArray.forEach((fileIssues) => {
    fileIssues.issues.forEach((issueReport) => {
      const defect = issueReport.defect;
      const problemInfo: ProblemInfo = {
        line: defect.reportLine,
        column: defect.reportColumn,
        endLine: defect.reportLine,
        endColumn: defect.reportColumn,
        start: 0,
        end: 0,
        type: '',
        severity: defect.severity,
        faultId: FaultID.LAST_ID,
        problem: defect.problem,
        suggest: '',
        rule: defect.description,
        ruleTag: -1,
        autofixable: defect.fixable
      };
      if (problemInfo.autofixable) {
        const fix = issueReport.fix as RuleFix;
        const replacementText = fix.text;
        const start = fix.range[0];
        const end = fix.range[1];
        problemInfo.autofix = [{ replacementText, start, end }];
        problemInfo.autofixTitle = defect.ruleId;
      }
      const filePath = path.normalize(defect.mergeKey.split('%')[0]);
      const problems = result.get(filePath) || [];
      problems.push(problemInfo);
      result.set(filePath, problems);
    });
  });
  return result;
}