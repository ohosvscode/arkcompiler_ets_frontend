import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
import { TemplateElement } from "./TemplateElement";
export declare class TemplateLiteral extends Expression {
    constructor(pointer: KNativePointer);
    static createTemplateLiteral(quasis: readonly TemplateElement[], quasisLen: number, expressions: readonly Expression[], expressionsLen: number, multilineString: string): TemplateLiteral;
    static updateTemplateLiteral(original: TemplateLiteral | undefined, quasis: readonly TemplateElement[], quasisLen: number, expressions: readonly Expression[], expressionsLen: number, multilineString: string): TemplateLiteral;
    get quasisConst(): readonly TemplateElement[];
    get expressionsConst(): readonly Expression[];
}
export declare function isTemplateLiteral(node: AstNode): node is TemplateLiteral;
//# sourceMappingURL=TemplateLiteral.d.ts.map