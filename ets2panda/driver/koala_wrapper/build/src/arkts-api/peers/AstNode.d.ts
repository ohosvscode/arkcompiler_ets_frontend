import { KInt, KNativePointer as KPtr, KNativePointer } from "@koalaui/interop";
import { ArktsObject } from "./ArktsObject";
export declare abstract class AstNode extends ArktsObject {
    protected constructor(peer: KNativePointer);
    get originalPeer(): KNativePointer;
    set originalPeer(peer: KNativePointer);
    getChildren(): readonly AstNode[];
    getSubtree(): readonly AstNode[];
    updateChildren(): void;
    updateModifiers(modifierFlags: KInt | undefined): this;
    dump(indentation?: number): string;
    protected dumpMessage(): string;
    dumpJson(): string;
    dumpSrc(): string;
    dumpModifiers(): string;
    get parent(): AstNode;
    set parent(node: AstNode);
    get modifiers(): KInt;
    set modifiers(flags: KInt | undefined);
}
export declare class UnsupportedNode extends AstNode {
    constructor(peer: KPtr);
}
//# sourceMappingURL=AstNode.d.ts.map