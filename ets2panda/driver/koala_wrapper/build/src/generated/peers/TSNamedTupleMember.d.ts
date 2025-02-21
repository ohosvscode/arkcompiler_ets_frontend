import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypeNode } from "./TypeNode";
import { Expression } from "./Expression";
export declare class TSNamedTupleMember extends TypeNode {
    constructor(pointer: KNativePointer);
    static createTSNamedTupleMember(label: Expression | undefined, elementType: TypeNode | undefined, optional_arg: boolean): TSNamedTupleMember;
    static updateTSNamedTupleMember(original: TSNamedTupleMember | undefined, label: Expression | undefined, elementType: TypeNode | undefined, optional_arg: boolean): TSNamedTupleMember;
    get labelConst(): Expression | undefined;
    get elementType(): TypeNode | undefined;
    get elementTypeConst(): TypeNode | undefined;
    get isOptionalConst(): boolean;
}
export declare function isTSNamedTupleMember(node: AstNode): node is TSNamedTupleMember;
//# sourceMappingURL=TSNamedTupleMember.d.ts.map