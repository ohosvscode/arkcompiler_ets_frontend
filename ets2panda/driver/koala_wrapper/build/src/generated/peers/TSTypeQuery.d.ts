import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
import { Expression } from "./Expression";
export declare class TSTypeQuery extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSTypeQuery(exprName?: Expression): TSTypeQuery;
    static updateTSTypeQuery(original?: TSTypeQuery, exprName?: Expression): TSTypeQuery;
    get exprNameConst(): Expression | undefined;
}
export declare function isTSTypeQuery(node: AstNode): node is TSTypeQuery;
//# sourceMappingURL=TSTypeQuery.d.ts.map