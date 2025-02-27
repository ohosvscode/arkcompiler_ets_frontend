import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
import { Statement } from "./Statement";
export declare class BlockExpression extends Expression {
    constructor(pointer: KNativePointer);
    get statementsConst(): readonly Statement[];
    get statements(): readonly Statement[];
}
export declare function isBlockExpression(node: AstNode): node is BlockExpression;
//# sourceMappingURL=BlockExpression.d.ts.map