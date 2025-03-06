import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Literal } from "./Literal";
export declare class BooleanLiteral extends Literal {
    constructor(pointer: KNativePointer);
    static createBooleanLiteral(value: boolean): BooleanLiteral;
    static updateBooleanLiteral(original: BooleanLiteral | undefined, value: boolean): BooleanLiteral;
    get valueConst(): boolean;
}
export declare function isBooleanLiteral(node: AstNode): node is BooleanLiteral;
//# sourceMappingURL=BooleanLiteral.d.ts.map