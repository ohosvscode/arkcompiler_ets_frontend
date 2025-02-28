import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { Expression } from "./Expression";
export declare class ReturnStatement extends Statement {
    constructor(pointer: KNativePointer);
    static createReturnStatement(): ReturnStatement;
    static updateReturnStatement(original?: ReturnStatement): ReturnStatement;
    static create1ReturnStatement(argument?: Expression): ReturnStatement;
    static update1ReturnStatement(original?: ReturnStatement, argument?: Expression): ReturnStatement;
    get argument(): Expression | undefined;
    get argumentConst(): Expression | undefined;
}
export declare function isReturnStatement(node: AstNode): node is ReturnStatement;
//# sourceMappingURL=ReturnStatement.d.ts.map