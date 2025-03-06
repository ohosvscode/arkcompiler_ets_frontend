import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { ClassElement } from "./ClassElement";
import { Expression } from "./Expression";
export declare class ClassStaticBlock extends ClassElement {
    constructor(pointer: KNativePointer);
    static createClassStaticBlock(value?: Expression): ClassStaticBlock;
    static updateClassStaticBlock(original?: ClassStaticBlock, value?: Expression): ClassStaticBlock;
}
export declare function isClassStaticBlock(node: AstNode): node is ClassStaticBlock;
//# sourceMappingURL=ClassStaticBlock.d.ts.map