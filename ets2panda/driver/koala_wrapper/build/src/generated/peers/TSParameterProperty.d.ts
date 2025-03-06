import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
import { Es2pandaAccessibilityOption } from "./../Es2pandaEnums";
export declare class TSParameterProperty extends Expression {
    constructor(pointer: KNativePointer);
    static createTSParameterProperty(accessibility: Es2pandaAccessibilityOption, parameter: Expression | undefined, readonly_arg: boolean, isStatic: boolean, isExport: boolean): TSParameterProperty;
    static updateTSParameterProperty(original: TSParameterProperty | undefined, accessibility: Es2pandaAccessibilityOption, parameter: Expression | undefined, readonly_arg: boolean, isStatic: boolean, isExport: boolean): TSParameterProperty;
    get accessibilityConst(): Es2pandaAccessibilityOption;
    get readonlyConst(): boolean;
    get isStaticConst(): boolean;
    get isExportConst(): boolean;
    get parameterConst(): Expression | undefined;
}
export declare function isTSParameterProperty(node: AstNode): node is TSParameterProperty;
//# sourceMappingURL=TSParameterProperty.d.ts.map