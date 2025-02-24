import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
import { Expression } from "./Expression";
import { TSTypeParameterInstantiation } from "./TSTypeParameterInstantiation";
export declare class TSImportType extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSImportType(param: Expression | undefined, typeParams: TSTypeParameterInstantiation | undefined, qualifier: Expression | undefined, isTypeof: boolean): TSImportType;
    static updateTSImportType(original: TSImportType | undefined, param: Expression | undefined, typeParams: TSTypeParameterInstantiation | undefined, qualifier: Expression | undefined, isTypeof: boolean): TSImportType;
    get paramConst(): Expression | undefined;
    get typeParamsConst(): TSTypeParameterInstantiation | undefined;
    get qualifierConst(): Expression | undefined;
    get isTypeofConst(): boolean;
}
export declare function isTSImportType(node: AstNode): node is TSImportType;
//# sourceMappingURL=TSImportType.d.ts.map