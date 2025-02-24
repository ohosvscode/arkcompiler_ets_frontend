import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
export declare class ExportDefaultDeclaration extends Statement {
    constructor(pointer: KNativePointer);
    static createExportDefaultDeclaration(decl: AstNode | undefined, exportEquals: boolean): ExportDefaultDeclaration;
    static updateExportDefaultDeclaration(original: ExportDefaultDeclaration | undefined, decl: AstNode | undefined, exportEquals: boolean): ExportDefaultDeclaration;
    get decl(): AstNode | undefined;
    get declConst(): AstNode | undefined;
    get isExportEqualsConst(): boolean;
}
export declare function isExportDefaultDeclaration(node: AstNode): node is ExportDefaultDeclaration;
//# sourceMappingURL=ExportDefaultDeclaration.d.ts.map