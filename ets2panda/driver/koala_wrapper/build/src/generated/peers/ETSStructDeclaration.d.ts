import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { ClassDeclaration } from "./ClassDeclaration";
import { ClassDefinition } from "./ClassDefinition";
export declare class ETSStructDeclaration extends ClassDeclaration {
    constructor(pointer: KNativePointer);
    static createETSStructDeclaration(def?: ClassDefinition): ETSStructDeclaration;
    static updateETSStructDeclaration(original?: ETSStructDeclaration, def?: ClassDefinition): ETSStructDeclaration;
}
export declare function isETSStructDeclaration(node: AstNode): node is ETSStructDeclaration;
//# sourceMappingURL=ETSStructDeclaration.d.ts.map