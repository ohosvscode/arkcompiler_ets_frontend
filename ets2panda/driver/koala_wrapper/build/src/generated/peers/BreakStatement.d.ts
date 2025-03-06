import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { Identifier } from "./Identifier";
export declare class BreakStatement extends Statement {
    constructor(pointer: KNativePointer);
    static createBreakStatement(): BreakStatement;
    static updateBreakStatement(original?: BreakStatement): BreakStatement;
    static create1BreakStatement(ident?: Identifier): BreakStatement;
    static update1BreakStatement(original?: BreakStatement, ident?: Identifier): BreakStatement;
    get identConst(): Identifier | undefined;
    get ident(): Identifier | undefined;
    get targetConst(): AstNode | undefined;
}
export declare function isBreakStatement(node: AstNode): node is BreakStatement;
//# sourceMappingURL=BreakStatement.d.ts.map