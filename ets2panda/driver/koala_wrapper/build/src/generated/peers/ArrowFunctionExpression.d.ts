import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
import { ScriptFunction } from "./ScriptFunction";
import { AnnotationUsage } from "./AnnotationUsage";
export declare class ArrowFunctionExpression extends Expression {
    constructor(pointer: KNativePointer);
    static createArrowFunctionExpression(func?: ScriptFunction): ArrowFunctionExpression;
    static updateArrowFunctionExpression(original?: ArrowFunctionExpression, func?: ScriptFunction): ArrowFunctionExpression;
    static create1ArrowFunctionExpression(other?: ArrowFunctionExpression): ArrowFunctionExpression;
    static update1ArrowFunctionExpression(original?: ArrowFunctionExpression, other?: ArrowFunctionExpression): ArrowFunctionExpression;
    get functionConst(): ScriptFunction | undefined;
    get function(): ScriptFunction | undefined;
    get annotations(): readonly AnnotationUsage[];
    get annotationsConst(): readonly AnnotationUsage[];
}
export declare function isArrowFunctionExpression(node: AstNode): node is ArrowFunctionExpression;
//# sourceMappingURL=ArrowFunctionExpression.d.ts.map