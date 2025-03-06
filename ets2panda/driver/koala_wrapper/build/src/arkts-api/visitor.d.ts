import { AstNode } from "./peers/AstNode";
type Visitor = (node: AstNode) => AstNode;
export interface DoubleNode {
    originNode: AstNode;
    translatedNode: AstNode;
}
export declare class StructInfo {
    stateVariables: Set<DoubleNode>;
    initializeBody: AstNode[];
    updateBody: AstNode[];
}
export declare class GlobalInfo {
    private _structCollection;
    private static instance;
    private _structMap;
    private constructor();
    static getInfoInstance(): GlobalInfo;
    add(str: string): void;
    getStructCollection(): Set<string>;
    getStructInfo(structName: string): StructInfo;
    setStructInfo(structName: string, info: StructInfo): void;
}
export declare function visitEachChild(node: AstNode, visitor: Visitor): AstNode;
export {};
//# sourceMappingURL=visitor.d.ts.map