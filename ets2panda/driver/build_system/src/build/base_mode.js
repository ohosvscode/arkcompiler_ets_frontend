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
exports.BaseMode = exports.global = void 0;
const os = __importStar(require("os"));
const path = __importStar(require("path"));
const fs = __importStar(require("fs"));
const child_process = __importStar(require("child_process"));
const es2panda_1 = require("libarkts/arkoala-arkts/libarkts/build/src/es2panda");
var es2panda_2 = require("libarkts/arkoala-arkts/libarkts/build/src/es2panda");
Object.defineProperty(exports, "global", { enumerable: true, get: function () { return es2panda_2.arktsGlobal; } });
const wrapper = __importStar(require("../../../ts_wrapper"));
const pre_define_1 = require("../pre_define");
const utils_1 = require("../utils");
const plugins_driver_1 = require("../plugins/plugins_driver");
;
;
class BaseMode {
    constructor(buildConfig) {
        this.buildConfig = buildConfig;
        this.entryFiles = new Set(buildConfig.compileFiles);
        this.outputDir = buildConfig.loaderOutPath;
        this.cacheDir = buildConfig.cachePath;
        this.pandaSdkPath = buildConfig.pandaSdkPath;
        this.buildSdkPath = buildConfig.buildSdkPath;
        this.packageName = buildConfig.packageName;
        this.sourceRoots = buildConfig.sourceRoots;
        this.moduleRootPath = buildConfig.moduleRootPath;
        this.dependentModuleList = buildConfig.dependentModuleList;
        this.moduleInfos = new Map();
        this.mergedAbcFile = path.resolve(this.outputDir, pre_define_1.MERGED_ABC_FILE);
        this.abcLinkerCmd = ['"' + this.buildConfig.abcLinkerPath + '"'];
    }
    compile(fileInfo) {
        (0, utils_1.ensurePathExists)(fileInfo.abcFilePath);
        let ets2pandaCmd = [
            '_',
            '--extension',
            'sts',
            '--arktsconfig',
            fileInfo.arktsConfigFile,
            '--output',
            fileInfo.abcFilePath,
        ];
        ets2pandaCmd.push(fileInfo.filePath);
        console.log("ets2pandaCmd: ", ets2pandaCmd);
        try {
            es2panda_1.arktsGlobal.filePath = fileInfo.filePath;
            es2panda_1.arktsGlobal.config = es2panda_1.arkts.Config.create(ets2pandaCmd).peer;
            const source = fs.readFileSync(fileInfo.filePath).toString();
            es2panda_1.arktsGlobal.context = es2panda_1.arkts.Context.createFromString(source).peer;
            es2panda_1.arkts.proceedToState(es2panda_1.arkts.Es2pandaContextState.ES2PANDA_STATE_PARSED);
            console.log('parsed');
            let ast = es2panda_1.arkts.EtsScript.fromContext();
            // PluginDriver.getInstance().getPluginContext().setArkTSProgram(arktsGlobal.context.program);
            plugins_driver_1.PluginDriver.getInstance().getPluginContext().setArkTSAst(ast);
            plugins_driver_1.PluginDriver.getInstance().runPluginHook(plugins_driver_1.PluginHook.PARSED);
            ast = es2panda_1.arkts.EtsScript.fromContext();
            es2panda_1.arkts.Context.destroyAndRecreate(ast);
            es2panda_1.arkts.proceedToState(es2panda_1.arkts.Es2pandaContextState.ES2PANDA_STATE_CHECKED);
            let program = new wrapper.Program(es2panda_1.arktsGlobal.context, ast.originalPeer);
            console.log('kee  ');
            console.log(program.toString);
            console.log('checked');
            ast = es2panda_1.arkts.EtsScript.fromContext();
            plugins_driver_1.PluginDriver.getInstance().getPluginContext().setArkTSAst(ast);
            plugins_driver_1.PluginDriver.getInstance().runPluginHook(plugins_driver_1.PluginHook.CHECKED);
            console.log('after checked finished');
            ast = es2panda_1.arkts.EtsScript.fromContext();
            es2panda_1.arkts.Context.destroyAndRecreate(ast);
            es2panda_1.arkts.proceedToState(es2panda_1.arkts.Es2pandaContextState.ES2PANDA_STATE_BIN_GENERATED);
            console.log('bin generated');
        }
        catch (error) {
            if (error instanceof Error) {
                console.error(`compile abc files failed. Error: ${error.message}`);
            }
        }
        finally {
            plugins_driver_1.PluginDriver.getInstance().runPluginHook(plugins_driver_1.PluginHook.CLEAN);
            es2panda_1.arkts.destroyConfig(es2panda_1.arktsGlobal.config);
        }
    }
    mergeAbcFiles() {
        let linkerInputFile = path.join(this.cacheDir, pre_define_1.LINKER_INPUT_FILE);
        let linkerInputContent = '';
        this.moduleInfos.forEach((moduleInfo) => {
            moduleInfo.compileFileInfos.forEach((fileInfo) => {
                linkerInputContent += fileInfo.abcFilePath + os.EOL;
            });
        });
        fs.writeFileSync(linkerInputFile, linkerInputContent);
        this.abcLinkerCmd.push('--output');
        this.abcLinkerCmd.push('"' + this.mergedAbcFile + '"');
        this.abcLinkerCmd.push('--');
        this.abcLinkerCmd.push('@' + '"' + linkerInputFile + '"');
        let abcLinkerCmdStr = this.abcLinkerCmd.join(' ');
        console.log(abcLinkerCmdStr);
        (0, utils_1.ensurePathExists)(this.mergedAbcFile);
        try {
            child_process.execSync(abcLinkerCmdStr).toString();
        }
        catch (error) {
            if (error instanceof Error) {
                console.error(`Link abc files failed. Error: ${error.message}`);
            }
        }
    }
    writeArkTSConfigFile(packageName, moduleRootPath, sourceRoots, arktsConfigFile, pathSection) {
        if (!this.sourceRoots || this.sourceRoots.length == 0) {
            console.error("ERROR: SourceRoots not set from hvigor"); // Replace with hivgor throw to stop build process
            return;
        }
        let baseUrl = path.resolve(moduleRootPath, sourceRoots[0]);
        pathSection[packageName] = [baseUrl];
        let arktsConfig = {
            compilerOptions: {
                package: packageName,
                baseUrl: baseUrl,
                paths: pathSection
            }
        };
        (0, utils_1.ensurePathExists)(arktsConfigFile);
        fs.writeFileSync(arktsConfigFile, JSON.stringify(arktsConfig, null, 2), 'utf-8');
        let moduleInfo = this.moduleInfos.get(moduleRootPath);
        moduleInfo ? (moduleInfo.arktsConfigFile = arktsConfigFile) :
            console.error(`ERROR: Unrecognized ModuleRootPath: ${moduleRootPath}`);
    }
    generateArkTSConfigForModules() {
        let pathSection = {};
        let es2pandLibPath = path.resolve(this.pandaSdkPath, 'ets');
        let systemSdkPath = path.resolve(this.buildSdkPath, 'local', 'sdk');
        pathSection['std'] = [path.resolve(es2pandLibPath, 'stdlib', 'std')];
        pathSection['escompat'] = [path.resolve(es2pandLibPath, 'stdlib', 'escompat')];
        // TODO: read all sdk path from a config file (400+)
        pathSection['@ohos.hilog'] = [path.resolve(systemSdkPath, '@ohos.hilog')];
        pathSection['ohos.arkui'] = [path.resolve(systemSdkPath, 'ohos.arkui')];
        this.moduleInfos.forEach((moduleInfo, moduleRootPath) => {
            pathSection[moduleInfo.packageName] = [
                path.resolve(moduleRootPath),
                path.resolve(moduleRootPath, moduleInfo.sourceRoots[0])
            ];
        });
        this.moduleInfos.forEach((moduleInfo, moduleRootPath) => {
            this.writeArkTSConfigFile(moduleInfo.packageName, moduleRootPath, moduleInfo.sourceRoots, moduleInfo.arktsConfigFile, pathSection);
        });
    }
    generateModuleInfos() {
        if (!this.packageName || !this.moduleRootPath || !this.sourceRoots) {
            console.error("ERROR: main module info from hvigor is not correct");
        }
        let mainModuleInfo = {
            packageName: this.packageName,
            moduleRootPath: this.moduleRootPath,
            sourceRoots: this.sourceRoots,
            entryFile: '',
            arktsConfigFile: path.join(this.cacheDir, this.packageName, pre_define_1.ARKTSCONFIG_JSON_FILE),
            compileFileInfos: []
        };
        this.moduleInfos.set(this.moduleRootPath, mainModuleInfo);
        this.dependentModuleList.forEach((module) => {
            if (!module.packageName || !module.modulePath || !module.sourceRoots || !module.entryFile) {
                console.error("ERROR: dependent module info from hvigor is not correct");
            }
            let moduleInfo = {
                packageName: module.packageName,
                moduleRootPath: module.modulePath,
                sourceRoots: module.sourceRoots,
                entryFile: module.entryFile,
                arktsConfigFile: path.join(this.cacheDir, module.packageName, pre_define_1.ARKTSCONFIG_JSON_FILE),
                compileFileInfos: []
            };
            this.moduleInfos.set(module.modulePath, moduleInfo);
        });
        this.entryFiles.forEach((file) => {
            for (const [modulePath, moduleInfo] of this.moduleInfos) {
                if (file.startsWith(modulePath)) {
                    let filePathFromModuleRoot = path.relative(modulePath, file);
                    let filePathInCache = path.join(this.cacheDir, moduleInfo.packageName, filePathFromModuleRoot);
                    let abcFilePath = path.resolve((0, utils_1.changeFileExtension)(filePathInCache, pre_define_1.ABC_SUFFIX));
                    let fileInfo = {
                        filePath: file,
                        dependentFiles: [],
                        abcFilePath: abcFilePath,
                        arktsConfigFile: moduleInfo.arktsConfigFile
                    };
                    moduleInfo.compileFileInfos.push(fileInfo);
                    return;
                }
            }
            console.error(`ERROR: File "${file}" does not belong to any module in moduleInfos.`);
        });
    }
    async run() {
        this.generateModuleInfos();
        this.generateArkTSConfigForModules();
        const compilePromises = [];
        this.moduleInfos.forEach((moduleInfo) => {
            moduleInfo.compileFileInfos.forEach((fileInfo) => {
                compilePromises.push(new Promise((resolve) => {
                    this.compile(fileInfo);
                    resolve();
                }));
            });
        });
        await Promise.all(compilePromises);
        this.mergeAbcFiles();
    }
}
exports.BaseMode = BaseMode;
