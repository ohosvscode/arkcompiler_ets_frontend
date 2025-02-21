import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { MaybeOptionalExpression } from "./MaybeOptionalExpression";
import { Expression } from "./Expression";
import { Es2pandaMemberExpressionKind } from "./../Es2pandaEnums";
export declare class MemberExpression extends MaybeOptionalExpression {
    constructor(pointer: KNativePointer);
    static createMemberExpression(object_arg: Expression | undefined, property: Expression | undefined, kind: Es2pandaMemberExpressionKind, computed: boolean, optional_arg: boolean): MemberExpression;
    static updateMemberExpression(original: MemberExpression | undefined, object_arg: Expression | undefined, property: Expression | undefined, kind: Es2pandaMemberExpressionKind, computed: boolean, optional_arg: boolean): MemberExpression;
    get object(): Expression | undefined;
    get objectConst(): Expression | undefined;
    get property(): Expression | undefined;
    get propertyConst(): Expression | undefined;
    get isComputedConst(): boolean;
    get kindConst(): Es2pandaMemberExpressionKind;
    get isIgnoreBoxConst(): boolean;
}
export declare function isMemberExpression(node: AstNode): node is MemberExpression;
//# sourceMappingURL=MemberExpression.d.ts.map