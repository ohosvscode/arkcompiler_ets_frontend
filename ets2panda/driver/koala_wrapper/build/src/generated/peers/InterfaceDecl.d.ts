import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TSInterfaceDeclaration } from "./TSInterfaceDeclaration";
export declare abstract class InterfaceDecl extends TSInterfaceDeclaration {
    constructor(pointer: KNativePointer);
}
export declare function isInterfaceDecl(node: AstNode): node is InterfaceDecl;
//# sourceMappingURL=InterfaceDecl.d.ts.map