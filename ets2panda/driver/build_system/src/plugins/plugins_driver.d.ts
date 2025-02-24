export declare enum PluginHook {
    NEW = "afterNew",
    PARSED = "parsed",
    SCOPE_INITED = "scopeInited",
    CHECKED = "checked",
    LOWERED = "lowered",
    ASM_GENERATED = "asmGenerated",
    BIN_GENERATED = "binGenerated",
    CLEAN = "clean"
}
declare class PluginContext {
    private ast;
    private program;
    constructor();
    setArkTSAst(ast: object): void;
    getArkTSAst(): object | undefined;
    setArkTSProgram(program: object): void;
    getArkTSProgram(): object | undefined;
}
export declare class PluginDriver {
    private static instance;
    private sortedPlugins;
    private allPlugins;
    private context;
    constructor();
    static getInstance(): PluginDriver;
    initPlugins(pluginConfig: object): void;
    private getPlugins;
    private getSortedPlugins;
    runPluginHook(hook: PluginHook): void;
    getPluginContext(): PluginContext;
}
export {};
