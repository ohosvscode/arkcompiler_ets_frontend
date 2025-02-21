import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { Identifier } from "./Identifier";
export declare class ExportSpecifier extends Statement {
    constructor(pointer: KNativePointer);
    static createExportSpecifier(local?: Identifier, exported?: Identifier): ExportSpecifier;
    static updateExportSpecifier(original?: ExportSpecifier, local?: Identifier, exported?: Identifier): ExportSpecifier;
    get localConst(): Identifier | undefined;
    get exportedConst(): Identifier | undefined;
}
export declare function isExportSpecifier(node: AstNode): node is ExportSpecifier;
//# sourceMappingURL=ExportSpecifier.d.ts.map