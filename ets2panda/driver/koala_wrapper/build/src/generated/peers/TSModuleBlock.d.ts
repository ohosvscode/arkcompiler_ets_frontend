import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
export declare class TSModuleBlock extends Statement {
    constructor(pointer: KNativePointer);
    get statementsConst(): readonly Statement[];
}
export declare function isTSModuleBlock(node: AstNode): node is TSModuleBlock;
//# sourceMappingURL=TSModuleBlock.d.ts.map