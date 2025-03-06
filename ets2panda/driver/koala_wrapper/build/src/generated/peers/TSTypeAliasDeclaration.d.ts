import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { AnnotatedStatement } from "./AnnotatedStatement";
import { Identifier } from "./Identifier";
import { TSTypeParameterDeclaration } from "./TSTypeParameterDeclaration";
import { TypeNode } from "./TypeNode";
import { Decorator } from "./Decorator";
import { AnnotationUsage } from "./AnnotationUsage";
export declare class TSTypeAliasDeclaration extends AnnotatedStatement {
    constructor(pointer: KNativePointer);
    static createTSTypeAliasDeclaration(id?: Identifier, typeParams?: TSTypeParameterDeclaration, typeAnnotation?: TypeNode): TSTypeAliasDeclaration;
    static updateTSTypeAliasDeclaration(original?: TSTypeAliasDeclaration, id?: Identifier, typeParams?: TSTypeParameterDeclaration, typeAnnotation?: TypeNode): TSTypeAliasDeclaration;
    static create1TSTypeAliasDeclaration(id?: Identifier): TSTypeAliasDeclaration;
    static update1TSTypeAliasDeclaration(original?: TSTypeAliasDeclaration, id?: Identifier): TSTypeAliasDeclaration;
    get id(): Identifier | undefined;
    get idConst(): Identifier | undefined;
    get typeParamsConst(): TSTypeParameterDeclaration | undefined;
    get decoratorsConst(): readonly Decorator[];
    get annotations(): readonly AnnotationUsage[];
    get annotationsConst(): readonly AnnotationUsage[];
    get typeAnnotationConst(): TypeNode | undefined;
}
export declare function isTSTypeAliasDeclaration(node: AstNode): node is TSTypeAliasDeclaration;
//# sourceMappingURL=TSTypeAliasDeclaration.d.ts.map