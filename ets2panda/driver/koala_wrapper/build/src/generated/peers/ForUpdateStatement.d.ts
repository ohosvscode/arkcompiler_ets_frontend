import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { LoopStatement } from "./LoopStatement";
import { Expression } from "./Expression";
import { Statement } from "./Statement";
export declare class ForUpdateStatement extends LoopStatement {
    constructor(pointer: KNativePointer);
    get init(): AstNode | undefined;
    get initConst(): AstNode | undefined;
    get test(): Expression | undefined;
    get testConst(): Expression | undefined;
    get updateConst(): Expression | undefined;
    get body(): Statement | undefined;
    get bodyConst(): Statement | undefined;
}
export declare function isForUpdateStatement(node: AstNode): node is ForUpdateStatement;
//# sourceMappingURL=ForUpdateStatement.d.ts.map