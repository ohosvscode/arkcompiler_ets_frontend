"use strict";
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
var __createBinding = (this && this.__createBinding) || (Object.create ? (function(o, m, k, k2) {
    if (k2 === undefined) k2 = k;
    var desc = Object.getOwnPropertyDescriptor(m, k);
    if (!desc || ("get" in desc ? !m.__esModule : desc.writable || desc.configurable)) {
      desc = { enumerable: true, get: function() { return m[k]; } };
    }
    Object.defineProperty(o, k2, desc);
}) : (function(o, m, k, k2) {
    if (k2 === undefined) k2 = k;
    o[k2] = m[k];
}));
var __setModuleDefault = (this && this.__setModuleDefault) || (Object.create ? (function(o, v) {
    Object.defineProperty(o, "default", { enumerable: true, value: v });
}) : function(o, v) {
    o["default"] = v;
});
var __importStar = (this && this.__importStar) || (function () {
    var ownKeys = function(o) {
        ownKeys = Object.getOwnPropertyNames || function (o) {
            var ar = [];
            for (var k in o) if (Object.prototype.hasOwnProperty.call(o, k)) ar[ar.length] = k;
            return ar;
        };
        return ownKeys(o);
    };
    return function (mod) {
        if (mod && mod.__esModule) return mod;
        var result = {};
        if (mod != null) for (var k = ownKeys(mod), i = 0; i < k.length; i++) if (k[i] !== "default") __createBinding(result, mod, k[i]);
        __setModuleDefault(result, mod);
        return result;
    };
})();
Object.defineProperty(exports, "__esModule", { value: true });
exports.processBuildConfig = processBuildConfig;
exports.initBuildEnv = initBuildEnv;
const fs = __importStar(require("fs"));
const path = __importStar(require("path"));
const utils_1 = require("../utils");
const plugins_driver_1 = require("../plugins/plugins_driver");
const pre_define_1 = require("../pre_define");
function processBuildConfig(projectConfig) {
    let buildConfig = { ...projectConfig };
    let buildSdkPath = buildConfig.buildSdkPath;
    buildConfig.pandaSdkPath = path.resolve(buildSdkPath, pre_define_1.PANDA_SDK_PATH_FROM_SDK);
    initPlatformSpecificConfig(buildConfig);
    initBuildEnv(buildConfig);
    plugins_driver_1.PluginDriver.getInstance().initPlugins(buildConfig.plugins);
    return buildConfig;
}
function initPlatformSpecificConfig(buildConfig) {
    const arkPlatformPath = path.resolve(buildConfig.pandaSdkPath);
    if ((0, utils_1.isWindows)()) {
        buildConfig.abcLinkerPath = path.join(arkPlatformPath, 'windows_host_tools', 'bin', 'ark_link.exe');
    }
    if ((0, utils_1.isMac)() || (0, utils_1.isLinux)()) {
        buildConfig.abcLinkerPath = path.join(arkPlatformPath, 'linux_host_tools', 'bin', 'ark_link');
    }
    if (!fs.existsSync(buildConfig.abcLinkerPath)) {
        console.error(`ERROR: ark_link not found in path: ${buildConfig.abcLinkerPath}`);
    }
}
function initBuildEnv(buildConfig) {
    const arkPlatformPath = path.resolve(buildConfig.pandaSdkPath);
    const currentPath = process.env.PATH;
    let tsWrapperPath = path.resolve(arkPlatformPath, 'linux_host_tools', 'lib');
    if ((0, utils_1.isWindows)()) {
        tsWrapperPath = path.resolve(arkPlatformPath, 'windows_host_tools', 'lib');
    }
    process.env.PATH = `${currentPath}${path.delimiter}${tsWrapperPath}`;
    console.log('Updated PATH:', process.env.PATH);
}
