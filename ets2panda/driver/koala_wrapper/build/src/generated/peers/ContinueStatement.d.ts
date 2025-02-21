import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { Identifier } from "./Identifier";
export declare class ContinueStatement extends Statement {
    constructor(pointer: KNativePointer);
    static createContinueStatement(): ContinueStatement;
    static updateContinueStatement(original?: ContinueStatement): ContinueStatement;
    static create1ContinueStatement(ident?: Identifier): ContinueStatement;
    static update1ContinueStatement(original?: ContinueStatement, ident?: Identifier): ContinueStatement;
    get identConst(): Identifier | undefined;
    get ident(): Identifier | undefined;
    get targetConst(): AstNode | undefined;
}
export declare function isContinueStatement(node: AstNode): node is ContinueStatement;
//# sourceMappingURL=ContinueStatement.d.ts.map