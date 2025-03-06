import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { Identifier } from "./Identifier";
export declare class ImportSpecifier extends Statement {
    constructor(pointer: KNativePointer);
    static createImportSpecifier(imported?: Identifier, local?: Identifier): ImportSpecifier;
    static updateImportSpecifier(original?: ImportSpecifier, imported?: Identifier, local?: Identifier): ImportSpecifier;
    get imported(): Identifier | undefined;
    get importedConst(): Identifier | undefined;
    get local(): Identifier | undefined;
    get localConst(): Identifier | undefined;
}
export declare function isImportSpecifier(node: AstNode): node is ImportSpecifier;
//# sourceMappingURL=ImportSpecifier.d.ts.map