import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { Expression } from "./Expression";
export declare class AssertStatement extends Statement {
    constructor(pointer: KNativePointer);
    static createAssertStatement(test?: Expression, second?: Expression): AssertStatement;
    static updateAssertStatement(original?: AssertStatement, test?: Expression, second?: Expression): AssertStatement;
    get testConst(): Expression | undefined;
    get test(): Expression | undefined;
    get secondConst(): Expression | undefined;
}
export declare function isAssertStatement(node: AstNode): node is AssertStatement;
//# sourceMappingURL=AssertStatement.d.ts.map