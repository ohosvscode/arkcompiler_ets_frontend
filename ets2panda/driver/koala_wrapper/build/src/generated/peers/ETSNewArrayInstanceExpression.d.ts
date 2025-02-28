import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
import { TypeNode } from "./TypeNode";
export declare class ETSNewArrayInstanceExpression extends Expression {
    constructor(pointer: KNativePointer);
    static createETSNewArrayInstanceExpression(typeReference?: TypeNode, dimension?: Expression): ETSNewArrayInstanceExpression;
    static updateETSNewArrayInstanceExpression(original?: ETSNewArrayInstanceExpression, typeReference?: TypeNode, dimension?: Expression): ETSNewArrayInstanceExpression;
    get typeReference(): TypeNode | undefined;
    get typeReferenceConst(): TypeNode | undefined;
    get dimension(): Expression | undefined;
    get dimensionConst(): Expression | undefined;
}
export declare function isETSNewArrayInstanceExpression(node: AstNode): node is ETSNewArrayInstanceExpression;
//# sourceMappingURL=ETSNewArrayInstanceExpression.d.ts.map