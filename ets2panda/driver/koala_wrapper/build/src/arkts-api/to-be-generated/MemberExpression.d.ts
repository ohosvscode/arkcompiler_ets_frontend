import { AstNode, Es2pandaMemberExpressionKind, KNativePointer } from "../../reexport-for-generated";
export declare class MemberExpression extends AstNode {
    constructor(peer: KNativePointer);
    static create(object: AstNode, property: AstNode, kind: Es2pandaMemberExpressionKind, computed: boolean, optional: boolean): MemberExpression;
    protected dumpMessage(): string;
    get object(): AstNode;
    get property(): AstNode;
    get kind(): Es2pandaMemberExpressionKind;
    get computed(): boolean;
    get optional(): boolean;
}
//# sourceMappingURL=MemberExpression.d.ts.map