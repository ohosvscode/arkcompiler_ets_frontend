import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { ClassDefinition } from "./ClassDefinition";
import { Decorator } from "./Decorator";
export declare class ClassDeclaration extends Statement {
    constructor(pointer: KNativePointer);
    static createClassDeclaration(def?: ClassDefinition): ClassDeclaration;
    static updateClassDeclaration(original?: ClassDeclaration, def?: ClassDefinition): ClassDeclaration;
    get definition(): ClassDefinition | undefined;
    get definitionConst(): ClassDefinition | undefined;
    get decoratorsConst(): readonly Decorator[];
}
export declare function isClassDeclaration(node: AstNode): node is ClassDeclaration;
//# sourceMappingURL=ClassDeclaration.d.ts.map