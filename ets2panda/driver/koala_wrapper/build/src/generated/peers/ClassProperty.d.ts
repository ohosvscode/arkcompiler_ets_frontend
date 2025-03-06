import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { ClassElement } from "./ClassElement";
import { Expression } from "./Expression";
import { TypeNode } from "./TypeNode";
import { Es2pandaModifierFlags } from "./../Es2pandaEnums";
import { AnnotationUsage } from "./AnnotationUsage";
export declare class ClassProperty extends ClassElement {
    constructor(pointer: KNativePointer);
    static createClassProperty(key: Expression | undefined, value: Expression | undefined, typeAnnotation: TypeNode | undefined, modifiers: Es2pandaModifierFlags, isComputed: boolean): ClassProperty;
    static updateClassProperty(original: ClassProperty | undefined, key: Expression | undefined, value: Expression | undefined, typeAnnotation: TypeNode | undefined, modifiers: Es2pandaModifierFlags, isComputed: boolean): ClassProperty;
    get typeAnnotationConst(): TypeNode | undefined;
    get annotations(): readonly AnnotationUsage[];
    get annotationsConst(): readonly AnnotationUsage[];
}
export declare function isClassProperty(node: AstNode): node is ClassProperty;
//# sourceMappingURL=ClassProperty.d.ts.map