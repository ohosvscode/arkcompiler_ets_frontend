import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
export declare abstract class LoopStatement extends Statement {
    constructor(pointer: KNativePointer);
}
export declare function isLoopStatement(node: AstNode): node is LoopStatement;
//# sourceMappingURL=LoopStatement.d.ts.map