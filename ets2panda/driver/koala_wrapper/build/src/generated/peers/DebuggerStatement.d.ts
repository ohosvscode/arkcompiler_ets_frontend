import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
export declare class DebuggerStatement extends Statement {
    constructor(pointer: KNativePointer);
    static createDebuggerStatement(): DebuggerStatement;
    static updateDebuggerStatement(original?: DebuggerStatement): DebuggerStatement;
}
export declare function isDebuggerStatement(node: AstNode): node is DebuggerStatement;
//# sourceMappingURL=DebuggerStatement.d.ts.map