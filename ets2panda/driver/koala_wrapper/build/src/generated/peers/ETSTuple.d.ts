import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
export declare class ETSTuple extends TypeNode {
    constructor(pointer: KNativePointer);
    static createETSTuple(): ETSTuple;
    static updateETSTuple(original?: ETSTuple): ETSTuple;
    static create1ETSTuple(size: number): ETSTuple;
    static update1ETSTuple(original: ETSTuple | undefined, size: number): ETSTuple;
    static create2ETSTuple(typeList: readonly TypeNode[], typeListLen: number): ETSTuple;
    static update2ETSTuple(original: ETSTuple | undefined, typeList: readonly TypeNode[], typeListLen: number): ETSTuple;
    get getTupleSizeConst(): number;
    get getTupleTypeAnnotationsListConst(): readonly TypeNode[];
    get hasSpreadTypeConst(): boolean;
}
export declare function isETSTuple(node: AstNode): node is ETSTuple;
//# sourceMappingURL=ETSTuple.d.ts.map