import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
export declare class TSInterfaceBody extends Expression {
    constructor(pointer: KNativePointer);
    static createTSInterfaceBody(body: readonly AstNode[], bodyLen: number): TSInterfaceBody;
    static updateTSInterfaceBody(original: TSInterfaceBody | undefined, body: readonly AstNode[], bodyLen: number): TSInterfaceBody;
    get bodyPtr(): readonly AstNode[];
    get body(): readonly AstNode[];
    get bodyConst(): readonly AstNode[];
}
export declare function isTSInterfaceBody(node: AstNode): node is TSInterfaceBody;
//# sourceMappingURL=TSInterfaceBody.d.ts.map