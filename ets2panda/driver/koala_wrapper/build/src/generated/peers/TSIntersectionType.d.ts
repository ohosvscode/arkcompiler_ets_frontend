import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
import { Expression } from "./Expression";
export declare class TSIntersectionType extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSIntersectionType(types: readonly Expression[], typesLen: number): TSIntersectionType;
    static updateTSIntersectionType(original: TSIntersectionType | undefined, types: readonly Expression[], typesLen: number): TSIntersectionType;
    get typesConst(): readonly Expression[];
}
export declare function isTSIntersectionType(node: AstNode): node is TSIntersectionType;
//# sourceMappingURL=TSIntersectionType.d.ts.map