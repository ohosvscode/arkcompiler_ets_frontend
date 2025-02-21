import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
export declare abstract class TypedStatement extends Statement {
    constructor(pointer: KNativePointer);
}
export declare function isTypedStatement(node: AstNode): node is TypedStatement;
//# sourceMappingURL=TypedStatement.d.ts.map