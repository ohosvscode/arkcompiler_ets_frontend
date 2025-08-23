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

import * as os from 'os';
import * as path from 'path';
import * as fs from 'fs';
import * as child_process from 'child_process';

import {
    ABC_SUFFIX,
    ARKTSCONFIG_JSON_FILE,
    DECL_ETS_SUFFIX,
    DECL_TS_SUFFIX,
    LANGUAGE_VERSION,
    LINKER_INPUT_FILE,
    MERGED_ABC_FILE,
    MERGED_CYCLE_FILE,
    STATIC_RECORD_FILE,
    STATIC_RECORD_FILE_CONTENT,
    TS_SUFFIX
} from '../pre_define';
import {
    changeDeclgenFileExtension,
    changeFileExtension,
    createFileIfNotExists,
    ensurePathExists,
    getFileHash,
    isMac,
    isMixCompileProject,
    checkDependencyModuleInfoCorrectness,
    isEtsDeclFile
} from '../util/utils';
import {
    PluginDriver,
    PluginHook
} from '../plugins/plugins_driver';
import {
    Logger,
    LogData,
    LogDataFactory
} from '../logger';
import { DependencyAnalyzer } from '../dependency_analyzer';
import { ErrorCode, DriverError } from '../util/error';
import {
    BuildConfig,
    BUILD_MODE,
    OHOS_MODULE_TYPE,
    CompileFileInfo,
    DependencyModuleConfig,
    KPointer,
    ModuleInfo,
    ES2PANDA_MODE,
    CompileTask as ProcessCompileTask,
    CompileJobInfo,
    JobInfo
} from '../types';
import {
    ArkTSConfigGenerator
} from './generate_arktsconfig';
import { KitImportTransformer } from '../plugins/KitImportTransformer';
import {
    BS_PERF_FILE_NAME,
    CompileSingleData,
    RECORDE_COMPILE_NODE,
    RECORDE_MODULE_NODE,
    RECORDE_RUN_NODE
} from '../utils/record_time_mem';
// import { WorkerInfo, TaskManager, DriverProcess, DriverThread } from '../util/TaskManager';
// import { handleCompileWorkerExit } from '../util/worker_exit_handler';
import { initKoalaModules } from '../init/init_koala_modules';

export abstract class BaseMode {
    private buildConfig: BuildConfig;
    public entryFiles: Set<string>;
    public fileToModule: Map<string, ModuleInfo>;
    public moduleInfos: Map<string, ModuleInfo>;
    public mergedAbcFile: string;
    public abcLinkerCmd: string[];
    public logger: Logger;
    public depAnalyzer: DependencyAnalyzer;
    public abcFiles: Set<string>;
    public hashCacheFile: string;
    public filesHashCache: Record<string, string>;
    public jobs: Record<string, JobInfo>;
    public jobQueue: JobInfo[];
    public completedJobQueue: CompileJobInfo[];
    // NOTE: should be Ets2panda Wrapper Module
    public koalaModule: any;

    constructor(buildConfig: BuildConfig) {
        this.buildConfig = buildConfig;
        this.entryFiles = new Set<string>(buildConfig.compileFiles);
        this.fileToModule = new Map<string, ModuleInfo>();
        this.moduleInfos = new Map<string, ModuleInfo>();
        this.mergedAbcFile = path.resolve(this.outputDir, MERGED_ABC_FILE);
        this.abcLinkerCmd = ['"' + this.buildConfig.abcLinkerPath + '"'];
        this.logger = Logger.getInstance();
        this.depAnalyzer = new DependencyAnalyzer(this.buildConfig);
        this.abcFiles = new Set<string>();
        this.hashCacheFile = path.join(this.cacheDir, 'hash_cache.json');
        this.filesHashCache = this.loadHashCache();
        this.jobs = {};
        this.jobQueue = [];
        this.completedJobQueue = [];
    }

    public get skipDeclCheck() {
        return this.buildConfig.skipDeclCheck ?? true;
    }

    public get es2pandaMode() {
        return this.buildConfig.es2pandaMode
    }

    public get entryFile() {
        return this.buildConfig.entryFile;
    }

    public get mainPackageName() {
        return this.buildConfig.packageName;
    }

    public get mainModuleRootPath() {
        return this.buildConfig.moduleRootPath;
    }

    public get mainModuleType() {
        return this.buildConfig.moduleType;
    }

    public get outputDir() {
        return this.buildConfig.loaderOutPath;
    }

    public get cacheDir() {
        return this.buildConfig.cachePath;
    }

    public set cacheDir(dir: string) {
        this.buildConfig.cachePath = dir;
    }

    public get dependencyModuleList() {
        return this.buildConfig.dependencyModuleList;
    }

    public get enableDeclgenEts2Ts() {
        return this.buildConfig.enableDeclgenEts2Ts;
    }

    public set enableDeclgenEts2Ts(enable: boolean) {
        this.buildConfig.enableDeclgenEts2Ts = enable;
    }

    public get isBuildConfigModified(): boolean | undefined {
        return this.buildConfig.isBuildConfigModified;
    }

    public set isBuildConfigModified(modified: boolean) {
        this.buildConfig.isBuildConfigModified = modified;
    }

    public get byteCodeHar() {
        return this.buildConfig.byteCodeHar;
    }

    public get mainSourceRoots() {
        return this.buildConfig.sourceRoots;
    }

    public get declgenV1OutPath(): string | undefined {
        return this.buildConfig.declgenV1OutPath;
    }

    public get declgenV2OutPath(): string | undefined {
        return this.buildConfig.declgenV2OutPath;
    }

    public get declgenBridgeCodePath(): string | undefined {
        return this.buildConfig.declgenBridgeCodePath;
    }

    public get isDebug() {
        return this.buildConfig.buildMode === BUILD_MODE.DEBUG;
    }



    private formEts2pandaCmd(jobInfo: CompileJobInfo, simultaneous: boolean = false): string[] {
        let { inputFilePath, outputFilePath, arktsConfigFile }: CompileFileInfo = jobInfo.compileFileInfo;

        const ets2pandaCmd: string[] = [
            '_',
            '--extension',
            'ets',
            '--arktsconfig',
            arktsConfigFile
        ]

        if (simultaneous) {
            ets2pandaCmd.push('--simultaneous')
        }

        if (jobInfo.isAbcJob) {
            ets2pandaCmd.push('--output')
            ets2pandaCmd.push(outputFilePath)
        }

        if (this.isDebug) {
            ets2pandaCmd.push('--debug-info');
            ets2pandaCmd.push('--opt-level=0');
        }

        ets2pandaCmd.push(inputFilePath)
        return ets2pandaCmd
    }

    private compile(job: CompileJobInfo) {
        console.log("[DEBUG] runEs2panda START")
        console.log("[DEBUG] jobInfo", job)

        let { inputFilePath, outputFilePath }: CompileFileInfo = job.compileFileInfo;
        ensurePathExists(inputFilePath);
        const source = fs.readFileSync(inputFilePath).toString();

        const ets2pandaCmd: string[] = this.formEts2pandaCmd(job)
        this.logger.printInfo('ets2pandaCmd: ' + ets2pandaCmd.join(' '));

        const { arkts, arktsGlobal } = this.koalaModule;

        try {
            arktsGlobal.filePath = inputFilePath;
            arktsGlobal.config = arkts.Config.create(ets2pandaCmd).peer;
            arktsGlobal.compilerContext = arkts.Context.createFromString(source);
            PluginDriver.getInstance().getPluginContext().setArkTSProgram(arktsGlobal.compilerContext.program);

            arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_PARSED, arktsGlobal.compilerContext.peer);
            this.logger.printInfo('es2panda proceedToState parsed');
            let ast = arkts.EtsScript.fromContext();
            if (this.buildConfig.aliasConfig && Object.keys(this.buildConfig.aliasConfig).length > 0) {
                // if aliasConfig is set, transform aliasName@kit.xxx to default@ohos.xxx through the plugin
                this.logger.printInfo('Transforming import statements with alias config');
                let transformAst = new KitImportTransformer(
                    arkts,
                    arktsGlobal.compilerContext.program,
                    this.buildConfig.buildSdkPath,
                    this.buildConfig.aliasConfig
                ).transform(ast);
                PluginDriver.getInstance().getPluginContext().setArkTSAst(transformAst);
            } else {
                PluginDriver.getInstance().getPluginContext().setArkTSAst(ast);
            }
            PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);
            this.logger.printInfo('plugin parsed finished');

            arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_CHECKED, arktsGlobal.compilerContext.peer);
            this.logger.printInfo('es2panda proceedToState checked');

            // if ((this.byteCodeHar || this.mainModuleType === OHOS_MODULE_TYPE.SHARED) && (this.declgenV2OutPath)) {
            if (!job.isAbcJob) {
                console.log("[DEBUG] generateStaticDeclarationsFromContext")
                ensurePathExists(outputFilePath);

                // Generate 1.2 declaration files(a temporary solution while binary import not pushed)
                arkts.generateStaticDeclarationsFromContext(outputFilePath);
                console.log("[DEBUG] runEs2panda FINISH [DECL]")
                return;
            }

            ast = arkts.EtsScript.fromContext();
            PluginDriver.getInstance().getPluginContext().setArkTSAst(ast);
            PluginDriver.getInstance().runPluginHook(PluginHook.CHECKED);
            this.logger.printInfo('plugin checked finished');

            arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_BIN_GENERATED, arktsGlobal.compilerContext.peer);
            this.logger.printInfo('es2panda bin generated');
        } catch (error) {
            if (error instanceof Error) {
                throw new DriverError(
                    LogDataFactory.newInstance(
                        ErrorCode.BUILDSYSTEM_COMPILE_ABC_FAIL,
                        'Compile abc files failed.',
                        error.message,
                        inputFilePath
                    )
                );
            }
        } finally {
            PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN);
            arktsGlobal.es2panda._DestroyContext(arktsGlobal.compilerContext.peer);
            arkts.destroyConfig(arktsGlobal.config);
        }
        console.log("[DEBUG] runEs2panda FINISH [ABC]")
    }

    public async run(): Promise<void> {
        this.jobs = this.depAnalyzer.collectJobs(this.entryFiles, this.fileToModule, this.moduleInfos);
        this.initCompileQueues();

        debugger;
        while (this.haveQueuedJobs()) {
            let job: CompileJobInfo = this.consumeJob()!
            if (job.fileList.length > 1) {
                // Compile cycle simultaneous
                this.compileSimultaneous(job)
            } else {
                this.compile(job)
            }
            this.dispatchNextJob(job)
        }
        this.mergeAbcFiles()
    }

    public compileSimultaneous(job: CompileJobInfo): void {
        let compileSingleData = new CompileSingleData(path.join(path.resolve(), BS_PERF_FILE_NAME));
        compileSingleData.record(RECORDE_COMPILE_NODE.PROCEED_PARSE);

        const ets2pandaCmd: string[] = this.formEts2pandaCmd(job, true)
        this.logger.printInfo('ets2pandaCmd: ' + ets2pandaCmd.join(' '));

        const module: ModuleInfo = this.fileToModule.get(job.compileFileInfo.inputFilePath)!

        let { arkts, arktsGlobal } = initKoalaModules(this.buildConfig);
        try {
            arktsGlobal.config = arkts.Config.create(ets2pandaCmd).peer;
            arktsGlobal.compilerContext = arkts.Context.createContextGenerateAbcForExternalSourceFiles(this.buildConfig.compileFiles);
            PluginDriver.getInstance().getPluginContext().setArkTSProgram(arktsGlobal.compilerContext.program);

            arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_PARSED, arktsGlobal.compilerContext.peer);
            this.logger.printInfo('es2panda proceedToState parsed');
            compileSingleData.record(RECORDE_COMPILE_NODE.PLUGIN_PARSE, RECORDE_COMPILE_NODE.PROCEED_PARSE);

            let ast = arkts.EtsScript.fromContext();

            if (this.buildConfig.aliasConfig && Object.keys(this.buildConfig.aliasConfig).length > 0) {
                // if aliasConfig is set, transform aliasName@kit.xxx to default@ohos.xxx through the plugin
                this.logger.printInfo('Transforming import statements with alias config');
                let transformAst = new KitImportTransformer(
                    arkts,
                    arktsGlobal.compilerContext.program,
                    this.buildConfig.buildSdkPath,
                    this.buildConfig.aliasConfig
                ).transform(ast);
                PluginDriver.getInstance().getPluginContext().setArkTSAst(transformAst);
            } else {
                PluginDriver.getInstance().getPluginContext().setArkTSAst(ast);
            }

            PluginDriver.getInstance().getPluginContext().setArkTSAst(ast);
            PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);
            this.logger.printInfo('plugin parsed finished');
            compileSingleData.record(RECORDE_COMPILE_NODE.PROCEED_CHECK, RECORDE_COMPILE_NODE.PLUGIN_PARSE);

            arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_CHECKED, arktsGlobal.compilerContext.peer);
            this.logger.printInfo('es2panda proceedToState checked');
            compileSingleData.record(RECORDE_COMPILE_NODE.PLUGIN_CHECK, RECORDE_COMPILE_NODE.PROCEED_CHECK);

            // if (this.byteCodeHar || this.moduleType === OHOS_MODULE_TYPE.SHARED) {
            for (const file of job.fileList) {
                this.fileToModule.get(file)!
                const declEtsOutputPath: string = changeFileExtension(
                    path.resolve(this.cacheDir, module.packageName,
                        path.relative(module.moduleRootPath, file)
                    ),
                    DECL_ETS_SUFFIX
                )

                //  const declEtsOutputPath: string = changeFileExtension(
                //      path.join(this.declgenV2OutPath as string, filePathFromModuleRoot),
                //      DECL_ETS_SUFFIX
                //  );
                ensurePathExists(declEtsOutputPath);

                arkts.generateStaticDeclarationsFromContext(declEtsOutputPath);
            }
            // }

            ast = arkts.EtsScript.fromContext();
            PluginDriver.getInstance().getPluginContext().setArkTSAst(ast);
            PluginDriver.getInstance().runPluginHook(PluginHook.CHECKED);
            this.logger.printInfo('plugin checked finished');
            compileSingleData.record(RECORDE_COMPILE_NODE.BIN_GENERATE, RECORDE_COMPILE_NODE.PLUGIN_CHECK);

            arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_BIN_GENERATED, arktsGlobal.compilerContext.peer);
            this.logger.printInfo('es2panda bin generated');
            compileSingleData.record(RECORDE_COMPILE_NODE.CFG_DESTROY, RECORDE_COMPILE_NODE.BIN_GENERATE);
        } catch (error) {
            if (error instanceof Error) {
                throw new DriverError(
                    LogDataFactory.newInstance(
                        ErrorCode.BUILDSYSTEM_COMPILE_ABC_FAIL,
                        'Compile abc files failed.',
                        error.message,
                        job.compileFileInfo.inputFilePath
                    )
                );
            }
        } finally {
            arktsGlobal.es2panda._DestroyContext(arktsGlobal.compilerContext.peer);
            PluginDriver.getInstance().runPluginHook(PluginHook.CLEAN);
            arkts.destroyConfig(arktsGlobal.config);
            compileSingleData.record(RECORDE_COMPILE_NODE.END, RECORDE_COMPILE_NODE.CFG_DESTROY);
            compileSingleData.writeSumSingle(path.resolve());
        }
    }

    private mergeAbcFiles(): void {
        let linkerInputFile: string = path.join(this.cacheDir, LINKER_INPUT_FILE);
        let linkerInputContent: string = '';
        // this.abcFiles.forEach((abcFile: string) => {
        //     linkerInputContent += abcFile + os.EOL;
        // });
        this.completedJobQueue.forEach((job: CompileJobInfo) => {
            if (job.compileFileInfo.outputFilePath.endsWith(ABC_SUFFIX)) {
                linkerInputContent += job.compileFileInfo.outputFilePath + os.EOL;
            }
        })

        fs.writeFileSync(linkerInputFile, linkerInputContent);
        this.abcLinkerCmd.push('--strip-unused');
        this.abcLinkerCmd.push('--output');
        this.abcLinkerCmd.push('"' + this.mergedAbcFile + '"');
        this.abcLinkerCmd.push('--');
        this.abcLinkerCmd.push('@' + '"' + linkerInputFile + '"');

        let abcLinkerCmdStr: string = this.abcLinkerCmd.join(' ');
        if (isMac()) {
            const loadLibrary = 'DYLD_LIBRARY_PATH=' + '"' + process.env.DYLD_LIBRARY_PATH + '"';
            abcLinkerCmdStr = loadLibrary + ' ' + abcLinkerCmdStr;
        }
        this.logger.printInfo(abcLinkerCmdStr);

        ensurePathExists(this.mergedAbcFile);
        try {
            child_process.execSync(abcLinkerCmdStr).toString();
        } catch (error) {
            if (error instanceof Error) {
                throw new DriverError(
                    LogDataFactory.newInstance(
                        ErrorCode.BUILDSYSTEM_LINK_ABC_FAIL,
                        'Link abc files failed.',
                        error.message
                    )
                );
            }
        }
    }

    private getDependencyModules(moduleInfo: ModuleInfo): Map<string, ModuleInfo>[] {
        const dynamicDependencyModules: Map<string, ModuleInfo> = new Map<string, ModuleInfo>();
        const staticDependencyModules: Map<string, ModuleInfo> = new Map<string, ModuleInfo>();

        if (moduleInfo.dependencies) {
            moduleInfo.dependencies.forEach((packageName: string) => {
                let dependency: ModuleInfo | undefined = this.moduleInfos.get(packageName);
                if (!dependency) {
                    const logData: LogData = LogDataFactory.newInstance(
                        ErrorCode.BUILDSYSTEM_DEPENDENT_MODULE_INFO_NOT_FOUND,
                        `Module ${packageName} not found in moduleInfos`
                    );
                    this.logger.printErrorAndExit(logData);
                } else {
                    this.processDependencyModule(packageName, dependency, dynamicDependencyModules, staticDependencyModules);
                }
            });
        }
        return [dynamicDependencyModules, staticDependencyModules];
    }

    private processDependencyModule(
        packageName: string,
        module: ModuleInfo,
        dynamicDependencyModules: Map<string, ModuleInfo>,
        staticDependencyModules: Map<string, ModuleInfo>
    ): void {
        if (module.language === LANGUAGE_VERSION.ARKTS_1_2) {
            staticDependencyModules.set(packageName, module);
        } else if (module.language === LANGUAGE_VERSION.ARKTS_1_1) {
            dynamicDependencyModules.set(packageName, module);
        } else if (module.language === LANGUAGE_VERSION.ARKTS_HYBRID) {
            staticDependencyModules.set(packageName, module);
            dynamicDependencyModules.set(packageName, module);
        }
    }

    protected generateArkTSConfigForModules(): void {
        console.log("[DEBUG] generateArkTSConfigForModules START")
        // Just to init the generator
        ArkTSConfigGenerator.getInstance(this.buildConfig)

        const dependenciesSets = new Map<string, Set<ModuleInfo>>;

        // Fill dependenciesSets
        this.moduleInfos.forEach((moduleInfo: ModuleInfo) => {
            dependenciesSets.set(moduleInfo.packageName, new Set())
            moduleInfo.dependencies?.forEach((dependency: string) => {
                dependenciesSets.get(moduleInfo.packageName)!.add(this.moduleInfos.get(dependency)!)
            });

        });
        console.log("[DEBUG] dependenciesSets: ", dependenciesSets)

        // Generate ArktsConfigs
        dependenciesSets.forEach((dependencies: Set<ModuleInfo>, module: string) => {
            let moduleInfo = this.moduleInfos.get(module)!
            let arktsConfig = ArkTSConfigGenerator.getInstance().
                generateArkTSConfigFile(moduleInfo, this.enableDeclgenEts2Ts);
            dependencies.forEach((dependency: ModuleInfo) => {
                arktsConfig.addPathMappings({ [dependency.packageName]: [dependency.moduleRootPath] })
            });
            fs.writeFileSync(moduleInfo.arktsConfigFile, JSON.stringify(arktsConfig.getCompilerOptions(), null, 2))
        });
        console.log("[DEBUG] generateArkTSConfigForModules FINISH")
    }

    private collectModuleDependencies(): void {
        this.moduleInfos.forEach((moduleInfo: ModuleInfo) => {
            let [dynamicDepModules, staticDepModules] = this.getDependencyModules(moduleInfo);
            moduleInfo.dynamicDependencyModules = dynamicDepModules;
            moduleInfo.staticDependencyModules = staticDepModules;
        });
    }

    protected collectModuleInfos(): void {
        console.log("[DEBUG] collectModuleInfos START")
        if (!this.mainPackageName || !this.mainModuleRootPath || !this.mainSourceRoots) {
            throw new DriverError(
                LogDataFactory.newInstance(
                    ErrorCode.BUILDSYSTEM_MODULE_INFO_NOT_CORRECT_FAIL,
                    'Main module info is not correct.'
                )
            );
        }

        const mainModuleInfo: ModuleInfo = this.getMainModuleInfo();
        this.moduleInfos.set(this.mainPackageName, mainModuleInfo);

        this.dependencyModuleList.forEach((dependency: DependencyModuleConfig) => {
            if (!checkDependencyModuleInfoCorrectness(dependency)) {
                throw new DriverError(
                    LogDataFactory.newInstance(
                        ErrorCode.BUILDSYSTEM_DEPENDENT_MODULE_INFO_NOT_CORRECT_FAIL,
                        'Dependent module info is not correct.'
                    )
                );
            }
            if (this.moduleInfos.has(dependency.packageName)) {
                return;
            }
            let moduleInfo: ModuleInfo = {
                isMainModule: false,
                packageName: dependency.packageName,
                moduleRootPath: dependency.modulePath,
                moduleType: dependency.moduleType,
                sourceRoots: dependency.sourceRoots,
                entryFile: path.join(dependency.modulePath, dependency.entryFile),
                arktsConfigFile: path.resolve(this.cacheDir, dependency.packageName, ARKTSCONFIG_JSON_FILE),
                dynamicDependencyModules: new Map<string, ModuleInfo>(),
                staticDependencyModules: new Map<string, ModuleInfo>(),
                declgenV1OutPath: dependency.declgenV1OutPath,
                declgenV2OutPath: dependency.declgenV2OutPath,
                declgenBridgeCodePath: dependency.declgenBridgeCodePath,
                language: dependency.language,
                declFilesPath: dependency.declFilesPath,
                dependencies: dependency.dependencies ?? [],
                byteCodeHar: dependency.byteCodeHar,
                abcPath: dependency.abcPath,
            };
            this.moduleInfos.set(dependency.packageName, moduleInfo);
            this.moduleInfos.get(this.mainPackageName)!.dependencies.push(dependency.packageName)
        });

        this.collectModuleDependencies();
        console.log("[DEBUG] collectModuleInfos FINISH")
    }

    protected getMainModuleInfo(): ModuleInfo {
        return {
            isMainModule: true,
            packageName: this.mainPackageName,
            moduleRootPath: this.mainModuleRootPath,
            moduleType: this.mainModuleType,
            sourceRoots: this.mainSourceRoots,
            entryFile: path.join(this.mainModuleRootPath, this.entryFile),
            arktsConfigFile: path.resolve(this.cacheDir, this.mainPackageName, ARKTSCONFIG_JSON_FILE),
            dynamicDependencyModules: new Map<string, ModuleInfo>(),
            staticDependencyModules: new Map<string, ModuleInfo>(),
            declgenV1OutPath: this.declgenV1OutPath,
            declgenV2OutPath: this.declgenV2OutPath,
            declgenBridgeCodePath: this.declgenBridgeCodePath,
            byteCodeHar: this.byteCodeHar,
            language: LANGUAGE_VERSION.ARKTS_1_2,
            dependencies: []
        };
    }

    private loadHashCache(): Record<string, string> {
        try {
            if (!fs.existsSync(this.hashCacheFile)) {
                return {};
            }

            const cacheContent: string = fs.readFileSync(this.hashCacheFile, 'utf-8');
            const cacheData: Record<string, string> = JSON.parse(cacheContent);
            const filteredCache: Record<string, string> = Object.fromEntries(
                Object.entries(cacheData).filter(([file]) => this.entryFiles.has(file))
            );
            return filteredCache;
        } catch (error) {
            if (error instanceof Error) {
                const logData: LogData = LogDataFactory.newInstance(
                    ErrorCode.BUILDSYSTEM_LOAD_HASH_CACHE_FAIL,
                    'Failed to load hash cache.',
                    error.message
                );
                this.logger.printError(logData);
            }
            return {};
        }
    }

    private saveHashCache(): void {
        ensurePathExists(this.hashCacheFile);
        fs.writeFileSync(this.hashCacheFile, JSON.stringify(this.filesHashCache, null, 2));
    }

    protected processEntryFiles(): void {
        this.entryFiles.forEach((file: string) => {
            for (const [_, moduleInfo] of this.moduleInfos) {
                const relativePath = path.relative(moduleInfo.moduleRootPath, file);
                if (relativePath.startsWith('..') || path.isAbsolute(relativePath)) {
                    continue;
                }
                this.filesHashCache[file] = getFileHash(file);
                this.fileToModule.set(path.resolve(file), moduleInfo);
                return;
            }
            throw new DriverError(
                LogDataFactory.newInstance(
                    ErrorCode.BUILDSYSTEM_FILE_NOT_BELONG_TO_ANY_MODULE_FAIL,
                    'File does not belong to any module in moduleInfos.',
                    '',
                    file
                )
            );
        });
    }

    protected processBuildConfig(): void {
        console.log("[DEBUG] processBuildConfig START")
        let compileSingleData = new CompileSingleData(path.join(path.resolve(), BS_PERF_FILE_NAME));
        compileSingleData.record(RECORDE_MODULE_NODE.COLLECT_INFO);
        this.collectModuleInfos();
        console.log("[DEBUG] ModuleInfos: ", this.moduleInfos)
        compileSingleData.record(RECORDE_MODULE_NODE.GEN_CONFIG, RECORDE_MODULE_NODE.COLLECT_INFO);
        this.generateArkTSConfigForModules();
        compileSingleData.record(RECORDE_MODULE_NODE.CLT_FILES, RECORDE_MODULE_NODE.GEN_CONFIG);
        this.processEntryFiles();
        compileSingleData.record(RECORDE_MODULE_NODE.SAVE_CACHE, RECORDE_MODULE_NODE.CLT_FILES);
        this.saveHashCache();
        compileSingleData.record(RECORDE_MODULE_NODE.END, RECORDE_MODULE_NODE.SAVE_CACHE);
        compileSingleData.writeSumSingle(path.resolve());
        console.log("[DEBUG] processBuildConfig FINISH")
    }

    public async runSimultaneous(): Promise<void> {
        let compileSingleData = new CompileSingleData(path.join(path.resolve(), BS_PERF_FILE_NAME));
        compileSingleData.record(RECORDE_RUN_NODE.GEN_MODULE);
        const mainModule: ModuleInfo = this.moduleInfos.get(this.mainPackageName)!
        const outputFile: string = changeFileExtension(
            path.resolve(mainModule.moduleRootPath, mainModule.entryFile),
            ABC_SUFFIX
        )
        // We do not need any queues, just form CompileJob for main module entry file
        // Ets2panda will build simultaneous
        this.compileSimultaneous({
            id: outputFile,
            isAbcJob: true,
            fileList: [mainModule.entryFile],
            jobDependencies: [],
            jobDependants: [],
            compileFileInfo: {
                inputFilePath: mainModule.entryFile,
                outputFilePath: outputFile,
                arktsConfigFile: mainModule.arktsConfigFile
            }
        });
        compileSingleData.record(RECORDE_RUN_NODE.END, RECORDE_RUN_NODE.COMPILE_FILES);
        compileSingleData.writeSumSingle(path.resolve());
    }

    public async runParallel(): Promise<void> {
        throw new DriverError(
            LogDataFactory.newInstance(
                ErrorCode.BUILDSYSTEM_COMPILE_ABC_FAIL,
                'Parallel mode is currently unavailable.',
            )
        )
        /* NOTE: to be refactored
            this.jobs = this.depAnalyzer.collectJobs(this.entryFiles, this.fileToModule, this.moduleInfos);
            this.initCompileQueues();

            const taskManager = new TaskManager<ProcessCompileTask>(handleCompileWorkerExit);
            taskManager.startWorkers(DriverProcess, path.resolve(__dirname, 'compile_worker.js'));

            const taskPromises = this.jobQueue.map((job: JobInfo) => {
                let compileJob: CompileJobInfo = this.prepareCompileJob(job)
                taskManager.submitJob(job.id,
                    {
                        job: compileJob,
                        // We need to pass buildConfig as well in order to init plugins, koalaModule and Logger
                        // for the child proccess
                        buildConfig: this.buildConfig
                    })
            });

            await Promise.all(taskPromises);
            this.mergeAbcFiles();
            await taskManager.shutdownWorkers();
        */
    }

    private addJobToQueue(job: JobInfo): void {
        if (this.jobQueue.some((queuedJob: JobInfo) => queuedJob.id === job.id)) {
            return;
        }

        console.log("[DEBUG] added Job", job, "to the queue")
        this.jobQueue.push(job);
    }

    private initCompileQueues(): void {
        Object.values(this.jobs).forEach((job: JobInfo) => {
            if (job.jobDependencies.length === 0) {
                this.addJobToQueue(job);
            }
        });
    }

    private dispatchNextJob(completedJob: CompileJobInfo) {
        let completedJobId = completedJob.id;
        completedJob.jobDependants.forEach((dependantJobId: string) => {
            const depJob: JobInfo = this.jobs[dependantJobId];
            const depIndex = depJob.jobDependencies.indexOf(completedJobId);
            if (depIndex !== -1) {
                depJob.jobDependencies.splice(depIndex, 1);
                console.log("[DEBUG] removed Job", completedJobId, "from the queue")
                if (depJob.jobDependencies.length === 0) {
                    this.addJobToQueue(depJob);
                } else {
                    console.log("[DEBUG] Job", depJob.id, "still have dependencies", depJob.jobDependencies)
                }
            }
        });
        this.completedJobQueue.push(completedJob)
    }

    private haveQueuedJobs(): boolean {
        return (this.jobQueue.length > 0);
    }

    private prepareCompileJob(job: JobInfo) {
        const isCycle: boolean = job.fileList.length > 1
        const inputFile: string = job.fileList[0]!
        const module: ModuleInfo = this.fileToModule.get(inputFile)!
        const arktsConfigFile: string = module.arktsConfigFile
        let outputFile: string

        if (isCycle) {
            outputFile = path.resolve(this.cacheDir, "cycles", job.id, MERGED_CYCLE_FILE)
        } else {
            if (job.isAbcJob) {
                outputFile = path.resolve(this.cacheDir, module.packageName,
                    changeFileExtension(
                        path.relative(module.moduleRootPath, inputFile),
                        ABC_SUFFIX
                    )
                )
            } else {
                outputFile = path.resolve(this.cacheDir, module.packageName,
                    changeFileExtension(
                        path.relative(module.moduleRootPath, inputFile),
                        DECL_ETS_SUFFIX
                    )
                )
            }
        }
        ensurePathExists(outputFile);
        let res: CompileJobInfo = {
            ...job,
            compileFileInfo: {
                inputFilePath: inputFile,
                outputFilePath: outputFile,
                arktsConfigFile: arktsConfigFile
            }
        }
        return res;
    }

    private consumeJob(): CompileJobInfo | null {
        if (this.jobQueue.length == 0) {
            console.log("[DEBUG] job queue is empty!")
            return null;
        }

        let job: JobInfo = this.jobQueue.shift()!
        return this.prepareCompileJob(job)
    }

    public async runConcurrent(): Promise<void> {
        throw new DriverError(
            LogDataFactory.newInstance(
                ErrorCode.BUILDSYSTEM_COMPILE_ABC_FAIL,
                'Concurrent mode is currently unavailable.'
            )
        )
        //  NOTE: to be refactored
        //  this.jobs = this.depAnalyzer.collectJobs(this.entryFiles, this.fileToModule, this.moduleInfos);
        //  this.initCompileQueues();

        //  const processingJobs = new Set<string>();
        //  const workers: DriverThread[] = [];
        //  await this.invokeWorkers(processingJobs, workers);
    }

    // NOTE: to be refactored
    /*
    protected collectAbcFileFromByteCodeHar(): void {
        // the abc of the dependent bytecode har needs to be included When compiling hsp/hap
        // but it's not required when compiling har
        if (this.buildConfig.moduleType === OHOS_MODULE_TYPE.HAR) {
            return;
        }
        for (const [packageName, moduleInfo] of this.moduleInfos) {
            if (!(moduleInfo.moduleType === OHOS_MODULE_TYPE.HAR && moduleInfo.byteCodeHar)) {
                continue;
            }
            if (moduleInfo.language === LANGUAGE_VERSION.ARKTS_1_1) {
                continue;
            }
            if (!moduleInfo.abcPath) {
                const logData: LogData = LogDataFactory.newInstance(
                    ErrorCode.BUILDSYSTEM_ABC_FILE_MISSING_IN_BCHAR,
                    `abc file not found in bytecode har ${packageName}. `
                );
                this.logger.printError(logData);
                continue;
            }
            if (!fs.existsSync(moduleInfo.abcPath)) {
                const logData: LogData = LogDataFactory.newInstance(
                    ErrorCode.BUILDSYSTEM_ABC_FILE_NOT_EXIST_IN_BCHAR,
                    `${moduleInfo.abcPath} does not exist. `
                );
                this.logger.printErrorAndExit(logData);
            }
            this.abcFiles.add(moduleInfo.abcPath);
        }
    }

    public async generateDeclaration(): Promise<void> {
      const compilePromises: Promise<void>[] = [];
      this.filesToCompile.forEach((fileInfo: CompileFileInfo, _: string) => {
        compilePromises.push(new Promise<void>((resolve) => {
          this.declgen(fileInfo);
          resolve();
        }));
      });
      await Promise.all(compilePromises);
    }

    public async generateDeclarationParallell(): Promise<void> {
        this.processBuildConfig();

        const taskManager = new TaskManager<CompileTask>(handleCompileWorkerExit);

        try {
            taskManager.startWorkers(DriverProcess, path.resolve(__dirname, 'declgen_worker.js'));

            const taskPromises = Array.from(this.fileToModule.values()).map(task =>
                taskManager.submitTask({
                    fileInfo: task,
                    buildConfig: this.getSerializableConfig() as BuildConfig,
                    moduleInfos: Array.from(this.moduleInfos.entries())
                })
            );

            await Promise.all(taskPromises);

            this.logger.printInfo('All declaration generation tasks complete.');
        } catch (error) {
            this.logger.printError(LogDataFactory.newInstance(
                ErrorCode.BUILDSYSTEM_DECLGEN_FAIL,
                `Generate declaration files failed.\n${(error as Error)?.message || error}`
            ));
        } finally {
            await taskManager.shutdown();
        }
    }

    public declgen(fileInfo: CompileFileInfo): void {
      const source = fs.readFileSync(fileInfo.inputFilePath, 'utf8');
      const moduleInfo: ModuleInfo = this.moduleInfos.get(fileInfo.packageName)!;
      const filePathFromModuleRoot: string = path.relative(moduleInfo.moduleRootPath, fileInfo.inputFilePath);
      const declEtsOutputPath: string = changeDeclgenFileExtension(
        path.join(moduleInfo.declgenV1OutPath as string, moduleInfo.packageName, filePathFromModuleRoot),
        DECL_ETS_SUFFIX
      );
      const etsOutputPath: string = changeDeclgenFileExtension(
        path.join(moduleInfo.declgenBridgeCodePath as string, moduleInfo.packageName, filePathFromModuleRoot),
        TS_SUFFIX
      );
      ensurePathExists(declEtsOutputPath);
      ensurePathExists(etsOutputPath);
      const arktsGlobal: ArkTSGlobal = this.buildConfig.arktsGlobal;
      const arkts: ArkTS = this.buildConfig.arkts;
      let errorStatus = false;
      try {
        const staticRecordPath = path.join(
          moduleInfo.declgenV1OutPath as string,
          STATIC_RECORD_FILE
        )
        const declEtsOutputDir = path.dirname(declEtsOutputPath);
        const staticRecordRelativePath = changeFileExtension(
          path.relative(declEtsOutputDir, staticRecordPath).replace(/\\/g, '\/'),
          "",
          DECL_TS_SUFFIX
        );
        createFileIfNotExists(staticRecordPath, STATIC_RECORD_FILE_CONTENT);

        arktsGlobal.filePath = fileInfo.inputFilePath;
        arktsGlobal.config = arkts.Config.create([
          '_',
          '--extension',
          'ets',
          '--arktsconfig',
          fileInfo.arktsConfigFile,
          fileInfo.inputFilePath
        ]).peer;
        arktsGlobal.compilerContext = arkts.Context.createFromStringWithHistory(source);
        PluginDriver.getInstance().getPluginContext().setArkTSProgram(arktsGlobal.compilerContext.program);

        arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_PARSED, arktsGlobal.compilerContext.peer, this.skipDeclCheck);

        let ast = arkts.EtsScript.fromContext();
        PluginDriver.getInstance().getPluginContext().setArkTSAst(ast);
        PluginDriver.getInstance().runPluginHook(PluginHook.PARSED);

        arkts.proceedToState(arkts.Es2pandaContextState.ES2PANDA_STATE_CHECKED, arktsGlobal.compilerContext.peer, this.skipDeclCheck);

        ast = arkts.EtsScript.fromContext();
        PluginDriver.getInstance().getPluginContext().setArkTSAst(ast);
        PluginDriver.getInstance().runPluginHook(PluginHook.CHECKED);

        arkts.generateTsDeclarationsFromContext(
          declEtsOutputPath,
          etsOutputPath,
          false,
          false,
          staticRecordRelativePath
        ); // Generate 1.0 declaration files & 1.0 glue code
        this.logger.printInfo('declaration files generated');
      } catch (error) {
        errorStatus = true;
        if (error instanceof Error) {
          const logData: LogData = LogDataFactory.newInstance(
            ErrorCode.BUILDSYSTEM_DECLGEN_FAIL,
            'Generate declaration files failed.',
            error.message,
            fileInfo.inputFilePath
          );
          this.logger.printError(logData);
        }
      } finally {
        if (!errorStatus) {
          // when error occur,wrapper will destroy context.
          arktsGlobal.es2panda._DestroyContext(arktsGlobal.compilerContext.peer);
        }
        arkts.destroyConfig(arktsGlobal.config);
      }
    }

    private isFileChanged(etsFilePath: string, abcFilePath: string): boolean {
        if (fs.existsSync(abcFilePath)) {
            const etsFileLastModified: number = fs.statSync(etsFilePath).mtimeMs;
            const abcFileLastModified: number = fs.statSync(abcFilePath).mtimeMs;
            if (etsFileLastModified < abcFileLastModified) {
                const currentHash = getFileHash(etsFilePath);
                const cachedHash = this.filesHashCache[etsFilePath];
                if (cachedHash && cachedHash === currentHash) {
                    return false;
                }
            }
        }
        return true;
    }

    private assignTaskToIdleWorker(workerInfo: WorkerInfo, processingJobs: Set<string>, serializableConfig: Object, globalContextPtr: KPointer): void {
        console.log("[DEBUG] assignTaskToIdleWorker START")

        let jobInfo = this.consumeJob();
        if (!jobInfo) {
            return;
        }

        processingJobs.add(jobInfo.id);
        workerInfo.worker.send('ASSIGN_TASK', jobInfo);
        workerInfo.isIdle = false;
        console.log("[DEBUG] assignTaskToIdleWorker FINISH")
    }

    private checkAllTasksDone(workerPool: WorkerInfo[]): boolean {
        if (this.jobQueue.length === 0) {
            for (let i = 0; i < workerPool.length; i++) {
                if (!workerPool[i].isIdle) {
                    return false;
                }
            }
            return true;
        }
        return false;
    }

    private processAfterCompile(config: KPointer, globalContext: KPointer): void {

        let arktsGlobal = this.koalaModule.arktsGlobal;
        let arkts = this.koalaModule.arkts;

        arktsGlobal.es2panda._DestroyGlobalContext(globalContext);
        arkts.destroyConfig(config);
        arktsGlobal.es2panda._MemFinalize();

        this.mergeAbcFiles();
    }

    CC-OFFNXT(huge_depth)
    private async invokeWorkers(processingJobs: Set<string>, workers: DriverThread[]): Promise<void> {
      return new Promise<void>((resolve) => {
        const numWorkers = 1;

        let files: string[] = [];

        Object.entries(this.jobs).forEach(([key, job]) => {
          for (let i = 0; i < job.fileList.length; i++) {
            files.push(job.fileList[i]);
          }
        });

        let arkts = this.buildConfig.arkts;
        let fileInfo = this.fileToModule.values().next().value!;
        console.log("[DEBUG] fileInfo:", fileInfo)

        let ets2pandaCmd: string[] = [
          '_',
          '--extension',
          'ets',
          '--arktsconfig',
          fileInfo.arktsConfigFile,
          '--output',
          fileInfo.inputFilePath,
        ];

        if (this.isDebug) {
          ets2pandaCmd.push('--debug-info');
          ets2pandaCmd.push('--opt-level=0');
        }
        ets2pandaCmd.push(fileInfo.inputFilePath);

        arkts.MemInitialize();

        let config = arkts.Config.create(ets2pandaCmd).peer;

        let globalContextPtr = arkts.CreateGlobalContext(config, files, files.length, false);
        const serializableConfig = this.getSerializableConfig();

        const workerPool: WorkerInfo[] = [];
        for (let i = 0; i < numWorkers; i++) {
          const worker = new DriverThread(
            path.resolve(__dirname, 'compile_thread_worker.js'),
            { workerData: { workerId: i } }
          );
          console.log("[DEBUG] created thread ", i)

          workers.push(worker);
          workerPool.push({ worker, id: i, isIdle: true, isKilled: false  });
          this.assignTaskToIdleWorker(workerPool[i], processingJobs, serializableConfig, globalContextPtr);
          worker.on('message', (msg) => {
            if (msg.type === 'TASK_FINISH') {
              const workerInfo = workerPool.find(w => w.worker === worker);
              if (workerInfo) {
                workerInfo.isIdle = true;
              }
              const jobId = msg.jobId;
              finishedJob.push(jobId);
              processingJobs.delete(jobId);
              const completedJob = this.jobs[jobId];
              this.completeJob(completedJob);
              for (let j = 0; j < workerPool.length; j++) {
                if (workerPool[j].isIdle) {
                  this.assignTaskToIdleWorker(workerPool[j], processingJobs, serializableConfig, globalContextPtr);
                }
              }
            }
            if (this.checkAllTasksDone(workerPool)) {
              workers.forEach(worker => worker.send('EXIT'));
              this.processAfterCompile(config, globalContextPtr);
              resolve();
            }
          });
        }
      });
    }
    */
}
