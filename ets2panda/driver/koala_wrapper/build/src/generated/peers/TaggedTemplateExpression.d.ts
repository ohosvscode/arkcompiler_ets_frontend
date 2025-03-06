import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
import { TemplateLiteral } from "./TemplateLiteral";
import { TSTypeParameterInstantiation } from "./TSTypeParameterInstantiation";
export declare class TaggedTemplateExpression extends Expression {
    constructor(pointer: KNativePointer);
    static createTaggedTemplateExpression(tag?: Expression, quasi?: TemplateLiteral, typeParams?: TSTypeParameterInstantiation): TaggedTemplateExpression;
    static updateTaggedTemplateExpression(original?: TaggedTemplateExpression, tag?: Expression, quasi?: TemplateLiteral, typeParams?: TSTypeParameterInstantiation): TaggedTemplateExpression;
    get tagConst(): Expression | undefined;
    get quasiConst(): TemplateLiteral | undefined;
    get typeParamsConst(): TSTypeParameterInstantiation | undefined;
}
export declare function isTaggedTemplateExpression(node: AstNode): node is TaggedTemplateExpression;
//# sourceMappingURL=TaggedTemplateExpression.d.ts.map