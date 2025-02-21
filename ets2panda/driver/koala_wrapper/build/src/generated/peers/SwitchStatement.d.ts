import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { Expression } from "./Expression";
import { SwitchCaseStatement } from "./SwitchCaseStatement";
export declare class SwitchStatement extends Statement {
    constructor(pointer: KNativePointer);
    static createSwitchStatement(discriminant: Expression | undefined, cases: readonly SwitchCaseStatement[], casesLen: number): SwitchStatement;
    static updateSwitchStatement(original: SwitchStatement | undefined, discriminant: Expression | undefined, cases: readonly SwitchCaseStatement[], casesLen: number): SwitchStatement;
    get discriminantConst(): Expression | undefined;
    get discriminant(): Expression | undefined;
    get casesConst(): readonly SwitchCaseStatement[];
    get cases(): readonly SwitchCaseStatement[];
}
export declare function isSwitchStatement(node: AstNode): node is SwitchStatement;
//# sourceMappingURL=SwitchStatement.d.ts.map