import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { BlockStatement } from "./BlockStatement";
import { Identifier } from "./Identifier";
import { AnnotationUsage } from "./AnnotationUsage";
export declare class ETSModule extends BlockStatement {
    constructor(pointer: KNativePointer);
    get ident(): Identifier | undefined;
    get identConst(): Identifier | undefined;
    get isETSScriptConst(): boolean;
    get isNamespaceConst(): boolean;
    get isNamespaceChainLastNodeConst(): boolean;
    get annotations(): readonly AnnotationUsage[];
    get annotationsConst(): readonly AnnotationUsage[];
}
export declare function isETSModule(node: AstNode): node is ETSModule;
//# sourceMappingURL=ETSModule.d.ts.map