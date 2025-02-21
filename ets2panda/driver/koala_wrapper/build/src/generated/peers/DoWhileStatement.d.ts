import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { LoopStatement } from "./LoopStatement";
import { Statement } from "./Statement";
import { Expression } from "./Expression";
export declare class DoWhileStatement extends LoopStatement {
    constructor(pointer: KNativePointer);
    get bodyConst(): Statement | undefined;
    get body(): Statement | undefined;
    get testConst(): Expression | undefined;
    get test(): Expression | undefined;
}
export declare function isDoWhileStatement(node: AstNode): node is DoWhileStatement;
//# sourceMappingURL=DoWhileStatement.d.ts.map