import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
import { Expression } from "./Expression";
export declare class TSLiteralType extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSLiteralType(literal?: Expression): TSLiteralType;
    static updateTSLiteralType(original?: TSLiteralType, literal?: Expression): TSLiteralType;
    get literalConst(): Expression | undefined;
}
export declare function isTSLiteralType(node: AstNode): node is TSLiteralType;
//# sourceMappingURL=TSLiteralType.d.ts.map