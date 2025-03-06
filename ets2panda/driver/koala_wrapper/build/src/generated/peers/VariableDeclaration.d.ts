import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { Es2pandaVariableDeclarationKind } from "./../Es2pandaEnums";
import { VariableDeclarator } from "./VariableDeclarator";
import { Decorator } from "./Decorator";
import { AnnotationUsage } from "./AnnotationUsage";
export declare class VariableDeclaration extends Statement {
    constructor(pointer: KNativePointer);
    static createVariableDeclaration(kind: Es2pandaVariableDeclarationKind, declarators: readonly VariableDeclarator[], declaratorsLen: number): VariableDeclaration;
    static updateVariableDeclaration(original: VariableDeclaration | undefined, kind: Es2pandaVariableDeclarationKind, declarators: readonly VariableDeclarator[], declaratorsLen: number): VariableDeclaration;
    get declaratorsConst(): readonly VariableDeclarator[];
    get kindConst(): Es2pandaVariableDeclarationKind;
    get decoratorsConst(): readonly Decorator[];
    get annotations(): readonly AnnotationUsage[];
    get annotationsConst(): readonly AnnotationUsage[];
}
export declare function isVariableDeclaration(node: AstNode): node is VariableDeclaration;
//# sourceMappingURL=VariableDeclaration.d.ts.map