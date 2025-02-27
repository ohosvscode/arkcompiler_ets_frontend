import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
import { ScriptFunction } from "./ScriptFunction";
import { Identifier } from "./Identifier";
export declare class FunctionExpression extends Expression {
    constructor(pointer: KNativePointer);
    static createFunctionExpression(func?: ScriptFunction): FunctionExpression;
    static updateFunctionExpression(original?: FunctionExpression, func?: ScriptFunction): FunctionExpression;
    static create1FunctionExpression(namedExpr?: Identifier, func?: ScriptFunction): FunctionExpression;
    static update1FunctionExpression(original?: FunctionExpression, namedExpr?: Identifier, func?: ScriptFunction): FunctionExpression;
    get functionConst(): ScriptFunction | undefined;
    get function(): ScriptFunction | undefined;
    get isAnonymousConst(): boolean;
    get id(): Identifier | undefined;
}
export declare function isFunctionExpression(node: AstNode): node is FunctionExpression;
//# sourceMappingURL=FunctionExpression.d.ts.map