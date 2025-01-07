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

import * as path from 'path'

import {
  isLinux,
  isMac,
  isWindows,
} from '../utils'

import { CompileStage } from '../pre_define';

export let buildConfig: Record<string, any> = {};

export interface PluginProperty {
  stage: CompileStage
  transformer: () => void
  priority?: number
}

export interface Plugin {
  name: string
  properties: PluginProperty[]
}

export interface PluginJob {
  name: string
  transformer: () => void
  priority?: number
}

export interface Plugins {
  parsed: PluginJob[],
  checked: PluginJob[],
}

export function processBuildConfig(projectConfig: Object) {
  buildConfig = {...projectConfig};
  initPlatformSpecificConfig();
  initPlugins();
}

function initPlatformSpecificConfig(): void {
  const arkPlatformPath: string = buildConfig.compileToolPath;  // TODO: set the real path
  if (isWindows()) {
    buildConfig.es2pandaPath = path.join(arkPlatformPath, 'bin', 'ets2panda.exe');
    buildConfig.abcLinkerPath = path.join(arkPlatformPath, 'bin', 'abc_linker.exe');
    buildConfig.depAnalyzerPath = path.join(arkPlatformPath, 'bin', 'dep_analyzer.exe');
    return;
  }

  if (isMac() || isLinux()) {
    buildConfig.es2pandaPath = path.join(arkPlatformPath, 'bin', 'ets2panda');
    buildConfig.abcLinkerPath = path.join(arkPlatformPath, 'bin', 'abc_linker');
    buildConfig.depAnalyzerPath = path.join(arkPlatformPath, 'bin', 'dep_analyzer');
  }
}

function initPlugins() {
  // TODO: maybe put the plugin configuration in a json file is better
  let builtinPlugins: Plugin[] = [
    {name: 'ArkUI', properties: [
      {stage: CompileStage.PARSED, transformer: foo, priority: 0},
      {stage: CompileStage.CHECKED, transformer: foo, priority: 0}
    ]},
  ];

  // TODO: add plugins from hvigor

  let plugins: Plugins = {
    parsed: [],
    checked: []
  };

  builtinPlugins.forEach(plugin => {
    let properties = plugin.properties;
    properties.forEach(prop => {
      let job: PluginJob = {name: plugin.name, transformer: prop.transformer, priority: prop.priority};
      switch (prop.stage) {
        case CompileStage.PARSED:
          plugins.parsed.push(job);
        case CompileStage.CHECKED:
          plugins.checked.push(job);
      }
    })
  })

  let comparator = (job1: PluginJob, job2: PluginJob) => {
    if (job1.priority !== undefined && job2.priority !== undefined ) {
      return job1.priority - job2.priority;
    } else if (job1.priority === undefined && job2.priority === undefined) {
      return 0;
    } else if (job1.priority === undefined) {
      return -1;
    } else {
      return 1;
    }
  }

  plugins.parsed.sort(comparator);
  plugins.checked.sort(comparator);

  buildConfig.plugins = plugins;
}

export function cleanUpBuildConfig() {
  buildConfig = {}
}

function foo() {}