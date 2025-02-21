import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { Identifier } from "./Identifier";
export declare class LabelledStatement extends Statement {
    constructor(pointer: KNativePointer);
    get bodyConst(): Statement | undefined;
    get identConst(): Identifier | undefined;
    get ident(): Identifier | undefined;
}
export declare function isLabelledStatement(node: AstNode): node is LabelledStatement;
//# sourceMappingURL=LabelledStatement.d.ts.map