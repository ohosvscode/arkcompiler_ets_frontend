import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypedStatement } from "./TypedStatement";
import { TSInterfaceHeritage } from "./TSInterfaceHeritage";
import { TSInterfaceBody } from "./TSInterfaceBody";
import { Identifier } from "./Identifier";
import { TSTypeParameterDeclaration } from "./TSTypeParameterDeclaration";
import { Decorator } from "./Decorator";
import { ClassDeclaration } from "./ClassDeclaration";
import { AnnotationUsage } from "./AnnotationUsage";
export declare class TSInterfaceDeclaration extends TypedStatement {
    constructor(pointer: KNativePointer);
    static createTSInterfaceDeclaration(_extends: readonly TSInterfaceHeritage[], extendsLen: number, id: AstNode | undefined, typeParams: AstNode | undefined, body: AstNode | undefined, isStatic: boolean, isExternal: boolean): TSInterfaceDeclaration;
    static updateTSInterfaceDeclaration(original: TSInterfaceDeclaration | undefined, _extends: readonly TSInterfaceHeritage[], extendsLen: number, id: AstNode | undefined, typeParams: AstNode | undefined, body: AstNode | undefined, isStatic: boolean, isExternal: boolean): TSInterfaceDeclaration;
    get body(): TSInterfaceBody | undefined;
    get bodyConst(): TSInterfaceBody | undefined;
    get id(): Identifier | undefined;
    get idConst(): Identifier | undefined;
    get internalNameConst(): string;
    get isStaticConst(): boolean;
    get isFromExternalConst(): boolean;
    get typeParamsConst(): TSTypeParameterDeclaration | undefined;
    get typeParams(): TSTypeParameterDeclaration | undefined;
    get extends(): readonly TSInterfaceHeritage[];
    get extendsConst(): readonly TSInterfaceHeritage[];
    get decoratorsConst(): readonly Decorator[];
    get getAnonClass(): ClassDeclaration | undefined;
    get getAnonClassConst(): ClassDeclaration | undefined;
    get annotations(): readonly AnnotationUsage[];
    get annotationsConst(): readonly AnnotationUsage[];
}
export declare function isTSInterfaceDeclaration(node: AstNode): node is TSInterfaceDeclaration;
//# sourceMappingURL=TSInterfaceDeclaration.d.ts.map