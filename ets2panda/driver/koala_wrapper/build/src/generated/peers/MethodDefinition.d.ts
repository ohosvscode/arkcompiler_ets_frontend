import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { ClassElement } from "./ClassElement";
import { Es2pandaMethodDefinitionKind } from "./../Es2pandaEnums";
import { Expression } from "./Expression";
import { Es2pandaModifierFlags } from "./../Es2pandaEnums";
export declare class MethodDefinition extends ClassElement {
    constructor(pointer: KNativePointer);
    static createMethodDefinition(kind: Es2pandaMethodDefinitionKind, key: Expression | undefined, value: Expression | undefined, modifiers: Es2pandaModifierFlags, isComputed: boolean): MethodDefinition;
    static updateMethodDefinition(original: MethodDefinition | undefined, kind: Es2pandaMethodDefinitionKind, key: Expression | undefined, value: Expression | undefined, modifiers: Es2pandaModifierFlags, isComputed: boolean): MethodDefinition;
    get kindConst(): Es2pandaMethodDefinitionKind;
    get isConstructorConst(): boolean;
    get isExtensionMethodConst(): boolean;
    get overloadsConst(): readonly MethodDefinition[];
    get baseOverloadMethodConst(): MethodDefinition | undefined;
    get baseOverloadMethod(): MethodDefinition | undefined;
    get asyncPairMethodConst(): MethodDefinition | undefined;
    get asyncPairMethod(): MethodDefinition | undefined;
}
export declare function isMethodDefinition(node: AstNode): node is MethodDefinition;
//# sourceMappingURL=MethodDefinition.d.ts.map