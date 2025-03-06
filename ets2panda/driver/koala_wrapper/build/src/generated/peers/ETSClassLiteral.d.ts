import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
import { TypeNode } from "./TypeNode";
export declare class ETSClassLiteral extends Expression {
    constructor(pointer: KNativePointer);
    static createETSClassLiteral(expr?: TypeNode): ETSClassLiteral;
    static updateETSClassLiteral(original?: ETSClassLiteral, expr?: TypeNode): ETSClassLiteral;
    get exprConst(): TypeNode | undefined;
}
export declare function isETSClassLiteral(node: AstNode): node is ETSClassLiteral;
//# sourceMappingURL=ETSClassLiteral.d.ts.map