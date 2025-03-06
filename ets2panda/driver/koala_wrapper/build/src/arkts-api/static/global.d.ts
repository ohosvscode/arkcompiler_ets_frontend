import { KNativePointer } from "@koalaui/interop";
import { Es2pandaNativeModule } from "../../Es2pandaNativeModule";
import { Es2pandaNativeModule as GeneratedEs2pandaNativeModule } from "../../generated/Es2pandaNativeModule";
import { InteropNativeModule } from "../../InteropNativeModule";
export declare class global {
    static filePath: string;
    private static _config?;
    static set config(config: KNativePointer);
    static get config(): KNativePointer;
    static configIsInitialized(): boolean;
    private static _context?;
    static set context(context: KNativePointer);
    static get context(): KNativePointer;
    private static _es2panda;
    static get es2panda(): Es2pandaNativeModule;
    private static _generatedEs2panda;
    static get generatedEs2panda(): GeneratedEs2pandaNativeModule;
    private static _interop;
    static get interop(): InteropNativeModule;
    static resetConfig(): void;
}
//# sourceMappingURL=global.d.ts.map