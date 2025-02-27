import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
export declare class EmptyStatement extends Statement {
    constructor(pointer: KNativePointer);
    static createEmptyStatement(): EmptyStatement;
    static updateEmptyStatement(original?: EmptyStatement): EmptyStatement;
}
export declare function isEmptyStatement(node: AstNode): node is EmptyStatement;
//# sourceMappingURL=EmptyStatement.d.ts.map