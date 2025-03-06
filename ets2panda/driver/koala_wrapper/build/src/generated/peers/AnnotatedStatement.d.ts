import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
export declare abstract class AnnotatedStatement extends Statement {
    constructor(pointer: KNativePointer);
}
export declare function isAnnotatedStatement(node: AstNode): node is AnnotatedStatement;
//# sourceMappingURL=AnnotatedStatement.d.ts.map