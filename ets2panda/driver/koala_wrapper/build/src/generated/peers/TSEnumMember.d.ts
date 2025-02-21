import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { Expression } from "./Expression";
export declare class TSEnumMember extends Statement {
    constructor(pointer: KNativePointer);
    static createTSEnumMember(key?: Expression, init?: Expression): TSEnumMember;
    static updateTSEnumMember(original?: TSEnumMember, key?: Expression, init?: Expression): TSEnumMember;
    static create1TSEnumMember(key: Expression | undefined, init: Expression | undefined, isGenerated: boolean): TSEnumMember;
    static update1TSEnumMember(original: TSEnumMember | undefined, key: Expression | undefined, init: Expression | undefined, isGenerated: boolean): TSEnumMember;
    get keyConst(): Expression | undefined;
    get key(): Expression | undefined;
    get initConst(): Expression | undefined;
    get init(): Expression | undefined;
    get isGeneratedConst(): boolean;
}
export declare function isTSEnumMember(node: AstNode): node is TSEnumMember;
//# sourceMappingURL=TSEnumMember.d.ts.map