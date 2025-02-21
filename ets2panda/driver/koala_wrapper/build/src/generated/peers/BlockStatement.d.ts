import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
export declare class BlockStatement extends Statement {
    constructor(pointer: KNativePointer);
    get statementsConst(): readonly Statement[];
    get statements(): readonly Statement[];
}
export declare function isBlockStatement(node: AstNode): node is BlockStatement;
//# sourceMappingURL=BlockStatement.d.ts.map