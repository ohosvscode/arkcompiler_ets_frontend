import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { BlockStatement } from "./BlockStatement";
import { CatchClause } from "./CatchClause";
export declare class TryStatement extends Statement {
    constructor(pointer: KNativePointer);
    get finallyBlockConst(): BlockStatement | undefined;
    get blockConst(): BlockStatement | undefined;
    get hasFinalizerConst(): boolean;
    get catchClausesConst(): readonly CatchClause[];
    get finallyCanCompleteNormallyConst(): boolean;
}
export declare function isTryStatement(node: AstNode): node is TryStatement;
//# sourceMappingURL=TryStatement.d.ts.map