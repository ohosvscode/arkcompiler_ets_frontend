import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { Expression } from "./Expression";
export declare class Decorator extends Statement {
    constructor(pointer: KNativePointer);
    static createDecorator(expr?: Expression): Decorator;
    static updateDecorator(original?: Decorator, expr?: Expression): Decorator;
    get exprConst(): Expression | undefined;
}
export declare function isDecorator(node: AstNode): node is Decorator;
//# sourceMappingURL=Decorator.d.ts.map