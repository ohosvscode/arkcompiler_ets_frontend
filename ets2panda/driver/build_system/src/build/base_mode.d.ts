export { arktsGlobal as global } from 'libarkts/arkoala-arkts/libarkts/build/src/es2panda';
import { BuildConfigType } from '../init/process_build_config';
interface CompileFileInfo {
    filePath: string;
    dependentFiles: string[];
    abcFilePath: string;
    arktsConfigFile: string;
}
interface ModuleInfo {
    packageName: string;
    moduleRootPath: string;
    sourceRoots: string[];
    entryFile: string;
    arktsConfigFile: string;
    compileFileInfos: CompileFileInfo[];
}
interface DependentModule {
    packageName: string;
    moduleName: string;
    moduleType: string;
    modulePath: string;
    sourceRoots: string[];
    entryFile: string;
}
export declare abstract class BaseMode {
    buildConfig: Record<string, BuildConfigType>;
    entryFiles: Set<string>;
    outputDir: string;
    cacheDir: string;
    pandaSdkPath: string;
    buildSdkPath: string;
    packageName: string;
    sourceRoots: string[];
    moduleRootPath: string;
    dependentModuleList: DependentModule[];
    moduleInfos: Map<string, ModuleInfo>;
    mergedAbcFile: string;
    abcLinkerCmd: string[];
    constructor(buildConfig: Record<string, BuildConfigType>);
    compile(fileInfo: CompileFileInfo): void;
    mergeAbcFiles(): void;
    private writeArkTSConfigFile;
    private generateArkTSConfigForModules;
    private generateModuleInfos;
    run(): Promise<void>;
}
