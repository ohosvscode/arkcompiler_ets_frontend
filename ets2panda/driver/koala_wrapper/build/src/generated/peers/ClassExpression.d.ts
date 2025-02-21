import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
import { ClassDefinition } from "./ClassDefinition";
export declare class ClassExpression extends Expression {
    constructor(pointer: KNativePointer);
    static createClassExpression(def?: ClassDefinition): ClassExpression;
    static updateClassExpression(original?: ClassExpression, def?: ClassDefinition): ClassExpression;
    get definitionConst(): ClassDefinition | undefined;
}
export declare function isClassExpression(node: AstNode): node is ClassExpression;
//# sourceMappingURL=ClassExpression.d.ts.map