import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { CallExpression } from "./CallExpression";
import { Expression } from "./Expression";
import { TSTypeParameterInstantiation } from "./TSTypeParameterInstantiation";
export declare class DirectEvalExpression extends CallExpression {
    constructor(pointer: KNativePointer);
    static createDirectEvalExpression(callee: Expression | undefined, _arguments: readonly Expression[], argumentsLen: number, typeParams: TSTypeParameterInstantiation | undefined, optional_arg: boolean, parserStatus: number): DirectEvalExpression;
    static updateDirectEvalExpression(original: DirectEvalExpression | undefined, callee: Expression | undefined, _arguments: readonly Expression[], argumentsLen: number, typeParams: TSTypeParameterInstantiation | undefined, optional_arg: boolean, parserStatus: number): DirectEvalExpression;
}
export declare function isDirectEvalExpression(node: AstNode): node is DirectEvalExpression;
//# sourceMappingURL=DirectEvalExpression.d.ts.map