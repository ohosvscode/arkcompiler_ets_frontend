import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { AnnotatedExpression } from "./AnnotatedExpression";
import { TypeNode } from "./TypeNode";
import { Decorator } from "./Decorator";
export declare class Identifier extends AnnotatedExpression {
    constructor(pointer: KNativePointer);
    static createIdentifier(): Identifier;
    static updateIdentifier(original?: Identifier): Identifier;
    static create1Identifier(name: string): Identifier;
    static update1Identifier(original: Identifier | undefined, name: string): Identifier;
    static create2Identifier(name: string, typeAnnotation?: TypeNode): Identifier;
    static update2Identifier(original: Identifier | undefined, name: string, typeAnnotation?: TypeNode): Identifier;
    get nameConst(): string;
    get name(): string;
    get decoratorsConst(): readonly Decorator[];
    get isErrorPlaceHolderConst(): boolean;
    get isOptionalConst(): boolean;
    get isReferenceConst(): boolean;
    get isTdzConst(): boolean;
    get isAccessorConst(): boolean;
    get isMutatorConst(): boolean;
    get isReceiverConst(): boolean;
    get isPrivateIdentConst(): boolean;
    get isIgnoreBoxConst(): boolean;
    get isAnnotationDeclConst(): boolean;
    get isAnnotationUsageConst(): boolean;
    get typeAnnotationConst(): TypeNode | undefined;
}
export declare function isIdentifier(node: AstNode): node is Identifier;
//# sourceMappingURL=Identifier.d.ts.map