import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Expression } from "./Expression";
export declare class TemplateElement extends Expression {
    constructor(pointer: KNativePointer);
    static createTemplateElement(): TemplateElement;
    static updateTemplateElement(original?: TemplateElement): TemplateElement;
    static create1TemplateElement(raw: string, cooked: string): TemplateElement;
    static update1TemplateElement(original: TemplateElement | undefined, raw: string, cooked: string): TemplateElement;
    get rawConst(): string;
    get cookedConst(): string;
}
export declare function isTemplateElement(node: AstNode): node is TemplateElement;
//# sourceMappingURL=TemplateElement.d.ts.map