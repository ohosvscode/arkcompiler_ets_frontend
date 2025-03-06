import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
import { Es2pandaTSOperatorType } from "./../Es2pandaEnums";
export declare class TSTypeOperator extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSTypeOperator(type: TypeNode | undefined, operatorType: Es2pandaTSOperatorType): TSTypeOperator;
    static updateTSTypeOperator(original: TSTypeOperator | undefined, type: TypeNode | undefined, operatorType: Es2pandaTSOperatorType): TSTypeOperator;
    get typeConst(): TypeNode | undefined;
    get isReadonlyConst(): boolean;
    get isKeyofConst(): boolean;
    get isUniqueConst(): boolean;
}
export declare function isTSTypeOperator(node: AstNode): node is TSTypeOperator;
//# sourceMappingURL=TSTypeOperator.d.ts.map