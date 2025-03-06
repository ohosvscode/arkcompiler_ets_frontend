import { ArktsObject } from "./ArktsObject";
import { KNativePointer } from "@koalaui/interop";
export declare class Config extends ArktsObject {
    constructor(peer: KNativePointer);
    static create(input: readonly string[]): Config;
    static createDefault(): Config;
    readonly path: string;
}
//# sourceMappingURL=Config.d.ts.map