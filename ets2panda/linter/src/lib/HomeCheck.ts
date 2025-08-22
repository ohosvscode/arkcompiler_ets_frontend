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
import * as fs from 'node:fs';
import * as path from 'node:path';
import type { FileIssues, RuleFix } from 'homecheck';
import type { CommandLineOptions } from './CommandLineOptions';
import type { ProblemInfo } from './ProblemInfo';
import { FaultID } from './Problems';
import { Logger } from './Logger';
import { shouldProcessFile } from './LinterRunner';

interface RuleConfigInfo {
  ruleSet?: string[];
  rules?: Record<string, number>;
  files: string[];
}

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


const RULE_ID_RE = /^(@migration\/[a-z0-9-]+|[a-z0-9-]+)$/i;


function stripJsonComments(input: string): string {
  return input.replace(/\/\*[\s\S]*?\*\//g, '').replace(/(^|\s)\/\/.*$/gm, '');
}

function readJsoncFile(filePath: string): any {
  const raw = fs.readFileSync(filePath, 'utf8');
  return JSON.parse(stripJsonComments(raw));
}

function loadResources(): { userRules: Record<string, any>; bundles: Record<string, string[]> } {
  const resourcesDir = path.join(__dirname, '../../package/');

  if (!fs.existsSync(resourcesDir)) {
    throw new Error(`Critical Error: 'resources' directory not found at expected path: ${resourcesDir}. Please check your project structure.`);
  }

  const userRulesPath = path.join(resourcesDir, 'user-rules.json');
  if (!fs.existsSync(userRulesPath)) {
    throw new Error(`Critical Error: 'user-rules.json' not found at: ${userRulesPath}`);
  }
  const bundlesPath = path.join(resourcesDir, 'rulebundles.json');
  if (!fs.existsSync(bundlesPath)) {
    throw new Error(`Critical Error: 'rulebundles.json' not found at: ${bundlesPath}`);
  }

  const userRules = readJsoncFile(userRulesPath);
  if (!userRules || typeof userRules !== 'object') {
    throw new Error(`Error: 'user-rules.json' is malformed.`);
  }

  type BundlesShape = { [mother: string]: string[] } | { bundles: Array<{ driver: string; children: string[] }> };
  const obj = readJsoncFile(bundlesPath) as BundlesShape;
  let bundles: Record<string, string[]>;

  if (Array.isArray((obj as any)?.bundles)) {
    const map: Record<string, string[]> = {};
    for (const b of (obj as any).bundles) {
      if (typeof b?.driver === 'string' && Array.isArray(b?.children)) {
        map[b.driver] = b.children.filter((x: any) => typeof x === 'string');
      }
    }
    bundles = map;
  } else {
    bundles = obj as Record<string, string[]>;
  }

  return { userRules, bundles };
}

function collectDisabledLeaves(cfg: Record<string, any>): Set<string> {
  const block: Record<string, unknown> = (cfg['plugin:@migration/all'] as any) ?? (cfg['rules'] as any) ?? cfg;
  const disabled = new Set<string>();
  for (const [rule, val] of Object.entries(block)) {
    if (Number(val) === 0) disabled.add(rule);
  }
  return disabled;
}

function collectEnabledLeaves(cfg: Record<string, any>): Set<string> {
  const enabled = new Set<string>();
  const block = (cfg['plugin:@migration/all'] ?? cfg['rules'] ?? cfg) as Record<string, number | boolean>;
  for (const [rule, v] of Object.entries(block)) {
    const on = (v === 1) || (v === true);
    if (on) enabled.add(rule);
  }
  return enabled;
}

function buildRulesForHomeCheck(
  enabledLeaves: Set<string>,
  bundles: Record<string, string[]>
): Record<string, number> {
  const rules: Record<string, number> = {};

  const allBundleChildren = new Set<string>();
  for (const children of Object.values(bundles)) {
    for (const c of children) allBundleChildren.add(c);
  }

  const allMothers = new Set(Object.keys(bundles));

  for (const leaf of enabledLeaves) {
    if (!allBundleChildren.has(leaf) && !allMothers.has(leaf)) {
      rules[leaf] = 1;
    }
  }

  for (const [mother, children] of Object.entries(bundles)) {
    if (children.some((c) => enabledLeaves.has(c)) || enabledLeaves.has(mother)) {
      rules[mother] = 1;
    }
  }

  return rules;
}


export function getHomeCheckConfigInfo(cmdOptions: CommandLineOptions): {
  ruleConfigInfo: RuleConfigInfo;
  projectConfigInfo: ProjectConfigInfo;
} {
  const inputFiles = cmdOptions.inputFiles.filter((input) => shouldProcessFile(cmdOptions, input));
  let fliesTocheck: string[] = inputFiles;
  if (cmdOptions.scanWholeProjectInHomecheck === true) {
    fliesTocheck = [];
  }

  const languageTags = new Map<string, number>();
  inputFiles.forEach((file) => languageTags.set(path.normalize(file), 2));

  const { userRules, bundles } = loadResources();
  const enabledLeaves = collectEnabledLeaves(userRules);
  const disabledLeaves = collectDisabledLeaves(userRules);
  const rules = buildRulesForHomeCheck(enabledLeaves, bundles);

  const sanitizedRules: Record<string, number> = {};
  for (const [k, v] of Object.entries(rules)) {
    if ((v === 1) && /^@migration\//.test(k)) {
      sanitizedRules[k] = 1;
    }
  }
  
  const ruleConfigInfo: RuleConfigInfo = {
    rules: sanitizedRules,
    files: ['**/*.ets', '**/*.ts', '**/*.js']
  };

  (cmdOptions as any).__disabledHomecheckLeaves = Array.from(disabledLeaves);
  (cmdOptions as any).__enabledHomecheckLeaves = Array.from(enabledLeaves);

  try {
    const outDir = cmdOptions.outputFilePath ? cmdOptions.outputFilePath : process.cwd();
    fs.mkdirSync(outDir, { recursive: true });

    const dumpPath = path.join(outDir, 'effective-homecheck-config.json');
    fs.writeFileSync(dumpPath, JSON.stringify(ruleConfigInfo, null, 2), 'utf8');

    Logger.info(`[homecheck.ruleConfigInfo] dumped to: ${dumpPath}`);
  } catch (e: any) {
    Logger.error(`[homecheck.ruleConfigInfo] failed to write dump file: ${e?.message ?? e}`);
  }

  const projectConfigInfo: ProjectConfigInfo = {
    projectName: cmdOptions.arktsWholeProjectPath,
    projectPath: cmdOptions.arktsWholeProjectPath,
    logPath: cmdOptions.outputFilePath ? path.join(cmdOptions.outputFilePath, 'HomeCheck.log') : './HomeCheck.log',
    arkCheckPath: './node_modules/homecheck',
    ohosSdkPath: cmdOptions.sdkDefaultApiPath ? cmdOptions.sdkDefaultApiPath : '',
    hmsSdkPath: cmdOptions.sdkExternalApiPath ? cmdOptions.sdkExternalApiPath[0] : '',
    reportDir: './',
    languageTags: languageTags,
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



