import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { LoopStatement } from "./LoopStatement";
import { Expression } from "./Expression";
import { Statement } from "./Statement";
export declare class WhileStatement extends LoopStatement {
    constructor(pointer: KNativePointer);
    get testConst(): Expression | undefined;
    get test(): Expression | undefined;
    get bodyConst(): Statement | undefined;
    get body(): Statement | undefined;
}
export declare function isWhileStatement(node: AstNode): node is WhileStatement;
//# sourceMappingURL=WhileStatement.d.ts.map