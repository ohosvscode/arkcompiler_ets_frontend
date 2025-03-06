import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { StringLiteral } from "./StringLiteral";
import { ExportSpecifier } from "./ExportSpecifier";
export declare class ExportNamedDeclaration extends Statement {
    constructor(pointer: KNativePointer);
    static createExportNamedDeclaration(source: StringLiteral | undefined, specifiers: readonly ExportSpecifier[], specifiersLen: number): ExportNamedDeclaration;
    static updateExportNamedDeclaration(original: ExportNamedDeclaration | undefined, source: StringLiteral | undefined, specifiers: readonly ExportSpecifier[], specifiersLen: number): ExportNamedDeclaration;
    static create1ExportNamedDeclaration(decl: AstNode | undefined, specifiers: readonly ExportSpecifier[], specifiersLen: number): ExportNamedDeclaration;
    static update1ExportNamedDeclaration(original: ExportNamedDeclaration | undefined, decl: AstNode | undefined, specifiers: readonly ExportSpecifier[], specifiersLen: number): ExportNamedDeclaration;
    static create2ExportNamedDeclaration(decl?: AstNode): ExportNamedDeclaration;
    static update2ExportNamedDeclaration(original?: ExportNamedDeclaration, decl?: AstNode): ExportNamedDeclaration;
    get declConst(): AstNode | undefined;
    get sourceConst(): StringLiteral | undefined;
    get specifiersConst(): readonly ExportSpecifier[];
}
export declare function isExportNamedDeclaration(node: AstNode): node is ExportNamedDeclaration;
//# sourceMappingURL=ExportNamedDeclaration.d.ts.map