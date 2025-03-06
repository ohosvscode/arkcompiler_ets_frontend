import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { ETSImportDeclaration } from "./ETSImportDeclaration";
export declare class ETSReExportDeclaration extends Statement {
    constructor(pointer: KNativePointer);
    get getETSImportDeclarationsConst(): ETSImportDeclaration | undefined;
    get getETSImportDeclarations(): ETSImportDeclaration | undefined;
    get getProgramPathConst(): string;
}
export declare function isETSReExportDeclaration(node: AstNode): node is ETSReExportDeclaration;
//# sourceMappingURL=ETSReExportDeclaration.d.ts.map