import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { ImportDeclaration } from "./ImportDeclaration";
import { StringLiteral } from "./StringLiteral";
export declare class ETSImportDeclaration extends ImportDeclaration {
    constructor(pointer: KNativePointer);
    get hasDeclConst(): boolean;
    get isPureDynamicConst(): boolean;
    get assemblerName(): string;
    get assemblerNameConst(): string;
    get sourceConst(): StringLiteral | undefined;
    get resolvedSource(): StringLiteral | undefined;
    get resolvedSourceConst(): StringLiteral | undefined;
}
export declare function isETSImportDeclaration(node: AstNode): node is ETSImportDeclaration;
//# sourceMappingURL=ETSImportDeclaration.d.ts.map