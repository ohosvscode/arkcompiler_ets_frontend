import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { MaybeOptionalExpression } from "./MaybeOptionalExpression";
import { Expression } from "./Expression";
import { TSTypeParameterInstantiation } from "./TSTypeParameterInstantiation";
import { BlockStatement } from "./BlockStatement";
export declare class CallExpression extends MaybeOptionalExpression {
    constructor(pointer: KNativePointer);
    static createCallExpression(callee: Expression | undefined, _arguments: readonly Expression[], argumentsLen: number, typeParams: TSTypeParameterInstantiation | undefined, optional_arg: boolean, trailingComma: boolean): CallExpression;
    static create1CallExpression(other?: CallExpression): CallExpression;
    static update1CallExpression(original?: CallExpression, other?: CallExpression): CallExpression;
    get calleeConst(): Expression | undefined;
    get callee(): Expression | undefined;
    get typeParamsConst(): TSTypeParameterInstantiation | undefined;
    get typeParams(): TSTypeParameterInstantiation | undefined;
    get argumentsConst(): readonly Expression[];
    get arguments(): readonly Expression[];
    get hasTrailingCommaConst(): boolean;
    get trailingBlockConst(): BlockStatement | undefined;
    get isTrailingBlockInNewLineConst(): boolean;
}
export declare function isCallExpression(node: AstNode): node is CallExpression;
//# sourceMappingURL=CallExpression.d.ts.map