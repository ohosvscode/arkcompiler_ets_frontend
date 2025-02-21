import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { Expression } from "./Expression";
export declare class AnnotationDeclaration extends Statement {
    constructor(pointer: KNativePointer);
    static createAnnotationDeclaration(expr?: Expression): AnnotationDeclaration;
    static updateAnnotationDeclaration(original?: AnnotationDeclaration, expr?: Expression): AnnotationDeclaration;
    static create1AnnotationDeclaration(expr: Expression | undefined, properties: readonly AstNode[], propertiesLen: number): AnnotationDeclaration;
    static update1AnnotationDeclaration(original: AnnotationDeclaration | undefined, expr: Expression | undefined, properties: readonly AstNode[], propertiesLen: number): AnnotationDeclaration;
    get internalNameConst(): string;
    get exprConst(): Expression | undefined;
    get expr(): Expression | undefined;
    get properties(): readonly AstNode[];
    get propertiesConst(): readonly AstNode[];
    get propertiesPtrConst(): readonly AstNode[];
}
export declare function isAnnotationDeclaration(node: AstNode): node is AnnotationDeclaration;
//# sourceMappingURL=AnnotationDeclaration.d.ts.map