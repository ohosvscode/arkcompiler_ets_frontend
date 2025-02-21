import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
import { Identifier } from "./Identifier";
export declare class TSQualifiedName extends Expression {
    constructor(pointer: KNativePointer);
    static createTSQualifiedName(left?: Expression, right?: Identifier): TSQualifiedName;
    static updateTSQualifiedName(original?: TSQualifiedName, left?: Expression, right?: Identifier): TSQualifiedName;
    get leftConst(): Expression | undefined;
    get left(): Expression | undefined;
    get rightConst(): Identifier | undefined;
    get right(): Identifier | undefined;
}
export declare function isTSQualifiedName(node: AstNode): node is TSQualifiedName;
//# sourceMappingURL=TSQualifiedName.d.ts.map