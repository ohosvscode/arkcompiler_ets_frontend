import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
export declare class ImportExpression extends Expression {
    constructor(pointer: KNativePointer);
    static createImportExpression(source?: Expression): ImportExpression;
    static updateImportExpression(original?: ImportExpression, source?: Expression): ImportExpression;
    get source(): Expression | undefined;
    get sourceConst(): Expression | undefined;
}
export declare function isImportExpression(node: AstNode): node is ImportExpression;
//# sourceMappingURL=ImportExpression.d.ts.map