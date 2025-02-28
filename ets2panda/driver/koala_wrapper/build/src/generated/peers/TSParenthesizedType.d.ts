import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
import { Expression } from "./Expression";
export declare class TSParenthesizedType extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSParenthesizedType(type?: TypeNode): TSParenthesizedType;
    static updateTSParenthesizedType(original?: TSParenthesizedType, type?: TypeNode): TSParenthesizedType;
    get typeConst(): Expression | undefined;
}
export declare function isTSParenthesizedType(node: AstNode): node is TSParenthesizedType;
//# sourceMappingURL=TSParenthesizedType.d.ts.map