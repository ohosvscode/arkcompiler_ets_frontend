import { ArktsObject } from "./ArktsObject";
import { KNativePointer } from "@koalaui/interop";
import { AstNode } from "./AstNode";
export declare class Context extends ArktsObject {
    constructor(peer: KNativePointer);
    static createFromString(source: string): Context;
    static destroyAndRecreate(ast: AstNode): Context;
}
//# sourceMappingURL=Context.d.ts.map