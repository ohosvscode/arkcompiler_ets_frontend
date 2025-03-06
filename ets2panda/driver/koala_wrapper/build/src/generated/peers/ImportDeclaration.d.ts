import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { StringLiteral } from "./StringLiteral";
import { Es2pandaImportKinds } from "./../Es2pandaEnums";
export declare class ImportDeclaration extends Statement {
    constructor(pointer: KNativePointer);
    static createImportDeclaration(source: StringLiteral | undefined, specifiers: readonly AstNode[], specifiersLen: number, importKind: Es2pandaImportKinds): ImportDeclaration;
    static updateImportDeclaration(original: ImportDeclaration | undefined, source: StringLiteral | undefined, specifiers: readonly AstNode[], specifiersLen: number, importKind: Es2pandaImportKinds): ImportDeclaration;
    get sourceConst(): StringLiteral | undefined;
    get source(): StringLiteral | undefined;
    get specifiersConst(): readonly AstNode[];
    get specifiers(): readonly AstNode[];
    get isTypeKindConst(): boolean;
}
export declare function isImportDeclaration(node: AstNode): node is ImportDeclaration;
//# sourceMappingURL=ImportDeclaration.d.ts.map