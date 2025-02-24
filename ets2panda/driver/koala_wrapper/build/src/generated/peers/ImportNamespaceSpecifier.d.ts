import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { Identifier } from "./Identifier";
export declare class ImportNamespaceSpecifier extends Statement {
    constructor(pointer: KNativePointer);
    static createImportNamespaceSpecifier(local?: Identifier): ImportNamespaceSpecifier;
    static updateImportNamespaceSpecifier(original?: ImportNamespaceSpecifier, local?: Identifier): ImportNamespaceSpecifier;
    get local(): Identifier | undefined;
    get localConst(): Identifier | undefined;
}
export declare function isImportNamespaceSpecifier(node: AstNode): node is ImportNamespaceSpecifier;
//# sourceMappingURL=ImportNamespaceSpecifier.d.ts.map