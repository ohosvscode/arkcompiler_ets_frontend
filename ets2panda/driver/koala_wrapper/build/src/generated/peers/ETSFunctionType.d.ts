import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
import { TSTypeParameterDeclaration } from "./TSTypeParameterDeclaration";
import { Expression } from "./Expression";
import { TSInterfaceDeclaration } from "./TSInterfaceDeclaration";
import { Es2pandaScriptFunctionFlags } from "./../Es2pandaEnums";
export declare class ETSFunctionType extends TypeNode {
    constructor(pointer: KNativePointer);
    get typeParamsConst(): TSTypeParameterDeclaration | undefined;
    get typeParams(): TSTypeParameterDeclaration | undefined;
    get paramsConst(): readonly Expression[];
    get returnTypeConst(): TypeNode | undefined;
    get returnType(): TypeNode | undefined;
    get functionalInterface(): TSInterfaceDeclaration | undefined;
    get functionalInterfaceConst(): TSInterfaceDeclaration | undefined;
    get flags(): Es2pandaScriptFunctionFlags;
    get isThrowingConst(): boolean;
    get isRethrowingConst(): boolean;
    get isExtensionFunctionConst(): boolean;
}
export declare function isETSFunctionType(node: AstNode): node is ETSFunctionType;
//# sourceMappingURL=ETSFunctionType.d.ts.map