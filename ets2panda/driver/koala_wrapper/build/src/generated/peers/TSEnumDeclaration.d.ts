import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { TypedStatement } from "./TypedStatement";
import { Identifier } from "./Identifier";
import { ClassDefinition } from "./ClassDefinition";
import { Decorator } from "./Decorator";
export declare class TSEnumDeclaration extends TypedStatement {
    constructor(pointer: KNativePointer);
    static createTSEnumDeclaration(key: Identifier | undefined, members: readonly AstNode[], membersLen: number, isConst: boolean, isStatic: boolean, isDeclare: boolean): TSEnumDeclaration;
    static updateTSEnumDeclaration(original: TSEnumDeclaration | undefined, key: Identifier | undefined, members: readonly AstNode[], membersLen: number, isConst: boolean, isStatic: boolean, isDeclare: boolean): TSEnumDeclaration;
    get keyConst(): Identifier | undefined;
    get key(): Identifier | undefined;
    get membersConst(): readonly AstNode[];
    get internalNameConst(): string;
    get boxedClassConst(): ClassDefinition | undefined;
    get isConstConst(): boolean;
    get decoratorsConst(): readonly Decorator[];
}
export declare function isTSEnumDeclaration(node: AstNode): node is TSEnumDeclaration;
//# sourceMappingURL=TSEnumDeclaration.d.ts.map