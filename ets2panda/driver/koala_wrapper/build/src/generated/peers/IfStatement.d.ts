import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { Expression } from "./Expression";
export declare class IfStatement extends Statement {
    constructor(pointer: KNativePointer);
    get testConst(): Expression | undefined;
    get test(): Expression | undefined;
    get consequentConst(): Statement | undefined;
    get consequent(): Statement | undefined;
    get alternate(): Statement | undefined;
    get alternateConst(): Statement | undefined;
}
export declare function isIfStatement(node: AstNode): node is IfStatement;
//# sourceMappingURL=IfStatement.d.ts.map