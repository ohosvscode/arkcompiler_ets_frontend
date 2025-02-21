import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
import { CallExpression } from "./CallExpression";
export declare class ETSLaunchExpression extends Expression {
    constructor(pointer: KNativePointer);
    static createETSLaunchExpression(expr?: CallExpression): ETSLaunchExpression;
    static updateETSLaunchExpression(original?: ETSLaunchExpression, expr?: CallExpression): ETSLaunchExpression;
    get callConst(): CallExpression | undefined;
}
export declare function isETSLaunchExpression(node: AstNode): node is ETSLaunchExpression;
//# sourceMappingURL=ETSLaunchExpression.d.ts.map