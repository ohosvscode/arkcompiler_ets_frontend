import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
import { Identifier } from "./Identifier";
import { TypeNode } from "./TypeNode";
import { Es2pandaModifierFlags } from "./../Es2pandaEnums";
import { AnnotationUsage } from "./AnnotationUsage";
export declare class TSTypeParameter extends Expression {
    constructor(pointer: KNativePointer);
    static createTSTypeParameter(name?: Identifier, constraint?: TypeNode, defaultType?: TypeNode): TSTypeParameter;
    static updateTSTypeParameter(original?: TSTypeParameter, name?: Identifier, constraint?: TypeNode, defaultType?: TypeNode): TSTypeParameter;
    static create1TSTypeParameter(name: Identifier | undefined, constraint: TypeNode | undefined, defaultType: TypeNode | undefined, flags: Es2pandaModifierFlags): TSTypeParameter;
    static update1TSTypeParameter(original: TSTypeParameter | undefined, name: Identifier | undefined, constraint: TypeNode | undefined, defaultType: TypeNode | undefined, flags: Es2pandaModifierFlags): TSTypeParameter;
    get nameConst(): Identifier | undefined;
    get name(): Identifier | undefined;
    get constraint(): TypeNode | undefined;
    get constraintConst(): TypeNode | undefined;
    get defaultTypeConst(): TypeNode | undefined;
    get annotations(): readonly AnnotationUsage[];
    get annotationsConst(): readonly AnnotationUsage[];
}
export declare function isTSTypeParameter(node: AstNode): node is TSTypeParameter;
//# sourceMappingURL=TSTypeParameter.d.ts.map