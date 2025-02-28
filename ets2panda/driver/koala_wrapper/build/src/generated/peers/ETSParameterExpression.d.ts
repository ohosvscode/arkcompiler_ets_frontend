import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
import { AnnotatedExpression } from "./AnnotatedExpression";
import { AnnotationUsage } from "./AnnotationUsage";
export declare class ETSParameterExpression extends Expression {
    constructor(pointer: KNativePointer);
    static createETSParameterExpression(identOrSpread?: AnnotatedExpression, initializer?: Expression): ETSParameterExpression;
    static updateETSParameterExpression(original?: ETSParameterExpression, identOrSpread?: AnnotatedExpression, initializer?: Expression): ETSParameterExpression;
    get isDefaultConst(): boolean;
    get isRestParameterConst(): boolean;
    get getRequiredParamsConst(): number;
    get annotations(): readonly AnnotationUsage[];
    get annotationsConst(): readonly AnnotationUsage[];
}
export declare function isETSParameterExpression(node: AstNode): node is ETSParameterExpression;
//# sourceMappingURL=ETSParameterExpression.d.ts.map