import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
import { Expression } from "./Expression";
export declare class TSConditionalType extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSConditionalType(checkType?: Expression, extendsType?: Expression, trueType?: Expression, falseType?: Expression): TSConditionalType;
    static updateTSConditionalType(original?: TSConditionalType, checkType?: Expression, extendsType?: Expression, trueType?: Expression, falseType?: Expression): TSConditionalType;
    get checkTypeConst(): Expression | undefined;
    get extendsTypeConst(): Expression | undefined;
    get trueTypeConst(): Expression | undefined;
    get falseTypeConst(): Expression | undefined;
}
export declare function isTSConditionalType(node: AstNode): node is TSConditionalType;
//# sourceMappingURL=TSConditionalType.d.ts.map