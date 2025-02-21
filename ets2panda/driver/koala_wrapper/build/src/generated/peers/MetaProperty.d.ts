import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
import { Es2pandaMetaPropertyKind } from "./../Es2pandaEnums";
export declare class MetaProperty extends Expression {
    constructor(pointer: KNativePointer);
    static createMetaProperty(kind: Es2pandaMetaPropertyKind): MetaProperty;
    static updateMetaProperty(original: MetaProperty | undefined, kind: Es2pandaMetaPropertyKind): MetaProperty;
    get kindConst(): Es2pandaMetaPropertyKind;
}
export declare function isMetaProperty(node: AstNode): node is MetaProperty;
//# sourceMappingURL=MetaProperty.d.ts.map