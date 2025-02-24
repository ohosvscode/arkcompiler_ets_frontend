export type BuildConfigType = string | string[] | object;
export declare function processBuildConfig(projectConfig: Record<string, BuildConfigType>): Record<string, BuildConfigType>;
export declare function initBuildEnv(buildConfig: Record<string, BuildConfigType>): void;
