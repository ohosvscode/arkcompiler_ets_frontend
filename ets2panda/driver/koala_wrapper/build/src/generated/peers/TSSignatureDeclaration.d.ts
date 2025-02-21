import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypedAstNode } from "./TypedAstNode";
import { TSTypeParameterDeclaration } from "./TSTypeParameterDeclaration";
import { Expression } from "./Expression";
import { TypeNode } from "./TypeNode";
import { Es2pandaTSSignatureDeclarationKind } from "./../Es2pandaEnums";
export declare class TSSignatureDeclaration extends TypedAstNode {
    constructor(pointer: KNativePointer);
    get typeParamsConst(): TSTypeParameterDeclaration | undefined;
    get typeParams(): TSTypeParameterDeclaration | undefined;
    get paramsConst(): readonly Expression[];
    get returnTypeAnnotationConst(): TypeNode | undefined;
    get returnTypeAnnotation(): TypeNode | undefined;
    get kindConst(): Es2pandaTSSignatureDeclarationKind;
}
export declare function isTSSignatureDeclaration(node: AstNode): node is TSSignatureDeclaration;
//# sourceMappingURL=TSSignatureDeclaration.d.ts.map