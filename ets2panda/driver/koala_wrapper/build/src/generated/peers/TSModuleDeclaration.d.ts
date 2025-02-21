import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { Expression } from "./Expression";
export declare class TSModuleDeclaration extends Statement {
    constructor(pointer: KNativePointer);
    get nameConst(): Expression | undefined;
    get bodyConst(): Statement | undefined;
    get globalConst(): boolean;
    get isExternalOrAmbientConst(): boolean;
}
export declare function isTSModuleDeclaration(node: AstNode): node is TSModuleDeclaration;
//# sourceMappingURL=TSModuleDeclaration.d.ts.map