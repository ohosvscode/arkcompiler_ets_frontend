import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypedStatement } from "./TypedStatement";
import { Expression } from "./Expression";
import { BlockStatement } from "./BlockStatement";
export declare class CatchClause extends TypedStatement {
    constructor(pointer: KNativePointer);
    static createCatchClause(param?: Expression, body?: BlockStatement): CatchClause;
    static updateCatchClause(original?: CatchClause, param?: Expression, body?: BlockStatement): CatchClause;
    get param(): Expression | undefined;
    get paramConst(): Expression | undefined;
    get body(): BlockStatement | undefined;
    get bodyConst(): BlockStatement | undefined;
}
export declare function isCatchClause(node: AstNode): node is CatchClause;
//# sourceMappingURL=CatchClause.d.ts.map