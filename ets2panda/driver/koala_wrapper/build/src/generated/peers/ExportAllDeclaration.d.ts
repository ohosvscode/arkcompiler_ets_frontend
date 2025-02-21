import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { StringLiteral } from "./StringLiteral";
import { Identifier } from "./Identifier";
export declare class ExportAllDeclaration extends Statement {
    constructor(pointer: KNativePointer);
    static createExportAllDeclaration(source?: StringLiteral, exported?: Identifier): ExportAllDeclaration;
    static updateExportAllDeclaration(original?: ExportAllDeclaration, source?: StringLiteral, exported?: Identifier): ExportAllDeclaration;
    get sourceConst(): StringLiteral | undefined;
    get exportedConst(): Identifier | undefined;
}
export declare function isExportAllDeclaration(node: AstNode): node is ExportAllDeclaration;
//# sourceMappingURL=ExportAllDeclaration.d.ts.map