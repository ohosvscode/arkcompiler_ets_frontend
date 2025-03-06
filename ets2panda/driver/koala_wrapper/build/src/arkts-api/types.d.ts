import { KBoolean, KInt, KNativePointer as KPtr } from "@koalaui/interop";
import { Es2pandaContextState, Es2pandaIdentifierFlags, Es2pandaImportKinds, Es2pandaMethodDefinitionKind, Es2pandaModifierFlags, Es2pandaPrimitiveType, Es2pandaScriptFunctionFlags, Es2pandaTokenType, Es2pandaVariableDeclarationKind, Es2pandaVariableDeclaratorFlag } from "../generated/Es2pandaEnums";
import { AstNode } from "./peers/AstNode";
import { ArktsObject } from "./peers/ArktsObject";
import { AnnotationUsage, Expression } from "../generated";
export declare class EtsScript extends AstNode {
    constructor(peer: KPtr);
    static fromContext(): EtsScript;
    /**
     * @deprecated
     */
    static createFromSource(source: string, state?: Es2pandaContextState): EtsScript;
    /**
     * @deprecated
     */
    static updateByStatements(node: EtsScript, statements: readonly AstNode[]): EtsScript;
    get statements(): readonly AstNode[];
    set statements(nodes: readonly AstNode[]);
}
export declare class ExpressionStatement extends AstNode {
    constructor(peer: KPtr);
    static create(expression: AstNode): ExpressionStatement;
    readonly expression: AstNode;
}
export declare class CallExpression extends AstNode {
    constructor(peer: KPtr);
    static create(expression: AstNode, typeArguments: readonly AstNode[] | undefined, args: readonly AstNode[] | undefined, trailingBlock?: AstNode | undefined): CallExpression;
    readonly expression: AstNode;
    readonly typeArguments: readonly AstNode[] | undefined;
    readonly arguments: readonly AstNode[];
    readonly trailingBlock: AstNode | undefined;
}
export declare class AssignmentExpression extends AstNode {
    constructor(peer: KPtr);
    static create(left: AstNode, assignmentOperator: Es2pandaTokenType, right: AstNode): AssignmentExpression;
}
export declare class BinaryExpression extends AstNode {
    constructor(peer: KPtr);
    static create(left: AstNode, operatorType: Es2pandaTokenType, right: AstNode): BinaryExpression;
}
export declare class ETSPrimitiveType extends AstNode {
    constructor(peer: KPtr);
    static create(type: Es2pandaPrimitiveType): ETSPrimitiveType;
    readonly primitiveType: Es2pandaPrimitiveType;
}
export declare class ETSTypeReference extends AstNode {
    constructor(peer: KPtr);
    static create(part: ETSTypeReferencePart): ETSTypeReference;
    static createFromId(typeName: Identifier): ETSTypeReference;
}
export declare class ETSTypeReferencePart extends AstNode {
    constructor(peer: KPtr);
    static create(typeName: Identifier, typeParamsDecl?: AstNode): ETSTypeReferencePart;
    readonly typeName: Identifier;
}
export declare class TSUnionType extends AstNode {
    constructor(peer: KPtr);
    static create(node: undefined | TSUnionType, types: AstNode[]): TSUnionType;
    readonly types: readonly AstNode[];
}
export declare class ETSUnionType extends AstNode {
    constructor(peer: KPtr);
    static create(types: AstNode[]): ETSUnionType;
    readonly types: readonly AstNode[];
}
export declare class ETSFunctionType extends AstNode {
    constructor(peer: KPtr);
    static create(signature: FunctionSignature, scriptFunctionFlags: Es2pandaScriptFunctionFlags): ETSFunctionType;
    get flags(): Es2pandaScriptFunctionFlags;
    readonly params: AstNode[];
    readonly returnType: AstNode;
}
export declare class Identifier extends Expression {
    constructor(peer: KPtr);
    static create(name: string, typeAnnotation?: AstNode, isAnnotation?: boolean): Identifier;
    setOptional(optional: boolean): Identifier;
    setAnnotationUsage(): Identifier;
    protected dumpMessage(): string;
    get name(): string;
    set name(name: string);
    get isPrivate(): boolean;
    get identifierFlags(): Es2pandaIdentifierFlags;
    readonly typeAnnotation?: AstNode;
}
export declare class StringLiteral extends AstNode {
    constructor(peer: KPtr);
    static create(str: string): StringLiteral;
    protected dumpMessage(): string;
    readonly str: string;
}
export declare class NumberLiteral extends AstNode {
    constructor(peer: KPtr);
    static create(value: number): NumberLiteral;
    protected dumpMessage(): string;
    readonly value: number;
}
export declare class FunctionSignature extends ArktsObject {
    constructor(peer: KPtr);
    static create(typeParamsDecl: TSTypeParameterDeclaration | undefined, params: readonly AstNode[] | undefined, returnTypeAnnotation: AstNode | undefined): FunctionSignature;
}
export declare class ScriptFunction extends AstNode {
    constructor(peer: KPtr);
    static create(body: AstNode | undefined, functionFlags: Es2pandaScriptFunctionFlags, modifierFlags: Es2pandaModifierFlags, declare: boolean, ident: Identifier | undefined, parameters: ETSParameterExpression[] | undefined, typeParamsDecl: TSTypeParameterDeclaration | undefined, returnTypeAnnotation: AstNode | undefined): ScriptFunction;
    setIdent(id: Identifier): ScriptFunction;
    protected dumpMessage(): string;
    private _correctScriptFunctionFlags;
    private _hasReturn;
    private _isAsync;
    readonly parameters: ETSParameterExpression[];
    readonly typeParamsDecl?: TSTypeParameterDeclaration;
    readonly returnTypeAnnotation: AstNode | undefined;
    readonly body?: BlockStatement;
    readonly scriptFunctionFlags: KInt;
    readonly ident?: Identifier;
    get annotations(): AnnotationUsage[];
    set annotations(newAnnotations: AnnotationUsage[]);
}
export declare class ArrowFunctionExpression extends AstNode {
    constructor(peer: KPtr);
    static create(func: ScriptFunction): ArrowFunctionExpression;
    readonly scriptFunction: ScriptFunction;
}
export declare class FunctionDeclaration extends AstNode {
    constructor(peer: KPtr);
    static create(scriptFunction: ScriptFunction, isAnon: boolean): FunctionDeclaration;
    readonly scriptFunction: ScriptFunction;
    readonly parameters: readonly AstNode[];
    readonly name?: Identifier;
    readonly body?: BlockStatement;
    readonly typeParamsDecl?: TSTypeParameterDeclaration;
    readonly returnType?: AstNode;
    readonly isAnon: boolean;
}
export declare class FunctionExpression extends AstNode {
    constructor(peer: KPtr);
    static create(expression: ScriptFunction): FunctionExpression;
    readonly scriptFunction: ScriptFunction;
}
export declare class BlockStatement extends AstNode {
    constructor(peer: KPtr);
    static create(statements: readonly AstNode[]): BlockStatement;
    readonly statements: readonly AstNode[];
}
export declare class ETSParameterExpression extends AstNode {
    constructor(peer: KPtr);
    static create(identifier: Identifier, initializer: AstNode | undefined): ETSParameterExpression;
    get annotations(): AnnotationUsage[];
    set annotations(newAnnotations: AnnotationUsage[]);
    identifier: Identifier;
}
export declare class TSTypeParameterDeclaration extends AstNode {
    constructor(peer: KPtr);
    static create(parameters: AstNode[]): TSTypeParameterDeclaration;
    readonly parameters: readonly TSTypeParameter[];
}
export declare class TSTypeParameter extends AstNode {
    constructor(peer: KPtr);
    static create(name: Identifier, constraint: AstNode | undefined, defaultType: AstNode | undefined, modifierFlags: KInt): TSTypeParameter;
    readonly name: Identifier;
}
export declare class ReturnStatement extends AstNode {
    constructor(peer: KPtr);
    static create(argument?: AstNode): ReturnStatement;
    readonly argument: AstNode | undefined;
}
export declare class IfStatement extends AstNode {
    constructor(peer: KPtr);
    static create(test: AstNode, consequent: AstNode, alternate?: AstNode): IfStatement;
    test: AstNode;
    consequent: AstNode;
    alternate: AstNode | undefined;
}
export declare class StructDeclaration extends AstNode {
    constructor(peer: KPtr);
    static create(definition: ClassDefinition): StructDeclaration;
    readonly definition: ClassDefinition;
}
export declare class ClassDeclaration extends AstNode {
    constructor(peer: KPtr);
    static create(definition: ClassDefinition): ClassDeclaration;
    readonly definition: ClassDefinition;
}
export declare class ClassDefinition extends AstNode {
    constructor(peer: KPtr);
    static create(name: Identifier | undefined, members: readonly AstNode[], modifiers: KInt, classFlags: KInt, typeParamsDecl: TSTypeParameterDeclaration | undefined, superClass?: AstNode): ClassDefinition;
    readonly name: Identifier;
    readonly members: readonly AstNode[];
    readonly typeParamsDecl?: TSTypeParameterDeclaration;
    readonly superClass?: AstNode;
}
export declare class ClassStaticBlock extends AstNode {
    constructor(peer: KPtr);
}
export declare class MethodDefinition extends AstNode {
    constructor(peer: KPtr, key?: KPtr);
    static create(kind: Es2pandaMethodDefinitionKind, key: AstNode, value: AstNode, modifiers: KInt, isComputed: boolean): MethodDefinition;
    isConstructor(): boolean;
    readonly kind: Es2pandaMethodDefinitionKind;
    readonly scriptFunction: ScriptFunction;
    readonly name: Identifier;
}
export declare class ClassElement extends AstNode {
    constructor(peer: KPtr);
    readonly key: AstNode;
    readonly value?: AstNode;
}
export declare class ClassProperty extends ClassElement {
    constructor(peer: KPtr);
    static create(key: AstNode, value: AstNode, typeAnnotation: AstNode, modifiers: KInt, isComputed: boolean): ClassProperty;
    get annotations(): AnnotationUsage[];
    set annotations(newAnnotations: AnnotationUsage[]);
    readonly typeAnnotation: ETSTypeReference;
}
export declare class VariableDeclaration extends AstNode {
    constructor(peer: KPtr);
    static create(modifiers: KInt, kind: Es2pandaVariableDeclarationKind, declarators: readonly VariableDeclarator[]): VariableDeclaration;
    readonly declarationKind: Es2pandaVariableDeclarationKind;
    readonly declarators: readonly VariableDeclarator[];
}
export declare class VariableDeclarator extends AstNode {
    constructor(peer: KPtr);
    static create(flag: Es2pandaVariableDeclaratorFlag, name: Identifier, initializer: AstNode | undefined): VariableDeclarator;
    readonly name: Identifier;
}
export declare class ETSUndefinedType extends AstNode {
    constructor(peer: KPtr);
}
export declare class SuperExpression extends AstNode {
    constructor(peer: KPtr);
    static create(): SuperExpression;
    readonly id?: Identifier;
}
export declare class ImportSource extends ArktsObject {
    constructor(peer: KPtr);
    static create(source: StringLiteral, hasDecl: boolean): ImportSource;
}
export declare class EtsImportDeclaration extends AstNode {
    constructor(peer: KPtr);
    static create(source: StringLiteral, specifiers: readonly ImportSpecifier[], importKind: Es2pandaImportKinds, hasDecl: boolean): EtsImportDeclaration;
    readonly importSource: StringLiteral;
    readonly resolvedSource: StringLiteral;
    readonly importSpecifiers: readonly ImportSpecifier[];
    readonly importKind: Es2pandaImportKinds;
    readonly hasDecl: boolean;
}
export declare class ImportSpecifier extends AstNode {
    constructor(peer: KPtr);
    static create(imported: Identifier, local: Identifier): ImportSpecifier;
}
export declare class TSTypeParameterInstantiation extends AstNode {
    constructor(peer: KPtr);
    static create(parameters: readonly AstNode[]): TSTypeParameterInstantiation;
}
export declare class TSInterfaceDeclaration extends AstNode {
    constructor(peer: KPtr);
    static create(extendsParams: readonly AstNode[], id: AstNode, typeParams: AstNode, body: AstNode, isStatic: KBoolean, isExternal: KBoolean): TSInterfaceDeclaration;
}
export declare class UndefinedLiteral extends AstNode {
    constructor(peer: KPtr);
    static create(): UndefinedLiteral;
}
export declare class AnnotationDeclaration extends AstNode {
    constructor(peer: KPtr);
    static create(expr: AstNode): AnnotationDeclaration;
}
//# sourceMappingURL=types.d.ts.map