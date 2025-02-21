import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { Identifier } from "./Identifier";
export declare class ImportDefaultSpecifier extends Statement {
    constructor(pointer: KNativePointer);
    static createImportDefaultSpecifier(local?: Identifier): ImportDefaultSpecifier;
    static updateImportDefaultSpecifier(original?: ImportDefaultSpecifier, local?: Identifier): ImportDefaultSpecifier;
    get localConst(): Identifier | undefined;
    get local(): Identifier | undefined;
}
export declare function isImportDefaultSpecifier(node: AstNode): node is ImportDefaultSpecifier;
//# sourceMappingURL=ImportDefaultSpecifier.d.ts.map