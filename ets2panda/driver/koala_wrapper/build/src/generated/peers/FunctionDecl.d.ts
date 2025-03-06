import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { ScriptFunction } from "./ScriptFunction";
export declare abstract class FunctionDecl extends ScriptFunction {
    constructor(pointer: KNativePointer);
}
export declare function isFunctionDecl(node: AstNode): node is FunctionDecl;
//# sourceMappingURL=FunctionDecl.d.ts.map