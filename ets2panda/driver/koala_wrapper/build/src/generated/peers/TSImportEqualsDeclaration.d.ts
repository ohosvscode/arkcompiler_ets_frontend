import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { Identifier } from "./Identifier";
import { Expression } from "./Expression";
export declare class TSImportEqualsDeclaration extends Statement {
    constructor(pointer: KNativePointer);
    static createTSImportEqualsDeclaration(id: Identifier | undefined, moduleReference: Expression | undefined, isExport: boolean): TSImportEqualsDeclaration;
    static updateTSImportEqualsDeclaration(original: TSImportEqualsDeclaration | undefined, id: Identifier | undefined, moduleReference: Expression | undefined, isExport: boolean): TSImportEqualsDeclaration;
    get idConst(): Identifier | undefined;
    get moduleReferenceConst(): Expression | undefined;
    get isExportConst(): boolean;
}
export declare function isTSImportEqualsDeclaration(node: AstNode): node is TSImportEqualsDeclaration;
//# sourceMappingURL=TSImportEqualsDeclaration.d.ts.map