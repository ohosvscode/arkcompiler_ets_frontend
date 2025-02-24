import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { LoopStatement } from "./LoopStatement";
import { Expression } from "./Expression";
import { Statement } from "./Statement";
export declare class ForInStatement extends LoopStatement {
    constructor(pointer: KNativePointer);
    get left(): AstNode | undefined;
    get leftConst(): AstNode | undefined;
    get right(): Expression | undefined;
    get rightConst(): Expression | undefined;
    get body(): Statement | undefined;
    get bodyConst(): Statement | undefined;
}
export declare function isForInStatement(node: AstNode): node is ForInStatement;
//# sourceMappingURL=ForInStatement.d.ts.map