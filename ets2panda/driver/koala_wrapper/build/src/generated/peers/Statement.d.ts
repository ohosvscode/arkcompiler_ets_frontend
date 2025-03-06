import { AstNode, KNativePointer } from "../../reexport-for-generated";
export declare abstract class Statement extends AstNode {
    constructor(pointer: KNativePointer);
}
export declare function isStatement(node: AstNode): node is Statement;
//# sourceMappingURL=Statement.d.ts.map