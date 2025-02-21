import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
import { TSTypeParameter } from "./TSTypeParameter";
import { Es2pandaMappedOption } from "./../Es2pandaEnums";
export declare class TSMappedType extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSMappedType(typeParameter: TSTypeParameter | undefined, typeAnnotation: TypeNode | undefined, readonly_arg: Es2pandaMappedOption, optional_arg: Es2pandaMappedOption): TSMappedType;
    static updateTSMappedType(original: TSMappedType | undefined, typeParameter: TSTypeParameter | undefined, typeAnnotation: TypeNode | undefined, readonly_arg: Es2pandaMappedOption, optional_arg: Es2pandaMappedOption): TSMappedType;
    get typeParameter(): TSTypeParameter | undefined;
    get typeAnnotation(): TypeNode | undefined;
    get readonly(): Es2pandaMappedOption;
    get optional(): Es2pandaMappedOption;
}
export declare function isTSMappedType(node: AstNode): node is TSMappedType;
//# sourceMappingURL=TSMappedType.d.ts.map