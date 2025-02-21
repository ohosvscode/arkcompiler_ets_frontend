import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
export declare class ETSNewClassInstanceExpression extends Expression {
    constructor(pointer: KNativePointer);
    static createETSNewClassInstanceExpression(typeReference: Expression | undefined, _arguments: readonly Expression[], argumentsLen: number): ETSNewClassInstanceExpression;
    static updateETSNewClassInstanceExpression(original: ETSNewClassInstanceExpression | undefined, typeReference: Expression | undefined, _arguments: readonly Expression[], argumentsLen: number): ETSNewClassInstanceExpression;
    static create1ETSNewClassInstanceExpression(other?: ETSNewClassInstanceExpression): ETSNewClassInstanceExpression;
    static update1ETSNewClassInstanceExpression(original?: ETSNewClassInstanceExpression, other?: ETSNewClassInstanceExpression): ETSNewClassInstanceExpression;
    get getTypeRefConst(): Expression | undefined;
    get getArgumentsConst(): readonly Expression[];
}
export declare function isETSNewClassInstanceExpression(node: AstNode): node is ETSNewClassInstanceExpression;
//# sourceMappingURL=ETSNewClassInstanceExpression.d.ts.map