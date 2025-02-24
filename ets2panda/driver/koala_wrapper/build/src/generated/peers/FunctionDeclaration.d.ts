import { AstNode, KNativePointer } from "../../reexport-for-generated";
import { Statement } from "./Statement";
import { ScriptFunction } from "./ScriptFunction";
import { AnnotationUsage } from "./AnnotationUsage";
export declare class FunctionDeclaration extends Statement {
    constructor(pointer: KNativePointer);
    static createFunctionDeclaration(func: ScriptFunction | undefined, annotations: readonly AnnotationUsage[], annotationsLen: number, isAnonymous: boolean): FunctionDeclaration;
    static updateFunctionDeclaration(original: FunctionDeclaration | undefined, func: ScriptFunction | undefined, annotations: readonly AnnotationUsage[], annotationsLen: number, isAnonymous: boolean): FunctionDeclaration;
    static create1FunctionDeclaration(func: ScriptFunction | undefined, isAnonymous: boolean): FunctionDeclaration;
    static update1FunctionDeclaration(original: FunctionDeclaration | undefined, func: ScriptFunction | undefined, isAnonymous: boolean): FunctionDeclaration;
    get function(): ScriptFunction | undefined;
    get isAnonymousConst(): boolean;
    get functionConst(): ScriptFunction | undefined;
    get annotations(): readonly AnnotationUsage[];
    get annotationsConst(): readonly AnnotationUsage[];
}
export declare function isFunctionDeclaration(node: AstNode): node is FunctionDeclaration;
//# sourceMappingURL=FunctionDeclaration.d.ts.map