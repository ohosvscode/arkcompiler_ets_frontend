import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { Expression } from "./Expression";
export declare class ThrowStatement extends Statement {
    constructor(pointer: KNativePointer);
    static createThrowStatement(argument?: Expression): ThrowStatement;
    static updateThrowStatement(original?: ThrowStatement, argument?: Expression): ThrowStatement;
    get argumentConst(): Expression | undefined;
}
export declare function isThrowStatement(node: AstNode): node is ThrowStatement;
//# sourceMappingURL=ThrowStatement.d.ts.map