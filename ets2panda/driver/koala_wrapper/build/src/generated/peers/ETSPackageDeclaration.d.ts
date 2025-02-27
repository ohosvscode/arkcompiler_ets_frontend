import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { Expression } from "./Expression";
export declare class ETSPackageDeclaration extends Statement {
    constructor(pointer: KNativePointer);
    static createETSPackageDeclaration(name?: Expression): ETSPackageDeclaration;
    static updateETSPackageDeclaration(original?: ETSPackageDeclaration, name?: Expression): ETSPackageDeclaration;
}
export declare function isETSPackageDeclaration(node: AstNode): node is ETSPackageDeclaration;
//# sourceMappingURL=ETSPackageDeclaration.d.ts.map