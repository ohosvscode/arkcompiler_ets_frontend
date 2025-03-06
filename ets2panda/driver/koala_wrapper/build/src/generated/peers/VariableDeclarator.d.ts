import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypedStatement } from "./TypedStatement";
import { Es2pandaVariableDeclaratorFlag } from "./../Es2pandaEnums";
import { Expression } from "./Expression";
export declare class VariableDeclarator extends TypedStatement {
    constructor(pointer: KNativePointer);
    static createVariableDeclarator(flag: Es2pandaVariableDeclaratorFlag, ident?: Expression): VariableDeclarator;
    static updateVariableDeclarator(original: VariableDeclarator | undefined, flag: Es2pandaVariableDeclaratorFlag, ident?: Expression): VariableDeclarator;
    static create1VariableDeclarator(flag: Es2pandaVariableDeclaratorFlag, ident?: Expression, init?: Expression): VariableDeclarator;
    static update1VariableDeclarator(original: VariableDeclarator | undefined, flag: Es2pandaVariableDeclaratorFlag, ident?: Expression, init?: Expression): VariableDeclarator;
    get init(): Expression | undefined;
    get initConst(): Expression | undefined;
    get id(): Expression | undefined;
    get idConst(): Expression | undefined;
    get flag(): Es2pandaVariableDeclaratorFlag;
}
export declare function isVariableDeclarator(node: AstNode): node is VariableDeclarator;
//# sourceMappingURL=VariableDeclarator.d.ts.map