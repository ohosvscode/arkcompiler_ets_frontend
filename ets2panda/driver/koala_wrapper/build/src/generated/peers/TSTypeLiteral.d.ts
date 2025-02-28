import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
export declare class TSTypeLiteral extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSTypeLiteral(members: readonly AstNode[], membersLen: number): TSTypeLiteral;
    static updateTSTypeLiteral(original: TSTypeLiteral | undefined, members: readonly AstNode[], membersLen: number): TSTypeLiteral;
    get membersConst(): readonly AstNode[];
}
export declare function isTSTypeLiteral(node: AstNode): node is TSTypeLiteral;
//# sourceMappingURL=TSTypeLiteral.d.ts.map