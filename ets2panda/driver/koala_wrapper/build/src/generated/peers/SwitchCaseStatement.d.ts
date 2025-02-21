import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { Expression } from "./Expression";
export declare class SwitchCaseStatement extends Statement {
    constructor(pointer: KNativePointer);
    get test(): Expression | undefined;
    get testConst(): Expression | undefined;
    get consequentConst(): readonly Statement[];
}
export declare function isSwitchCaseStatement(node: AstNode): node is SwitchCaseStatement;
//# sourceMappingURL=SwitchCaseStatement.d.ts.map