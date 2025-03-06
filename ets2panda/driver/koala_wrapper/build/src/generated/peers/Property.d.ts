import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
import { Es2pandaPropertyKind } from "./../Es2pandaEnums";
export declare class Property extends Expression {
    constructor(pointer: KNativePointer);
    static createProperty(key?: Expression, value?: Expression): Property;
    static updateProperty(original?: Property, key?: Expression, value?: Expression): Property;
    static create1Property(kind: Es2pandaPropertyKind, key: Expression | undefined, value: Expression | undefined, isMethod: boolean, isComputed: boolean): Property;
    static update1Property(original: Property | undefined, kind: Es2pandaPropertyKind, key: Expression | undefined, value: Expression | undefined, isMethod: boolean, isComputed: boolean): Property;
    get key(): Expression | undefined;
    get keyConst(): Expression | undefined;
    get valueConst(): Expression | undefined;
    get value(): Expression | undefined;
    get kindConst(): Es2pandaPropertyKind;
    get isMethodConst(): boolean;
    get isShorthandConst(): boolean;
    get isComputedConst(): boolean;
    get isAccessorConst(): boolean;
}
export declare function isProperty(node: AstNode): node is Property;
//# sourceMappingURL=Property.d.ts.map