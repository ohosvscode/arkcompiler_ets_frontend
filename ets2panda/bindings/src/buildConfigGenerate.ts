import * as fs from 'fs';
import * as path from 'path';
import * as JSON5 from 'json5';

import {
    LSP_CACHE_PATH,
    LSP_BUILD_CONFIG_FILE
} from './preDefine';

export interface ModuleDescriptor {
    arktsversion: string;
    name: string;
    moduleType: string;
    srcPath: string;
}

function removeTrailingCommas(jsonString: string): string {
    return jsonString.replace(/,\s*([}\]])/g, '$1');
}

function parseJson5(filePath: string) {
    try {
        const rawContent = fs.readFileSync(filePath, 'utf8');
        const cleanedContent = removeTrailingCommas(rawContent);
        return JSON5.parse(cleanedContent);
    } catch (error) {
        console.error(`Error parsing ${filePath}:`, error);
        process.exit(1);
    }
}

function getModuleTypeFromConfig(modulePath: string): string {
    const moduleConfigPath = path.join(modulePath, 'src/main/module.json5');
    if (fs.existsSync(moduleConfigPath)) {
        try {
            const moduleData = parseJson5(moduleConfigPath);
            return moduleData.module?.type || "har";
        } catch (error) {
            console.error(`Error parsing ${moduleConfigPath}:`, error);
        }
    }
    return "har";
}

function getModulesFromBuildProfile(buildProfilePath: string): ModuleDescriptor[] {
    if (!fs.existsSync(buildProfilePath)) {
        console.error("Error: build-profile.json5 not found");
        process.exit(1);
    }

    const buildProfile = parseJson5(buildProfilePath);
    const modules = buildProfile.modules || [];

    return modules.map((module: any) => {
        const moduleSrcPath = path.resolve(path.dirname(buildProfilePath), module.srcPath);
        const arktsversion = module.arktsversion || "1.1";
        return {
            name: module.name,
            moduleType: getModuleTypeFromConfig(moduleSrcPath),
            srcPath: moduleSrcPath,
            arktsversion
        };
    });
}

function getEtsFiles(modulePath: string): string[] {
    const files: string[] = [];
    function traverseDir(dir: string) {
        if (!fs.existsSync(dir)) return;
        const entries = fs.readdirSync(dir, { withFileTypes: true });
        for (const entry of entries) {
            const fullPath = path.join(dir, entry.name);
            const relativePath = path.relative(modulePath, fullPath);
            if (entry.isDirectory()) {
                if (relativePath.startsWith('src' + path.sep + 'test') || relativePath.startsWith('src' + path.sep + 'ohosTest')) {
                    continue;
                }
                traverseDir(fullPath);
            } else if (entry.isFile() && entry.name.endsWith('.ets')) {
                files.push(fullPath);
            }
        }
    }
    traverseDir(modulePath);
    return files;
}

function getModuleDependencies(modulePath: string, visited = new Set()): string[] {
    if (visited.has(modulePath)) return [];
    visited.add(modulePath);

    const dependencies: string[] = [];
    const packageFilePath = path.join(modulePath, 'oh-package.json5');
    if (fs.existsSync(packageFilePath)) {
        try {
            const packageData = parseJson5(packageFilePath);
            if (packageData.dependencies) {
                for (const dep in packageData.dependencies) {
                    const depPath = packageData.dependencies[dep].replace('file:', '');
                    const absoluteDepPath = path.resolve(modulePath, depPath);
                    if (!visited.has(absoluteDepPath)) {
                        dependencies.push(absoluteDepPath);
                        dependencies.push(...getModuleDependencies(absoluteDepPath, visited));
                    }
                }
            }
        } catch (error) {
            console.error(`Error parsing ${packageFilePath}:`, error);
        }
    }
    return Array.from(new Set(dependencies)); // Remove duplicates
}

export function generateBuildConfigs(buildSdkPath: string, projectRoot: string, modules?: ModuleDescriptor[]): Record<string, any> {
    const allBuildConfigs: Record<string, any> = {};

    if (!modules) {
        const buildProfilePath = path.join(projectRoot, 'build-profile.json5');
        modules = getModulesFromBuildProfile(buildProfilePath);
    }

    const definedModules = modules;
    const cacheDir = path.join(projectRoot, LSP_CACHE_PATH)

    if (!fs.existsSync(cacheDir)) {
        fs.mkdirSync(cacheDir, { recursive: true });
    }

    for (const module of definedModules) {
        const modulePath = module.srcPath;
        const compileFiles = new Set(getEtsFiles(modulePath));

        // Get recursive dependencies
        const dependencies = getModuleDependencies(modulePath);
        for (const depPath of dependencies) {
            getEtsFiles(depPath).forEach(file => compileFiles.add(file));
        }

        const buildConfig = {
            plugins: {
                "ui-plugins": path.join(buildSdkPath, 'build-tools', 'ui-plugins', 'lib', 'ui-plugins', 'index'),
                "memo-plugin": path.join(buildSdkPath, 'build-tools', 'ui-plugins', 'lib', 'memo-plugins', 'index')
            },
            compileFiles: Array.from(compileFiles),
            packageName: module.name,
            moduleType: module.moduleType,
            buildType: "build",
            buildMode: "Debug",
            moduleRootPath: modulePath,
            sourceRoots: ["./"],
            hasMainModule: true,
            loaderOutPath: path.join(modulePath, 'build', 'default', 'cache'),
            cachePath: cacheDir,
            buildSdkPath: buildSdkPath,
            enableDeclgenEts2Ts: false,
            declgenDtsOutPath: path.join(modulePath, 'build', 'default', 'cache'),
            declgenTsOutPath: path.join(modulePath, 'build', 'default', 'cache'),
            dependentModuleList: dependencies.map(dep => {
                const depModule = definedModules.find(m => m.srcPath === dep);
                return {
                    packageName: path.basename(dep),
                    moduleName: path.basename(dep),
                    moduleType: depModule ? depModule.moduleType : "har",
                    modulePath: dep,
                    sourceRoots: ["./"],
                    entryFile: "index.ets",
                    language: depModule ? depModule.arktsversion : "1.1"
                };
            })
        };

        allBuildConfigs[module.name] = buildConfig;
    }

    const outputPath = path.join(cacheDir, LSP_BUILD_CONFIG_FILE);
    fs.writeFileSync(outputPath, JSON.stringify(allBuildConfigs, null, 4));
    return allBuildConfigs;
}
