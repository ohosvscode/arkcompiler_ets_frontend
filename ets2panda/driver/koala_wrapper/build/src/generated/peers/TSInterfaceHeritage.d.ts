import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
import { TypeNode } from "./TypeNode";
export declare class TSInterfaceHeritage extends Expression {
    constructor(pointer: KNativePointer);
    static createTSInterfaceHeritage(expr?: TypeNode): TSInterfaceHeritage;
    static updateTSInterfaceHeritage(original?: TSInterfaceHeritage, expr?: TypeNode): TSInterfaceHeritage;
    get expr(): TypeNode | undefined;
    get exprConst(): TypeNode | undefined;
}
export declare function isTSInterfaceHeritage(node: AstNode): node is TSInterfaceHeritage;
//# sourceMappingURL=TSInterfaceHeritage.d.ts.map