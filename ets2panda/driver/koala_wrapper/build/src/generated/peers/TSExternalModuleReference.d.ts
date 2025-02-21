import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
export declare class TSExternalModuleReference extends Expression {
    constructor(pointer: KNativePointer);
    static createTSExternalModuleReference(expr?: Expression): TSExternalModuleReference;
    static updateTSExternalModuleReference(original?: TSExternalModuleReference, expr?: Expression): TSExternalModuleReference;
    get exprConst(): Expression | undefined;
}
export declare function isTSExternalModuleReference(node: AstNode): node is TSExternalModuleReference;
//# sourceMappingURL=TSExternalModuleReference.d.ts.map