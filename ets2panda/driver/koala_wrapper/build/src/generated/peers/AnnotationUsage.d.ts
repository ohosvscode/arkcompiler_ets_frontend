import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { Expression } from "./Expression";
export declare class AnnotationUsage extends Statement {
    constructor(pointer: KNativePointer);
    static createAnnotationUsage(expr?: Expression): AnnotationUsage;
    static updateAnnotationUsage(original?: AnnotationUsage, expr?: Expression): AnnotationUsage;
    static create1AnnotationUsage(expr: Expression | undefined, properties: readonly AstNode[], propertiesLen: number): AnnotationUsage;
    static update1AnnotationUsage(original: AnnotationUsage | undefined, expr: Expression | undefined, properties: readonly AstNode[], propertiesLen: number): AnnotationUsage;
    get expr(): Expression | undefined;
    get properties(): readonly AstNode[];
    get propertiesConst(): readonly AstNode[];
    get propertiesPtrConst(): readonly AstNode[];
}
export declare function isAnnotationUsage(node: AstNode): node is AnnotationUsage;
//# sourceMappingURL=AnnotationUsage.d.ts.map