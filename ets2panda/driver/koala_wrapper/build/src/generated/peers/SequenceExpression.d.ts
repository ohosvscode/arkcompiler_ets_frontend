import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
export declare class SequenceExpression extends Expression {
    constructor(pointer: KNativePointer);
    static createSequenceExpression(sequence_arg: readonly Expression[], sequenceLen: number): SequenceExpression;
    static updateSequenceExpression(original: SequenceExpression | undefined, sequence_arg: readonly Expression[], sequenceLen: number): SequenceExpression;
    get sequenceConst(): readonly Expression[];
    get sequence(): readonly Expression[];
}
export declare function isSequenceExpression(node: AstNode): node is SequenceExpression;
//# sourceMappingURL=SequenceExpression.d.ts.map