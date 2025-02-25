/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
 
import {
    KNativePointer,
    KNativePointer as KPtr,
    KInt,
    Wrapper,
    nullptr,
    isNullPtr,
    KPointer,
    KBoolean,
    KStringPtr,
    wrapCallback
} from '@koalaui/interop';
import {
    acceptStringResult,
    acceptNativeObjectArrayResult,
    passString,
    passStringArray,
    NativeObjectWrapper,
} from '../utils'
import { Bridge as bridge } from '../bridge';
import {
    ContextState,
    AstNodeType,
    ScopeType,
    DeclType,
    ResolveBindingOptions,
    VariableKind,
    LetOrConstStatus,
    ScopeFlags,
    Enum,
    RegExpFlags,
    Id,
    TokenType,
    AstNodeFlags,
    ModifierFlags,
    PrivateFieldKind,
    ScriptFunctionFlags,
    TSOperatorType,
    MappedOption,
    BoxingUnboxingFlags,
    ClassDefinitionModifiers,
    OperandKind,
    OperandType,
    TypeRelationFlag,
    RelationResult,
    RelationType,
    ImportKinds,
    PropertyKind,
    Constant,
    TSSignatureDeclarationKind,
    TSIndexSignatureKind,
    EnumLiteralTypeKind,
    IdentifierFlags,
    MemberExpressionKind,
    TSTupleKind,
    MetaPropertyKind,
    ModuleFlag,
    ElementFlags,
    SignatureFlags,
    PrimitiveType,
    ObjectFlags,
    ObjectTypeKind,
    VariableDeclaratorFlag,
    TypeFacts,
    GlobalTypeId,
    MethodDefinitionKind,
    ETSObjectFlags,
    PropertySearchFlags,
    PropertyType,
    VariableDeclarationKind,
    AccessibilityOption,
    RecordTableFlags,
    CheckerStatus,
    OverrideErrorCode,
    ResolvedKind,
    LexicalScopeType,
    VariableParsingFlags,
    ExpressionParseFlags,
    StatementParsingFlags,
    ForStatementKind,
    CompilationMode,
    CheckDecision,
    CheckAction,
} from './enums'

import { global } from "../koala/arkts-api/static/global"
import { proceedToState } from "../koala/arkts-api/utilities/public"
import { Es2pandaAstNodeType } from "../koala/Es2pandaEnums"
import {
    Es2pandaClassDefinitionModifiers,
    Es2pandaContextState,
    Es2pandaExpressionParseFlags,
    Es2pandaIdentifierFlags,
    Es2pandaImportKinds,
    Es2pandaMethodDefinitionKind,
    Es2pandaModifierFlags,
    Es2pandaPrimitiveType,
    Es2pandaScriptFunctionFlags,
    Es2pandaTokenType,
    Es2pandaVariableDeclarationKind,
    Es2pandaVariableDeclaratorFlag,
} from "../koala/generated/Es2pandaEnums"

import {
    passNode,
    passNodeArray,
    resolveSource,
    unpackNode,
    unpackNodeArray,
    unpackNonNullableNode,
    unpackString,
    updatePeerByNode,
    throwError,
    filterSource
} from "../utils"

export function setGlobalContext(context: KNativePointer) {
    global.context = context
}

export function getGlobalContext(): KNativePointer {
    return global.context
}

export function setGlobalConfig(config: KNativePointer) {
    global.config = config
}

export const arrayOfNullptr = new BigUint64Array([nullptr])

export const allFlags: KInt =
    Object.values(Es2pandaModifierFlags).filter(
        (value: any) => { return (typeof value) === 'number' }
    ).reduce(
        (prev: KInt, next: KInt): KInt => (prev | next),
        0 as KInt
    )

export function assertValidPeer(peer: KPtr, expectedKind: Es2pandaAstNodeType): void {
    if (peer === nullptr) {
        throwError(`invalid peer: NULLPTR`)
    }
    const peerType = global.generatedEs2panda._AstNodeTypeConst(global.context, peer)
    if (peerType !== expectedKind) {
        throwError(`actual type of peer: ${peerType} expected: ${expectedKind}`)
    }
}

export class Config extends NativeObjectWrapper {
    static create(argv: string[]): Config {
        let _argv_ = passStringArray(argv);
        let _result_ = bridge.es2panda._CreateConfig(_argv_);
        return new Config(_result_);
    }

    static createDefault(): Config {
        if (global.configIsInitialized()) {
            console.warn(`Config already initialized`)
            return new Config(
                global.config
            )
        }
        return new Config(
            global.es2panda._CreateConfig(
                4
                // passStringArray(["", "--arktsconfig", "./arktsconfig.json", global.filePath])
            )
        )
    }

    get instance(): KNativePointer {
        return this.ptr;
    }

    destroy() {
        let _this_ = this.instance;
        bridge.es2panda._DestroyConfig(_this_);
    }
}

export class Context extends NativeObjectWrapper {
    static createFromFile(config: Config, fileName: string): Context {
        let _config_ = config.instance;
        let _fileName_ = passString(fileName);
        let _result_ = bridge.es2panda._CreateContextFromFile(_config_, _fileName_);
        global.context = _result_
        return new Context(_result_);
    }

    // static createFromString(config: Config, source: string, fileName: string): Context {
    //     let _config_ = config.instance;
    //     let _source_ = passString(source);
    //     let _fileName_ = passString(fileName);
    //     let _result_ = bridge.es2panda._CreateContextFromString(_config_, _source_, _fileName_);
    //     return new Context(_result_);
    // }
    static createFromString(
        source: string
    ): Context {
        if (!global.configIsInitialized()) {
            throwError(`Config not initialized`)
        }
        return new Context(
            global.es2panda._CreateContextFromString(
                global.config,
                passString(source),
                passString(global.filePath)
            )
        )
    }
    static destroyAndRecreate(
        ast: AstNode
    ): Context {
        const source = filterSource(ast.dumpSrc())
        global.es2panda._DestroyContext(global.context)
        global.context = Context.createFromString(source).peer

        return new Context(global.context);
    }
    get instance(): KNativePointer {
        return this.ptr;
    }

    proceedToState(state: ContextState): Context {
        let _this_ = this.instance;
        let _state_ = state;
        let _result_ = bridge.es2panda._ProceedToState(_this_, _state_);
        return new Context(_result_);
    }

    destroy() {
        let _this_ = this.instance;
        bridge.es2panda._DestroyContext(_this_);
    }

    state(): ContextState {
        let _this_ = this.instance;
        return bridge.es2panda._ContextState(_this_);
    }

    errorMessage(): string {
        let _this_ = this.instance;
        let _result_ = bridge.es2panda._ContextErrorMessage(_this_);
        return acceptStringResult(_result_);
    }

    program(): Program {
        let _this_ = this.instance;
        let _result_ = bridge.es2panda._ContextProgram(_this_);
        return new Program(_result_);
    }
}

export class Program extends NativeObjectWrapper {
    astNode(): AstNode {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ProgramAst(_instance_);
        return new AstNode(_result_);
    }

    externalSources(): ExternalSource[] {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ProgramExternalSources(_instance_);
        return acceptNativeObjectArrayResult<ExternalSource>(_result_, (instance: KNativePointer) => new ExternalSource(instance));
    }
}

export class ExternalSource extends NativeObjectWrapper {
    getName(): string {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExternalSourceName(_instance_);
        return acceptStringResult(_result_);
    }

    programs(): Program[] {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExternalSourcePrograms(_instance_);
        return acceptNativeObjectArrayResult<Program>(_result_, (instance: KNativePointer) => new Program(instance));
    }
}

export class ArkTsConfig extends NativeObjectWrapper {}

export class SourcePosition extends NativeObjectWrapper {
    static create(index: number, line: number): SourcePosition {
        let _context_ = global.context;
        let _index_ = index;
        let _line_ = line;
        let _result_ = bridge.es2panda._CreateSourcePosition(_context_, _index_, _line_);
        return new SourcePosition(_result_);
    }

    index(): number {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SourcePositionIndex(_context_, _instance_);
        return _result_;
    }

    line(): number {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SourcePositionLine(_context_, _instance_);
        return _result_;
    }
}

export class SourceRange extends NativeObjectWrapper {
    static create(start: SourcePosition, end: SourcePosition): SourceRange {
        let _context_ = global.context;
        let _start_ = start.instance;
        let _end_ = end.instance;
        let _result_ = bridge.es2panda._CreateSourceRange(_context_, _start_, _end_);
        return new SourceRange(_result_);
    }

    start(): SourcePosition {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SourceRangeStart(_context_, _instance_);
        return new SourcePosition(_result_);
    }

    end(): SourcePosition {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SourceRangeEnd(_context_, _instance_);
        return new SourcePosition(_result_);
    }
}

export class LabelPair extends NativeObjectWrapper {}

export class ScriptFunctionData extends NativeObjectWrapper {}

export class SignatureInfo extends NativeObjectWrapper {}

export class IndexInfo extends NativeObjectWrapper {}

export class ObjectDescriptor extends NativeObjectWrapper {}

export class ScopeFindResult extends NativeObjectWrapper {}

export class BindingProps extends NativeObjectWrapper {}

export class Declaration extends NativeObjectWrapper {}

export class AstVisitor extends NativeObjectWrapper {}

export class AstVerifier extends NativeObjectWrapper {}

export class VerifierMessage extends NativeObjectWrapper {}

export class VReg extends NativeObjectWrapper {}

export class IRNode extends NativeObjectWrapper {}

export class ErrorLogger extends NativeObjectWrapper {}

export class VerificationContext extends NativeObjectWrapper {}

export class VoidPtr extends NativeObjectWrapper {}

export class Utils extends NativeObjectWrapper {
    static allocMemory(numberOfElements: number, sizeOfElement: number): VoidPtr {
        let _context_ = global.context;
        let _numberOfElements_ = numberOfElements;
        let _sizeOfElement_ = sizeOfElement;
        let _result_ = bridge.es2panda._AllocMemory(_context_, _numberOfElements_, _sizeOfElement_);
        return new VoidPtr(_result_);
    }

    static logTypeError(errorMsg: string, pos: SourcePosition) {
        let _context_ = global.context;
        let _errorMsg_ = passString(errorMsg);
        let _pos_ = pos.instance;
        bridge.es2panda._LogTypeError(_context_, _errorMsg_, _pos_);
    }

    static logWarning(warnMsg: string, pos: SourcePosition) {
        let _context_ = global.context;
        let _warnMsg_ = passString(warnMsg);
        let _pos_ = pos.instance;
        bridge.es2panda._LogWarning(_context_, _warnMsg_, _pos_);
    }

    static logSyntaxError(errorMsg: string, pos: SourcePosition) {
        let _context_ = global.context;
        let _errorMsg_ = passString(errorMsg);
        let _pos_ = pos.instance;
        bridge.es2panda._LogSyntaxError(_context_, _errorMsg_, _pos_);
    }

    static es2pandaEnumFromString(str: string): Enum {
        let _context_ = global.context;
        let _str_ = passString(str);
        let _result_ = bridge.es2panda._Es2pandaEnumFromString(_context_, _str_);
        return _result_;
    }

    static es2pandaEnumToString(id: Enum): string {
        let _context_ = global.context;
        let _id_ = id;
        let _result_ = bridge.es2panda._Es2pandaEnumToString(_context_, _id_);
        return acceptStringResult(_result_);
    }

    static declarationFromIdentifier(node: Identifier): AstNode {
        let _context_ = global.context;
        let _node_ = node.instance;
        let _result_ = bridge.es2panda._DeclarationFromIdentifier(_context_, _node_);
        return new AstNode(_result_);
    }
}

export class VectorIterationGuard extends NativeObjectWrapper {}

export class Checker extends NativeObjectWrapper {}

export class VarBinder extends NativeObjectWrapper {}

export class ASTVerifier extends NativeObjectWrapper {
    static create(): ASTVerifier {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateASTVerifier(_context_);
        return new ASTVerifier(_result_);
    }

    verify(phaseName: string) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _phaseName_ = passString(phaseName);
        bridge.es2panda._ASTVerifierVerify(_context_, _instance_, _phaseName_);
    }

    introduceNewInvariants(occurredPhaseName: string) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _occurredPhaseName_ = passString(occurredPhaseName);
        bridge.es2panda._ASTVerifierIntroduceNewInvariants(_context_, _instance_, _occurredPhaseName_);
    }

    suppress() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._ASTVerifierSuppress(_context_, _instance_);
    }

    dumpMessagesConst() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._ASTVerifierDumpMessagesConst(_context_, _instance_);
    }

    treatAsWarningConst() {
        throw new Error("Param Type: VerifierInvariants");
    }

    treatAsErrorConst() {
        throw new Error("Param Type: VerifierInvariants");
    }

    hasErrorsConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ASTVerifierHasErrorsConst(_context_, _instance_);
        return _result_;
    }

    hasWarningsConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ASTVerifierHasWarningsConst(_context_, _instance_);
        return _result_;
    }
}

export class AstDumper extends NativeObjectWrapper {
    static create(node: AstNode, sourceCode: string): AstDumper {
        let _context_ = global.context;
        let _node_ = node.instance;
        let _sourceCode_ = passString(sourceCode);
        let _result_ = bridge.es2panda._CreateAstDumper(_context_, _node_, _sourceCode_);
        return new AstDumper(_result_);
    }

    static modifierToString() {
        throw new Error("Return Type: char *");
    }

    static typeOperatorToString() {
        throw new Error("Return Type: char *");
    }

    strConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstDumperStrConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }
}

export class AstNode extends NativeObjectWrapper {

    constructor(peer: KNativePointer) {
        if (isNullPtr(peer)) {
            throw new Error('trying to create new Node on NULLPTR')
        }
        super(peer)
        // console.log("Kee AstNode constructor _AstNodeTypeConst")
        // console.log("Kee AstNode constructor context:" + global.context)
        // this.type = global.generatedEs2panda._AstNodeTypeConst(global.context, this.peer)
        
        // console.log("Kee AstNode constructor updateChildren")
        // this.updateChildren()
    }

    // readonly type: Es2pandaAstNodeType

    public get originalPeer(): KNativePointer {
        return global.generatedEs2panda._AstNodeOriginalNodeConst(global.context, this.peer)
    }

    public set originalPeer(peer: KNativePointer) {
        global.generatedEs2panda._AstNodeSetOriginalNode(global.context, this.peer, peer)
    }

    public getChildren(): readonly AstNode[] {
        return unpackNodeArray(global.es2panda._AstNodeChildren(global.context, this.peer))
    }

    public getSubtree(): readonly AstNode[] {
        return this.getChildren().reduce(
            (prev: readonly AstNode[], curr: AstNode): readonly AstNode[] => {
                return prev.concat(curr.getSubtree())
            },
            [this]
        )
    }

    public updateChildren(): void {
        if (this.peer === nullptr) {
            throwError('updateChildren called on NULLPTR')
        }
        global.es2panda._AstNodeUpdateChildren(global.context, this.peer)
    }

    public updateModifiers(modifierFlags: KInt | undefined): this {
        global.generatedEs2panda._AstNodeClearModifier(global.context, this.peer, allFlags)
        global.generatedEs2panda._AstNodeAddModifier(global.context, this.peer, modifierFlags ?? Es2pandaModifierFlags.MODIFIER_FLAGS_NONE)
        return this
    }

    public dump(indentation: number = 0): string {
        const children = this.getChildren()
            .map((it) => it.dump(indentation + 1))
        const msg =
            `${indentation}_`
            // + Es2pandaAstNodeType[this.type]
            + ` <mods: ${this.modifiers}>`
            + this.dumpMessage()
        return "> " + " ".repeat(4 * indentation) + msg + "\n" + children.join("")
    }

    protected dumpMessage(): string {
        return ``
    }

    public dumpJson(): string {
        return unpackString(global.generatedEs2panda._AstNodeDumpJSONConst(global.context, this.peer))
    }

    public dumpSrc(): string {
        let peer: KNativePointer = global.generatedEs2panda._AstNodeDumpEtsSrcConst(global.context, this.peer)
        return unpackString(peer)
    }

    public dumpModifiers(): string {
        return unpackString(global.es2panda._AstNodeDumpModifiers(global.context, this.peer))
    }

    public get parent(): AstNode {
        const _parent = global.generatedEs2panda._AstNodeParent(global.context, this.peer)
        if (_parent === nullptr) {
            throwError('BAD ACCESS: PARENT IS NULLPTR')
        }
        return unpackNonNullableNode(_parent)
    }

    public set parent(node: AstNode) {
        global.generatedEs2panda._AstNodeSetParent(global.context, this.peer, node.peer)
    }

    isProgramConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsProgramConst(_context_, _instance_);
        return _result_;
    }

    isStatementConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsStatementConst(_context_, _instance_);
        return _result_;
    }

    isExpressionConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsExpressionConst(_context_, _instance_);
        return _result_;
    }

    isTypedConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsTypedConst(_context_, _instance_);
        return _result_;
    }

    asTyped(): Typed_AstNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeAsTyped(_context_, _instance_);
        return new Typed_AstNode(_result_);
    }

    asTypedConst(): Typed_AstNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeAsTypedConst(_context_, _instance_);
        return new Typed_AstNode(_result_);
    }

    isBrokenStatementConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsBrokenStatementConst(_context_, _instance_);
        return _result_;
    }

    asExpression(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeAsExpression(_context_, _instance_);
        return new Expression(_result_);
    }

    asExpressionConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeAsExpressionConst(_context_, _instance_);
        return new Expression(_result_);
    }

    asStatement(): Statement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeAsStatement(_context_, _instance_);
        return new Statement(_result_);
    }

    asStatementConst(): Statement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeAsStatementConst(_context_, _instance_);
        return new Statement(_result_);
    }

    setRange() {
        throw new Error("Param Type: lexer::SourceRange");
    }

    setStart() {
        throw new Error("Param Type: lexer::SourcePosition");
    }

    setEnd() {
        throw new Error("Param Type: lexer::SourcePosition");
    }

    startConst(): SourcePosition {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeStartConst(_context_, _instance_);
        return new SourcePosition(_result_);
    }

    endConst(): SourcePosition {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeEndConst(_context_, _instance_);
        return new SourcePosition(_result_);
    }

    rangeConst(): SourceRange {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeRangeConst(_context_, _instance_);
        return new SourceRange(_result_);
    }

    typeConst(): AstNodeType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeTypeConst(_context_, _instance_);
        return _result_;
    }

    parentConst(): AstNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeParentConst(_context_, _instance_);
        return new AstNode(_result_);
    }

    setParent(parent: AstNode) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _parent_ = parent.instance;
        bridge.es2panda._AstNodeSetParent(_context_, _instance_, _parent_);
    }

    variableConst(): Variable {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeVariableConst(_context_, _instance_);
        return new Variable(_result_);
    }

    setVariable(variable: Variable) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _variable_ = variable.instance;
        bridge.es2panda._AstNodeSetVariable(_context_, _instance_, _variable_);
    }

    decoratorsPtrConst() {
        throw new Error("Return Type: ArenaVector<ir::Decorator *> *");
    }

    addDecorators() {
        throw new Error("Param Type: ArenaVector<ir::Decorator *>");
    }

    canHaveDecoratorConst(inTs: boolean): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _inTs_ = inTs;
        let _result_ = bridge.es2panda._AstNodeCanHaveDecoratorConst(_context_, _instance_, _inTs_);
        return _result_;
    }

    isReadonlyConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsReadonlyConst(_context_, _instance_);
        return _result_;
    }

    isReadonlyTypeConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsReadonlyTypeConst(_context_, _instance_);
        return _result_;
    }

    isOptionalDeclarationConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsOptionalDeclarationConst(_context_, _instance_);
        return _result_;
    }

    isDefiniteConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsDefiniteConst(_context_, _instance_);
        return _result_;
    }

    isConstructorConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsConstructorConst(_context_, _instance_);
        return _result_;
    }

    isOverrideConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsOverrideConst(_context_, _instance_);
        return _result_;
    }

    setOverride() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._AstNodeSetOverride(_context_, _instance_);
    }

    isAsyncConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsAsyncConst(_context_, _instance_);
        return _result_;
    }

    isSynchronizedConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsSynchronizedConst(_context_, _instance_);
        return _result_;
    }

    isNativeConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsNativeConst(_context_, _instance_);
        return _result_;
    }

    isConstConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsConstConst(_context_, _instance_);
        return _result_;
    }

    isStaticConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsStaticConst(_context_, _instance_);
        return _result_;
    }

    isFinalConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsFinalConst(_context_, _instance_);
        return _result_;
    }

    isAbstractConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsAbstractConst(_context_, _instance_);
        return _result_;
    }

    isPublicConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsPublicConst(_context_, _instance_);
        return _result_;
    }

    isProtectedConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsProtectedConst(_context_, _instance_);
        return _result_;
    }

    isPrivateConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsPrivateConst(_context_, _instance_);
        return _result_;
    }

    isInternalConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsInternalConst(_context_, _instance_);
        return _result_;
    }

    isExportedConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsExportedConst(_context_, _instance_);
        return _result_;
    }

    isDefaultExportedConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsDefaultExportedConst(_context_, _instance_);
        return _result_;
    }

    isExportedTypeConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsExportedTypeConst(_context_, _instance_);
        return _result_;
    }

    isDeclareConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsDeclareConst(_context_, _instance_);
        return _result_;
    }

    isInConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsInConst(_context_, _instance_);
        return _result_;
    }

    isOutConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsOutConst(_context_, _instance_);
        return _result_;
    }

    isSetterConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsSetterConst(_context_, _instance_);
        return _result_;
    }

    addModifier(flags: ModifierFlags) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _flags_ = flags;
        bridge.es2panda._AstNodeAddModifier(_context_, _instance_, _flags_);
    }

    clearModifier(flags: ModifierFlags) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _flags_ = flags;
        bridge.es2panda._AstNodeClearModifier(_context_, _instance_, _flags_);
    }

    // modifiers(): ModifierFlags {
    //     let _context_ = this.context;
    //     let _instance_ = this.instance;
    //     let _result_ = bridge.es2panda._AstNodeModifiers(_context_, _instance_);
    //     return _result_;
    // }
    public get modifiers(): KInt {
        return global.generatedEs2panda._AstNodeModifiers(global.context, this.peer)
    }

    public set modifiers(flags: KInt | undefined) {
        global.generatedEs2panda._AstNodeClearModifier(global.context, this.peer, allFlags)
        global.generatedEs2panda._AstNodeAddModifier(global.context, this.peer, flags ?? Es2pandaModifierFlags.MODIFIER_FLAGS_NONE)
    }

    modifiersConst(): ModifierFlags {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeModifiersConst(_context_, _instance_);
        return _result_;
    }

    hasExportAliasConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeHasExportAliasConst(_context_, _instance_);
        return _result_;
    }

    asClassElement(): ClassElement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeAsClassElement(_context_, _instance_);
        return new ClassElement(_result_);
    }

    asClassElementConst(): ClassElement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeAsClassElementConst(_context_, _instance_);
        return new ClassElement(_result_);
    }

    static enclosingScope(context: Context, expr: AstNode): Scope {
        let _context_ = context.instance;
        let _expr_ = expr.instance;
        let _result_ = bridge.es2panda._AstNodeEnclosingScope(_context_, _expr_);
        return new Scope(_result_);
    }

    isScopeBearerConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeIsScopeBearerConst(_context_, _instance_);
        return _result_;
    }

    scopeConst(): Scope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeScopeConst(_context_, _instance_);
        return new Scope(_result_);
    }

    clearScope() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._AstNodeClearScope(_context_, _instance_);
    }

    getTopStatement(): BlockStatement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeGetTopStatement(_context_, _instance_);
        return new BlockStatement(_result_);
    }

    getTopStatementConst(): BlockStatement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeGetTopStatementConst(_context_, _instance_);
        return new BlockStatement(_result_);
    }

    clone(parent: AstNode): AstNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _parent_ = parent.instance;
        let _result_ = bridge.es2panda._AstNodeClone(_context_, _instance_, _parent_);
        return new AstNode(_result_);
    }

    transformChildren() {
        throw new Error("Param Type: NodeTransformer");
    }

    iterateConst() {
        throw new Error("Param Type: NodeTraverser");
    }

    transformChildrenRecursively() {
        throw new Error("Param Type: NodeTransformer");
    }

    transformChildrenRecursivelyPreorder() {
        throw new Error("Param Type: NodeTransformer");
    }

    transformChildrenRecursivelyPostorder() {
        throw new Error("Param Type: NodeTransformer");
    }

    iterateRecursivelyConst() {
        throw new Error("Param Type: NodeTraverser");
    }

    iterateRecursivelyPreorderConst() {
        throw new Error("Param Type: NodeTraverser");
    }

    iterateRecursivelyPostorderConst() {
        throw new Error("Param Type: NodeTraverser");
    }

    isAnyChildConst() {
        throw new Error("Param Type: NodePredicate");
    }

    findChildConst() {
        throw new Error("Param Type: NodePredicate");
    }

    dumpJSONConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeDumpJSONConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    dumpEtsSrcConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeDumpEtsSrcConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    dumpConst(dumper: AstDumper) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _dumper_ = dumper.instance;
        bridge.es2panda._AstNodeDumpConst(_context_, _instance_, _dumper_);
    }

    dumpConst1(dumper: SrcDumper) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _dumper_ = dumper.instance;
        bridge.es2panda._AstNodeDumpConst1(_context_, _instance_, _dumper_);
    }

    compileConst() {
        throw new Error("Param Type: compiler::PandaGen *");
    }

    compileConst1() {
        throw new Error("Param Type: compiler::ETSGen *");
    }

    check() {
        throw new Error("Return Type: checker::VerifiedType");
    }

    setTransformedNode(transformationName: string, transformedNode: AstNode) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _transformationName_ = passString(transformationName);
        let _transformedNode_ = transformedNode.instance;
        bridge.es2panda._AstNodeSetTransformedNode(_context_, _instance_, _transformationName_, _transformedNode_);
    }

    accept() {
        throw new Error("Param Type: ASTVisitorT *");
    }

    setOriginalNode(originalNode: AstNode) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _originalNode_ = originalNode.instance;
        bridge.es2panda._AstNodeSetOriginalNode(_context_, _instance_, _originalNode_);
    }

    originalNodeConst(): AstNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeOriginalNodeConst(_context_, _instance_);
        return new AstNode(_result_);
    }

    forEach() {
        throw new Error("Param Type: AstNodeForEachFunction");
    }

    findNearestScope(): Scope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeFindNearestScope(_context_, _instance_);
        return new Scope(_result_);
    }

    rebind(): Scope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeRebind(_context_, _instance_);
        return new Scope(_result_);
    }

    recheck() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._AstNodeRecheck(_context_, _instance_);
    }

    isExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsExpression(_instance_);
        return _result_;
    }

    isStatement(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsStatement(_instance_);
        return _result_;
    }

    isArrowFunctionExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsArrowFunctionExpression(_instance_);
        return _result_;
    }

    isAnnotationDeclaration(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsAnnotationDeclaration(_instance_);
        return _result_;
    }

    isAnnotationUsage(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsAnnotationUsage(_instance_);
        return _result_;
    }

    isAssertStatement(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsAssertStatement(_instance_);
        return _result_;
    }

    isAwaitExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsAwaitExpression(_instance_);
        return _result_;
    }

    isBigIntLiteral(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsBigIntLiteral(_instance_);
        return _result_;
    }

    isBinaryExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsBinaryExpression(_instance_);
        return _result_;
    }

    isBlockStatement(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsBlockStatement(_instance_);
        return _result_;
    }

    isBooleanLiteral(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsBooleanLiteral(_instance_);
        return _result_;
    }

    isBreakStatement(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsBreakStatement(_instance_);
        return _result_;
    }

    isCallExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsCallExpression(_instance_);
        return _result_;
    }

    isCatchClause(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsCatchClause(_instance_);
        return _result_;
    }

    isChainExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsChainExpression(_instance_);
        return _result_;
    }

    isCharLiteral(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsCharLiteral(_instance_);
        return _result_;
    }

    isClassDefinition(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsClassDefinition(_instance_);
        return _result_;
    }

    isClassDeclaration(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsClassDeclaration(_instance_);
        return _result_;
    }

    isClassExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsClassExpression(_instance_);
        return _result_;
    }

    isClassProperty(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsClassProperty(_instance_);
        return _result_;
    }

    isClassStaticBlock(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsClassStaticBlock(_instance_);
        return _result_;
    }

    isConditionalExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsConditionalExpression(_instance_);
        return _result_;
    }

    isContinueStatement(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsContinueStatement(_instance_);
        return _result_;
    }

    isDebuggerStatement(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsDebuggerStatement(_instance_);
        return _result_;
    }

    isDecorator(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsDecorator(_instance_);
        return _result_;
    }

    isDirectEvalExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsDirectEvalExpression(_instance_);
        return _result_;
    }

    isDoWhileStatement(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsDoWhileStatement(_instance_);
        return _result_;
    }

    isEmptyStatement(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsEmptyStatement(_instance_);
        return _result_;
    }

    isExportAllDeclaration(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsExportAllDeclaration(_instance_);
        return _result_;
    }

    isExportDefaultDeclaration(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsExportDefaultDeclaration(_instance_);
        return _result_;
    }

    isExportNamedDeclaration(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsExportNamedDeclaration(_instance_);
        return _result_;
    }

    isExportSpecifier(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsExportSpecifier(_instance_);
        return _result_;
    }

    isExpressionStatement(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsExpressionStatement(_instance_);
        return _result_;
    }

    isForInStatement(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsForInStatement(_instance_);
        return _result_;
    }

    isForOfStatement(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsForOfStatement(_instance_);
        return _result_;
    }

    isForUpdateStatement(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsForUpdateStatement(_instance_);
        return _result_;
    }

    isFunctionDeclaration(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsFunctionDeclaration(_instance_);
        return _result_;
    }

    isFunctionExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsFunctionExpression(_instance_);
        return _result_;
    }

    isIdentifier(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsIdentifier(_instance_);
        return _result_;
    }

    isDummyNode(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsDummyNode(_instance_);
        return _result_;
    }

    isIfStatement(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsIfStatement(_instance_);
        return _result_;
    }

    isImportDeclaration(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsImportDeclaration(_instance_);
        return _result_;
    }

    isImportExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsImportExpression(_instance_);
        return _result_;
    }

    isImportDefaultSpecifier(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsImportDefaultSpecifier(_instance_);
        return _result_;
    }

    isImportNamespaceSpecifier(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsImportNamespaceSpecifier(_instance_);
        return _result_;
    }

    isImportSpecifier(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsImportSpecifier(_instance_);
        return _result_;
    }

    isLabelledStatement(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsLabelledStatement(_instance_);
        return _result_;
    }

    isMemberExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsMemberExpression(_instance_);
        return _result_;
    }

    isMetaProperty(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsMetaProperty(_instance_);
        return _result_;
    }

    isMethodDefinition(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsMethodDefinition(_instance_);
        return _result_;
    }

    isNamedType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsNamedType(_instance_);
        return _result_;
    }

    isNewExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsNewExpression(_instance_);
        return _result_;
    }

    isNullLiteral(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsNullLiteral(_instance_);
        return _result_;
    }

    isUndefinedLiteral(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsUndefinedLiteral(_instance_);
        return _result_;
    }

    isNumberLiteral(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsNumberLiteral(_instance_);
        return _result_;
    }

    isOmittedExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsOmittedExpression(_instance_);
        return _result_;
    }

    isPrefixAssertionExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsPrefixAssertionExpression(_instance_);
        return _result_;
    }

    isProperty(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsProperty(_instance_);
        return _result_;
    }

    isRegExpLiteral(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsRegExpLiteral(_instance_);
        return _result_;
    }

    isETSReExportDeclaration(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsETSReExportDeclaration(_instance_);
        return _result_;
    }

    isReturnStatement(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsReturnStatement(_instance_);
        return _result_;
    }

    isScriptFunction(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsScriptFunction(_instance_);
        return _result_;
    }

    isSequenceExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsSequenceExpression(_instance_);
        return _result_;
    }

    isStringLiteral(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsStringLiteral(_instance_);
        return _result_;
    }

    isETSNullType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsETSNullType(_instance_);
        return _result_;
    }

    isETSUndefinedType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsETSUndefinedType(_instance_);
        return _result_;
    }

    isETSNeverType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsETSNeverType(_instance_);
        return _result_;
    }

    isETSStringLiteralType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsETSStringLiteralType(_instance_);
        return _result_;
    }

    isETSFunctionType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsETSFunctionType(_instance_);
        return _result_;
    }

    isETSWildcardType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsETSWildcardType(_instance_);
        return _result_;
    }

    isETSPrimitiveType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsETSPrimitiveType(_instance_);
        return _result_;
    }

    isETSPackageDeclaration(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsETSPackageDeclaration(_instance_);
        return _result_;
    }

    isETSClassLiteral(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsETSClassLiteral(_instance_);
        return _result_;
    }

    isETSTypeReference(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsETSTypeReference(_instance_);
        return _result_;
    }

    isETSTypeReferencePart(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsETSTypeReferencePart(_instance_);
        return _result_;
    }

    isETSUnionType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsETSUnionType(_instance_);
        return _result_;
    }

    isETSLaunchExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsETSLaunchExpression(_instance_);
        return _result_;
    }

    isETSNewArrayInstanceExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsETSNewArrayInstanceExpression(_instance_);
        return _result_;
    }

    isETSNewMultiDimArrayInstanceExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsETSNewMultiDimArrayInstanceExpression(_instance_);
        return _result_;
    }

    isETSNewClassInstanceExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsETSNewClassInstanceExpression(_instance_);
        return _result_;
    }

    isETSImportDeclaration(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsETSImportDeclaration(_instance_);
        return _result_;
    }

    isETSParameterExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsETSParameterExpression(_instance_);
        return _result_;
    }

    isETSTuple(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsETSTuple(_instance_);
        return _result_;
    }

    isETSModule(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsETSModule(_instance_);
        return _result_;
    }

    isSuperExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsSuperExpression(_instance_);
        return _result_;
    }

    isETSStructDeclaration(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsETSStructDeclaration(_instance_);
        return _result_;
    }

    isSwitchCaseStatement(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsSwitchCaseStatement(_instance_);
        return _result_;
    }

    isSwitchStatement(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsSwitchStatement(_instance_);
        return _result_;
    }

    isTSEnumDeclaration(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSEnumDeclaration(_instance_);
        return _result_;
    }

    isTSEnumMember(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSEnumMember(_instance_);
        return _result_;
    }

    isTSExternalModuleReference(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSExternalModuleReference(_instance_);
        return _result_;
    }

    isTSNumberKeyword(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSNumberKeyword(_instance_);
        return _result_;
    }

    isTSAnyKeyword(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSAnyKeyword(_instance_);
        return _result_;
    }

    isTSStringKeyword(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSStringKeyword(_instance_);
        return _result_;
    }

    isTSBooleanKeyword(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSBooleanKeyword(_instance_);
        return _result_;
    }

    isTSVoidKeyword(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSVoidKeyword(_instance_);
        return _result_;
    }

    isTSUndefinedKeyword(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSUndefinedKeyword(_instance_);
        return _result_;
    }

    isTSUnknownKeyword(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSUnknownKeyword(_instance_);
        return _result_;
    }

    isTSObjectKeyword(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSObjectKeyword(_instance_);
        return _result_;
    }

    isTSBigintKeyword(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSBigintKeyword(_instance_);
        return _result_;
    }

    isTSNeverKeyword(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSNeverKeyword(_instance_);
        return _result_;
    }

    isTSNonNullExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSNonNullExpression(_instance_);
        return _result_;
    }

    isTSNullKeyword(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSNullKeyword(_instance_);
        return _result_;
    }

    isTSArrayType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSArrayType(_instance_);
        return _result_;
    }

    isTSUnionType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSUnionType(_instance_);
        return _result_;
    }

    isTSTypeLiteral(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSTypeLiteral(_instance_);
        return _result_;
    }

    isTSPropertySignature(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSPropertySignature(_instance_);
        return _result_;
    }

    isTSMethodSignature(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSMethodSignature(_instance_);
        return _result_;
    }

    isTSSignatureDeclaration(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSSignatureDeclaration(_instance_);
        return _result_;
    }

    isTSParenthesizedType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSParenthesizedType(_instance_);
        return _result_;
    }

    isTSLiteralType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSLiteralType(_instance_);
        return _result_;
    }

    isTSInferType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSInferType(_instance_);
        return _result_;
    }

    isTSConditionalType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSConditionalType(_instance_);
        return _result_;
    }

    isTSImportType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSImportType(_instance_);
        return _result_;
    }

    isTSIntersectionType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSIntersectionType(_instance_);
        return _result_;
    }

    isTSMappedType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSMappedType(_instance_);
        return _result_;
    }

    isTSModuleBlock(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSModuleBlock(_instance_);
        return _result_;
    }

    isTSThisType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSThisType(_instance_);
        return _result_;
    }

    isTSTypeOperator(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSTypeOperator(_instance_);
        return _result_;
    }

    isTSTypeParameter(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSTypeParameter(_instance_);
        return _result_;
    }

    isTSTypeParameterDeclaration(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSTypeParameterDeclaration(_instance_);
        return _result_;
    }

    isTSTypeParameterInstantiation(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSTypeParameterInstantiation(_instance_);
        return _result_;
    }

    isTSTypePredicate(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSTypePredicate(_instance_);
        return _result_;
    }

    isTSParameterProperty(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSParameterProperty(_instance_);
        return _result_;
    }

    isTSModuleDeclaration(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSModuleDeclaration(_instance_);
        return _result_;
    }

    isTSImportEqualsDeclaration(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSImportEqualsDeclaration(_instance_);
        return _result_;
    }

    isTSFunctionType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSFunctionType(_instance_);
        return _result_;
    }

    isTSConstructorType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSConstructorType(_instance_);
        return _result_;
    }

    isTSTypeAliasDeclaration(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSTypeAliasDeclaration(_instance_);
        return _result_;
    }

    isTSTypeReference(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSTypeReference(_instance_);
        return _result_;
    }

    isTSQualifiedName(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSQualifiedName(_instance_);
        return _result_;
    }

    isTSIndexedAccessType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSIndexedAccessType(_instance_);
        return _result_;
    }

    isTSInterfaceDeclaration(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSInterfaceDeclaration(_instance_);
        return _result_;
    }

    isTSInterfaceBody(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSInterfaceBody(_instance_);
        return _result_;
    }

    isTSInterfaceHeritage(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSInterfaceHeritage(_instance_);
        return _result_;
    }

    isTSTupleType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSTupleType(_instance_);
        return _result_;
    }

    isTSNamedTupleMember(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSNamedTupleMember(_instance_);
        return _result_;
    }

    isTSIndexSignature(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSIndexSignature(_instance_);
        return _result_;
    }

    isTSTypeQuery(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSTypeQuery(_instance_);
        return _result_;
    }

    isTSAsExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSAsExpression(_instance_);
        return _result_;
    }

    isTSClassImplements(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSClassImplements(_instance_);
        return _result_;
    }

    isTSTypeAssertion(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTSTypeAssertion(_instance_);
        return _result_;
    }

    isTaggedTemplateExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTaggedTemplateExpression(_instance_);
        return _result_;
    }

    isTemplateElement(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTemplateElement(_instance_);
        return _result_;
    }

    isTemplateLiteral(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTemplateLiteral(_instance_);
        return _result_;
    }

    isThisExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsThisExpression(_instance_);
        return _result_;
    }

    isTypeofExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTypeofExpression(_instance_);
        return _result_;
    }

    isThrowStatement(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsThrowStatement(_instance_);
        return _result_;
    }

    isTryStatement(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsTryStatement(_instance_);
        return _result_;
    }

    isUnaryExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsUnaryExpression(_instance_);
        return _result_;
    }

    isUpdateExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsUpdateExpression(_instance_);
        return _result_;
    }

    isVariableDeclaration(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsVariableDeclaration(_instance_);
        return _result_;
    }

    isVariableDeclarator(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsVariableDeclarator(_instance_);
        return _result_;
    }

    isWhileStatement(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsWhileStatement(_instance_);
        return _result_;
    }

    isYieldExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsYieldExpression(_instance_);
        return _result_;
    }

    isOpaqueTypeNode(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsOpaqueTypeNode(_instance_);
        return _result_;
    }

    isBlockExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsBlockExpression(_instance_);
        return _result_;
    }

    isBrokenTypeNode(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsBrokenTypeNode(_instance_);
        return _result_;
    }

    isArrayExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsArrayExpression(_instance_);
        return _result_;
    }

    isArrayPattern(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsArrayPattern(_instance_);
        return _result_;
    }

    isAssignmentExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsAssignmentExpression(_instance_);
        return _result_;
    }

    isAssignmentPattern(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsAssignmentPattern(_instance_);
        return _result_;
    }

    isObjectExpression(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsObjectExpression(_instance_);
        return _result_;
    }

    isObjectPattern(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsObjectPattern(_instance_);
        return _result_;
    }

    isSpreadElement(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsSpreadElement(_instance_);
        return _result_;
    }

    isRestElement(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IsRestElement(_instance_);
        return _result_;
    }

    getName(): string {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AstNodeName(_instance_);
        return acceptStringResult(_result_);
    }
}

export class UnsupportedNode extends AstNode {
    constructor(peer: KPtr) {
        super(peer)
        // console.log(`WARNING: UNSUPPORTED NODE (arkts): ${Es2pandaAstNodeType[this.type]}`)
    }
}

export class EtsScript extends AstNode {
    constructor(peer: KPtr) {
        assertValidPeer(peer, Es2pandaAstNodeType.AST_NODE_TYPE_ETS_MODULE)
        super(peer)
    }

    static fromContext(): EtsScript {
        return new EtsScript(global.es2panda._ProgramAst(global.es2panda._ContextProgram(global.context)))
    }

    /**
     * @deprecated
     */
    static createFromSource(
        source: string,
        state: Es2pandaContextState = Es2pandaContextState.ES2PANDA_STATE_PARSED,
    ): EtsScript {
        if (!global.configIsInitialized()) {
            global.config = Config.createDefault().peer
        }
        global.context = Context.createFromString(source).peer
        proceedToState(state)
        return new EtsScript(global.es2panda._ProgramAst(global.es2panda._ContextProgram(global.context)))
    }

    /**
     * @deprecated
     */
    static updateByStatements(
        node: EtsScript,
        statements: readonly AstNode[],
    ): EtsScript {
        global.generatedEs2panda._BlockStatementSetStatements(global.context, node.peer, passNodeArray(statements), statements.length)
        return node
    }

    get statements(): readonly AstNode[] {
        return unpackNodeArray(global.generatedEs2panda._BlockStatementStatements(global.context, this.peer))
    }

    set statements(nodes: readonly AstNode[]) {
        global.generatedEs2panda._BlockStatementSetStatements(global.context, this.peer, passNodeArray(nodes), nodes.length)
    }
}

export class ETSUnionType extends AstNode {
    constructor(peer: KPtr) {
        assertValidPeer(peer, Es2pandaAstNodeType.AST_NODE_TYPE_ETS_UNION_TYPE)
        super(peer)
        this.types = unpackNodeArray(global.generatedEs2panda._TSUnionTypeTypesConst(global.context, this.peer))
    }

    static create(
        types: AstNode[],
    ): ETSUnionType {
        return new ETSUnionType(
            global.es2panda._CreateETSUnionTypeIr(
                global.context,
                passNodeArray(types),
                types.length
            )
        )
    }

    readonly types: readonly AstNode[]
}

export class ETSFunctionType extends AstNode {
    constructor(peer: KPtr) {
        assertValidPeer(peer, Es2pandaAstNodeType.AST_NODE_TYPE_ETS_FUNCTION_TYPE)
        super(peer)
    }

    static create(
        signature: FunctionSignature,
        scriptFunctionFlags: Es2pandaScriptFunctionFlags
    ): ETSFunctionType {
        return new ETSFunctionType(
            global.es2panda._CreateETSFunctionTypeIr(
                global.context,
                signature.peer,
                scriptFunctionFlags
            )
        )
    }
}

export class StructDeclaration extends AstNode {
    constructor(peer: KPtr) {
        assertValidPeer(peer, Es2pandaAstNodeType.AST_NODE_TYPE_STRUCT_DECLARATION)
        super(peer)
        // TODO: is struct definition the same as struct definition?
        this.definition = unpackNonNullableNode(global.generatedEs2panda._ClassDeclarationDefinition(global.context, this.peer))
    }

    static create(
        definition: ClassDefinition,
    ): StructDeclaration {
        return new StructDeclaration(
            global.generatedEs2panda._CreateETSStructDeclaration(
                global.context,
                passNode(definition)
            )
        )
    }

    readonly definition: ClassDefinition
}

export class ETSUndefinedType extends AstNode {
    constructor(peer: KPtr) {
        assertValidPeer(peer, Es2pandaAstNodeType.AST_NODE_TYPE_ETS_UNDEFINED_TYPE)
        super(peer)
    }
}

export class EtsImportDeclaration extends AstNode {
    constructor(peer: KPtr) {
        assertValidPeer(peer, Es2pandaAstNodeType.AST_NODE_TYPE_ETS_IMPORT_DECLARATION)
        super(peer)
        this.importSource = unpackNonNullableNode(global.generatedEs2panda._ETSImportDeclarationSourceConst(global.context, this.peer))
        this.importSpecifiers = unpackNodeArray(global.generatedEs2panda._ImportDeclarationSpecifiersConst(global.context, this.peer))
        this.resolvedSource = unpackNonNullableNode(global.generatedEs2panda._ETSImportDeclarationResolvedSource(global.context, this.peer))
        this.importKind = global.generatedEs2panda._ImportDeclarationIsTypeKindConst(global.context, this.peer)
        this.hasDecl = global.generatedEs2panda._ETSImportDeclarationHasDeclConst(global.context, this.peer)
    }

    static create(
        source: StringLiteral,
        specifiers: readonly ImportSpecifier[],
        importKind: Es2pandaImportKinds,
        hasDecl: boolean,
    ): EtsImportDeclaration {
        return new EtsImportDeclaration(
            global.generatedEs2panda._CreateETSImportDeclaration(
                global.context,
                ImportSource.create(
                    source,
                    hasDecl,
                ).peer,
                passNodeArray(specifiers),
                specifiers.length,
                +importKind
            )
        )
    }

    readonly importSource: StringLiteral
    readonly resolvedSource: StringLiteral
    readonly importSpecifiers: readonly ImportSpecifier[]
    readonly importKind: Es2pandaImportKinds
    readonly hasDecl: boolean
}

export class Annotated_AstNode extends AstNode {}

export class AnnotationAllowed_AstNode extends AstNode {
    // annotations() {
    //     throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    // }

    annotationsConst() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    // set annotations() {
    //     throw new Error("Param Type: ArenaVector<ir::AnnotationUsage *>");
    // }
}

export class Statement extends AstNode {
    setReturnType(type: Type) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _type_ = type.instance;
        bridge.es2panda._StatementSetReturnType(_context_, _instance_, _type_);
    }
}

export class TSMethodSignature extends AstNode {
    static create() {
        throw new Error("Param Type: ir::FunctionSignature");
    }

    static update() {
        throw new Error("Param Type: ir::FunctionSignature");
    }

    setScope(scope: Scope) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _scope_ = scope.instance;
        bridge.es2panda._TSMethodSignatureSetScope(_context_, _instance_, _scope_);
    }

    keyConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSMethodSignatureKeyConst(_context_, _instance_);
        return new Expression(_result_);
    }

    key(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSMethodSignatureKey(_context_, _instance_);
        return new Expression(_result_);
    }

    typeParamsConst(): TSTypeParameterDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSMethodSignatureTypeParamsConst(_context_, _instance_);
        return new TSTypeParameterDeclaration(_result_);
    }

    typeParams(): TSTypeParameterDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSMethodSignatureTypeParams(_context_, _instance_);
        return new TSTypeParameterDeclaration(_result_);
    }

    paramsConst() {
        throw new Error("Return Type: ArenaVector<ir::Expression *>");
    }

    returnTypeAnnotationConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSMethodSignatureReturnTypeAnnotationConst(_context_, _instance_);
        return new TypeNode(_result_);
    }

    returnTypeAnnotation(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSMethodSignatureReturnTypeAnnotation(_context_, _instance_);
        return new TypeNode(_result_);
    }

    computedConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSMethodSignatureComputedConst(_context_, _instance_);
        return _result_;
    }

    optionalConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSMethodSignatureOptionalConst(_context_, _instance_);
        return _result_;
    }
}

export class Typed_AstNode extends AstNode {
    tsTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypedTsTypeConst(_context_, _instance_);
        return new Type(_result_);
    }

    tsType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypedTsType(_context_, _instance_);
        return new Type(_result_);
    }

    setTsType(tsType: Type): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _tsType_ = tsType.instance;
        let _result_ = bridge.es2panda._TypedSetTsType(_context_, _instance_, _tsType_);
        return new Type(_result_);
    }
}

export class AnnotatedAstNode extends Annotated_AstNode {}

export class ScriptFunction extends AnnotationAllowed_AstNode {
    constructor(peer: KPtr) {
        assertValidPeer(peer, Es2pandaAstNodeType.AST_NODE_TYPE_SCRIPT_FUNCTION)
        super(peer)
        this.parameters = unpackNodeArray(global.generatedEs2panda._ScriptFunctionParams(global.context, this.peer))
        this.typeParamsDecl = unpackNode(global.generatedEs2panda._ScriptFunctionTypeParams(global.context, this.peer))
        this.body = unpackNode(global.generatedEs2panda._ScriptFunctionBody(global.context, this.peer))
        // this.signature = unpackNode(global.generatedEs2panda._ScriptFunctionSignature(global.context, this.peer))
        // this.declare = global.generatedEs2panda._ScriptFunctionDeclareConst(global.context, this.peer)
        this.ident = unpackNode(global.generatedEs2panda._ScriptFunctionId(global.context, this.peer))

        this.scriptFunctionFlags = this._correctScriptFunctionFlags()
    }

    static create(
        body: AstNode | undefined,
        signature: FunctionSignature | undefined,
        functionFlags: Es2pandaScriptFunctionFlags,
        modifierFlags: Es2pandaModifierFlags,
        declare: boolean,
        ident: Identifier | undefined,
        parameters?: ETSParameterExpression[],
    ): ScriptFunction {
        const peer = global.generatedEs2panda._CreateScriptFunction(
            global.context,
            passNode(body),
            signature?.peer ?? FunctionSignature.create(
                undefined,
                parameters!,
                undefined
            ).peer,
            functionFlags,
            modifierFlags
        )
        if (ident !== undefined) {
            global.generatedEs2panda._ScriptFunctionSetIdent(global.context, peer, ident.peer)
        }
        return new ScriptFunction(peer)
    }

    setIdent(id: Identifier): ScriptFunction {
        assertValidPeer(id.peer, Es2pandaAstNodeType.AST_NODE_TYPE_IDENTIFIER);
        global.generatedEs2panda._ScriptFunctionSetIdent(global.context, this.peer, id.peer);
        return this;
    }

    protected override dumpMessage(): string {
        const scriptFunctionFlags = global.generatedEs2panda._ScriptFunctionFlagsConst(global.context, this.peer)
        return ` <scriptFunctionFlags: ${scriptFunctionFlags} (${scriptFunctionFlags.toString(2).split("").reverse().join("")})>`
    }

    private _correctScriptFunctionFlags(): KInt {
        let flags: KInt = global.generatedEs2panda._ScriptFunctionFlagsConst(global.context, this.peer)
        if (this._hasReturn()) {
            flags |= Es2pandaScriptFunctionFlags.SCRIPT_FUNCTION_FLAGS_HAS_RETURN
            global.generatedEs2panda._ScriptFunctionAddFlag(global.context, this.peer, Es2pandaScriptFunctionFlags.SCRIPT_FUNCTION_FLAGS_HAS_RETURN)
        }
        if (this._isAsync()) {
            flags |= Es2pandaScriptFunctionFlags.SCRIPT_FUNCTION_FLAGS_ASYNC
            global.generatedEs2panda._ScriptFunctionAddFlag(global.context, this.peer, Es2pandaScriptFunctionFlags.SCRIPT_FUNCTION_FLAGS_ASYNC)
        }
        return flags
    }

    private _hasReturn(): boolean {
        if (this.body === undefined) {
            return false
        }
        let hasReturn: boolean = false
        // TODO: goes through whole subtree, optimizable (unnecessary now)
        this.body.getSubtree().forEach(
            (node: AstNode) => {
                hasReturn = hasReturn // || (node.type === Es2pandaAstNodeType.AST_NODE_TYPE_RETURN_STATEMENT)
            }
        )
        return hasReturn
    }

    private _isAsync(): boolean {
        return (this.modifiers & Es2pandaModifierFlags.MODIFIER_FLAGS_ASYNC) !== 0
    }

    readonly parameters: ETSParameterExpression[]
    readonly typeParamsDecl?: TSTypeParameterDeclaration
    readonly body?: BlockStatement
    // readonly signature: FunctionSignature
    readonly scriptFunctionFlags: KInt
    readonly ident?: Identifier

    get annotations(): AnnotationUsageIr[] {
        return unpackNodeArray(global.es2panda._ScriptFunctionAnnotations(
            global.context, 
            this.peer, 
            nullptr
        )) as AnnotationUsageIr[];
    }

    set annotations(newAnnotations: AnnotationUsageIr[]) {
        global.es2panda._ScriptFunctionSetAnnotations(
            global.context, 
            this.peer, 
            passNodeArray(newAnnotations),
            newAnnotations.length
        );
    }

    idConst(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionIdConst(_context_, _instance_);
        return new Identifier(_result_);
    }

    id(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionId(_context_, _instance_);
        return new Identifier(_result_);
    }

    signatureConst(): Signature {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionSignatureConst(_context_, _instance_);
        return new Signature(_result_);
    }

    signature(): Signature {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionSignature(_context_, _instance_);
        return new Signature(_result_);
    }

    paramsConst() {
        throw new Error("Return Type: ArenaVector<ir::Expression *>");
    }

    params() {
        throw new Error("Return Type: ArenaVector<ir::Expression *>");
    }

    returnStatementsConst() {
        throw new Error("Return Type: ArenaVector<ReturnStatement *>");
    }

    returnStatements() {
        throw new Error("Return Type: ArenaVector<ReturnStatement *>");
    }

    typeParamsConst(): TSTypeParameterDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionTypeParamsConst(_context_, _instance_);
        return new TSTypeParameterDeclaration(_result_);
    }

    typeParams(): TSTypeParameterDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionTypeParams(_context_, _instance_);
        return new TSTypeParameterDeclaration(_result_);
    }

    bodyConst(): AstNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionBodyConst(_context_, _instance_);
        return new AstNode(_result_);
    }

    // body(): AstNode {
    //     let _context_ = this.context;
    //     let _instance_ = this.instance;
    //     let _result_ = bridge.es2panda._ScriptFunctionBody(_context_, _instance_);
    //     return new AstNode(_result_);
    // }

    addReturnStatement(returnStatement: ReturnStatement) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _returnStatement_ = returnStatement.instance;
        bridge.es2panda._ScriptFunctionAddReturnStatement(_context_, _instance_, _returnStatement_);
    }

    setBody(body: AstNode) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _body_ = body.instance;
        bridge.es2panda._ScriptFunctionSetBody(_context_, _instance_, _body_);
    }

    returnTypeAnnotationConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionReturnTypeAnnotationConst(_context_, _instance_);
        return new TypeNode(_result_);
    }

    returnTypeAnnotation(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionReturnTypeAnnotation(_context_, _instance_);
        return new TypeNode(_result_);
    }

    setReturnTypeAnnotation(node: TypeNode) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _node_ = node.instance;
        bridge.es2panda._ScriptFunctionSetReturnTypeAnnotation(_context_, _instance_, _node_);
    }

    isEntryPointConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionIsEntryPointConst(_context_, _instance_);
        return _result_;
    }

    isGeneratorConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionIsGeneratorConst(_context_, _instance_);
        return _result_;
    }

    isAsyncFuncConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionIsAsyncFuncConst(_context_, _instance_);
        return _result_;
    }

    isAsyncImplFuncConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionIsAsyncImplFuncConst(_context_, _instance_);
        return _result_;
    }

    isArrowConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionIsArrowConst(_context_, _instance_);
        return _result_;
    }

    isOverloadConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionIsOverloadConst(_context_, _instance_);
        return _result_;
    }

    isExternalOverloadConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionIsExternalOverloadConst(_context_, _instance_);
        return _result_;
    }

    isConstructorConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionIsConstructorConst(_context_, _instance_);
        return _result_;
    }

    isGetterConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionIsGetterConst(_context_, _instance_);
        return _result_;
    }

    isSetterConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionIsSetterConst(_context_, _instance_);
        return _result_;
    }

    isExtensionAccessorConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionIsExtensionAccessorConst(_context_, _instance_);
        return _result_;
    }

    isMethodConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionIsMethodConst(_context_, _instance_);
        return _result_;
    }

    isProxyConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionIsProxyConst(_context_, _instance_);
        return _result_;
    }

    isStaticBlockConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionIsStaticBlockConst(_context_, _instance_);
        return _result_;
    }

    isEnumConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionIsEnumConst(_context_, _instance_);
        return _result_;
    }

    isHiddenConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionIsHiddenConst(_context_, _instance_);
        return _result_;
    }

    isExternalConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionIsExternalConst(_context_, _instance_);
        return _result_;
    }

    isImplicitSuperCallNeededConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionIsImplicitSuperCallNeededConst(_context_, _instance_);
        return _result_;
    }

    hasBodyConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionHasBodyConst(_context_, _instance_);
        return _result_;
    }

    hasRestParameterConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionHasRestParameterConst(_context_, _instance_);
        return _result_;
    }

    hasReturnStatementConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionHasReturnStatementConst(_context_, _instance_);
        return _result_;
    }

    hasThrowStatementConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionHasThrowStatementConst(_context_, _instance_);
        return _result_;
    }

    isThrowingConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionIsThrowingConst(_context_, _instance_);
        return _result_;
    }

    isRethrowingConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionIsRethrowingConst(_context_, _instance_);
        return _result_;
    }

    isDynamicConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionIsDynamicConst(_context_, _instance_);
        return _result_;
    }

    isExtensionMethodConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionIsExtensionMethodConst(_context_, _instance_);
        return _result_;
    }

    flagsConst(): ScriptFunctionFlags {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionFlagsConst(_context_, _instance_);
        return _result_;
    }

    hasReceiverConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionHasReceiverConst(_context_, _instance_);
        return _result_;
    }

    // setIdent(id: Identifier) {
    //     let _context_ = this.context;
    //     let _instance_ = this.instance;
    //     let _id_ = id.instance;
    //     bridge.es2panda._ScriptFunctionSetIdent(_context_, _instance_, _id_);
    // }

    setSignature(signature: Signature) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _signature_ = signature.instance;
        bridge.es2panda._ScriptFunctionSetSignature(_context_, _instance_, _signature_);
    }

    addFlag(flags: ScriptFunctionFlags) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _flags_ = flags;
        bridge.es2panda._ScriptFunctionAddFlag(_context_, _instance_, _flags_);
    }

    scriptFunctionAddModifier(flags: ModifierFlags) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _flags_ = flags;
        bridge.es2panda._ScriptFunctionAddModifier(_context_, _instance_, _flags_);
    }

    formalParamsLengthConst(): number {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScriptFunctionFormalParamsLengthConst(_context_, _instance_);
        return _result_;
    }

    setScope(scope: FunctionScope) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _scope_ = scope.instance;
        bridge.es2panda._ScriptFunctionSetScope(_context_, _instance_, _scope_);
    }

    // get annotations() {
    //     throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    // }

    annotationsConst() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    // set annotations() {
    //     throw new Error("Param Type: ArenaVector<ir::AnnotationUsage *>");
    // }
}

export class Annotated_Statement extends Statement {}

export class AnnotationAllowed_Statement extends Statement {
    annotations() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    annotationsConst() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    setAnnotations() {
        throw new Error("Param Type: ArenaVector<ir::AnnotationUsage *>");
    }
}

export class AnnotationDeclaration extends Statement {
    static create(expr: Expression): AnnotationDeclaration {
        let _context_ = global.context;
        let _expr_ = expr.instance;
        let _result_ = bridge.es2panda._CreateAnnotationDeclaration(_context_, _expr_);
        return new AnnotationDeclaration(_result_);
    }

    static update(origin: AnnotationDeclaration, expr: Expression): AnnotationDeclaration {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _expr_ = expr.instance;
        let _result_ = bridge.es2panda._UpdateAnnotationDeclaration(_context_, _origin_, _expr_);
        return new AnnotationDeclaration(_result_);
    }

    static create1() {
        throw new Error("Param Type: ArenaVector<AstNode *>");
    }

    static update1() {
        throw new Error("Param Type: ArenaVector<AstNode *>");
    }

    internalNameConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AnnotationDeclarationInternalNameConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    setInternalName(internalName: string) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _internalName_ = passString(internalName);
        bridge.es2panda._AnnotationDeclarationSetInternalName(_context_, _instance_, _internalName_);
    }

    exprConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AnnotationDeclarationExprConst(_context_, _instance_);
        return new Expression(_result_);
    }

    expr(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AnnotationDeclarationExpr(_context_, _instance_);
        return new Expression(_result_);
    }

    properties() {
        throw new Error("Return Type: ArenaVector<AstNode *>");
    }

    propertiesConst() {
        throw new Error("Return Type: ArenaVector<AstNode *>");
    }

    propertiesPtrConst() {
        throw new Error("Return Type: ArenaVector<AstNode *> *");
    }

    addProperties() {
        throw new Error("Param Type: ArenaVector<AstNode *>");
    }

    setScope(scope: LocalScope) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _scope_ = scope.instance;
        bridge.es2panda._AnnotationDeclarationSetScope(_context_, _instance_, _scope_);
    }

    getBaseNameConst(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AnnotationDeclarationGetBaseNameConst(_context_, _instance_);
        return new Identifier(_result_);
    }
}

export class AnnotationUsageIr extends Statement {
    constructor(peer: KPtr) {
        assertValidPeer(peer, Es2pandaAstNodeType.AST_NODE_TYPE_ANNOTATION_USAGE)
        super(peer)
        this.expr = unpackNonNullableNode(global.generatedEs2panda._AnnotationUsageIrExpr(global.context, this.peer))
        this.properties = unpackNodeArray(global.generatedEs2panda._AnnotationUsageIrPropertiesConst(global.context, this.peer))
    }

    static create(
        annoIdent: AstNode
    ): AnnotationUsageIr {
        return new AnnotationUsageIr(
            global.es2panda._CreateAnnotationUsageIr(
                global.context,
                passNode(annoIdent)
            )
        );
    }

    readonly expr: AstNode
    readonly properties: readonly ClassProperty[]

    // expr(): Expression {
    //     let _context_ = this.context;
    //     let _instance_ = this.instance;
    //     let _result_ = bridge.es2panda._AnnotationUsageIrExpr(_context_, _instance_);
    //     return new Expression(_result_);
    // }

    // properties() {
    //     throw new Error("Return Type: ArenaVector<AstNode *>");
    // }

    propertiesConst() {
        throw new Error("Return Type: ArenaVector<AstNode *>");
    }

    propertiesPtrConst() {
        throw new Error("Return Type: ArenaVector<AstNode *> *");
    }

    addProperty(property: AstNode) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _property_ = property.instance;
        bridge.es2panda._AnnotationUsageIrAddProperty(_context_, _instance_, _property_);
    }

    setProperties() {
        throw new Error("Param Type: ArenaVector<AstNode *>");
    }

    setScope(scope: AnnotationParamScope) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _scope_ = scope.instance;
        bridge.es2panda._AnnotationUsageIrSetScope(_context_, _instance_, _scope_);
    }

    getBaseNameConst(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AnnotationUsageIrGetBaseNameConst(_context_, _instance_);
        return new Identifier(_result_);
    }
}

export class AssertStatement extends Statement {
    static create(test: Expression, second: Expression): AssertStatement {
        let _context_ = global.context;
        let _test_ = test.instance;
        let _second_ = second.instance;
        let _result_ = bridge.es2panda._CreateAssertStatement(_context_, _test_, _second_);
        return new AssertStatement(_result_);
    }

    static update(origin: AssertStatement, test: Expression, second: Expression): AssertStatement {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _test_ = test.instance;
        let _second_ = second.instance;
        let _result_ = bridge.es2panda._UpdateAssertStatement(_context_, _origin_, _test_, _second_);
        return new AssertStatement(_result_);
    }

    testConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AssertStatementTestConst(_context_, _instance_);
        return new Expression(_result_);
    }

    test(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AssertStatementTest(_context_, _instance_);
        return new Expression(_result_);
    }

    secondConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AssertStatementSecondConst(_context_, _instance_);
        return new Expression(_result_);
    }
}

export class BlockStatement extends Statement {
    constructor(peer: KPtr) {
        assertValidPeer(peer, Es2pandaAstNodeType.AST_NODE_TYPE_BLOCK_STATEMENT)
        super(peer)
        this.statements = unpackNodeArray(global.generatedEs2panda._BlockStatementStatements(global.context, this.peer))
    }

    static create(
        statements: readonly AstNode[],
    ): BlockStatement {
        return new BlockStatement(
            global.generatedEs2panda._CreateBlockStatement(
                global.context,
                passNodeArray(statements),
                statements.length
            )
        )
    }

    readonly statements: readonly AstNode[]

    setScope(scope: Scope) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _scope_ = scope.instance;
        bridge.es2panda._BlockStatementSetScope(_context_, _instance_, _scope_);
    }

    setStatements() {
        throw new Error("Param Type: ArenaVector<Statement *>");
    }

    addTrailingBlock(stmt: AstNode, trailingBlock: BlockStatement) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _stmt_ = stmt.instance;
        let _trailingBlock_ = trailingBlock.instance;
        bridge.es2panda._BlockStatementAddTrailingBlock(_context_, _instance_, _stmt_, _trailingBlock_);
    }
}

export class BreakStatement extends Statement {
    static create(): BreakStatement {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateBreakStatement(_context_);
        return new BreakStatement(_result_);
    }

    static update(origin: BreakStatement): BreakStatement {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _result_ = bridge.es2panda._UpdateBreakStatement(_context_, _origin_);
        return new BreakStatement(_result_);
    }

    static create1(ident: Identifier): BreakStatement {
        let _context_ = global.context;
        let _ident_ = ident.instance;
        let _result_ = bridge.es2panda._CreateBreakStatement1(_context_, _ident_);
        return new BreakStatement(_result_);
    }

    static update1(origin: BreakStatement, ident: Identifier): BreakStatement {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _ident_ = ident.instance;
        let _result_ = bridge.es2panda._UpdateBreakStatement1(_context_, _origin_, _ident_);
        return new BreakStatement(_result_);
    }

    identConst(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._BreakStatementIdentConst(_context_, _instance_);
        return new Identifier(_result_);
    }

    ident(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._BreakStatementIdent(_context_, _instance_);
        return new Identifier(_result_);
    }

    targetConst(): AstNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._BreakStatementTargetConst(_context_, _instance_);
        return new AstNode(_result_);
    }

    setTarget(target: AstNode) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _target_ = target.instance;
        bridge.es2panda._BreakStatementSetTarget(_context_, _instance_, _target_);
    }
}

export class ClassDeclaration extends Statement {
        constructor(peer: KPtr) {
            assertValidPeer(peer, Es2pandaAstNodeType.AST_NODE_TYPE_CLASS_DECLARATION)
            super(peer)
            this.definition = unpackNonNullableNode(global.generatedEs2panda._ClassDeclarationDefinition(global.context, this.peer))
        }
    
        static create(
            definition: ClassDefinition,
        ): ClassDeclaration {
            return new ClassDeclaration(
                global.generatedEs2panda._CreateClassDeclaration(
                    global.context,
                    passNode(definition)
                )
            )
        }
    
        readonly definition: ClassDefinition

    // static create(def: ClassDefinition): ClassDeclaration {
    //     let _context_ = global.context;
    //     let _def_ = def.instance;
    //     let _result_ = bridge.es2panda._CreateClassDeclaration(_context_, _def_);
    //     return new ClassDeclaration(_result_);
    // }

    static update(origin: ClassDeclaration, def: ClassDefinition): ClassDeclaration {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _def_ = def.instance;
        let _result_ = bridge.es2panda._UpdateClassDeclaration(_context_, _origin_, _def_);
        return new ClassDeclaration(_result_);
    }

    // definition(): ClassDefinition {
    //     let _context_ = this.context;
    //     let _instance_ = this.instance;
    //     let _result_ = bridge.es2panda._ClassDeclarationDefinition(_context_, _instance_);
    //     return new ClassDefinition(_result_);
    // }

    definitionConst(): ClassDefinition {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDeclarationDefinitionConst(_context_, _instance_);
        return new ClassDefinition(_result_);
    }

    decoratorsConst() {
        throw new Error("Return Type: ArenaVector<Decorator *>");
    }
}

export class ContinueStatement extends Statement {
    static create(): ContinueStatement {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateContinueStatement(_context_);
        return new ContinueStatement(_result_);
    }

    static update(origin: ContinueStatement): ContinueStatement {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _result_ = bridge.es2panda._UpdateContinueStatement(_context_, _origin_);
        return new ContinueStatement(_result_);
    }

    static create1(ident: Identifier): ContinueStatement {
        let _context_ = global.context;
        let _ident_ = ident.instance;
        let _result_ = bridge.es2panda._CreateContinueStatement1(_context_, _ident_);
        return new ContinueStatement(_result_);
    }

    static update1(origin: ContinueStatement, ident: Identifier): ContinueStatement {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _ident_ = ident.instance;
        let _result_ = bridge.es2panda._UpdateContinueStatement1(_context_, _origin_, _ident_);
        return new ContinueStatement(_result_);
    }

    identConst(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ContinueStatementIdentConst(_context_, _instance_);
        return new Identifier(_result_);
    }

    ident(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ContinueStatementIdent(_context_, _instance_);
        return new Identifier(_result_);
    }

    targetConst(): AstNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ContinueStatementTargetConst(_context_, _instance_);
        return new AstNode(_result_);
    }

    setTarget(target: AstNode) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _target_ = target.instance;
        bridge.es2panda._ContinueStatementSetTarget(_context_, _instance_, _target_);
    }
}

export class DebuggerStatement extends Statement {
    static create(): DebuggerStatement {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateDebuggerStatement(_context_);
        return new DebuggerStatement(_result_);
    }

    static update(origin: DebuggerStatement): DebuggerStatement {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _result_ = bridge.es2panda._UpdateDebuggerStatement(_context_, _origin_);
        return new DebuggerStatement(_result_);
    }
}

export class Decorator extends Statement {
    static create(expr: Expression): Decorator {
        let _context_ = global.context;
        let _expr_ = expr.instance;
        let _result_ = bridge.es2panda._CreateDecorator(_context_, _expr_);
        return new Decorator(_result_);
    }

    static update(origin: Decorator, expr: Expression): Decorator {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _expr_ = expr.instance;
        let _result_ = bridge.es2panda._UpdateDecorator(_context_, _origin_, _expr_);
        return new Decorator(_result_);
    }

    exprConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._DecoratorExprConst(_context_, _instance_);
        return new Expression(_result_);
    }
}

export class ETSPackageDeclaration extends Statement {
    static create(name: Expression): ETSPackageDeclaration {
        let _context_ = global.context;
        let _name_ = name.instance;
        let _result_ = bridge.es2panda._CreateETSPackageDeclaration(_context_, _name_);
        return new ETSPackageDeclaration(_result_);
    }

    static update(origin: ETSPackageDeclaration, name: Expression): ETSPackageDeclaration {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _name_ = name.instance;
        let _result_ = bridge.es2panda._UpdateETSPackageDeclaration(_context_, _origin_, _name_);
        return new ETSPackageDeclaration(_result_);
    }
}

export class ETSReExportDeclaration extends Statement {
    static create() {
        throw new Error("Param Type: std::vector<std::string>");
    }

    static update() {
        throw new Error("Param Type: std::vector<std::string>");
    }

    getETSImportDeclarationsConst(): ETSImportDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSReExportDeclarationGetETSImportDeclarationsConst(_context_, _instance_);
        return new ETSImportDeclaration(_result_);
    }

    getETSImportDeclarations(): ETSImportDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSReExportDeclarationGetETSImportDeclarations(_context_, _instance_);
        return new ETSImportDeclaration(_result_);
    }

    getUserPathsConst() {
        throw new Error("Return Type: ArenaVector<util::StringView>");
    }

    getProgramPathConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSReExportDeclarationGetProgramPathConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }
}

export class ETSStructDeclaration extends Statement {
    static create(def: ClassDefinition): ETSStructDeclaration {
        let _context_ = global.context;
        let _def_ = def.instance;
        let _result_ = bridge.es2panda._CreateETSStructDeclaration(_context_, _def_);
        return new ETSStructDeclaration(_result_);
    }

    static update(origin: ETSStructDeclaration, def: ClassDefinition): ETSStructDeclaration {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _def_ = def.instance;
        let _result_ = bridge.es2panda._UpdateETSStructDeclaration(_context_, _origin_, _def_);
        return new ETSStructDeclaration(_result_);
    }
}

export class EmptyStatement extends Statement {
    static create(): EmptyStatement {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateEmptyStatement(_context_);
        return new EmptyStatement(_result_);
    }

    static update(origin: EmptyStatement): EmptyStatement {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _result_ = bridge.es2panda._UpdateEmptyStatement(_context_, _origin_);
        return new EmptyStatement(_result_);
    }
}

export class ExportAllDeclaration extends Statement {
    static create(source: StringLiteral, exported: Identifier): ExportAllDeclaration {
        let _context_ = global.context;
        let _source_ = source.instance;
        let _exported_ = exported.instance;
        let _result_ = bridge.es2panda._CreateExportAllDeclaration(_context_, _source_, _exported_);
        return new ExportAllDeclaration(_result_);
    }

    static update(origin: ExportAllDeclaration, source: StringLiteral, exported: Identifier): ExportAllDeclaration {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _source_ = source.instance;
        let _exported_ = exported.instance;
        let _result_ = bridge.es2panda._UpdateExportAllDeclaration(_context_, _origin_, _source_, _exported_);
        return new ExportAllDeclaration(_result_);
    }

    sourceConst(): StringLiteral {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExportAllDeclarationSourceConst(_context_, _instance_);
        return new StringLiteral(_result_);
    }

    exportedConst(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExportAllDeclarationExportedConst(_context_, _instance_);
        return new Identifier(_result_);
    }
}

export class ExportDefaultDeclaration extends Statement {
    static create(decl: AstNode, exportEquals: boolean): ExportDefaultDeclaration {
        let _context_ = global.context;
        let _decl_ = decl.instance;
        let _exportEquals_ = exportEquals;
        let _result_ = bridge.es2panda._CreateExportDefaultDeclaration(_context_, _decl_, _exportEquals_);
        return new ExportDefaultDeclaration(_result_);
    }

    static update(origin: ExportDefaultDeclaration, decl: AstNode, exportEquals: boolean): ExportDefaultDeclaration {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _decl_ = decl.instance;
        let _exportEquals_ = exportEquals;
        let _result_ = bridge.es2panda._UpdateExportDefaultDeclaration(_context_, _origin_, _decl_, _exportEquals_);
        return new ExportDefaultDeclaration(_result_);
    }

    decl(): AstNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExportDefaultDeclarationDecl(_context_, _instance_);
        return new AstNode(_result_);
    }

    declConst(): AstNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExportDefaultDeclarationDeclConst(_context_, _instance_);
        return new AstNode(_result_);
    }

    isExportEqualsConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExportDefaultDeclarationIsExportEqualsConst(_context_, _instance_);
        return _result_;
    }
}

export class ExportNamedDeclaration extends Statement {
    static create() {
        throw new Error("Param Type: ArenaVector<ExportSpecifier *>");
    }

    static update() {
        throw new Error("Param Type: ArenaVector<ExportSpecifier *>");
    }

    static create1() {
        throw new Error("Param Type: ArenaVector<ExportSpecifier *>");
    }

    static update1() {
        throw new Error("Param Type: ArenaVector<ExportSpecifier *>");
    }

    static create2(decl: AstNode): ExportNamedDeclaration {
        let _context_ = global.context;
        let _decl_ = decl.instance;
        let _result_ = bridge.es2panda._CreateExportNamedDeclaration2(_context_, _decl_);
        return new ExportNamedDeclaration(_result_);
    }

    static update2(origin: ExportNamedDeclaration, decl: AstNode): ExportNamedDeclaration {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _decl_ = decl.instance;
        let _result_ = bridge.es2panda._UpdateExportNamedDeclaration2(_context_, _origin_, _decl_);
        return new ExportNamedDeclaration(_result_);
    }

    declConst(): AstNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExportNamedDeclarationDeclConst(_context_, _instance_);
        return new AstNode(_result_);
    }

    sourceConst(): StringLiteral {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExportNamedDeclarationSourceConst(_context_, _instance_);
        return new StringLiteral(_result_);
    }

    specifiersConst() {
        throw new Error("Return Type: ArenaVector<ExportSpecifier *>");
    }
}

export class ExportSpecifier extends Statement {
    static create(local: Identifier, exported: Identifier): ExportSpecifier {
        let _context_ = global.context;
        let _local_ = local.instance;
        let _exported_ = exported.instance;
        let _result_ = bridge.es2panda._CreateExportSpecifier(_context_, _local_, _exported_);
        return new ExportSpecifier(_result_);
    }

    static update(origin: ExportSpecifier, local: Identifier, exported: Identifier): ExportSpecifier {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _local_ = local.instance;
        let _exported_ = exported.instance;
        let _result_ = bridge.es2panda._UpdateExportSpecifier(_context_, _origin_, _local_, _exported_);
        return new ExportSpecifier(_result_);
    }

    localConst(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExportSpecifierLocalConst(_context_, _instance_);
        return new Identifier(_result_);
    }

    exportedConst(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExportSpecifierExportedConst(_context_, _instance_);
        return new Identifier(_result_);
    }
}

export class ExpressionStatement extends Statement {
    constructor(peer: KPtr) {
        assertValidPeer(peer, Es2pandaAstNodeType.AST_NODE_TYPE_EXPRESSION_STATEMENT)
        super(peer)
        this.expression = unpackNonNullableNode(global.generatedEs2panda._ExpressionStatementGetExpression(global.context, this.peer))
    }
    readonly expression: AstNode;
    static create(
        expression: AstNode,
    ): ExpressionStatement {
        return new ExpressionStatement(
            global.generatedEs2panda._CreateExpressionStatement(
                global.context,
                expression.peer
            )
        )
    }
    // static create(expr: Expression): ExpressionStatement {
    //     let _context_ = global.context;
    //     let _expr_ = expr.instance;
    //     let _result_ = bridge.es2panda._CreateExpressionStatement(_context_, _expr_);
    //     return new ExpressionStatement(_result_);
    // }

    static update(origin: ExpressionStatement, expr: Expression): ExpressionStatement {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _expr_ = expr.instance;
        let _result_ = bridge.es2panda._UpdateExpressionStatement(_context_, _origin_, _expr_);
        return new ExpressionStatement(_result_);
    }

    getExpressionConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExpressionStatementGetExpressionConst(_context_, _instance_);
        return new Expression(_result_);
    }

    getExpression(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExpressionStatementGetExpression(_context_, _instance_);
        return new Expression(_result_);
    }

    setExpression(expr: Expression) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _expr_ = expr.instance;
        bridge.es2panda._ExpressionStatementSetExpression(_context_, _instance_, _expr_);
    }
}

export class IfStatement extends Statement {
    static create(test: Expression, consequent: Statement, alternate: Statement): IfStatement {
        let _context_ = global.context;
        let _test_ = test.instance;
        let _consequent_ = consequent.instance;
        let _alternate_ = alternate.instance;
        let _result_ = bridge.es2panda._CreateIfStatement(_context_, _test_, _consequent_, _alternate_);
        return new IfStatement(_result_);
    }

    static update(origin: IfStatement, test: Expression, consequent: Statement, alternate: Statement): IfStatement {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _test_ = test.instance;
        let _consequent_ = consequent.instance;
        let _alternate_ = alternate.instance;
        let _result_ = bridge.es2panda._UpdateIfStatement(_context_, _origin_, _test_, _consequent_, _alternate_);
        return new IfStatement(_result_);
    }

    testConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IfStatementTestConst(_context_, _instance_);
        return new Expression(_result_);
    }

    test(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IfStatementTest(_context_, _instance_);
        return new Expression(_result_);
    }

    consequentConst(): Statement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IfStatementConsequentConst(_context_, _instance_);
        return new Statement(_result_);
    }

    consequent(): Statement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IfStatementConsequent(_context_, _instance_);
        return new Statement(_result_);
    }

    alternate(): Statement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IfStatementAlternate(_context_, _instance_);
        return new Statement(_result_);
    }

    alternateConst(): Statement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IfStatementAlternateConst(_context_, _instance_);
        return new Statement(_result_);
    }
}

export class ImportDeclaration extends Statement {
    static create() {
        throw new Error("Param Type: ArenaVector<AstNode *>");
    }

    static update() {
        throw new Error("Param Type: ArenaVector<AstNode *>");
    }

    sourceConst(): StringLiteral {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ImportDeclarationSourceConst(_context_, _instance_);
        return new StringLiteral(_result_);
    }

    source(): StringLiteral {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ImportDeclarationSource(_context_, _instance_);
        return new StringLiteral(_result_);
    }

    specifiersConst() {
        throw new Error("Return Type: ArenaVector<AstNode *>");
    }

    specifiers() {
        throw new Error("Return Type: ArenaVector<AstNode *>");
    }

    isTypeKindConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ImportDeclarationIsTypeKindConst(_context_, _instance_);
        return _result_;
    }
}

export class ImportDefaultSpecifier extends Statement {
    static create(local: Identifier): ImportDefaultSpecifier {
        let _context_ = global.context;
        let _local_ = local.instance;
        let _result_ = bridge.es2panda._CreateImportDefaultSpecifier(_context_, _local_);
        return new ImportDefaultSpecifier(_result_);
    }

    static update(origin: ImportDefaultSpecifier, local: Identifier): ImportDefaultSpecifier {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _local_ = local.instance;
        let _result_ = bridge.es2panda._UpdateImportDefaultSpecifier(_context_, _origin_, _local_);
        return new ImportDefaultSpecifier(_result_);
    }

    localConst(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ImportDefaultSpecifierLocalConst(_context_, _instance_);
        return new Identifier(_result_);
    }

    local(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ImportDefaultSpecifierLocal(_context_, _instance_);
        return new Identifier(_result_);
    }
}

export class ImportNamespaceSpecifier extends Statement {
    static create(local: Identifier): ImportNamespaceSpecifier {
        let _context_ = global.context;
        let _local_ = local.instance;
        let _result_ = bridge.es2panda._CreateImportNamespaceSpecifier(_context_, _local_);
        return new ImportNamespaceSpecifier(_result_);
    }

    static update(origin: ImportNamespaceSpecifier, local: Identifier): ImportNamespaceSpecifier {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _local_ = local.instance;
        let _result_ = bridge.es2panda._UpdateImportNamespaceSpecifier(_context_, _origin_, _local_);
        return new ImportNamespaceSpecifier(_result_);
    }

    local(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ImportNamespaceSpecifierLocal(_context_, _instance_);
        return new Identifier(_result_);
    }

    localConst(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ImportNamespaceSpecifierLocalConst(_context_, _instance_);
        return new Identifier(_result_);
    }
}

export class ImportSpecifier extends Statement {
    static create(imported: Identifier, local: Identifier): ImportSpecifier {
        let _context_ = global.context;
        let _imported_ = imported.instance;
        let _local_ = local.instance;
        let _result_ = bridge.es2panda._CreateImportSpecifier(_context_, _imported_, _local_);
        return new ImportSpecifier(_result_);
    }

    static update(origin: ImportSpecifier, imported: Identifier, local: Identifier): ImportSpecifier {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _imported_ = imported.instance;
        let _local_ = local.instance;
        let _result_ = bridge.es2panda._UpdateImportSpecifier(_context_, _origin_, _imported_, _local_);
        return new ImportSpecifier(_result_);
    }

    imported(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ImportSpecifierImported(_context_, _instance_);
        return new Identifier(_result_);
    }

    importedConst(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ImportSpecifierImportedConst(_context_, _instance_);
        return new Identifier(_result_);
    }

    local(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ImportSpecifierLocal(_context_, _instance_);
        return new Identifier(_result_);
    }

    localConst(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ImportSpecifierLocalConst(_context_, _instance_);
        return new Identifier(_result_);
    }
}

export class LabelledStatement extends Statement {
    static create(ident: Identifier, body: Statement): LabelledStatement {
        let _context_ = global.context;
        let _ident_ = ident.instance;
        let _body_ = body.instance;
        let _result_ = bridge.es2panda._CreateLabelledStatement(_context_, _ident_, _body_);
        return new LabelledStatement(_result_);
    }

    static update(origin: LabelledStatement, ident: Identifier, body: Statement): LabelledStatement {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _ident_ = ident.instance;
        let _body_ = body.instance;
        let _result_ = bridge.es2panda._UpdateLabelledStatement(_context_, _origin_, _ident_, _body_);
        return new LabelledStatement(_result_);
    }

    bodyConst(): Statement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._LabelledStatementBodyConst(_context_, _instance_);
        return new Statement(_result_);
    }

    identConst(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._LabelledStatementIdentConst(_context_, _instance_);
        return new Identifier(_result_);
    }

    ident(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._LabelledStatementIdent(_context_, _instance_);
        return new Identifier(_result_);
    }

    getReferencedStatementConst(): AstNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._LabelledStatementGetReferencedStatementConst(_context_, _instance_);
        return new AstNode(_result_);
    }
}

export class LoopStatement extends Statement {
    loopStatementScopeConst(): LoopScope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._LoopStatementScopeConst(_context_, _instance_);
        return new LoopScope(_result_);
    }

    setScope(scope: LoopScope) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _scope_ = scope.instance;
        bridge.es2panda._LoopStatementSetScope(_context_, _instance_, _scope_);
    }
}

export class ReturnStatement extends Statement {
    constructor(peer: KPtr) {
        assertValidPeer(peer, Es2pandaAstNodeType.AST_NODE_TYPE_RETURN_STATEMENT)
        super(peer)
        this.argument = unpackNode(
            global.generatedEs2panda._ReturnStatementArgument(global.context, this.peer)
        )
    }

    static create(
        argument?: AstNode,
    ): ReturnStatement {
        if (argument === undefined) {
            return new ReturnStatement(
                global.generatedEs2panda._CreateReturnStatement(
                    global.context
                )
            )
        }
        return new ReturnStatement(
            global.es2panda._CreateReturnStatement1(
                global.context,
                passNode(argument)
            )
        )
    }

    readonly argument: AstNode | undefined


    // static create(): ReturnStatement {
    //     let _context_ = global.context;
    //     let _result_ = bridge.es2panda._CreateReturnStatement(_context_);
    //     return new ReturnStatement(_result_);
    // }

    static update(origin: ReturnStatement): ReturnStatement {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _result_ = bridge.es2panda._UpdateReturnStatement(_context_, _origin_);
        return new ReturnStatement(_result_);
    }

    static create1(argument: Expression): ReturnStatement {
        let _context_ = global.context;
        let _argument_ = argument.instance;
        let _result_ = bridge.es2panda._CreateReturnStatement1(_context_, _argument_);
        return new ReturnStatement(_result_);
    }

    static update1(origin: ReturnStatement, argument: Expression): ReturnStatement {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _argument_ = argument.instance;
        let _result_ = bridge.es2panda._UpdateReturnStatement1(_context_, _origin_, _argument_);
        return new ReturnStatement(_result_);
    }

    // get argument(): Expression {
    //     let _context_ = this.context;
    //     let _instance_ = this.instance;
    //     let _result_ = bridge.es2panda._ReturnStatementArgument(_context_, _instance_);
    //     return new Expression(_result_);
    // }

    argumentConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ReturnStatementArgumentConst(_context_, _instance_);
        return new Expression(_result_);
    }

    returnType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ReturnStatementReturnType(_context_, _instance_);
        return new Type(_result_);
    }

    returnTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ReturnStatementReturnTypeConst(_context_, _instance_);
        return new Type(_result_);
    }

    setArgument(arg: Expression) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _arg_ = arg.instance;
        bridge.es2panda._ReturnStatementSetArgument(_context_, _instance_, _arg_);
    }
}

export class SwitchCaseStatement extends Statement {
    static create() {
        throw new Error("Param Type: ArenaVector<Statement *>");
    }

    static update() {
        throw new Error("Param Type: ArenaVector<Statement *>");
    }

    test(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SwitchCaseStatementTest(_context_, _instance_);
        return new Expression(_result_);
    }

    testConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SwitchCaseStatementTestConst(_context_, _instance_);
        return new Expression(_result_);
    }

    consequentConst() {
        throw new Error("Return Type: ArenaVector<Statement *>");
    }

    checkAndTestCase(comparedExprType: Type, unboxedDiscType: Type, node: Expression, isDefaultCase: boolean) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _comparedExprType_ = comparedExprType.instance;
        let _unboxedDiscType_ = unboxedDiscType.instance;
        let _node_ = node.instance;
        let _isDefaultCase_ = isDefaultCase;
        bridge.es2panda._SwitchCaseStatementCheckAndTestCase(_context_, _instance_, _comparedExprType_, _unboxedDiscType_, _node_, _isDefaultCase_);
    }
}

export class SwitchStatement extends Statement {
    static create() {
        throw new Error("Param Type: ArenaVector<SwitchCaseStatement *>");
    }

    static update() {
        throw new Error("Param Type: ArenaVector<SwitchCaseStatement *>");
    }

    discriminantConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SwitchStatementDiscriminantConst(_context_, _instance_);
        return new Expression(_result_);
    }

    discriminant(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SwitchStatementDiscriminant(_context_, _instance_);
        return new Expression(_result_);
    }

    casesConst() {
        throw new Error("Return Type: ArenaVector<SwitchCaseStatement *>");
    }

    cases() {
        throw new Error("Return Type: ArenaVector<SwitchCaseStatement *>");
    }

    setScope(scope: LocalScope) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _scope_ = scope.instance;
        bridge.es2panda._SwitchStatementSetScope(_context_, _instance_, _scope_);
    }
}

export class TSEnumMember extends Statement {
    static create(key: Expression, init: Expression): TSEnumMember {
        let _context_ = global.context;
        let _key_ = key.instance;
        let _init_ = init.instance;
        let _result_ = bridge.es2panda._CreateTSEnumMember(_context_, _key_, _init_);
        return new TSEnumMember(_result_);
    }

    static update(origin: TSEnumMember, key: Expression, init: Expression): TSEnumMember {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _key_ = key.instance;
        let _init_ = init.instance;
        let _result_ = bridge.es2panda._UpdateTSEnumMember(_context_, _origin_, _key_, _init_);
        return new TSEnumMember(_result_);
    }

    static create1(key: Expression, init: Expression, isGenerated: boolean): TSEnumMember {
        let _context_ = global.context;
        let _key_ = key.instance;
        let _init_ = init.instance;
        let _isGenerated_ = isGenerated;
        let _result_ = bridge.es2panda._CreateTSEnumMember1(_context_, _key_, _init_, _isGenerated_);
        return new TSEnumMember(_result_);
    }

    static update1(origin: TSEnumMember, key: Expression, init: Expression, isGenerated: boolean): TSEnumMember {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _key_ = key.instance;
        let _init_ = init.instance;
        let _isGenerated_ = isGenerated;
        let _result_ = bridge.es2panda._UpdateTSEnumMember1(_context_, _origin_, _key_, _init_, _isGenerated_);
        return new TSEnumMember(_result_);
    }

    keyConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSEnumMemberKeyConst(_context_, _instance_);
        return new Expression(_result_);
    }

    key(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSEnumMemberKey(_context_, _instance_);
        return new Expression(_result_);
    }

    initConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSEnumMemberInitConst(_context_, _instance_);
        return new Expression(_result_);
    }

    init(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSEnumMemberInit(_context_, _instance_);
        return new Expression(_result_);
    }

    isGeneratedConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSEnumMemberIsGeneratedConst(_context_, _instance_);
        return _result_;
    }

    nameConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSEnumMemberNameConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }
}

export class TSImportEqualsDeclaration extends Statement {
    static create(id: Identifier, moduleReference: Expression, isExport: boolean): TSImportEqualsDeclaration {
        let _context_ = global.context;
        let _id_ = id.instance;
        let _moduleReference_ = moduleReference.instance;
        let _isExport_ = isExport;
        let _result_ = bridge.es2panda._CreateTSImportEqualsDeclaration(_context_, _id_, _moduleReference_, _isExport_);
        return new TSImportEqualsDeclaration(_result_);
    }

    static update(origin: TSImportEqualsDeclaration, id: Identifier, moduleReference: Expression, isExport: boolean): TSImportEqualsDeclaration {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _id_ = id.instance;
        let _moduleReference_ = moduleReference.instance;
        let _isExport_ = isExport;
        let _result_ = bridge.es2panda._UpdateTSImportEqualsDeclaration(_context_, _origin_, _id_, _moduleReference_, _isExport_);
        return new TSImportEqualsDeclaration(_result_);
    }

    idConst(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSImportEqualsDeclarationIdConst(_context_, _instance_);
        return new Identifier(_result_);
    }

    moduleReferenceConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSImportEqualsDeclarationModuleReferenceConst(_context_, _instance_);
        return new Expression(_result_);
    }

    isExportConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSImportEqualsDeclarationIsExportConst(_context_, _instance_);
        return _result_;
    }
}

export class TSModuleBlock extends Statement {
    static create() {
        throw new Error("Param Type: ArenaVector<Statement *>");
    }

    static update() {
        throw new Error("Param Type: ArenaVector<Statement *>");
    }

    setScope(scope: LocalScope) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _scope_ = scope.instance;
        bridge.es2panda._TSModuleBlockSetScope(_context_, _instance_, _scope_);
    }

    statementsConst() {
        throw new Error("Return Type: ArenaVector<Statement *>");
    }
}

export class TSModuleDeclaration extends Statement {
    static create() {
        throw new Error("Param Type: ConstructorFlags");
    }

    static update() {
        throw new Error("Param Type: ConstructorFlags");
    }

    setScope(scope: LocalScope) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _scope_ = scope.instance;
        bridge.es2panda._TSModuleDeclarationSetScope(_context_, _instance_, _scope_);
    }

    nameConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSModuleDeclarationNameConst(_context_, _instance_);
        return new Expression(_result_);
    }

    bodyConst(): Statement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSModuleDeclarationBodyConst(_context_, _instance_);
        return new Statement(_result_);
    }

    globalConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSModuleDeclarationGlobalConst(_context_, _instance_);
        return _result_;
    }

    isExternalOrAmbientConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSModuleDeclarationIsExternalOrAmbientConst(_context_, _instance_);
        return _result_;
    }
}

export class ThrowStatement extends Statement {
    static create(argument: Expression): ThrowStatement {
        let _context_ = global.context;
        let _argument_ = argument.instance;
        let _result_ = bridge.es2panda._CreateThrowStatement(_context_, _argument_);
        return new ThrowStatement(_result_);
    }

    static update(origin: ThrowStatement, argument: Expression): ThrowStatement {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _argument_ = argument.instance;
        let _result_ = bridge.es2panda._UpdateThrowStatement(_context_, _origin_, _argument_);
        return new ThrowStatement(_result_);
    }

    argumentConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ThrowStatementArgumentConst(_context_, _instance_);
        return new Expression(_result_);
    }
}

export class TryStatement extends Statement {
    static create() {
        throw new Error("Param Type: ArenaVector<CatchClause *>");
    }

    static update() {
        throw new Error("Param Type: ArenaVector<CatchClause *>");
    }

    finallyBlockConst(): BlockStatement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TryStatementFinallyBlockConst(_context_, _instance_);
        return new BlockStatement(_result_);
    }

    blockConst(): BlockStatement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TryStatementBlockConst(_context_, _instance_);
        return new BlockStatement(_result_);
    }

    addFinalizerInsertion() {
        throw new Error("Return Type: std::pair<compiler::LabelPair, Statement *>");
    }

    hasFinalizerConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TryStatementHasFinalizerConst(_context_, _instance_);
        return _result_;
    }

    hasDefaultCatchClauseConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TryStatementHasDefaultCatchClauseConst(_context_, _instance_);
        return _result_;
    }

    catchClausesConst() {
        throw new Error("Return Type: ArenaVector<CatchClause *>");
    }

    finallyCanCompleteNormallyConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TryStatementFinallyCanCompleteNormallyConst(_context_, _instance_);
        return _result_;
    }

    setFinallyCanCompleteNormally(finallyCanCompleteNormally: boolean) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _finallyCanCompleteNormally_ = finallyCanCompleteNormally;
        bridge.es2panda._TryStatementSetFinallyCanCompleteNormally(_context_, _instance_, _finallyCanCompleteNormally_);
    }
}

export class Typed_Statement extends Statement {
    tsTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypedTsTypeConst(_context_, _instance_);
        return new Type(_result_);
    }

    tsType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypedTsType(_context_, _instance_);
        return new Type(_result_);
    }

    setTsType(tsType: Type): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _tsType_ = tsType.instance;
        let _result_ = bridge.es2panda._TypedSetTsType(_context_, _instance_, _tsType_);
        return new Type(_result_);
    }
}

export class TypedAstNode extends Typed_AstNode {}

export class AnnotatedStatement extends Annotated_Statement {}

export class TSPropertySignature extends AnnotatedAstNode {
    static create(key: Expression, typeAnnotation: TypeNode, computed: boolean, optional: boolean, readonly: boolean): TSPropertySignature {
        let _context_ = global.context;
        let _key_ = key.instance;
        let _typeAnnotation_ = typeAnnotation.instance;
        let _computed_ = computed;
        let _optional_ = optional;
        let _readonly_ = readonly;
        let _result_ = bridge.es2panda._CreateTSPropertySignature(_context_, _key_, _typeAnnotation_, _computed_, _optional_, _readonly_);
        return new TSPropertySignature(_result_);
    }

    static update(origin: TSPropertySignature, key: Expression, typeAnnotation: TypeNode, computed: boolean, optional: boolean, readonly: boolean): TSPropertySignature {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _key_ = key.instance;
        let _typeAnnotation_ = typeAnnotation.instance;
        let _computed_ = computed;
        let _optional_ = optional;
        let _readonly_ = readonly;
        let _result_ = bridge.es2panda._UpdateTSPropertySignature(_context_, _origin_, _key_, _typeAnnotation_, _computed_, _optional_, _readonly_);
        return new TSPropertySignature(_result_);
    }

    keyConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSPropertySignatureKeyConst(_context_, _instance_);
        return new Expression(_result_);
    }

    key(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSPropertySignatureKey(_context_, _instance_);
        return new Expression(_result_);
    }

    computedConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSPropertySignatureComputedConst(_context_, _instance_);
        return _result_;
    }

    optionalConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSPropertySignatureOptionalConst(_context_, _instance_);
        return _result_;
    }

    readonlyConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSPropertySignatureReadonlyConst(_context_, _instance_);
        return _result_;
    }

    typeAnnotationConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSPropertySignatureTypeAnnotationConst(_context_, _instance_);
        return new TypeNode(_result_);
    }

    setTsTypeAnnotation(typeAnnotation: TypeNode) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _typeAnnotation_ = typeAnnotation.instance;
        bridge.es2panda._TSPropertySignatureSetTsTypeAnnotation(_context_, _instance_, _typeAnnotation_);
    }
}

export class FunctionDeclaration extends AnnotationAllowed_Statement {
    constructor(peer: KPtr) {
        assertValidPeer(peer, Es2pandaAstNodeType.AST_NODE_TYPE_FUNCTION_DECLARATION)
        super(peer)
        this.scriptFunction = unpackNonNullableNode(global.generatedEs2panda._FunctionDeclarationFunction(global.context, this.peer))
        this.parameters = unpackNodeArray(global.generatedEs2panda._ScriptFunctionParams(global.context, this.scriptFunction.peer))
        this.name = unpackNode(global.generatedEs2panda._ScriptFunctionId(global.context, this.scriptFunction.peer))
        this.body = unpackNode(global.generatedEs2panda._ScriptFunctionBody(global.context, this.scriptFunction.peer))
        this.typeParamsDecl = unpackNode(global.generatedEs2panda._ScriptFunctionTypeParams(global.context, this.scriptFunction.peer))
        this.returnType = unpackNode(global.generatedEs2panda._ScriptFunctionReturnTypeAnnotation(global.context, this.scriptFunction.peer))
        this.isAnon = global.generatedEs2panda._FunctionDeclarationIsAnonymousConst(global.context, this.peer)
    }

    static create(
        scriptFunction: ScriptFunction,
        isAnon: boolean
    ): FunctionDeclaration {
        const res = new FunctionDeclaration(
            global.es2panda._CreateFunctionDeclaration(
                global.context,
                scriptFunction.peer,
                // TODO: support annotations
                arrayOfNullptr,
                0,
                isAnon
            )
        )
        // TODO: maybe wrong
        res.modifiers = scriptFunction.modifiers
        return res
    }

    readonly scriptFunction: ScriptFunction
    readonly parameters: readonly AstNode[]
    readonly name?: Identifier
    readonly body?: BlockStatement
    readonly typeParamsDecl?: TSTypeParameterDeclaration
    readonly returnType?: AstNode
    readonly isAnon: boolean

    static create1(func: ScriptFunction, isAnonymous: boolean): FunctionDeclaration {
        let _context_ = global.context;
        let _func_ = func.instance;
        let _isAnonymous_ = isAnonymous;
        let _result_ = bridge.es2panda._CreateFunctionDeclaration1(_context_, _func_, _isAnonymous_);
        return new FunctionDeclaration(_result_);
    }

    static update1(origin: FunctionDeclaration, func: ScriptFunction, isAnonymous: boolean): FunctionDeclaration {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _func_ = func.instance;
        let _isAnonymous_ = isAnonymous;
        let _result_ = bridge.es2panda._UpdateFunctionDeclaration1(_context_, _origin_, _func_, _isAnonymous_);
        return new FunctionDeclaration(_result_);
    }

    function(): ScriptFunction {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._FunctionDeclarationFunction(_context_, _instance_);
        return new ScriptFunction(_result_);
    }

    isAnonymousConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._FunctionDeclarationIsAnonymousConst(_context_, _instance_);
        return _result_;
    }

    functionConst(): ScriptFunction {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._FunctionDeclarationFunctionConst(_context_, _instance_);
        return new ScriptFunction(_result_);
    }

    annotations() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    annotationsConst() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    setAnnotations() {
        throw new Error("Param Type: ArenaVector<ir::AnnotationUsage *>");
    }
}

export class VariableDeclaration extends AnnotationAllowed_Statement {
    constructor(peer: KPtr) {
        assertValidPeer(peer, Es2pandaAstNodeType.AST_NODE_TYPE_VARIABLE_DECLARATION)
        super(peer)
        this.declarationKind = global.generatedEs2panda._VariableDeclarationKindConst(global.context, this.peer)
        this.declarators = unpackNodeArray(global.generatedEs2panda._VariableDeclarationDeclaratorsConst(global.context, this.peer))
    }

    static create(
        modifiers: KInt,
        kind: Es2pandaVariableDeclarationKind,
        declarators: readonly VariableDeclarator[]
    ): VariableDeclaration {
        const peer = global.generatedEs2panda._CreateVariableDeclaration(
            global.context,
            kind,
            passNodeArray(declarators),
            declarators.length
        )
        global.generatedEs2panda._AstNodeClearModifier(global.context, peer, allFlags)
        global.generatedEs2panda._AstNodeAddModifier(global.context, peer, modifiers)
        return new VariableDeclaration(peer)
    }

    readonly declarationKind: Es2pandaVariableDeclarationKind
    readonly declarators: readonly VariableDeclarator[]
}

export class AnnotationAllowed_BlockStatement extends BlockStatement {
    annotations() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    annotationsConst() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    setAnnotations() {
        throw new Error("Param Type: ArenaVector<ir::AnnotationUsage *>");
    }
}

export class ETSImportDeclaration extends ImportDeclaration {
    static createETSImportDeclaration() {
        throw new Error("Param Type: ArenaVector<AstNode *>");
    }

    static updateETSImportDeclaration() {
        throw new Error("Param Type: ArenaVector<AstNode *>");
    }

    hasDeclConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSImportDeclarationHasDeclConst(_context_, _instance_);
        return _result_;
    }

    isPureDynamicConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSImportDeclarationIsPureDynamicConst(_context_, _instance_);
        return _result_;
    }

    assemblerName(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSImportDeclarationAssemblerName(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    assemblerNameConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSImportDeclarationAssemblerNameConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    sourceConst(): StringLiteral {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSImportDeclarationSourceConst(_context_, _instance_);
        return new StringLiteral(_result_);
    }

    resolvedSource(): StringLiteral {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSImportDeclarationResolvedSource(_context_, _instance_);
        return new StringLiteral(_result_);
    }

    resolvedSourceConst(): StringLiteral {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSImportDeclarationResolvedSourceConst(_context_, _instance_);
        return new StringLiteral(_result_);
    }
}

export class DoWhileStatement extends LoopStatement {
    static create(body: Statement, test: Expression): DoWhileStatement {
        let _context_ = global.context;
        let _body_ = body.instance;
        let _test_ = test.instance;
        let _result_ = bridge.es2panda._CreateDoWhileStatement(_context_, _body_, _test_);
        return new DoWhileStatement(_result_);
    }

    static update(origin: DoWhileStatement, body: Statement, test: Expression): DoWhileStatement {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _body_ = body.instance;
        let _test_ = test.instance;
        let _result_ = bridge.es2panda._UpdateDoWhileStatement(_context_, _origin_, _body_, _test_);
        return new DoWhileStatement(_result_);
    }

    bodyConst(): Statement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._DoWhileStatementBodyConst(_context_, _instance_);
        return new Statement(_result_);
    }

    body(): Statement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._DoWhileStatementBody(_context_, _instance_);
        return new Statement(_result_);
    }

    testConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._DoWhileStatementTestConst(_context_, _instance_);
        return new Expression(_result_);
    }

    test(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._DoWhileStatementTest(_context_, _instance_);
        return new Expression(_result_);
    }
}

export class ForInStatement extends LoopStatement {
    static create(left: AstNode, right: Expression, body: Statement): ForInStatement {
        let _context_ = global.context;
        let _left_ = left.instance;
        let _right_ = right.instance;
        let _body_ = body.instance;
        let _result_ = bridge.es2panda._CreateForInStatement(_context_, _left_, _right_, _body_);
        return new ForInStatement(_result_);
    }

    static update(origin: ForInStatement, left: AstNode, right: Expression, body: Statement): ForInStatement {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _left_ = left.instance;
        let _right_ = right.instance;
        let _body_ = body.instance;
        let _result_ = bridge.es2panda._UpdateForInStatement(_context_, _origin_, _left_, _right_, _body_);
        return new ForInStatement(_result_);
    }

    left(): AstNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ForInStatementLeft(_context_, _instance_);
        return new AstNode(_result_);
    }

    leftConst(): AstNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ForInStatementLeftConst(_context_, _instance_);
        return new AstNode(_result_);
    }

    right(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ForInStatementRight(_context_, _instance_);
        return new Expression(_result_);
    }

    rightConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ForInStatementRightConst(_context_, _instance_);
        return new Expression(_result_);
    }

    body(): Statement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ForInStatementBody(_context_, _instance_);
        return new Statement(_result_);
    }

    bodyConst(): Statement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ForInStatementBodyConst(_context_, _instance_);
        return new Statement(_result_);
    }
}

export class ForOfStatement extends LoopStatement {
    static create(left: AstNode, right: Expression, body: Statement, isAwait: boolean): ForOfStatement {
        let _context_ = global.context;
        let _left_ = left.instance;
        let _right_ = right.instance;
        let _body_ = body.instance;
        let _isAwait_ = isAwait;
        let _result_ = bridge.es2panda._CreateForOfStatement(_context_, _left_, _right_, _body_, _isAwait_);
        return new ForOfStatement(_result_);
    }

    static update(origin: ForOfStatement, left: AstNode, right: Expression, body: Statement, isAwait: boolean): ForOfStatement {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _left_ = left.instance;
        let _right_ = right.instance;
        let _body_ = body.instance;
        let _isAwait_ = isAwait;
        let _result_ = bridge.es2panda._UpdateForOfStatement(_context_, _origin_, _left_, _right_, _body_, _isAwait_);
        return new ForOfStatement(_result_);
    }

    left(): AstNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ForOfStatementLeft(_context_, _instance_);
        return new AstNode(_result_);
    }

    leftConst(): AstNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ForOfStatementLeftConst(_context_, _instance_);
        return new AstNode(_result_);
    }

    right(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ForOfStatementRight(_context_, _instance_);
        return new Expression(_result_);
    }

    rightConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ForOfStatementRightConst(_context_, _instance_);
        return new Expression(_result_);
    }

    body(): Statement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ForOfStatementBody(_context_, _instance_);
        return new Statement(_result_);
    }

    bodyConst(): Statement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ForOfStatementBodyConst(_context_, _instance_);
        return new Statement(_result_);
    }

    isAwaitConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ForOfStatementIsAwaitConst(_context_, _instance_);
        return _result_;
    }
}

export class ForUpdateStatement extends LoopStatement {
    static create(init: AstNode, test: Expression, update: Expression, body: Statement): ForUpdateStatement {
        let _context_ = global.context;
        let _init_ = init.instance;
        let _test_ = test.instance;
        let _update_ = update.instance;
        let _body_ = body.instance;
        let _result_ = bridge.es2panda._CreateForUpdateStatement(_context_, _init_, _test_, _update_, _body_);
        return new ForUpdateStatement(_result_);
    }

    static update(origin: ForUpdateStatement, init: AstNode, test: Expression, update: Expression, body: Statement): ForUpdateStatement {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _init_ = init.instance;
        let _test_ = test.instance;
        let _update_ = update.instance;
        let _body_ = body.instance;
        let _result_ = bridge.es2panda._UpdateForUpdateStatement(_context_, _origin_, _init_, _test_, _update_, _body_);
        return new ForUpdateStatement(_result_);
    }

    init(): AstNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ForUpdateStatementInit(_context_, _instance_);
        return new AstNode(_result_);
    }

    initConst(): AstNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ForUpdateStatementInitConst(_context_, _instance_);
        return new AstNode(_result_);
    }

    test(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ForUpdateStatementTest(_context_, _instance_);
        return new Expression(_result_);
    }

    testConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ForUpdateStatementTestConst(_context_, _instance_);
        return new Expression(_result_);
    }

    update(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ForUpdateStatementUpdate(_context_, _instance_);
        return new Expression(_result_);
    }

    updateConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ForUpdateStatementUpdateConst(_context_, _instance_);
        return new Expression(_result_);
    }

    body(): Statement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ForUpdateStatementBody(_context_, _instance_);
        return new Statement(_result_);
    }

    bodyConst(): Statement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ForUpdateStatementBodyConst(_context_, _instance_);
        return new Statement(_result_);
    }
}

export class WhileStatement extends LoopStatement {
    static create(test: Expression, body: Statement): WhileStatement {
        let _context_ = global.context;
        let _test_ = test.instance;
        let _body_ = body.instance;
        let _result_ = bridge.es2panda._CreateWhileStatement(_context_, _test_, _body_);
        return new WhileStatement(_result_);
    }

    static update(origin: WhileStatement, test: Expression, body: Statement): WhileStatement {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _test_ = test.instance;
        let _body_ = body.instance;
        let _result_ = bridge.es2panda._UpdateWhileStatement(_context_, _origin_, _test_, _body_);
        return new WhileStatement(_result_);
    }

    testConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._WhileStatementTestConst(_context_, _instance_);
        return new Expression(_result_);
    }

    test(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._WhileStatementTest(_context_, _instance_);
        return new Expression(_result_);
    }

    bodyConst(): Statement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._WhileStatementBodyConst(_context_, _instance_);
        return new Statement(_result_);
    }

    body(): Statement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._WhileStatementBody(_context_, _instance_);
        return new Statement(_result_);
    }
}

export class TypedStatement extends Typed_Statement {}

export class AnnotationAllowed_TypedAstNode extends TypedAstNode {
    annotations() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    annotationsConst() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    setAnnotations() {
        throw new Error("Param Type: ArenaVector<ir::AnnotationUsage *>");
    }
}

export class Expression extends TypedAstNode {
    isGroupedConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExpressionIsGroupedConst(_context_, _instance_);
        return _result_;
    }

    setGrouped() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._ExpressionSetGrouped(_context_, _instance_);
    }

    asLiteralConst(): Literal {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExpressionAsLiteralConst(_context_, _instance_);
        return new Literal(_result_);
    }

    asLiteral(): Literal {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExpressionAsLiteral(_context_, _instance_);
        return new Literal(_result_);
    }

    isLiteralConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExpressionIsLiteralConst(_context_, _instance_);
        return _result_;
    }

    isTypeNodeConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExpressionIsTypeNodeConst(_context_, _instance_);
        return _result_;
    }

    isAnnotatedExpressionConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExpressionIsAnnotatedExpressionConst(_context_, _instance_);
        return _result_;
    }

    asTypeNode(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExpressionAsTypeNode(_context_, _instance_);
        return new TypeNode(_result_);
    }

    asTypeNodeConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExpressionAsTypeNodeConst(_context_, _instance_);
        return new TypeNode(_result_);
    }

    asAnnotatedExpression(): AnnotatedExpression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExpressionAsAnnotatedExpression(_context_, _instance_);
        return new AnnotatedExpression(_result_);
    }

    asAnnotatedExpressionConst(): AnnotatedExpression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExpressionAsAnnotatedExpressionConst(_context_, _instance_);
        return new AnnotatedExpression(_result_);
    }

    isBrokenExpressionConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExpressionIsBrokenExpressionConst(_context_, _instance_);
        return _result_;
    }

    toStringConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExpressionToStringConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    tsTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExpressionTsTypeConst(_context_, _instance_);
        return new Type(_result_);
    }

    tsType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExpressionTsType(_context_, _instance_);
        return new Type(_result_);
    }

    setTsType(tsType: Type): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _tsType_ = tsType.instance;
        let _result_ = bridge.es2panda._ExpressionSetTsType(_context_, _instance_, _tsType_);
        return new Type(_result_);
    }
}

export class TSIndexSignature extends TypedAstNode {
    static create(param: Expression, typeAnnotation: TypeNode, readonly: boolean): TSIndexSignature {
        let _context_ = global.context;
        let _param_ = param.instance;
        let _typeAnnotation_ = typeAnnotation.instance;
        let _readonly_ = readonly;
        let _result_ = bridge.es2panda._CreateTSIndexSignature(_context_, _param_, _typeAnnotation_, _readonly_);
        return new TSIndexSignature(_result_);
    }

    static update(origin: TSIndexSignature, param: Expression, typeAnnotation: TypeNode, readonly: boolean): TSIndexSignature {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _param_ = param.instance;
        let _typeAnnotation_ = typeAnnotation.instance;
        let _readonly_ = readonly;
        let _result_ = bridge.es2panda._UpdateTSIndexSignature(_context_, _origin_, _param_, _typeAnnotation_, _readonly_);
        return new TSIndexSignature(_result_);
    }

    paramConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSIndexSignatureParamConst(_context_, _instance_);
        return new Expression(_result_);
    }

    typeAnnotationConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSIndexSignatureTypeAnnotationConst(_context_, _instance_);
        return new TypeNode(_result_);
    }

    readonlyConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSIndexSignatureReadonlyConst(_context_, _instance_);
        return _result_;
    }

    kindConst(): TSIndexSignatureKind {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSIndexSignatureKindConst(_context_, _instance_);
        return _result_;
    }

    tsTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSIndexSignatureTsTypeConst(_context_, _instance_);
        return new Type(_result_);
    }

    tsType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSIndexSignatureTsType(_context_, _instance_);
        return new Type(_result_);
    }

    setTsType(tsType: Type): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _tsType_ = tsType.instance;
        let _result_ = bridge.es2panda._TSIndexSignatureSetTsType(_context_, _instance_, _tsType_);
        return new Type(_result_);
    }
}

export class TSSignatureDeclaration extends TypedAstNode {
    static create() {
        throw new Error("Param Type: FunctionSignature");
    }

    static update() {
        throw new Error("Param Type: FunctionSignature");
    }

    setScope(scope: Scope) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _scope_ = scope.instance;
        bridge.es2panda._TSSignatureDeclarationSetScope(_context_, _instance_, _scope_);
    }

    typeParamsConst(): TSTypeParameterDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSSignatureDeclarationTypeParamsConst(_context_, _instance_);
        return new TSTypeParameterDeclaration(_result_);
    }

    typeParams(): TSTypeParameterDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSSignatureDeclarationTypeParams(_context_, _instance_);
        return new TSTypeParameterDeclaration(_result_);
    }

    paramsConst() {
        throw new Error("Return Type: ArenaVector<ir::Expression *>");
    }

    returnTypeAnnotationConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSSignatureDeclarationReturnTypeAnnotationConst(_context_, _instance_);
        return new TypeNode(_result_);
    }

    returnTypeAnnotation(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSSignatureDeclarationReturnTypeAnnotation(_context_, _instance_);
        return new TypeNode(_result_);
    }

    kindConst(): TSSignatureDeclarationKind {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSSignatureDeclarationKindConst(_context_, _instance_);
        return _result_;
    }

    tsTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSSignatureDeclarationTsTypeConst(_context_, _instance_);
        return new Type(_result_);
    }

    tsType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSSignatureDeclarationTsType(_context_, _instance_);
        return new Type(_result_);
    }

    setTsType(tsType: Type): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _tsType_ = tsType.instance;
        let _result_ = bridge.es2panda._TSSignatureDeclarationSetTsType(_context_, _instance_, _tsType_);
        return new Type(_result_);
    }
}

export function isETSNullType(node: AstNode): node is ETSNullType {
   return node instanceof ETSNullType
}

export class AnnotationUsage extends Statement {
    constructor(pointer: KNativePointer) {
       assertValidPeer(pointer, 2)
       super(pointer)
       console.warn("Warning: stub node AnnotationUsage")
   }
   static createAnnotationUsage(expr: Expression): AnnotationUsage {
       return new AnnotationUsage(global.generatedEs2panda._CreateAnnotationUsageIr(global.context, passNode(expr)))
   }
   static updateAnnotationUsage(original: AnnotationUsage, expr: Expression): AnnotationUsage {
       return new AnnotationUsage(global.generatedEs2panda._UpdateAnnotationUsageIr(global.context, passNode(original), passNode(expr)))
   }
   static create1AnnotationUsage(expr: Expression, properties: readonly AstNode[], propertiesLen: number): AnnotationUsage {
       return new AnnotationUsage(global.generatedEs2panda._CreateAnnotationUsageIr1(global.context, passNode(expr), passNodeArray(properties), propertiesLen))
   }
   static update1AnnotationUsage(original: AnnotationUsage, expr: Expression, properties: readonly AstNode[], propertiesLen: number): AnnotationUsage {
       return new AnnotationUsage(global.generatedEs2panda._UpdateAnnotationUsageIr1(global.context, passNode(original), passNode(expr), passNodeArray(properties), propertiesLen))
   }
   get expr(): Expression {
       return unpackNonNullableNode(global.generatedEs2panda._AnnotationUsageIrExpr(global.context, this.peer))
   }
   get properties(): readonly AstNode[] {
       return unpackNodeArray(global.generatedEs2panda._AnnotationUsageIrProperties(global.context, this.peer))
   }
   get propertiesConst(): readonly AstNode[] {
       return unpackNodeArray(global.generatedEs2panda._AnnotationUsageIrPropertiesConst(global.context, this.peer))
   }
   get propertiesPtrConst(): readonly AstNode[] {
       return unpackNodeArray(global.generatedEs2panda._AnnotationUsageIrPropertiesPtrConst(global.context, this.peer))
   }
}

export class TSTypeAliasDeclaration extends AnnotatedStatement {
    static create(id: Identifier, typeParams: TSTypeParameterDeclaration, typeAnnotation: TypeNode): TSTypeAliasDeclaration {
        let _context_ = global.context;
        let _id_ = id.instance;
        let _typeParams_ = typeParams.instance;
        let _typeAnnotation_ = typeAnnotation.instance;
        let _result_ = bridge.es2panda._CreateTSTypeAliasDeclaration(_context_, _id_, _typeParams_, _typeAnnotation_);
        return new TSTypeAliasDeclaration(_result_);
    }

    static update(origin: TSTypeAliasDeclaration, id: Identifier, typeParams: TSTypeParameterDeclaration, typeAnnotation: TypeNode): TSTypeAliasDeclaration {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _id_ = id.instance;
        let _typeParams_ = typeParams.instance;
        let _typeAnnotation_ = typeAnnotation.instance;
        let _result_ = bridge.es2panda._UpdateTSTypeAliasDeclaration(_context_, _origin_, _id_, _typeParams_, _typeAnnotation_);
        return new TSTypeAliasDeclaration(_result_);
    }

    static create1(id: Identifier): TSTypeAliasDeclaration {
        let _context_ = global.context;
        let _id_ = id.instance;
        let _result_ = bridge.es2panda._CreateTSTypeAliasDeclaration1(_context_, _id_);
        return new TSTypeAliasDeclaration(_result_);
    }

    static update1(origin: TSTypeAliasDeclaration, id: Identifier): TSTypeAliasDeclaration {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _id_ = id.instance;
        let _result_ = bridge.es2panda._UpdateTSTypeAliasDeclaration1(_context_, _origin_, _id_);
        return new TSTypeAliasDeclaration(_result_);
    }

    id(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSTypeAliasDeclarationId(_context_, _instance_);
        return new Identifier(_result_);
    }

    idConst(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSTypeAliasDeclarationIdConst(_context_, _instance_);
        return new Identifier(_result_);
    }

    typeParamsConst(): TSTypeParameterDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSTypeAliasDeclarationTypeParamsConst(_context_, _instance_);
        return new TSTypeParameterDeclaration(_result_);
    }

    decoratorsConst() {
        throw new Error("Return Type: ArenaVector<Decorator *>");
    }

    setTypeParameters(typeParams: TSTypeParameterDeclaration) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _typeParams_ = typeParams.instance;
        bridge.es2panda._TSTypeAliasDeclarationSetTypeParameters(_context_, _instance_, _typeParams_);
    }

    setTypeParameterTypes() {
        throw new Error("Param Type: ArenaVector<checker::Type *>");
    }

    typeParameterTypesConst() {
        throw new Error("Return Type: ArenaVector<checker::Type *>");
    }

    annotations() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    annotationsConst() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    setAnnotations() {
        throw new Error("Param Type: ArenaVector<ir::AnnotationUsage *>");
    }

    typeAnnotationConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSTypeAliasDeclarationTypeAnnotationConst(_context_, _instance_);
        return new TypeNode(_result_);
    }

    setTsTypeAnnotation(typeAnnotation: TypeNode) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _typeAnnotation_ = typeAnnotation.instance;
        bridge.es2panda._TSTypeAliasDeclarationSetTsTypeAnnotation(_context_, _instance_, _typeAnnotation_);
    }
}

export class ETSModule extends AnnotationAllowed_BlockStatement {
    static createETSModule() {
        throw new Error("Param Type: ArenaVector<Statement *>");
    }

    static updateETSModule() {
        throw new Error("Param Type: ArenaVector<Statement *>");
    }

    ident(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSModuleIdent(_context_, _instance_);
        return new Identifier(_result_);
    }

    identConst(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSModuleIdentConst(_context_, _instance_);
        return new Identifier(_result_);
    }

    isETSScriptConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSModuleIsETSScriptConst(_context_, _instance_);
        return _result_;
    }

    isNamespaceConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSModuleIsNamespaceConst(_context_, _instance_);
        return _result_;
    }

    isNamespaceChainLastNodeConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSModuleIsNamespaceChainLastNodeConst(_context_, _instance_);
        return _result_;
    }

    setNamespaceChainLastNode() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._ETSModuleSetNamespaceChainLastNode(_context_, _instance_);
    }

    annotations() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    annotationsConst() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    setAnnotations() {
        throw new Error("Param Type: ArenaVector<ir::AnnotationUsage *>");
    }
}

export class ClassDefinition extends AnnotationAllowed_TypedAstNode {
    constructor(peer: KPtr) {
        assertValidPeer(peer, Es2pandaAstNodeType.AST_NODE_TYPE_CLASS_DEFINITION)
        super(peer)
        this.name = unpackNonNullableNode(global.generatedEs2panda._ClassDefinitionIdent(global.context, this.peer))
        this.members = unpackNodeArray(global.generatedEs2panda._ClassDefinitionBody(global.context, this.peer))
        this.typeParamsDecl = unpackNode(global.generatedEs2panda._ClassDefinitionTypeParamsConst(global.context, this.peer))
        this.superClass = unpackNode(global.generatedEs2panda._ClassDefinitionSuper(global.context, this.peer))
        this.modifiers = global.generatedEs2panda._ClassDefinitionModifiersConst(global.context, this.peer)
    }

    static create(
        name: Identifier | undefined,
        members: readonly AstNode[],
        modifiers: KInt,
        classFlags: KInt,
        typeParamsDecl: TSTypeParameterDeclaration | undefined,
        superClass?: AstNode,
    ): ClassDefinition {
        const peer = global.es2panda._CreateClassDefinition1(
            global.context,
            passNode(name),
            passNodeArray(members),
            members.length,
            classFlags,
            modifiers
        )
        global.generatedEs2panda._ClassDefinitionSetTypeParams(global.context, peer, passNode(typeParamsDecl))
        global.generatedEs2panda._ClassDefinitionSetSuper(global.context, peer, passNode(superClass))
        return new ClassDefinition(
            peer
        )
    }

    readonly name: Identifier
    readonly members: readonly AstNode[]
    readonly typeParamsDecl?: TSTypeParameterDeclaration
    readonly superClass?: AstNode

    setScope(scope: LocalScope) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _scope_ = scope.instance;
        bridge.es2panda._ClassDefinitionSetScope(_context_, _instance_, _scope_);
    }

    identConst(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionIdentConst(_context_, _instance_);
        return new Identifier(_result_);
    }

    ident(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionIdent(_context_, _instance_);
        return new Identifier(_result_);
    }

    setIdent(ident: Identifier) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _ident_ = ident.instance;
        bridge.es2panda._ClassDefinitionSetIdent(_context_, _instance_, _ident_);
    }

    internalNameConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionInternalNameConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    setInternalName(internalName: string) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _internalName_ = passString(internalName);
        bridge.es2panda._ClassDefinitionSetInternalName(_context_, _instance_, _internalName_);
    }

    super(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionSuper(_context_, _instance_);
        return new Expression(_result_);
    }

    superConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionSuperConst(_context_, _instance_);
        return new Expression(_result_);
    }

    setSuper(superClass: Expression) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _superClass_ = superClass.instance;
        bridge.es2panda._ClassDefinitionSetSuper(_context_, _instance_, _superClass_);
    }

    isGlobalConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionIsGlobalConst(_context_, _instance_);
        return _result_;
    }

    isLocalConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionIsLocalConst(_context_, _instance_);
        return _result_;
    }

    isExternConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionIsExternConst(_context_, _instance_);
        return _result_;
    }

    isFromExternalConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionIsFromExternalConst(_context_, _instance_);
        return _result_;
    }

    isInnerConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionIsInnerConst(_context_, _instance_);
        return _result_;
    }

    isGlobalInitializedConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionIsGlobalInitializedConst(_context_, _instance_);
        return _result_;
    }

    isClassDefinitionCheckedConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionIsClassDefinitionCheckedConst(_context_, _instance_);
        return _result_;
    }

    isAnonymousConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionIsAnonymousConst(_context_, _instance_);
        return _result_;
    }

    isNamespaceTransformedConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionIsNamespaceTransformedConst(_context_, _instance_);
        return _result_;
    }

    isModuleConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionIsModuleConst(_context_, _instance_);
        return _result_;
    }

    setGlobalInitialized() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._ClassDefinitionSetGlobalInitialized(_context_, _instance_);
    }

    setInnerModifier() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._ClassDefinitionSetInnerModifier(_context_, _instance_);
    }

    setClassDefinitionChecked() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._ClassDefinitionSetClassDefinitionChecked(_context_, _instance_);
    }

    setAnonymousModifier() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._ClassDefinitionSetAnonymousModifier(_context_, _instance_);
    }

    setNamespaceTransformed() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._ClassDefinitionSetNamespaceTransformed(_context_, _instance_);
    }

    classDefinitionModifiersConst(): ClassDefinitionModifiers {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionModifiersConst(_context_, _instance_);
        return _result_;
    }

    setModifiers(modifiers: ClassDefinitionModifiers) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _modifiers_ = modifiers;
        bridge.es2panda._ClassDefinitionSetModifiers(_context_, _instance_, _modifiers_);
    }

    addProperties() {
        throw new Error("Param Type: ArenaVector<AstNode *>");
    }

    body() {
        throw new Error("Return Type: ArenaVector<AstNode *>");
    }

    bodyConst() {
        throw new Error("Return Type: ArenaVector<AstNode *>");
    }

    ctor(): MethodDefinition {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionCtor(_context_, _instance_);
        return new MethodDefinition(_result_);
    }

    setCtor(ctor: MethodDefinition) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _ctor_ = ctor.instance;
        bridge.es2panda._ClassDefinitionSetCtor(_context_, _instance_, _ctor_);
    }

    implements() {
        throw new Error("Return Type: ArenaVector<ir::TSClassImplements *>");
    }

    implementsConst() {
        throw new Error("Return Type: ArenaVector<ir::TSClassImplements *>");
    }

    typeParamsConst(): TSTypeParameterDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionTypeParamsConst(_context_, _instance_);
        return new TSTypeParameterDeclaration(_result_);
    }

    typeParams(): TSTypeParameterDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionTypeParams(_context_, _instance_);
        return new TSTypeParameterDeclaration(_result_);
    }

    setTypeParams(typeParams: TSTypeParameterDeclaration) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _typeParams_ = typeParams.instance;
        bridge.es2panda._ClassDefinitionSetTypeParams(_context_, _instance_, _typeParams_);
    }

    superTypeParamsConst(): TSTypeParameterInstantiation {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionSuperTypeParamsConst(_context_, _instance_);
        return new TSTypeParameterInstantiation(_result_);
    }

    superTypeParams(): TSTypeParameterInstantiation {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionSuperTypeParams(_context_, _instance_);
        return new TSTypeParameterInstantiation(_result_);
    }

    static localTypeCounter(context: Context): number {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._ClassDefinitionLocalTypeCounter(_context_);
        return _result_;
    }

    localIndexConst(): number {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionLocalIndexConst(_context_, _instance_);
        return _result_;
    }

    localPrefixConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionLocalPrefixConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    captureVariable(_var_: Variable): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let __var__ = _var_.instance;
        let _result_ = bridge.es2panda._ClassDefinitionCaptureVariable(_context_, _instance_, __var__);
        return _result_;
    }

    addToLocalVariableIsNeeded(_var_: Variable): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let __var__ = _var_.instance;
        let _result_ = bridge.es2panda._ClassDefinitionAddToLocalVariableIsNeeded(_context_, _instance_, __var__);
        return _result_;
    }

    isLocalVariableNeededConst(_var_: Variable): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let __var__ = _var_.instance;
        let _result_ = bridge.es2panda._ClassDefinitionIsLocalVariableNeededConst(_context_, _instance_, __var__);
        return _result_;
    }

    capturedVariablesConst() {
        throw new Error("Return Type: ArenaSet<varbinder::Variable *>");
    }

    eraseCapturedVariable(_var_: Variable): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let __var__ = _var_.instance;
        let _result_ = bridge.es2panda._ClassDefinitionEraseCapturedVariable(_context_, _instance_, __var__);
        return _result_;
    }

    setOrigEnumDecl(enumDecl: TSEnumDeclaration) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _enumDecl_ = enumDecl.instance;
        bridge.es2panda._ClassDefinitionSetOrigEnumDecl(_context_, _instance_, _enumDecl_);
    }

    origEnumDeclConst(): TSEnumDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionOrigEnumDeclConst(_context_, _instance_);
        return new TSEnumDeclaration(_result_);
    }

    getAnonClass(): ClassDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionGetAnonClass(_context_, _instance_);
        return new ClassDeclaration(_result_);
    }

    setAnonClass(anonClass: ClassDeclaration) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _anonClass_ = anonClass.instance;
        bridge.es2panda._ClassDefinitionSetAnonClass(_context_, _instance_, _anonClass_);
    }

    ctorConst(): FunctionExpression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionCtorConst(_context_, _instance_);
        return new FunctionExpression(_result_);
    }

    hasPrivateMethodConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionHasPrivateMethodConst(_context_, _instance_);
        return _result_;
    }

    hasComputedInstanceFieldConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionHasComputedInstanceFieldConst(_context_, _instance_);
        return _result_;
    }

    hasMatchingPrivateKeyConst(name: string): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _name_ = passString(name);
        let _result_ = bridge.es2panda._ClassDefinitionHasMatchingPrivateKeyConst(_context_, _instance_, _name_);
        return _result_;
    }

    tsTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionTsTypeConst(_context_, _instance_);
        return new Type(_result_);
    }

    tsType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassDefinitionTsType(_context_, _instance_);
        return new Type(_result_);
    }

    setTsType(tsType: Type): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _tsType_ = tsType.instance;
        let _result_ = bridge.es2panda._ClassDefinitionSetTsType(_context_, _instance_, _tsType_);
        return new Type(_result_);
    }

    annotations() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    annotationsConst() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    setAnnotations() {
        throw new Error("Param Type: ArenaVector<ir::AnnotationUsage *>");
    }
}

export class Annotated_Expression extends Expression {}

export class AnnotationAllowed_Expression extends Expression {
    // get annotations() {
    //     throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    // }

    annotationsConst() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    // set annotations() {
    //     throw new Error("Param Type: ArenaVector<ir::AnnotationUsage *>");
    // }
}

export class AssignmentExpression extends Expression {
    static create(left: Expression, right: Expression, assignmentOperator: TokenType): AssignmentExpression {
        let _context_ = global.context;
        let _left_ = left.instance;
        let _right_ = right.instance;
        let _assignmentOperator_ = assignmentOperator;
        let _result_ = bridge.es2panda._CreateAssignmentExpression(_context_, _left_, _right_, _assignmentOperator_);
        return new AssignmentExpression(_result_);
    }

    static update(origin: AssignmentExpression, left: Expression, right: Expression, assignmentOperator: TokenType): AssignmentExpression {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _left_ = left.instance;
        let _right_ = right.instance;
        let _assignmentOperator_ = assignmentOperator;
        let _result_ = bridge.es2panda._UpdateAssignmentExpression(_context_, _origin_, _left_, _right_, _assignmentOperator_);
        return new AssignmentExpression(_result_);
    }

    static create1(type: AstNodeType, left: Expression, right: Expression, assignmentOperator: TokenType): AssignmentExpression {
        let _context_ = global.context;
        let _type_ = type;
        let _left_ = left.instance;
        let _right_ = right.instance;
        let _assignmentOperator_ = assignmentOperator;
        let _result_ = bridge.es2panda._CreateAssignmentExpression1(_context_, _type_, _left_, _right_, _assignmentOperator_);
        return new AssignmentExpression(_result_);
    }

    static update1(origin: AssignmentExpression, type: AstNodeType, left: Expression, right: Expression, assignmentOperator: TokenType): AssignmentExpression {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _type_ = type;
        let _left_ = left.instance;
        let _right_ = right.instance;
        let _assignmentOperator_ = assignmentOperator;
        let _result_ = bridge.es2panda._UpdateAssignmentExpression1(_context_, _origin_, _type_, _left_, _right_, _assignmentOperator_);
        return new AssignmentExpression(_result_);
    }

    leftConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AssignmentExpressionLeftConst(_context_, _instance_);
        return new Expression(_result_);
    }

    left(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AssignmentExpressionLeft(_context_, _instance_);
        return new Expression(_result_);
    }

    right(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AssignmentExpressionRight(_context_, _instance_);
        return new Expression(_result_);
    }

    rightConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AssignmentExpressionRightConst(_context_, _instance_);
        return new Expression(_result_);
    }

    setRight(expr: Expression) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _expr_ = expr.instance;
        bridge.es2panda._AssignmentExpressionSetRight(_context_, _instance_, _expr_);
    }

    setLeft(expr: Expression) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _expr_ = expr.instance;
        bridge.es2panda._AssignmentExpressionSetLeft(_context_, _instance_, _expr_);
    }

    resultConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AssignmentExpressionResultConst(_context_, _instance_);
        return new Expression(_result_);
    }

    result(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AssignmentExpressionResult(_context_, _instance_);
        return new Expression(_result_);
    }

    operatorTypeConst(): TokenType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AssignmentExpressionOperatorTypeConst(_context_, _instance_);
        return _result_;
    }

    setOperatorType(tokenType: TokenType): TokenType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _tokenType_ = tokenType;
        let _result_ = bridge.es2panda._AssignmentExpressionSetOperatorType(_context_, _instance_, _tokenType_);
        return _result_;
    }

    setResult(expr: Expression) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _expr_ = expr.instance;
        bridge.es2panda._AssignmentExpressionSetResult(_context_, _instance_, _expr_);
    }

    isLogicalExtendedConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AssignmentExpressionIsLogicalExtendedConst(_context_, _instance_);
        return _result_;
    }

    target(): Variable {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AssignmentExpressionTarget(_context_, _instance_);
        return new Variable(_result_);
    }

    targetConst(): Variable {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AssignmentExpressionTargetConst(_context_, _instance_);
        return new Variable(_result_);
    }

    setIgnoreConstAssign() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._AssignmentExpressionSetIgnoreConstAssign(_context_, _instance_);
    }

    isIgnoreConstAssignConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AssignmentExpressionIsIgnoreConstAssignConst(_context_, _instance_);
        return _result_;
    }

    convertibleToAssignmentPatternLeft(mustBePattern: boolean): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _mustBePattern_ = mustBePattern;
        let _result_ = bridge.es2panda._AssignmentExpressionConvertibleToAssignmentPatternLeft(_context_, _instance_, _mustBePattern_);
        return _result_;
    }

    convertibleToAssignmentPatternRight(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AssignmentExpressionConvertibleToAssignmentPatternRight(_context_, _instance_);
        return _result_;
    }

    convertibleToAssignmentPattern(mustBePattern: boolean): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _mustBePattern_ = mustBePattern;
        let _result_ = bridge.es2panda._AssignmentExpressionConvertibleToAssignmentPattern(_context_, _instance_, _mustBePattern_);
        return _result_;
    }

    compilePatternConst() {
        throw new Error("Param Type: compiler::PandaGen *");
    }
}

export class AwaitExpression extends Expression {
    static create(argument: Expression): AwaitExpression {
        let _context_ = global.context;
        let _argument_ = argument.instance;
        let _result_ = bridge.es2panda._CreateAwaitExpression(_context_, _argument_);
        return new AwaitExpression(_result_);
    }

    static update(origin: AwaitExpression, argument: Expression): AwaitExpression {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _argument_ = argument.instance;
        let _result_ = bridge.es2panda._UpdateAwaitExpression(_context_, _origin_, _argument_);
        return new AwaitExpression(_result_);
    }

    argumentConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AwaitExpressionArgumentConst(_context_, _instance_);
        return new Expression(_result_);
    }
}

export class BinaryExpression extends Expression {
    // static create(left: Expression, right: Expression, operatorType: TokenType): BinaryExpression {
    // koala
    static create(
        left: AstNode,
        operatorType: Es2pandaTokenType,
        right: AstNode
    ): BinaryExpression {
        let _context_ = global.context;
        let _left_ = left.instance;
        let _right_ = right.instance;
        let _operatorType_ = operatorType;
        let _result_ = bridge.es2panda._CreateBinaryExpression(_context_, _left_, _right_, _operatorType_);
        return new BinaryExpression(_result_);
    }

    static update(origin: BinaryExpression, left: Expression, right: Expression, operatorType: TokenType): BinaryExpression {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _left_ = left.instance;
        let _right_ = right.instance;
        let _operatorType_ = operatorType;
        let _result_ = bridge.es2panda._UpdateBinaryExpression(_context_, _origin_, _left_, _right_, _operatorType_);
        return new BinaryExpression(_result_);
    }

    leftConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._BinaryExpressionLeftConst(_context_, _instance_);
        return new Expression(_result_);
    }

    left(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._BinaryExpressionLeft(_context_, _instance_);
        return new Expression(_result_);
    }

    rightConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._BinaryExpressionRightConst(_context_, _instance_);
        return new Expression(_result_);
    }

    right(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._BinaryExpressionRight(_context_, _instance_);
        return new Expression(_result_);
    }

    resultConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._BinaryExpressionResultConst(_context_, _instance_);
        return new Expression(_result_);
    }

    result(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._BinaryExpressionResult(_context_, _instance_);
        return new Expression(_result_);
    }

    operatorTypeConst(): TokenType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._BinaryExpressionOperatorTypeConst(_context_, _instance_);
        return _result_;
    }

    isLogicalConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._BinaryExpressionIsLogicalConst(_context_, _instance_);
        return _result_;
    }

    isLogicalExtendedConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._BinaryExpressionIsLogicalExtendedConst(_context_, _instance_);
        return _result_;
    }

    isBitwiseConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._BinaryExpressionIsBitwiseConst(_context_, _instance_);
        return _result_;
    }

    isArithmeticConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._BinaryExpressionIsArithmeticConst(_context_, _instance_);
        return _result_;
    }

    setLeft(expr: Expression) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _expr_ = expr.instance;
        bridge.es2panda._BinaryExpressionSetLeft(_context_, _instance_, _expr_);
    }

    setRight(expr: Expression) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _expr_ = expr.instance;
        bridge.es2panda._BinaryExpressionSetRight(_context_, _instance_, _expr_);
    }

    setResult(expr: Expression) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _expr_ = expr.instance;
        bridge.es2panda._BinaryExpressionSetResult(_context_, _instance_, _expr_);
    }

    setOperator(operatorType: TokenType) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _operatorType_ = operatorType;
        bridge.es2panda._BinaryExpressionSetOperator(_context_, _instance_, _operatorType_);
    }

    operationType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._BinaryExpressionOperationType(_context_, _instance_);
        return new Type(_result_);
    }

    setOperationType(operationType: Type) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _operationType_ = operationType.instance;
        bridge.es2panda._BinaryExpressionSetOperationType(_context_, _instance_, _operationType_);
    }

    operationTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._BinaryExpressionOperationTypeConst(_context_, _instance_);
        return new Type(_result_);
    }

    compileOperandsConst() {
        throw new Error("Param Type: compiler::ETSGen *");
    }
}

export class BlockExpression extends Expression {
    static create() {
        throw new Error("Param Type: ArenaVector<ir::Statement *>");
    }

    static update() {
        throw new Error("Param Type: ArenaVector<ir::Statement *>");
    }

    statementsConst() {
        throw new Error("Return Type: ArenaVector<ir::Statement *>");
    }

    statements() {
        throw new Error("Return Type: ArenaVector<ir::Statement *>");
    }

    addStatements() {
        throw new Error("Param Type: ArenaVector<ir::Statement *>");
    }

    addStatement(statement: Statement) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _statement_ = statement.instance;
        bridge.es2panda._BlockExpressionAddStatement(_context_, _instance_, _statement_);
    }

    setScope(scope: Scope) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _scope_ = scope.instance;
        bridge.es2panda._BlockExpressionSetScope(_context_, _instance_, _scope_);
    }
}

export class ChainExpression extends Expression {
    static create(expression: Expression): ChainExpression {
        let _context_ = global.context;
        let _expression_ = expression.instance;
        let _result_ = bridge.es2panda._CreateChainExpression(_context_, _expression_);
        return new ChainExpression(_result_);
    }

    static update(origin: ChainExpression, expression: Expression): ChainExpression {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _expression_ = expression.instance;
        let _result_ = bridge.es2panda._UpdateChainExpression(_context_, _origin_, _expression_);
        return new ChainExpression(_result_);
    }

    getExpressionConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ChainExpressionGetExpressionConst(_context_, _instance_);
        return new Expression(_result_);
    }

    getExpression(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ChainExpressionGetExpression(_context_, _instance_);
        return new Expression(_result_);
    }

    compileToRegConst() {
        throw new Error("Param Type: compiler::PandaGen *");
    }
}

export class ClassExpression extends Expression {
    static create(def: ClassDefinition): ClassExpression {
        let _context_ = global.context;
        let _def_ = def.instance;
        let _result_ = bridge.es2panda._CreateClassExpression(_context_, _def_);
        return new ClassExpression(_result_);
    }

    static update(origin: ClassExpression, def: ClassDefinition): ClassExpression {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _def_ = def.instance;
        let _result_ = bridge.es2panda._UpdateClassExpression(_context_, _origin_, _def_);
        return new ClassExpression(_result_);
    }

    definitionConst(): ClassDefinition {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassExpressionDefinitionConst(_context_, _instance_);
        return new ClassDefinition(_result_);
    }
}

export class ConditionalExpression extends Expression {
    static create(test: Expression, consequent: Expression, alternate: Expression): ConditionalExpression {
        let _context_ = global.context;
        let _test_ = test.instance;
        let _consequent_ = consequent.instance;
        let _alternate_ = alternate.instance;
        let _result_ = bridge.es2panda._CreateConditionalExpression(_context_, _test_, _consequent_, _alternate_);
        return new ConditionalExpression(_result_);
    }

    static update(origin: ConditionalExpression, test: Expression, consequent: Expression, alternate: Expression): ConditionalExpression {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _test_ = test.instance;
        let _consequent_ = consequent.instance;
        let _alternate_ = alternate.instance;
        let _result_ = bridge.es2panda._UpdateConditionalExpression(_context_, _origin_, _test_, _consequent_, _alternate_);
        return new ConditionalExpression(_result_);
    }

    testConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ConditionalExpressionTestConst(_context_, _instance_);
        return new Expression(_result_);
    }

    test(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ConditionalExpressionTest(_context_, _instance_);
        return new Expression(_result_);
    }

    setTest(expr: Expression) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _expr_ = expr.instance;
        bridge.es2panda._ConditionalExpressionSetTest(_context_, _instance_, _expr_);
    }

    consequentConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ConditionalExpressionConsequentConst(_context_, _instance_);
        return new Expression(_result_);
    }

    consequent(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ConditionalExpressionConsequent(_context_, _instance_);
        return new Expression(_result_);
    }

    setConsequent(expr: Expression) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _expr_ = expr.instance;
        bridge.es2panda._ConditionalExpressionSetConsequent(_context_, _instance_, _expr_);
    }

    alternateConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ConditionalExpressionAlternateConst(_context_, _instance_);
        return new Expression(_result_);
    }

    alternate(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ConditionalExpressionAlternate(_context_, _instance_);
        return new Expression(_result_);
    }

    setAlternate(expr: Expression) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _expr_ = expr.instance;
        bridge.es2panda._ConditionalExpressionSetAlternate(_context_, _instance_, _expr_);
    }
}

export class ETSClassLiteral extends Expression {
    static create(expr: TypeNode): ETSClassLiteral {
        let _context_ = global.context;
        let _expr_ = expr.instance;
        let _result_ = bridge.es2panda._CreateETSClassLiteral(_context_, _expr_);
        return new ETSClassLiteral(_result_);
    }

    static update(origin: ETSClassLiteral, expr: TypeNode): ETSClassLiteral {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _expr_ = expr.instance;
        let _result_ = bridge.es2panda._UpdateETSClassLiteral(_context_, _origin_, _expr_);
        return new ETSClassLiteral(_result_);
    }

    exprConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSClassLiteralExprConst(_context_, _instance_);
        return new TypeNode(_result_);
    }
}

export class ETSLaunchExpression extends Expression {
    static create(expr: CallExpression): ETSLaunchExpression {
        let _context_ = global.context;
        let _expr_ = expr.instance;
        let _result_ = bridge.es2panda._CreateETSLaunchExpression(_context_, _expr_);
        return new ETSLaunchExpression(_result_);
    }

    static update(origin: ETSLaunchExpression, expr: CallExpression): ETSLaunchExpression {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _expr_ = expr.instance;
        let _result_ = bridge.es2panda._UpdateETSLaunchExpression(_context_, _origin_, _expr_);
        return new ETSLaunchExpression(_result_);
    }

    isStaticCallConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSLaunchExpressionIsStaticCallConst(_context_, _instance_);
        return _result_;
    }

    callConst(): CallExpression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSLaunchExpressionCallConst(_context_, _instance_);
        return new CallExpression(_result_);
    }
}

export class ETSNewArrayInstanceExpression extends Expression {
    static create(typeReference: TypeNode, dimension: Expression): ETSNewArrayInstanceExpression {
        let _context_ = global.context;
        let _typeReference_ = typeReference.instance;
        let _dimension_ = dimension.instance;
        let _result_ = bridge.es2panda._CreateETSNewArrayInstanceExpression(_context_, _typeReference_, _dimension_);
        return new ETSNewArrayInstanceExpression(_result_);
    }

    static update(origin: ETSNewArrayInstanceExpression, typeReference: TypeNode, dimension: Expression): ETSNewArrayInstanceExpression {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _typeReference_ = typeReference.instance;
        let _dimension_ = dimension.instance;
        let _result_ = bridge.es2panda._UpdateETSNewArrayInstanceExpression(_context_, _origin_, _typeReference_, _dimension_);
        return new ETSNewArrayInstanceExpression(_result_);
    }

    typeReference(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSNewArrayInstanceExpressionTypeReference(_context_, _instance_);
        return new TypeNode(_result_);
    }

    typeReferenceConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSNewArrayInstanceExpressionTypeReferenceConst(_context_, _instance_);
        return new TypeNode(_result_);
    }

    dimension(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSNewArrayInstanceExpressionDimension(_context_, _instance_);
        return new Expression(_result_);
    }

    dimensionConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSNewArrayInstanceExpressionDimensionConst(_context_, _instance_);
        return new Expression(_result_);
    }

    signatureConst(): Signature {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSNewArrayInstanceExpressionSignatureConst(_context_, _instance_);
        return new Signature(_result_);
    }

    signature(): Signature {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSNewArrayInstanceExpressionSignature(_context_, _instance_);
        return new Signature(_result_);
    }

    setDimension(dimension: Expression) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _dimension_ = dimension.instance;
        bridge.es2panda._ETSNewArrayInstanceExpressionSetDimension(_context_, _instance_, _dimension_);
    }

    setSignature(signature: Signature) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _signature_ = signature.instance;
        bridge.es2panda._ETSNewArrayInstanceExpressionSetSignature(_context_, _instance_, _signature_);
    }
}

export class ETSNewClassInstanceExpression extends Expression {
    static create() {
        throw new Error("Param Type: ArenaVector<ir::Expression *>");
    }

    static update() {
        throw new Error("Param Type: ArenaVector<ir::Expression *>");
    }

    static create1() {
        throw new Error("Param Type: ETSNewClassInstanceExpression");
    }

    static update1() {
        throw new Error("Param Type: ETSNewClassInstanceExpression");
    }

    getTypeRefConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSNewClassInstanceExpressionGetTypeRefConst(_context_, _instance_);
        return new Expression(_result_);
    }

    getArgumentsConst() {
        throw new Error("Return Type: ArenaVector<ir::Expression *>");
    }

    setArguments() {
        throw new Error("Param Type: ArenaVector<ir::Expression *>");
    }

    getSignatureConst(): Signature {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSNewClassInstanceExpressionGetSignatureConst(_context_, _instance_);
        return new Signature(_result_);
    }

    setSignature(signature: Signature) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _signature_ = signature.instance;
        bridge.es2panda._ETSNewClassInstanceExpressionSetSignature(_context_, _instance_, _signature_);
    }

    addToArgumentsFront(expr: Expression) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _expr_ = expr.instance;
        bridge.es2panda._ETSNewClassInstanceExpressionAddToArgumentsFront(_context_, _instance_, _expr_);
    }

    static typeIsAllowedForInstantiation(type: Type): boolean {
        let _context_ = global.context;
        let _type_ = type.instance;
        let _result_ = bridge.es2panda._ETSNewClassInstanceExpressionTypeIsAllowedForInstantiation(_context_, _type_);
        return _result_;
    }
}

export class ETSNewMultiDimArrayInstanceExpression extends Expression {
    static create() {
        throw new Error("Param Type: ArenaVector<ir::Expression *>");
    }

    static update() {
        throw new Error("Param Type: ArenaVector<ir::Expression *>");
    }

    static create1() {
        throw new Error("Param Type: ETSNewMultiDimArrayInstanceExpression");
    }

    static update1() {
        throw new Error("Param Type: ETSNewMultiDimArrayInstanceExpression");
    }

    typeReference(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSNewMultiDimArrayInstanceExpressionTypeReference(_context_, _instance_);
        return new TypeNode(_result_);
    }

    typeReferenceConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSNewMultiDimArrayInstanceExpressionTypeReferenceConst(_context_, _instance_);
        return new TypeNode(_result_);
    }

    dimensions() {
        throw new Error("Return Type: ArenaVector<ir::Expression *>");
    }

    dimensionsConst() {
        throw new Error("Return Type: ArenaVector<ir::Expression *>");
    }

    signature(): Signature {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSNewMultiDimArrayInstanceExpressionSignature(_context_, _instance_);
        return new Signature(_result_);
    }

    signatureConst(): Signature {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSNewMultiDimArrayInstanceExpressionSignatureConst(_context_, _instance_);
        return new Signature(_result_);
    }

    setSignature(signature: Signature) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _signature_ = signature.instance;
        bridge.es2panda._ETSNewMultiDimArrayInstanceExpressionSetSignature(_context_, _instance_, _signature_);
    }
}

export class FunctionExpression extends Expression {
    static create(func: ScriptFunction): FunctionExpression {
        let _context_ = global.context;
        let _func_ = func.instance;
        let _result_ = bridge.es2panda._CreateFunctionExpression(_context_, _func_);
        return new FunctionExpression(_result_);
    }

    static update(origin: FunctionExpression, func: ScriptFunction): FunctionExpression {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _func_ = func.instance;
        let _result_ = bridge.es2panda._UpdateFunctionExpression(_context_, _origin_, _func_);
        return new FunctionExpression(_result_);
    }

    static create1(namedExpr: Identifier, func: ScriptFunction): FunctionExpression {
        let _context_ = global.context;
        let _namedExpr_ = namedExpr.instance;
        let _func_ = func.instance;
        let _result_ = bridge.es2panda._CreateFunctionExpression1(_context_, _namedExpr_, _func_);
        return new FunctionExpression(_result_);
    }

    static update1(origin: FunctionExpression, namedExpr: Identifier, func: ScriptFunction): FunctionExpression {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _namedExpr_ = namedExpr.instance;
        let _func_ = func.instance;
        let _result_ = bridge.es2panda._UpdateFunctionExpression1(_context_, _origin_, _namedExpr_, _func_);
        return new FunctionExpression(_result_);
    }

    functionConst(): ScriptFunction {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._FunctionExpressionFunctionConst(_context_, _instance_);
        return new ScriptFunction(_result_);
    }

    get scriptFunction(): ScriptFunction {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._FunctionExpressionFunction(_context_, _instance_);
        return new ScriptFunction(_result_);
    }

    isAnonymousConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._FunctionExpressionIsAnonymousConst(_context_, _instance_);
        return _result_;
    }

    id(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._FunctionExpressionId(_context_, _instance_);
        return new Identifier(_result_);
    }
}

export class ImportExpression extends Expression {
    static create(source: Expression): ImportExpression {
        let _context_ = global.context;
        let _source_ = source.instance;
        let _result_ = bridge.es2panda._CreateImportExpression(_context_, _source_);
        return new ImportExpression(_result_);
    }

    static update(origin: ImportExpression, source: Expression): ImportExpression {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _source_ = source.instance;
        let _result_ = bridge.es2panda._UpdateImportExpression(_context_, _origin_, _source_);
        return new ImportExpression(_result_);
    }

    source(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ImportExpressionSource(_context_, _instance_);
        return new Expression(_result_);
    }

    sourceConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ImportExpressionSourceConst(_context_, _instance_);
        return new Expression(_result_);
    }
}

export class Literal extends Expression {}

export class MaybeOptionalExpression extends Expression {
    isOptionalConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._MaybeOptionalExpressionIsOptionalConst(_context_, _instance_);
        return _result_;
    }

    clearOptional() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._MaybeOptionalExpressionClearOptional(_context_, _instance_);
    }
}

export class MetaProperty extends Expression {
    static create(kind: MetaPropertyKind): MetaProperty {
        let _context_ = global.context;
        let _kind_ = kind;
        let _result_ = bridge.es2panda._CreateMetaProperty(_context_, _kind_);
        return new MetaProperty(_result_);
    }

    static update(origin: MetaProperty, kind: MetaPropertyKind): MetaProperty {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _kind_ = kind;
        let _result_ = bridge.es2panda._UpdateMetaProperty(_context_, _origin_, _kind_);
        return new MetaProperty(_result_);
    }

    kindConst(): MetaPropertyKind {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._MetaPropertyKindConst(_context_, _instance_);
        return _result_;
    }
}

export class NewExpression extends Expression {
    static create() {
        throw new Error("Param Type: ArenaVector<Expression *>");
    }

    static update() {
        throw new Error("Param Type: ArenaVector<Expression *>");
    }

    calleeConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._NewExpressionCalleeConst(_context_, _instance_);
        return new Expression(_result_);
    }

    argumentsConst() {
        throw new Error("Return Type: ArenaVector<Expression *>");
    }
}

export class OmittedExpression extends Expression {
    static create(): OmittedExpression {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateOmittedExpression(_context_);
        return new OmittedExpression(_result_);
    }

    static update(origin: OmittedExpression): OmittedExpression {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _result_ = bridge.es2panda._UpdateOmittedExpression(_context_, _origin_);
        return new OmittedExpression(_result_);
    }
}

export class PrefixAssertionExpression extends Expression {
    static create(expr: Expression, type: TypeNode): PrefixAssertionExpression {
        let _context_ = global.context;
        let _expr_ = expr.instance;
        let _type_ = type.instance;
        let _result_ = bridge.es2panda._CreatePrefixAssertionExpression(_context_, _expr_, _type_);
        return new PrefixAssertionExpression(_result_);
    }

    static update(origin: PrefixAssertionExpression, expr: Expression, type: TypeNode): PrefixAssertionExpression {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _expr_ = expr.instance;
        let _type_ = type.instance;
        let _result_ = bridge.es2panda._UpdatePrefixAssertionExpression(_context_, _origin_, _expr_, _type_);
        return new PrefixAssertionExpression(_result_);
    }

    exprConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._PrefixAssertionExpressionExprConst(_context_, _instance_);
        return new Expression(_result_);
    }

    prefixAssertionExpressionTypeConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._PrefixAssertionExpressionTypeConst(_context_, _instance_);
        return new TypeNode(_result_);
    }
}

export class Property extends Expression {
    static create(key: Expression, value: Expression): Property {
        let _context_ = global.context;
        let _key_ = key.instance;
        let _value_ = value.instance;
        let _result_ = bridge.es2panda._CreateProperty(_context_, _key_, _value_);
        return new Property(_result_);
    }

    static update(origin: Property, key: Expression, value: Expression): Property {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _key_ = key.instance;
        let _value_ = value.instance;
        let _result_ = bridge.es2panda._UpdateProperty(_context_, _origin_, _key_, _value_);
        return new Property(_result_);
    }

    static create1(kind: PropertyKind, key: Expression, value: Expression, isMethod: boolean, isComputed: boolean): Property {
        let _context_ = global.context;
        let _kind_ = kind;
        let _key_ = key.instance;
        let _value_ = value.instance;
        let _isMethod_ = isMethod;
        let _isComputed_ = isComputed;
        let _result_ = bridge.es2panda._CreateProperty1(_context_, _kind_, _key_, _value_, _isMethod_, _isComputed_);
        return new Property(_result_);
    }

    static update1(origin: Property, kind: PropertyKind, key: Expression, value: Expression, isMethod: boolean, isComputed: boolean): Property {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _kind_ = kind;
        let _key_ = key.instance;
        let _value_ = value.instance;
        let _isMethod_ = isMethod;
        let _isComputed_ = isComputed;
        let _result_ = bridge.es2panda._UpdateProperty1(_context_, _origin_, _kind_, _key_, _value_, _isMethod_, _isComputed_);
        return new Property(_result_);
    }

    key(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._PropertyKey(_context_, _instance_);
        return new Expression(_result_);
    }

    keyConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._PropertyKeyConst(_context_, _instance_);
        return new Expression(_result_);
    }

    valueConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._PropertyValueConst(_context_, _instance_);
        return new Expression(_result_);
    }

    value(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._PropertyValue(_context_, _instance_);
        return new Expression(_result_);
    }

    kindConst(): PropertyKind {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._PropertyKindConst(_context_, _instance_);
        return _result_;
    }

    isMethodConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._PropertyIsMethodConst(_context_, _instance_);
        return _result_;
    }

    isShorthandConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._PropertyIsShorthandConst(_context_, _instance_);
        return _result_;
    }

    isComputedConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._PropertyIsComputedConst(_context_, _instance_);
        return _result_;
    }

    isAccessorConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._PropertyIsAccessorConst(_context_, _instance_);
        return _result_;
    }

    static isAccessorKind(kind: PropertyKind): boolean {
        let _context_ = global.context;
        let _kind_ = kind;
        let _result_ = bridge.es2panda._PropertyIsAccessorKind(_context_, _kind_);
        return _result_;
    }

    convertibleToPatternProperty(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._PropertyConvertibleToPatternProperty(_context_, _instance_);
        return _result_;
    }

    validateExpression(): ValidationInfo {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._PropertyValidateExpression(_context_, _instance_);
        return new ValidationInfo(_result_);
    }
}

export class SequenceExpression extends Expression {
    static create() {
        throw new Error("Param Type: ArenaVector<Expression *>");
    }

    static update() {
        throw new Error("Param Type: ArenaVector<Expression *>");
    }

    sequenceConst() {
        throw new Error("Return Type: ArenaVector<Expression *>");
    }

    sequence() {
        throw new Error("Return Type: ArenaVector<Expression *>");
    }
}

export class SuperExpression extends Expression {
    // static create(): SuperExpression {
    //     let _context_ = global.context;
    //     let _result_ = bridge.es2panda._CreateSuperExpression(_context_);
    //     return new SuperExpression(_result_);
    // }
    constructor(peer: KPtr) {
        assertValidPeer(peer, Es2pandaAstNodeType.AST_NODE_TYPE_SUPER_EXPRESSION)
        super(peer)
        this.id = unpackNonNullableNode(global.generatedEs2panda._TSInterfaceDeclarationId(global.context, this.peer));
    }

    static create(
    ): SuperExpression {
        return new SuperExpression(
            global.generatedEs2panda._CreateSuperExpression(
                global.context,
            )
        )
    }

    readonly id?: Identifier;


    static update(origin: SuperExpression): SuperExpression {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _result_ = bridge.es2panda._UpdateSuperExpression(_context_, _origin_);
        return new SuperExpression(_result_);
    }
}

export class TSClassImplements extends Expression {
    static create(expression: Expression, typeParameters: TSTypeParameterInstantiation): TSClassImplements {
        let _context_ = global.context;
        let _expression_ = expression.instance;
        let _typeParameters_ = typeParameters.instance;
        let _result_ = bridge.es2panda._CreateTSClassImplements(_context_, _expression_, _typeParameters_);
        return new TSClassImplements(_result_);
    }

    static update(origin: TSClassImplements, expression: Expression, typeParameters: TSTypeParameterInstantiation): TSClassImplements {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _expression_ = expression.instance;
        let _typeParameters_ = typeParameters.instance;
        let _result_ = bridge.es2panda._UpdateTSClassImplements(_context_, _origin_, _expression_, _typeParameters_);
        return new TSClassImplements(_result_);
    }

    static create1(expression: Expression): TSClassImplements {
        let _context_ = global.context;
        let _expression_ = expression.instance;
        let _result_ = bridge.es2panda._CreateTSClassImplements1(_context_, _expression_);
        return new TSClassImplements(_result_);
    }

    static update1(origin: TSClassImplements, expression: Expression): TSClassImplements {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _expression_ = expression.instance;
        let _result_ = bridge.es2panda._UpdateTSClassImplements1(_context_, _origin_, _expression_);
        return new TSClassImplements(_result_);
    }

    expr(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSClassImplementsExpr(_context_, _instance_);
        return new Expression(_result_);
    }

    exprConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSClassImplementsExprConst(_context_, _instance_);
        return new Expression(_result_);
    }

    typeParametersConst(): TSTypeParameterInstantiation {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSClassImplementsTypeParametersConst(_context_, _instance_);
        return new TSTypeParameterInstantiation(_result_);
    }
}

export class TSExternalModuleReference extends Expression {
    static create(expr: Expression): TSExternalModuleReference {
        let _context_ = global.context;
        let _expr_ = expr.instance;
        let _result_ = bridge.es2panda._CreateTSExternalModuleReference(_context_, _expr_);
        return new TSExternalModuleReference(_result_);
    }

    static update(origin: TSExternalModuleReference, expr: Expression): TSExternalModuleReference {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _expr_ = expr.instance;
        let _result_ = bridge.es2panda._UpdateTSExternalModuleReference(_context_, _origin_, _expr_);
        return new TSExternalModuleReference(_result_);
    }

    exprConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSExternalModuleReferenceExprConst(_context_, _instance_);
        return new Expression(_result_);
    }
}

export class TSInterfaceBody extends Expression {
    static create() {
        throw new Error("Param Type: ArenaVector<AstNode *>");
    }

    static update() {
        throw new Error("Param Type: ArenaVector<AstNode *>");
    }

    bodyPtr() {
        throw new Error("Return Type: ArenaVector<AstNode *> *");
    }

    body() {
        throw new Error("Return Type: ArenaVector<AstNode *>");
    }

    bodyConst() {
        throw new Error("Return Type: ArenaVector<AstNode *>");
    }
}

export class TSInterfaceHeritage extends Expression {
    static create(expr: TypeNode): TSInterfaceHeritage {
        let _context_ = global.context;
        let _expr_ = expr.instance;
        let _result_ = bridge.es2panda._CreateTSInterfaceHeritage(_context_, _expr_);
        return new TSInterfaceHeritage(_result_);
    }

    static update(origin: TSInterfaceHeritage, expr: TypeNode): TSInterfaceHeritage {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _expr_ = expr.instance;
        let _result_ = bridge.es2panda._UpdateTSInterfaceHeritage(_context_, _origin_, _expr_);
        return new TSInterfaceHeritage(_result_);
    }

    expr(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSInterfaceHeritageExpr(_context_, _instance_);
        return new TypeNode(_result_);
    }

    exprConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSInterfaceHeritageExprConst(_context_, _instance_);
        return new TypeNode(_result_);
    }
}

export class TSNonNullExpression extends Expression {
    static create(expr: Expression): TSNonNullExpression {
        let _context_ = global.context;
        let _expr_ = expr.instance;
        let _result_ = bridge.es2panda._CreateTSNonNullExpression(_context_, _expr_);
        return new TSNonNullExpression(_result_);
    }

    static update(origin: TSNonNullExpression, expr: Expression): TSNonNullExpression {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _expr_ = expr.instance;
        let _result_ = bridge.es2panda._UpdateTSNonNullExpression(_context_, _origin_, _expr_);
        return new TSNonNullExpression(_result_);
    }

    exprConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSNonNullExpressionExprConst(_context_, _instance_);
        return new Expression(_result_);
    }

    expr(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSNonNullExpressionExpr(_context_, _instance_);
        return new Expression(_result_);
    }

    setExpr(expr: Expression) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _expr_ = expr.instance;
        bridge.es2panda._TSNonNullExpressionSetExpr(_context_, _instance_, _expr_);
    }

    originalTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSNonNullExpressionOriginalTypeConst(_context_, _instance_);
        return new Type(_result_);
    }

    setOriginalType(type: Type) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _type_ = type.instance;
        bridge.es2panda._TSNonNullExpressionSetOriginalType(_context_, _instance_, _type_);
    }
}

export class TSParameterProperty extends Expression {
    static create(accessibility: AccessibilityOption, parameter: Expression, readonly: boolean, isStatic: boolean, isExport: boolean): TSParameterProperty {
        let _context_ = global.context;
        let _accessibility_ = accessibility;
        let _parameter_ = parameter.instance;
        let _readonly_ = readonly;
        let _isStatic_ = isStatic;
        let _isExport_ = isExport;
        let _result_ = bridge.es2panda._CreateTSParameterProperty(_context_, _accessibility_, _parameter_, _readonly_, _isStatic_, _isExport_);
        return new TSParameterProperty(_result_);
    }

    static update(origin: TSParameterProperty, accessibility: AccessibilityOption, parameter: Expression, readonly: boolean, isStatic: boolean, isExport: boolean): TSParameterProperty {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _accessibility_ = accessibility;
        let _parameter_ = parameter.instance;
        let _readonly_ = readonly;
        let _isStatic_ = isStatic;
        let _isExport_ = isExport;
        let _result_ = bridge.es2panda._UpdateTSParameterProperty(_context_, _origin_, _accessibility_, _parameter_, _readonly_, _isStatic_, _isExport_);
        return new TSParameterProperty(_result_);
    }

    accessibilityConst(): AccessibilityOption {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSParameterPropertyAccessibilityConst(_context_, _instance_);
        return _result_;
    }

    readonlyConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSParameterPropertyReadonlyConst(_context_, _instance_);
        return _result_;
    }

    isStaticConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSParameterPropertyIsStaticConst(_context_, _instance_);
        return _result_;
    }

    isExportConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSParameterPropertyIsExportConst(_context_, _instance_);
        return _result_;
    }

    parameterConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSParameterPropertyParameterConst(_context_, _instance_);
        return new Expression(_result_);
    }
}

export class TSQualifiedName extends Expression {
    static create(left: Expression, right: Identifier): TSQualifiedName {
        let _context_ = global.context;
        let _left_ = left.instance;
        let _right_ = right.instance;
        let _result_ = bridge.es2panda._CreateTSQualifiedName(_context_, _left_, _right_);
        return new TSQualifiedName(_result_);
    }

    static update(origin: TSQualifiedName, left: Expression, right: Identifier): TSQualifiedName {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _left_ = left.instance;
        let _right_ = right.instance;
        let _result_ = bridge.es2panda._UpdateTSQualifiedName(_context_, _origin_, _left_, _right_);
        return new TSQualifiedName(_result_);
    }

    leftConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSQualifiedNameLeftConst(_context_, _instance_);
        return new Expression(_result_);
    }

    left(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSQualifiedNameLeft(_context_, _instance_);
        return new Expression(_result_);
    }

    rightConst(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSQualifiedNameRightConst(_context_, _instance_);
        return new Identifier(_result_);
    }

    right(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSQualifiedNameRight(_context_, _instance_);
        return new Identifier(_result_);
    }

    nameConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSQualifiedNameNameConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    resolveLeftMostQualifiedName(): TSQualifiedName {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSQualifiedNameResolveLeftMostQualifiedName(_context_, _instance_);
        return new TSQualifiedName(_result_);
    }

    resolveLeftMostQualifiedNameConst(): TSQualifiedName {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSQualifiedNameResolveLeftMostQualifiedNameConst(_context_, _instance_);
        return new TSQualifiedName(_result_);
    }
}

export class TSTypeParameter extends Expression {
    constructor(peer: KPtr) {
        assertValidPeer(peer, Es2pandaAstNodeType.AST_NODE_TYPE_TS_TYPE_PARAMETER)
        super(peer)
        this.name = unpackNonNullableNode(global.generatedEs2panda._TSTypeParameterName(global.context, this.peer))
    }

    static create(
        name: Identifier,
        constraint: AstNode | undefined,
        defaultType: AstNode | undefined,
        modifierFlags: KInt,
    ): TSTypeParameter {
        const peer = global.generatedEs2panda._CreateTSTypeParameter(
            global.context,
            passNode(name),
            passNode(constraint),
            passNode(defaultType)
        )
        global.generatedEs2panda._AstNodeClearModifier(global.context, peer, allFlags)
        global.generatedEs2panda._AstNodeAddModifier(global.context, peer, modifierFlags)
        return new TSTypeParameter(
            peer
        )
    }

    readonly name: Identifier

    // static create(name: Identifier, constraint: TypeNode, defaultType: TypeNode): TSTypeParameter {
    //     let _context_ = global.context;
    //     let _name_ = name.instance;
    //     let _constraint_ = constraint.instance;
    //     let _defaultType_ = defaultType.instance;
    //     let _result_ = bridge.es2panda._CreateTSTypeParameter(_context_, _name_, _constraint_, _defaultType_);
    //     return new TSTypeParameter(_result_);
    // }

    // static update(origin: TSTypeParameter, name: Identifier, constraint: TypeNode, defaultType: TypeNode): TSTypeParameter {
    //     let _context_ = global.context;
    //     let _origin_ = origin.instance;
    //     let _name_ = name.instance;
    //     let _constraint_ = constraint.instance;
    //     let _defaultType_ = defaultType.instance;
    //     let _result_ = bridge.es2panda._UpdateTSTypeParameter(_context_, _origin_, _name_, _constraint_, _defaultType_);
    //     return new TSTypeParameter(_result_);
    // }

    static create1(name: Identifier, constraint: TypeNode, defaultType: TypeNode, flags: ModifierFlags): TSTypeParameter {
        let _context_ = global.context;
        let _name_ = name.instance;
        let _constraint_ = constraint.instance;
        let _defaultType_ = defaultType.instance;
        let _flags_ = flags;
        let _result_ = bridge.es2panda._CreateTSTypeParameter1(_context_, _name_, _constraint_, _defaultType_, _flags_);
        return new TSTypeParameter(_result_);
    }

    static update1(origin: TSTypeParameter, name: Identifier, constraint: TypeNode, defaultType: TypeNode, flags: ModifierFlags): TSTypeParameter {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _name_ = name.instance;
        let _constraint_ = constraint.instance;
        let _defaultType_ = defaultType.instance;
        let _flags_ = flags;
        let _result_ = bridge.es2panda._UpdateTSTypeParameter1(_context_, _origin_, _name_, _constraint_, _defaultType_, _flags_);
        return new TSTypeParameter(_result_);
    }

    nameConst(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSTypeParameterNameConst(_context_, _instance_);
        return new Identifier(_result_);
    }

    tSTypeParameterName(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSTypeParameterName(_context_, _instance_);
        return new Identifier(_result_);
    }

    constraint(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSTypeParameterConstraint(_context_, _instance_);
        return new TypeNode(_result_);
    }

    constraintConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSTypeParameterConstraintConst(_context_, _instance_);
        return new TypeNode(_result_);
    }

    setConstraint(constraint: TypeNode) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _constraint_ = constraint.instance;
        bridge.es2panda._TSTypeParameterSetConstraint(_context_, _instance_, _constraint_);
    }

    defaultTypeConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSTypeParameterDefaultTypeConst(_context_, _instance_);
        return new TypeNode(_result_);
    }

    setDefaultType(defaultType: TypeNode) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _defaultType_ = defaultType.instance;
        bridge.es2panda._TSTypeParameterSetDefaultType(_context_, _instance_, _defaultType_);
    }

    annotations() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    annotationsConst() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    setAnnotations() {
        throw new Error("Param Type: ArenaVector<ir::AnnotationUsage *>");
    }
}

export class TSTypeParameterDeclaration extends Expression {
    constructor(peer: KPtr) {
        assertValidPeer(peer, Es2pandaAstNodeType.AST_NODE_TYPE_TS_TYPE_PARAMETER_DECLARATION)
        super(peer)
        this.parameters = unpackNodeArray(global.generatedEs2panda._TSTypeParameterDeclarationParamsConst(global.context, this.peer))
    }

    // TODO: think about valid type of parameters
    static create(
        parameters: AstNode[],
    ): TSTypeParameterDeclaration {
        return new TSTypeParameterDeclaration(
            global.generatedEs2panda._CreateTSTypeParameterDeclaration(
                global.context,
                passNodeArray(parameters),
                parameters.length,
                // TODO: fix
                parameters.length
            )
        )
    }

    readonly parameters: readonly TSTypeParameter[]

    setScope(scope: LocalScope) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _scope_ = scope.instance;
        bridge.es2panda._TSTypeParameterDeclarationSetScope(_context_, _instance_, _scope_);
    }

    paramsConst() {
        throw new Error("Return Type: ArenaVector<TSTypeParameter *>");
    }

    addParam(param: TSTypeParameter) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _param_ = param.instance;
        bridge.es2panda._TSTypeParameterDeclarationAddParam(_context_, _instance_, _param_);
    }

    requiredParamsConst(): number {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSTypeParameterDeclarationRequiredParamsConst(_context_, _instance_);
        return _result_;
    }
}

export class TSTypeParameterInstantiation extends Expression {
    constructor(peer: KPtr) {
        assertValidPeer(peer, Es2pandaAstNodeType.AST_NODE_TYPE_TS_TYPE_PARAMETER_INSTANTIATION)
        super(peer)
    }

    static create(
        parameters: readonly AstNode[],
    ): TSTypeParameterInstantiation {
        return new TSTypeParameterInstantiation(
            global.generatedEs2panda._CreateTSTypeParameterInstantiation(
                global.context,
                passNodeArray(parameters),
                parameters.length
            )
        )
    }
}

export class TaggedTemplateExpression extends Expression {
    static create(tag: Expression, quasi: TemplateLiteral, typeParams: TSTypeParameterInstantiation): TaggedTemplateExpression {
        let _context_ = global.context;
        let _tag_ = tag.instance;
        let _quasi_ = quasi.instance;
        let _typeParams_ = typeParams.instance;
        let _result_ = bridge.es2panda._CreateTaggedTemplateExpression(_context_, _tag_, _quasi_, _typeParams_);
        return new TaggedTemplateExpression(_result_);
    }

    static update(origin: TaggedTemplateExpression, tag: Expression, quasi: TemplateLiteral, typeParams: TSTypeParameterInstantiation): TaggedTemplateExpression {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _tag_ = tag.instance;
        let _quasi_ = quasi.instance;
        let _typeParams_ = typeParams.instance;
        let _result_ = bridge.es2panda._UpdateTaggedTemplateExpression(_context_, _origin_, _tag_, _quasi_, _typeParams_);
        return new TaggedTemplateExpression(_result_);
    }

    tagConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TaggedTemplateExpressionTagConst(_context_, _instance_);
        return new Expression(_result_);
    }

    quasiConst(): TemplateLiteral {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TaggedTemplateExpressionQuasiConst(_context_, _instance_);
        return new TemplateLiteral(_result_);
    }

    typeParamsConst(): TSTypeParameterInstantiation {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TaggedTemplateExpressionTypeParamsConst(_context_, _instance_);
        return new TSTypeParameterInstantiation(_result_);
    }
}

export class TemplateElement extends Expression {
    static create(): TemplateElement {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateTemplateElement(_context_);
        return new TemplateElement(_result_);
    }

    static update(origin: TemplateElement): TemplateElement {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _result_ = bridge.es2panda._UpdateTemplateElement(_context_, _origin_);
        return new TemplateElement(_result_);
    }

    static create1(raw: string, cooked: string): TemplateElement {
        let _context_ = global.context;
        let _raw_ = passString(raw);
        let _cooked_ = passString(cooked);
        let _result_ = bridge.es2panda._CreateTemplateElement1(_context_, _raw_, _cooked_);
        return new TemplateElement(_result_);
    }

    static update1(origin: TemplateElement, raw: string, cooked: string): TemplateElement {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _raw_ = passString(raw);
        let _cooked_ = passString(cooked);
        let _result_ = bridge.es2panda._UpdateTemplateElement1(_context_, _origin_, _raw_, _cooked_);
        return new TemplateElement(_result_);
    }

    rawConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TemplateElementRawConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    cookedConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TemplateElementCookedConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }
}

export class TemplateLiteral extends Expression {
    static create() {
        throw new Error("Param Type: ArenaVector<TemplateElement *>");
    }

    static update() {
        throw new Error("Param Type: ArenaVector<TemplateElement *>");
    }

    quasisConst() {
        throw new Error("Return Type: ArenaVector<TemplateElement *>");
    }

    expressionsConst() {
        throw new Error("Return Type: ArenaVector<Expression *>");
    }

    getMultilineStringConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TemplateLiteralGetMultilineStringConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }
}

export class ThisExpression extends Expression {
    static create(): ThisExpression {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateThisExpression(_context_);
        return new ThisExpression(_result_);
    }

    static update(origin: ThisExpression): ThisExpression {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _result_ = bridge.es2panda._UpdateThisExpression(_context_, _origin_);
        return new ThisExpression(_result_);
    }
}

export class TypeNode extends Expression {
    getType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeNodeGetType(_context_, _instance_);
        return new Type(_result_);
    }

    annotations() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    annotationsConst() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    setAnnotations() {
        throw new Error("Param Type: ArenaVector<ir::AnnotationUsage *>");
    }
}

export class ETSNullType extends TypeNode {
    constructor(pointer: KNativePointer) {
       assertValidPeer(pointer, 62)
       super(pointer)
       console.warn("Warning: stub node ETSNullType")
   }
   static createETSNullType(): ETSNullType {
       return new ETSNullType(global.generatedEs2panda._CreateETSNullTypeIr(global.context))
   }
   static updateETSNullType(original: ETSNullType): ETSNullType {
       return new ETSNullType(global.generatedEs2panda._UpdateETSNullTypeIr(global.context, passNode(original)))
   }
}

export class TypeofExpression extends Expression {
    static create(argument: Expression): TypeofExpression {
        let _context_ = global.context;
        let _argument_ = argument.instance;
        let _result_ = bridge.es2panda._CreateTypeofExpression(_context_, _argument_);
        return new TypeofExpression(_result_);
    }

    static update(origin: TypeofExpression, argument: Expression): TypeofExpression {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _argument_ = argument.instance;
        let _result_ = bridge.es2panda._UpdateTypeofExpression(_context_, _origin_, _argument_);
        return new TypeofExpression(_result_);
    }

    argumentConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeofExpressionArgumentConst(_context_, _instance_);
        return new Expression(_result_);
    }
}

export class UnaryExpression extends Expression {
    static create(argument: Expression, unaryOperator: TokenType): UnaryExpression {
        let _context_ = global.context;
        let _argument_ = argument.instance;
        let _unaryOperator_ = unaryOperator;
        let _result_ = bridge.es2panda._CreateUnaryExpression(_context_, _argument_, _unaryOperator_);
        return new UnaryExpression(_result_);
    }

    static update(origin: UnaryExpression, argument: Expression, unaryOperator: TokenType): UnaryExpression {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _argument_ = argument.instance;
        let _unaryOperator_ = unaryOperator;
        let _result_ = bridge.es2panda._UpdateUnaryExpression(_context_, _origin_, _argument_, _unaryOperator_);
        return new UnaryExpression(_result_);
    }

    operatorTypeConst(): TokenType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._UnaryExpressionOperatorTypeConst(_context_, _instance_);
        return _result_;
    }

    argument(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._UnaryExpressionArgument(_context_, _instance_);
        return new Expression(_result_);
    }

    argumentConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._UnaryExpressionArgumentConst(_context_, _instance_);
        return new Expression(_result_);
    }
}

export class UpdateExpression extends Expression {
    static create(argument: Expression, updateOperator: TokenType, isPrefix: boolean): UpdateExpression {
        let _context_ = global.context;
        let _argument_ = argument.instance;
        let _updateOperator_ = updateOperator;
        let _isPrefix_ = isPrefix;
        let _result_ = bridge.es2panda._CreateUpdateExpression(_context_, _argument_, _updateOperator_, _isPrefix_);
        return new UpdateExpression(_result_);
    }

    static update(origin: UpdateExpression, argument: Expression, updateOperator: TokenType, isPrefix: boolean): UpdateExpression {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _argument_ = argument.instance;
        let _updateOperator_ = updateOperator;
        let _isPrefix_ = isPrefix;
        let _result_ = bridge.es2panda._UpdateUpdateExpression(_context_, _origin_, _argument_, _updateOperator_, _isPrefix_);
        return new UpdateExpression(_result_);
    }

    operatorTypeConst(): TokenType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._UpdateExpressionOperatorTypeConst(_context_, _instance_);
        return _result_;
    }

    argument(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._UpdateExpressionArgument(_context_, _instance_);
        return new Expression(_result_);
    }

    argumentConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._UpdateExpressionArgumentConst(_context_, _instance_);
        return new Expression(_result_);
    }

    isPrefixConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._UpdateExpressionIsPrefixConst(_context_, _instance_);
        return _result_;
    }
}

export class YieldExpression extends Expression {
    static create(argument: Expression, isDelegate: boolean): YieldExpression {
        let _context_ = global.context;
        let _argument_ = argument.instance;
        let _isDelegate_ = isDelegate;
        let _result_ = bridge.es2panda._CreateYieldExpression(_context_, _argument_, _isDelegate_);
        return new YieldExpression(_result_);
    }

    static update(origin: YieldExpression, argument: Expression, isDelegate: boolean): YieldExpression {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _argument_ = argument.instance;
        let _isDelegate_ = isDelegate;
        let _result_ = bridge.es2panda._UpdateYieldExpression(_context_, _origin_, _argument_, _isDelegate_);
        return new YieldExpression(_result_);
    }

    hasDelegateConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._YieldExpressionHasDelegateConst(_context_, _instance_);
        return _result_;
    }

    argumentConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._YieldExpressionArgumentConst(_context_, _instance_);
        return new Expression(_result_);
    }
}

export class AnnotationAllowed_TypedStatement extends TypedStatement {
    annotations() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    annotationsConst() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    setAnnotations() {
        throw new Error("Param Type: ArenaVector<ir::AnnotationUsage *>");
    }
}

export class CatchClause extends TypedStatement {
    static create(param: Expression, body: BlockStatement): CatchClause {
        let _context_ = global.context;
        let _param_ = param.instance;
        let _body_ = body.instance;
        let _result_ = bridge.es2panda._CreateCatchClause(_context_, _param_, _body_);
        return new CatchClause(_result_);
    }

    static update(origin: CatchClause, param: Expression, body: BlockStatement): CatchClause {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _param_ = param.instance;
        let _body_ = body.instance;
        let _result_ = bridge.es2panda._UpdateCatchClause(_context_, _origin_, _param_, _body_);
        return new CatchClause(_result_);
    }

    param(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._CatchClauseParam(_context_, _instance_);
        return new Expression(_result_);
    }

    paramConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._CatchClauseParamConst(_context_, _instance_);
        return new Expression(_result_);
    }

    body(): BlockStatement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._CatchClauseBody(_context_, _instance_);
        return new BlockStatement(_result_);
    }

    bodyConst(): BlockStatement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._CatchClauseBodyConst(_context_, _instance_);
        return new BlockStatement(_result_);
    }

    setScope(scope: CatchScope) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _scope_ = scope.instance;
        bridge.es2panda._CatchClauseSetScope(_context_, _instance_, _scope_);
    }

    isDefaultCatchClauseConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._CatchClauseIsDefaultCatchClauseConst(_context_, _instance_);
        return _result_;
    }

    tsTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._CatchClauseTsTypeConst(_context_, _instance_);
        return new Type(_result_);
    }

    tsType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._CatchClauseTsType(_context_, _instance_);
        return new Type(_result_);
    }

    setTsType(tsType: Type): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _tsType_ = tsType.instance;
        let _result_ = bridge.es2panda._CatchClauseSetTsType(_context_, _instance_, _tsType_);
        return new Type(_result_);
    }
}

export class ClassElement extends TypedStatement {
    id(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassElementId(_context_, _instance_);
        return new Identifier(_result_);
    }

    idConst(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassElementIdConst(_context_, _instance_);
        return new Identifier(_result_);
    }

    get key(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassElementKey(_context_, _instance_);
        return new Expression(_result_);
    }

    keyConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassElementKeyConst(_context_, _instance_);
        return new Expression(_result_);
    }

    get value(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassElementValue(_context_, _instance_);
        return new Expression(_result_);
    }

    setValue(value: Expression) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _value_ = value.instance;
        bridge.es2panda._ClassElementSetValue(_context_, _instance_, _value_);
    }

    valueConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassElementValueConst(_context_, _instance_);
        return new Expression(_result_);
    }

    isPrivateElementConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassElementIsPrivateElementConst(_context_, _instance_);
        return _result_;
    }

    decoratorsConst() {
        throw new Error("Return Type: ArenaVector<Decorator *>");
    }

    isComputedConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassElementIsComputedConst(_context_, _instance_);
        return _result_;
    }

    addDecorator(decorator: Decorator) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _decorator_ = decorator.instance;
        bridge.es2panda._ClassElementAddDecorator(_context_, _instance_, _decorator_);
    }

    toPrivateFieldKindConst(isStatic: boolean): PrivateFieldKind {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _isStatic_ = isStatic;
        let _result_ = bridge.es2panda._ClassElementToPrivateFieldKindConst(_context_, _instance_, _isStatic_);
        return _result_;
    }

    tsTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassElementTsTypeConst(_context_, _instance_);
        return new Type(_result_);
    }

    tsType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassElementTsType(_context_, _instance_);
        return new Type(_result_);
    }

    setTsType(tsType: Type): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _tsType_ = tsType.instance;
        let _result_ = bridge.es2panda._ClassElementSetTsType(_context_, _instance_, _tsType_);
        return new Type(_result_);
    }
}

export class TSEnumDeclaration extends TypedStatement {
    static create() {
        throw new Error("Param Type: ArenaVector<AstNode *>");
    }

    static update() {
        throw new Error("Param Type: ArenaVector<AstNode *>");
    }

    setScope(scope: LocalScope) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _scope_ = scope.instance;
        bridge.es2panda._TSEnumDeclarationSetScope(_context_, _instance_, _scope_);
    }

    keyConst(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSEnumDeclarationKeyConst(_context_, _instance_);
        return new Identifier(_result_);
    }

    key(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSEnumDeclarationKey(_context_, _instance_);
        return new Identifier(_result_);
    }

    membersConst() {
        throw new Error("Return Type: ArenaVector<AstNode *>");
    }

    internalNameConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSEnumDeclarationInternalNameConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    setInternalName(internalName: string) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _internalName_ = passString(internalName);
        bridge.es2panda._TSEnumDeclarationSetInternalName(_context_, _instance_, _internalName_);
    }

    boxedClassConst(): ClassDefinition {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSEnumDeclarationBoxedClassConst(_context_, _instance_);
        return new ClassDefinition(_result_);
    }

    setBoxedClass(wrapperClass: ClassDefinition) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _wrapperClass_ = wrapperClass.instance;
        bridge.es2panda._TSEnumDeclarationSetBoxedClass(_context_, _instance_, _wrapperClass_);
    }

    isConstConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSEnumDeclarationIsConstConst(_context_, _instance_);
        return _result_;
    }

    decoratorsConst() {
        throw new Error("Return Type: ArenaVector<Decorator *>");
    }

    tsTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSEnumDeclarationTsTypeConst(_context_, _instance_);
        return new Type(_result_);
    }

    tsType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSEnumDeclarationTsType(_context_, _instance_);
        return new Type(_result_);
    }

    setTsType(tsType: Type): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _tsType_ = tsType.instance;
        let _result_ = bridge.es2panda._TSEnumDeclarationSetTsType(_context_, _instance_, _tsType_);
        return new Type(_result_);
    }
}

export class VariableDeclarator extends TypedStatement {
    // static create(flag: VariableDeclaratorFlag, ident: Expression): VariableDeclarator {
    //     let _context_ = global.context;
    //     let _flag_ = flag;
    //     let _ident_ = ident.instance;
    //     let _result_ = bridge.es2panda._CreateVariableDeclarator(_context_, _flag_, _ident_);
    //     return new VariableDeclarator(_result_);
    // }

    // static update(origin: VariableDeclarator, flag: VariableDeclaratorFlag, ident: Expression): VariableDeclarator {
    //     let _context_ = global.context;
    //     let _origin_ = origin.instance;
    //     let _flag_ = flag;
    //     let _ident_ = ident.instance;
    //     let _result_ = bridge.es2panda._UpdateVariableDeclarator(_context_, _origin_, _flag_, _ident_);
    //     return new VariableDeclarator(_result_);
    // }
    constructor(peer: KPtr) {
        assertValidPeer(peer, Es2pandaAstNodeType.AST_NODE_TYPE_VARIABLE_DECLARATOR)
        super(peer)
        this.name = unpackNonNullableNode(global.generatedEs2panda._VariableDeclaratorId(global.context, this.peer))
    }

    static create(
        flag: Es2pandaVariableDeclaratorFlag,
        name: Identifier,
        initializer: AstNode | undefined
    ): VariableDeclarator {
        const peer = global.generatedEs2panda._CreateVariableDeclarator(
            global.context,
            flag,
            passNode(name)
        )
        if (initializer !== undefined) {
            global.generatedEs2panda._VariableDeclaratorSetInit(global.context, peer, initializer.peer)
        }
        return new VariableDeclarator(peer)
    }

    readonly name: Identifier
    static create1(flag: VariableDeclaratorFlag, ident: Expression, init: Expression): VariableDeclarator {
        let _context_ = global.context;
        let _flag_ = flag;
        let _ident_ = ident.instance;
        let _init_ = init.instance;
        let _result_ = bridge.es2panda._CreateVariableDeclarator1(_context_, _flag_, _ident_, _init_);
        return new VariableDeclarator(_result_);
    }

    static update1(origin: VariableDeclarator, flag: VariableDeclaratorFlag, ident: Expression, init: Expression): VariableDeclarator {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _flag_ = flag;
        let _ident_ = ident.instance;
        let _init_ = init.instance;
        let _result_ = bridge.es2panda._UpdateVariableDeclarator1(_context_, _origin_, _flag_, _ident_, _init_);
        return new VariableDeclarator(_result_);
    }

    init(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._VariableDeclaratorInit(_context_, _instance_);
        return new Expression(_result_);
    }

    initConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._VariableDeclaratorInitConst(_context_, _instance_);
        return new Expression(_result_);
    }

    setInit(init: Expression) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _init_ = init.instance;
        bridge.es2panda._VariableDeclaratorSetInit(_context_, _instance_, _init_);
    }

    id(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._VariableDeclaratorId(_context_, _instance_);
        return new Expression(_result_);
    }

    idConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._VariableDeclaratorIdConst(_context_, _instance_);
        return new Expression(_result_);
    }

    flag(): VariableDeclaratorFlag {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._VariableDeclaratorFlag(_context_, _instance_);
        return _result_;
    }

    tsTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._VariableDeclaratorTsTypeConst(_context_, _instance_);
        return new Type(_result_);
    }

    tsType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._VariableDeclaratorTsType(_context_, _instance_);
        return new Type(_result_);
    }

    setTsType(tsType: Type): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _tsType_ = tsType.instance;
        let _result_ = bridge.es2panda._VariableDeclaratorSetTsType(_context_, _instance_, _tsType_);
        return new Type(_result_);
    }
}

export class AnnotatedExpression extends Annotated_Expression {
    typeAnnotationConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._AnnotatedExpressionTypeAnnotationConst(_context_, _instance_);
        return new TypeNode(_result_);
    }

    setTsTypeAnnotation(typeAnnotation: TypeNode) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _typeAnnotation_ = typeAnnotation.instance;
        bridge.es2panda._AnnotatedExpressionSetTsTypeAnnotation(_context_, _instance_, _typeAnnotation_);
    }
}

export class ArrowFunctionExpression extends AnnotationAllowed_Expression {
    static create(func: ScriptFunction): ArrowFunctionExpression {
        let _context_ = global.context;
        let _func_ = func.instance;
        let _result_ = bridge.es2panda._CreateArrowFunctionExpression(_context_, _func_);
        return new ArrowFunctionExpression(_result_);
    }

    static update(origin: ArrowFunctionExpression, func: ScriptFunction): ArrowFunctionExpression {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _func_ = func.instance;
        let _result_ = bridge.es2panda._UpdateArrowFunctionExpression(_context_, _origin_, _func_);
        return new ArrowFunctionExpression(_result_);
    }

    static create1() {
        throw new Error("Param Type: ArrowFunctionExpression");
    }

    static update1() {
        throw new Error("Param Type: ArrowFunctionExpression");
    }

    get scriptFunctionConst(): ScriptFunction {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ArrowFunctionExpressionFunctionConst(_context_, _instance_);
        return new ScriptFunction(_result_);
    }

    get scriptFunction(): ScriptFunction {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ArrowFunctionExpressionFunction(_context_, _instance_);
        return new ScriptFunction(_result_);
    }

    createTypeAnnotation(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ArrowFunctionExpressionCreateTypeAnnotation(_context_, _instance_);
        return new TypeNode(_result_);
    }

    createReturnNodeFromType(returnType: Type): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _returnType_ = returnType.instance;
        let _result_ = bridge.es2panda._ArrowFunctionExpressionCreateReturnNodeFromType(_context_, _instance_, _returnType_);
        return new TypeNode(_result_);
    }

    isVarFromSubscopeConst(_var_: Variable): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let __var__ = _var_.instance;
        let _result_ = bridge.es2panda._ArrowFunctionExpressionIsVarFromSubscopeConst(_context_, _instance_, __var__);
        return _result_;
    }

    annotations() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    annotationsConst() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    setAnnotations() {
        throw new Error("Param Type: ArenaVector<ir::AnnotationUsage *>");
    }
}

export class ETSParameterExpression extends AnnotationAllowed_Expression {
    // static create(identOrSpread: AnnotatedExpression, initializer: Expression): ETSParameterExpression {
    //     let _context_ = global.context;
    //     let _identOrSpread_ = identOrSpread.instance;
    //     let _initializer_ = initializer.instance;
    //     let _result_ = bridge.es2panda._CreateETSParameterExpression(_context_, _identOrSpread_, _initializer_);
    //     return new ETSParameterExpression(_result_);
    // }

    // static update(origin: ETSParameterExpression, identOrSpread: AnnotatedExpression, initializer: Expression): ETSParameterExpression {
    //     let _context_ = global.context;
    //     let _origin_ = origin.instance;
    //     let _identOrSpread_ = identOrSpread.instance;
    //     let _initializer_ = initializer.instance;
    //     let _result_ = bridge.es2panda._UpdateETSParameterExpression(_context_, _origin_, _identOrSpread_, _initializer_);
    //     return new ETSParameterExpression(_result_);
    // }

    static create(
        identifier: Identifier,
        initializer: AstNode | undefined
    ): ETSParameterExpression {
        return new ETSParameterExpression(
            global.generatedEs2panda._CreateETSParameterExpression(
                global.context,
                passNode(identifier),
                passNode(initializer)
            )
        )
    }

    get annotations(): AnnotationUsageIr[] {
        return unpackNodeArray(global.es2panda._ETSParameterExpressionAnnotations(
            global.context, 
            this.peer, 
            nullptr
        )) as AnnotationUsageIr[];
    }

    set annotations(newAnnotations: AnnotationUsageIr[]) {
        global.es2panda._ETSParameterExpressionSetAnnotations(
            global.context, 
            this.peer, 
            passNodeArray(newAnnotations),
            newAnnotations.length
        );
    }

    nameConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSParameterExpressionNameConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    identConst(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSParameterExpressionIdentConst(_context_, _instance_);
        return new Identifier(_result_);
    }

    ident(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSParameterExpressionIdent(_context_, _instance_);
        return new Identifier(_result_);
    }

    restParameterConst(): SpreadElement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSParameterExpressionRestParameterConst(_context_, _instance_);
        return new SpreadElement(_result_);
    }

    restParameter(): SpreadElement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSParameterExpressionRestParameter(_context_, _instance_);
        return new SpreadElement(_result_);
    }

    initializerConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSParameterExpressionInitializerConst(_context_, _instance_);
        return new Expression(_result_);
    }

    initializer(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSParameterExpressionInitializer(_context_, _instance_);
        return new Expression(_result_);
    }

    setLexerSaved(s: string) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _s_ = passString(s);
        bridge.es2panda._ETSParameterExpressionSetLexerSaved(_context_, _instance_, _s_);
    }

    lexerSavedConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSParameterExpressionLexerSavedConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    variableConst(): Variable {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSParameterExpressionVariableConst(_context_, _instance_);
        return new Variable(_result_);
    }

    setVariable(variable: Variable) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _variable_ = variable.instance;
        bridge.es2panda._ETSParameterExpressionSetVariable(_context_, _instance_, _variable_);
    }

    typeAnnotationConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSParameterExpressionTypeAnnotationConst(_context_, _instance_);
        return new TypeNode(_result_);
    }

    typeAnnotation(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSParameterExpressionTypeAnnotation(_context_, _instance_);
        return new TypeNode(_result_);
    }

    setTsTypeAnnotation(typeAnnotation: TypeNode) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _typeAnnotation_ = typeAnnotation.instance;
        bridge.es2panda._ETSParameterExpressionSetTsTypeAnnotation(_context_, _instance_, _typeAnnotation_);
    }

    isDefaultConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSParameterExpressionIsDefaultConst(_context_, _instance_);
        return _result_;
    }

    isRestParameterConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSParameterExpressionIsRestParameterConst(_context_, _instance_);
        return _result_;
    }

    getRequiredParamsConst(): number {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSParameterExpressionGetRequiredParamsConst(_context_, _instance_);
        return _result_;
    }

    setRequiredParams(value: number) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _value_ = value;
        bridge.es2panda._ETSParameterExpressionSetRequiredParams(_context_, _instance_, _value_);
    }

    setInitializer(initExpr: Expression) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _initExpr_ = initExpr.instance;
        bridge.es2panda._ETSParameterExpressionSetInitializer(_context_, _instance_, _initExpr_);
    }

    annotationsConst() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    setAnnotations() {
        throw new Error("Param Type: ArenaVector<ir::AnnotationUsage *>");
    }
}

export class TSInterfaceDeclaration extends AnnotationAllowed_TypedStatement {
    constructor(peer: KPtr) {
        assertValidPeer(peer, Es2pandaAstNodeType.AST_NODE_TYPE_TS_INTERFACE_DECLARATION)
        super(peer)
    }

    static create(
        extendsParams: readonly AstNode[],
        id: AstNode,
        typeParams: AstNode,
        body: AstNode,
        isStatic: KBoolean,
        isExternal: KBoolean,
    ): TSInterfaceDeclaration {
        return new TSInterfaceDeclaration(
            global.generatedEs2panda._CreateTSInterfaceDeclaration(
                global.context,
                passNodeArray(extendsParams),
                extendsParams.length,
                passNode(id),
                passNode(typeParams),
                passNode(body),
                isStatic,
                isExternal,
            )
        )
    }

    setScope(scope: LocalScope) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _scope_ = scope.instance;
        bridge.es2panda._TSInterfaceDeclarationSetScope(_context_, _instance_, _scope_);
    }

    body(): TSInterfaceBody {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSInterfaceDeclarationBody(_context_, _instance_);
        return new TSInterfaceBody(_result_);
    }

    bodyConst(): TSInterfaceBody {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSInterfaceDeclarationBodyConst(_context_, _instance_);
        return new TSInterfaceBody(_result_);
    }

    id(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSInterfaceDeclarationId(_context_, _instance_);
        return new Identifier(_result_);
    }

    idConst(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSInterfaceDeclarationIdConst(_context_, _instance_);
        return new Identifier(_result_);
    }

    internalNameConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSInterfaceDeclarationInternalNameConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    setInternalName(internalName: string) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _internalName_ = passString(internalName);
        bridge.es2panda._TSInterfaceDeclarationSetInternalName(_context_, _instance_, _internalName_);
    }

    isStaticConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSInterfaceDeclarationIsStaticConst(_context_, _instance_);
        return _result_;
    }

    isFromExternalConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSInterfaceDeclarationIsFromExternalConst(_context_, _instance_);
        return _result_;
    }

    typeParamsConst(): TSTypeParameterDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSInterfaceDeclarationTypeParamsConst(_context_, _instance_);
        return new TSTypeParameterDeclaration(_result_);
    }

    typeParams(): TSTypeParameterDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSInterfaceDeclarationTypeParams(_context_, _instance_);
        return new TSTypeParameterDeclaration(_result_);
    }

    extends() {
        throw new Error("Return Type: ArenaVector<TSInterfaceHeritage *>");
    }

    extendsConst() {
        throw new Error("Return Type: ArenaVector<TSInterfaceHeritage *>");
    }

    decoratorsConst() {
        throw new Error("Return Type: ArenaVector<Decorator *>");
    }

    getAnonClass(): ClassDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSInterfaceDeclarationGetAnonClass(_context_, _instance_);
        return new ClassDeclaration(_result_);
    }

    getAnonClassConst(): ClassDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSInterfaceDeclarationGetAnonClassConst(_context_, _instance_);
        return new ClassDeclaration(_result_);
    }

    setAnonClass(anonClass: ClassDeclaration) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _anonClass_ = anonClass.instance;
        bridge.es2panda._TSInterfaceDeclarationSetAnonClass(_context_, _instance_, _anonClass_);
    }

    tsTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSInterfaceDeclarationTsTypeConst(_context_, _instance_);
        return new Type(_result_);
    }

    tsType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSInterfaceDeclarationTsType(_context_, _instance_);
        return new Type(_result_);
    }

    setTsType(tsType: Type): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _tsType_ = tsType.instance;
        let _result_ = bridge.es2panda._TSInterfaceDeclarationSetTsType(_context_, _instance_, _tsType_);
        return new Type(_result_);
    }

    annotations() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    annotationsConst() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    setAnnotations() {
        throw new Error("Param Type: ArenaVector<ir::AnnotationUsage *>");
    }
}

export class AnnotationAllowed_ClassElement extends ClassElement {
    // get annotations() {
    //     throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    // }

    annotationsConst() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    // set annotations() {
    //     throw new Error("Param Type: ArenaVector<ir::AnnotationUsage *>");
    // }
}

export class ClassStaticBlock extends ClassElement {
    static create(value: Expression): ClassStaticBlock {
        let _context_ = global.context;
        let _value_ = value.instance;
        let _result_ = bridge.es2panda._CreateClassStaticBlock(_context_, _value_);
        return new ClassStaticBlock(_result_);
    }

    static update(origin: ClassStaticBlock, value: Expression): ClassStaticBlock {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _value_ = value.instance;
        let _result_ = bridge.es2panda._UpdateClassStaticBlock(_context_, _origin_, _value_);
        return new ClassStaticBlock(_result_);
    }

    function(): ScriptFunction {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassStaticBlockFunction(_context_, _instance_);
        return new ScriptFunction(_result_);
    }

    functionConst(): ScriptFunction {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassStaticBlockFunctionConst(_context_, _instance_);
        return new ScriptFunction(_result_);
    }

    nameConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassStaticBlockNameConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }
}

export class MethodDefinition extends ClassElement {
        constructor(peer: KPtr, key?: KPtr) {
            assertValidPeer(peer, Es2pandaAstNodeType.AST_NODE_TYPE_METHOD_DEFINITION)
            super(peer)
            this.kind = global.generatedEs2panda._MethodDefinitionKindConst(global.context, this.peer);
            this.scriptFunction = unpackNonNullableNode(global.generatedEs2panda._MethodDefinitionFunction(global.context, this.peer))
            assertValidPeer(this.scriptFunction.peer, Es2pandaAstNodeType.AST_NODE_TYPE_SCRIPT_FUNCTION);
    
            // Somehow the scriptFunction cannot attach method's key to its ident after checker
            if (key) {
                assertValidPeer(key, Es2pandaAstNodeType.AST_NODE_TYPE_IDENTIFIER);
                const _name = unpackNonNullableNode(key);
                this.scriptFunction = this.scriptFunction.setIdent(_name as Identifier);
            }
    
            this.name = unpackNonNullableNode(global.generatedEs2panda._ScriptFunctionId(global.context, this.scriptFunction.peer))
            this.kind = global.generatedEs2panda._MethodDefinitionKindConst(global.context, this.peer)
        }
    
        static create(
            kind: Es2pandaMethodDefinitionKind,
            key: AstNode,
            value: AstNode,
            modifiers: KInt,
            isComputed: boolean
        ): MethodDefinition {
            return new MethodDefinition(
                global.generatedEs2panda._CreateMethodDefinition(
                    global.context,
                    kind,
                    passNode(key),
                    passNode(value),
                    modifiers,
                    isComputed
                ),
                key.peer
            )
        }
    
        // TODO: does not work
        isConstructor(): boolean {
            return global.generatedEs2panda._MethodDefinitionIsConstructorConst(global.context, this.peer);
        }
    
        readonly kind: Es2pandaMethodDefinitionKind;
        readonly scriptFunction: ScriptFunction
        readonly name: Identifier

    // static create(kind: MethodDefinitionKind, key: Expression, value: Expression, modifiers: ModifierFlags, isComputed: boolean): MethodDefinition {
    //     let _context_ = global.context;
    //     let _kind_ = kind;
    //     let _key_ = key.instance;
    //     let _value_ = value.instance;
    //     let _modifiers_ = modifiers;
    //     let _isComputed_ = isComputed;
    //     let _result_ = bridge.es2panda._CreateMethodDefinition(_context_, _kind_, _key_, _value_, _modifiers_, _isComputed_);
    //     return new MethodDefinition(_result_);
    // }

    static update(origin: MethodDefinition, kind: MethodDefinitionKind, key: Expression, value: Expression, modifiers: ModifierFlags, isComputed: boolean): MethodDefinition {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _kind_ = kind;
        let _key_ = key.instance;
        let _value_ = value.instance;
        let _modifiers_ = modifiers;
        let _isComputed_ = isComputed;
        let _result_ = bridge.es2panda._UpdateMethodDefinition(_context_, _origin_, _kind_, _key_, _value_, _modifiers_, _isComputed_);
        return new MethodDefinition(_result_);
    }

    kindConst(): MethodDefinitionKind {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._MethodDefinitionKindConst(_context_, _instance_);
        return _result_;
    }

    isConstructorConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._MethodDefinitionIsConstructorConst(_context_, _instance_);
        return _result_;
    }

    isExtensionMethodConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._MethodDefinitionIsExtensionMethodConst(_context_, _instance_);
        return _result_;
    }

    overloadsConst() {
        throw new Error("Return Type: OverloadsT");
    }

    baseOverloadMethodConst(): MethodDefinition {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._MethodDefinitionBaseOverloadMethodConst(_context_, _instance_);
        return new MethodDefinition(_result_);
    }

    baseOverloadMethod(): MethodDefinition {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._MethodDefinitionBaseOverloadMethod(_context_, _instance_);
        return new MethodDefinition(_result_);
    }

    asyncPairMethodConst(): MethodDefinition {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._MethodDefinitionAsyncPairMethodConst(_context_, _instance_);
        return new MethodDefinition(_result_);
    }

    asyncPairMethod(): MethodDefinition {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._MethodDefinitionAsyncPairMethod(_context_, _instance_);
        return new MethodDefinition(_result_);
    }

    setOverloads() {
        throw new Error("Param Type: OverloadsT");
    }

    clearOverloads() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._MethodDefinitionClearOverloads(_context_, _instance_);
    }

    addOverload(overload: MethodDefinition) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _overload_ = overload.instance;
        bridge.es2panda._MethodDefinitionAddOverload(_context_, _instance_, _overload_);
    }

    setBaseOverloadMethod(baseOverloadMethod: MethodDefinition) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _baseOverloadMethod_ = baseOverloadMethod.instance;
        bridge.es2panda._MethodDefinitionSetBaseOverloadMethod(_context_, _instance_, _baseOverloadMethod_);
    }

    setAsyncPairMethod(method: MethodDefinition) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _method_ = method.instance;
        bridge.es2panda._MethodDefinitionSetAsyncPairMethod(_context_, _instance_, _method_);
    }

    hasOverload(overload: MethodDefinition): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _overload_ = overload.instance;
        let _result_ = bridge.es2panda._MethodDefinitionHasOverload(_context_, _instance_, _overload_);
        return _result_;
    }

    function(): ScriptFunction {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._MethodDefinitionFunction(_context_, _instance_);
        return new ScriptFunction(_result_);
    }

    functionConst(): ScriptFunction {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._MethodDefinitionFunctionConst(_context_, _instance_);
        return new ScriptFunction(_result_);
    }

    resolveReferencesConst() {
        throw new Error("Param Type: NodeTraverser");
    }
}

export class BigIntLiteral extends Literal {
    static create(src: string): BigIntLiteral {
        let _context_ = global.context;
        let _src_ = passString(src);
        let _result_ = bridge.es2panda._CreateBigIntLiteral(_context_, _src_);
        return new BigIntLiteral(_result_);
    }

    static update(origin: BigIntLiteral, src: string): BigIntLiteral {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _src_ = passString(src);
        let _result_ = bridge.es2panda._UpdateBigIntLiteral(_context_, _origin_, _src_);
        return new BigIntLiteral(_result_);
    }

    strConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._BigIntLiteralStrConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }
}

export class BooleanLiteral extends Literal {
    static create(value: boolean): BooleanLiteral {
        let _context_ = global.context;
        let _value_ = value;
        let _result_ = bridge.es2panda._CreateBooleanLiteral(_context_, _value_);
        return new BooleanLiteral(_result_);
    }

    static update(origin: BooleanLiteral, value: boolean): BooleanLiteral {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _value_ = value;
        let _result_ = bridge.es2panda._UpdateBooleanLiteral(_context_, _origin_, _value_);
        return new BooleanLiteral(_result_);
    }

    valueConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._BooleanLiteralValueConst(_context_, _instance_);
        return _result_;
    }
}

export class CharLiteral extends Literal {
    static create(): CharLiteral {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateCharLiteral(_context_);
        return new CharLiteral(_result_);
    }

    static update(origin: CharLiteral): CharLiteral {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _result_ = bridge.es2panda._UpdateCharLiteral(_context_, _origin_);
        return new CharLiteral(_result_);
    }

    static create1(character: number): CharLiteral {
        let _context_ = global.context;
        let _character_ = character;
        let _result_ = bridge.es2panda._CreateCharLiteral1(_context_, _character_);
        return new CharLiteral(_result_);
    }

    static update1(origin: CharLiteral, character: number): CharLiteral {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _character_ = character;
        let _result_ = bridge.es2panda._UpdateCharLiteral1(_context_, _origin_, _character_);
        return new CharLiteral(_result_);
    }

    charConst(): number {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._CharLiteralCharConst(_context_, _instance_);
        return _result_;
    }
}

export class NullLiteral extends Literal {
    static create(): NullLiteral {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateNullLiteral(_context_);
        return new NullLiteral(_result_);
    }

    static update(origin: NullLiteral): NullLiteral {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _result_ = bridge.es2panda._UpdateNullLiteral(_context_, _origin_);
        return new NullLiteral(_result_);
    }
}

export class NumberLiteral extends Literal {
    constructor(peer: KPtr) {
        assertValidPeer(peer, Es2pandaAstNodeType.AST_NODE_TYPE_NUMBER_LITERAL)
        super(peer)
        this.value = 0.0
    }

    static create(
        value: number,
    ): NumberLiteral {
        return new NumberLiteral(
            global.es2panda._CreateNumberLiteral(
                global.context,
                value
            )
        )
    }

    protected override dumpMessage(): string {
        return ` <value: ${this.value}>`
    }

    readonly value: number = 0.0

    strConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._NumberLiteralStrConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    setInt(new_value: number): boolean {
        let _instance_ = this.instance;
        let _new_value_ = new_value;
        let _result_ = bridge.es2panda._SetNumberLiteralInt(_instance_, _new_value_);
        return _result_;
    }

    setLong(new_value: number): boolean {
        let _instance_ = this.instance;
        let _new_value_ = new_value;
        let _result_ = bridge.es2panda._SetNumberLiteralLong(_instance_, _new_value_);
        return _result_;
    }

    setDouble(new_value: number): boolean {
        let _instance_ = this.instance;
        let _new_value_ = new_value;
        let _result_ = bridge.es2panda._SetNumberLiteralDouble(_instance_, _new_value_);
        return _result_;
    }

    setFloat(new_value: number): boolean {
        let _instance_ = this.instance;
        let _new_value_ = new_value;
        let _result_ = bridge.es2panda._SetNumberLiteralFloat(_instance_, _new_value_);
        return _result_;
    }

    static createByInt(value: number): AstNode {
        let _context_ = global.context;
        let _value_ = value;
        let _result_ = bridge.es2panda._CreateNumberLiteral(_context_, _value_);
        return new AstNode(_result_);
    }

    static createByLong(value: number): AstNode {
        let _context_ = global.context;
        let _value_ = value;
        let _result_ = bridge.es2panda._CreateNumberLiteral1(_context_, _value_);
        return new AstNode(_result_);
    }

    static createByDouble(value: number): AstNode {
        let _context_ = global.context;
        let _value_ = value;
        let _result_ = bridge.es2panda._CreateNumberLiteral2(_context_, _value_);
        return new AstNode(_result_);
    }

    static createByFloat(value: number): AstNode {
        let _context_ = global.context;
        let _value_ = value;
        let _result_ = bridge.es2panda._CreateNumberLiteral3(_context_, _value_);
        return new AstNode(_result_);
    }

    static updateByInt(original: AstNode, value: number): AstNode {
        let _context_ = global.context;
        let _original_ = original.instance;
        let _value_ = value;
        let _result_ = bridge.es2panda._UpdateNumberLiteral(_context_, _original_, _value_);
        return new AstNode(_result_);
    }

    static updateByLong(original: AstNode, value: number): AstNode {
        let _context_ = global.context;
        let _original_ = original.instance;
        let _value_ = value;
        let _result_ = bridge.es2panda._UpdateNumberLiteral1(_context_, _original_, _value_);
        return new AstNode(_result_);
    }

    static updateByDouble(original: AstNode, value: number): AstNode {
        let _context_ = global.context;
        let _original_ = original.instance;
        let _value_ = value;
        let _result_ = bridge.es2panda._UpdateNumberLiteral2(_context_, _original_, _value_);
        return new AstNode(_result_);
    }

    static updateByFloat(original: AstNode, value: number): AstNode {
        let _context_ = global.context;
        let _original_ = original.instance;
        let _value_ = value;
        let _result_ = bridge.es2panda._UpdateNumberLiteral3(_context_, _original_, _value_);
        return new AstNode(_result_);
    }
}

export class RegExpLiteral extends Literal {
    static create(pattern: string, flags: RegExpFlags, flagsStr: string): RegExpLiteral {
        let _context_ = global.context;
        let _pattern_ = passString(pattern);
        let _flags_ = flags;
        let _flagsStr_ = passString(flagsStr);
        let _result_ = bridge.es2panda._CreateRegExpLiteral(_context_, _pattern_, _flags_, _flagsStr_);
        return new RegExpLiteral(_result_);
    }

    static update(origin: RegExpLiteral, pattern: string, flags: RegExpFlags, flagsStr: string): RegExpLiteral {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _pattern_ = passString(pattern);
        let _flags_ = flags;
        let _flagsStr_ = passString(flagsStr);
        let _result_ = bridge.es2panda._UpdateRegExpLiteral(_context_, _origin_, _pattern_, _flags_, _flagsStr_);
        return new RegExpLiteral(_result_);
    }

    patternConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._RegExpLiteralPatternConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    flagsConst(): RegExpFlags {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._RegExpLiteralFlagsConst(_context_, _instance_);
        return _result_;
    }
}

export class StringLiteral extends Literal {
    static create1(context: Context): StringLiteral {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateStringLiteral(_context_);
        return new StringLiteral(_result_);
    }

    static update1(origin: StringLiteral): StringLiteral {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _result_ = bridge.es2panda._UpdateStringLiteral(_context_, _origin_);
        return new StringLiteral(_result_);
    }

    static create(str: string): StringLiteral {
        let _context_ = global.context;
        let _str_ = passString(str);
        let _result_ = bridge.es2panda._CreateStringLiteral1(_context_, _str_);
        return new StringLiteral(_result_);
    }

    static update(origin: StringLiteral, str: string): StringLiteral {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _str_ = passString(str);
        let _result_ = bridge.es2panda._UpdateStringLiteral1(_context_, _origin_, _str_);
        return new StringLiteral(_result_);
    }

    get str(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._StringLiteralStrConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }
    protected override dumpMessage(): string {
        return ` <str: ${this.str}>`
    }
}

export class UndefinedLiteral extends Literal {
    static create(): UndefinedLiteral {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateUndefinedLiteral(_context_);
        return new UndefinedLiteral(_result_);
    }

    static update(origin: UndefinedLiteral): UndefinedLiteral {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _result_ = bridge.es2panda._UpdateUndefinedLiteral(_context_, _origin_);
        return new UndefinedLiteral(_result_);
    }
}

export class CallExpression extends MaybeOptionalExpression {
    constructor(peer: KPtr) {
        assertValidPeer(peer, Es2pandaAstNodeType.AST_NODE_TYPE_CALL_EXPRESSION)
        super(peer)
        this.expression = unpackNonNullableNode(
            global.generatedEs2panda._CallExpressionCallee(global.context, this.peer))
        this.arguments = unpackNodeArray(
            global.generatedEs2panda._CallExpressionArguments(global.context, this.peer))
        this.trailingBlock = unpackNode(
            global.generatedEs2panda._CallExpressionTrailingBlockConst(global.context, this.peer))
    }
    static create(
        expression: AstNode,
        typeParamsDecl: TSTypeParameterDeclaration | undefined,
        args: readonly AstNode[] | undefined,
        trailingBlock: AstNode | undefined = undefined
    ): CallExpression {
        const peer = global.generatedEs2panda._CreateCallExpression(
            global.context,
            passNode(expression),
            passNodeArray(args),
            args?.length ?? 0,
            passNode(typeParamsDecl),
            false,
            false
        )
        const call = new CallExpression(peer)
        if (trailingBlock) {
            global.generatedEs2panda._CallExpressionSetTrailingBlock(
                global.context, peer, trailingBlock?.peer
            )
        }
        return call
    }

    readonly expression: AstNode // Expression
    readonly arguments: readonly AstNode[]
    readonly trailingBlock: AstNode|undefined // BlockStatement

    calleeConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._CallExpressionCalleeConst(_context_, _instance_);
        return new Expression(_result_);
    }

    callee(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._CallExpressionCallee(_context_, _instance_);
        return new Expression(_result_);
    }

    setCallee(callee: Expression) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _callee_ = callee.instance;
        bridge.es2panda._CallExpressionSetCallee(_context_, _instance_, _callee_);
    }

    typeParamsConst(): TSTypeParameterInstantiation {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._CallExpressionTypeParamsConst(_context_, _instance_);
        return new TSTypeParameterInstantiation(_result_);
    }

    typeParams(): TSTypeParameterInstantiation {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._CallExpressionTypeParams(_context_, _instance_);
        return new TSTypeParameterInstantiation(_result_);
    }

    argumentsConst() {
        throw new Error("Return Type: ArenaVector<Expression *>");
    }

    // arguments() {
    //     throw new Error("Return Type: ArenaVector<Expression *>");
    // }

    hasTrailingCommaConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._CallExpressionHasTrailingCommaConst(_context_, _instance_);
        return _result_;
    }

    signature(): Signature {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._CallExpressionSignature(_context_, _instance_);
        return new Signature(_result_);
    }

    signatureConst(): Signature {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._CallExpressionSignatureConst(_context_, _instance_);
        return new Signature(_result_);
    }

    setSignature(signature: Signature) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _signature_ = signature.instance;
        bridge.es2panda._CallExpressionSetSignature(_context_, _instance_, _signature_);
    }

    setTypeParams(typeParams: TSTypeParameterInstantiation) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _typeParams_ = typeParams.instance;
        bridge.es2panda._CallExpressionSetTypeParams(_context_, _instance_, _typeParams_);
    }

    uncheckedTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._CallExpressionUncheckedTypeConst(_context_, _instance_);
        return new Type(_result_);
    }

    setUncheckedType(type: Type) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _type_ = type.instance;
        bridge.es2panda._CallExpressionSetUncheckedType(_context_, _instance_, _type_);
    }

    setTrailingBlock(block: BlockStatement) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _block_ = block.instance;
        bridge.es2panda._CallExpressionSetTrailingBlock(_context_, _instance_, _block_);
    }

    isExtensionAccessorCall(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._CallExpressionIsExtensionAccessorCall(_context_, _instance_);
        return _result_;
    }

    trailingBlockConst(): BlockStatement {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._CallExpressionTrailingBlockConst(_context_, _instance_);
        return new BlockStatement(_result_);
    }

    setIsTrailingBlockInNewLine(isNewLine: boolean) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _isNewLine_ = isNewLine;
        bridge.es2panda._CallExpressionSetIsTrailingBlockInNewLine(_context_, _instance_, _isNewLine_);
    }

    isTrailingBlockInNewLineConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._CallExpressionIsTrailingBlockInNewLineConst(_context_, _instance_);
        return _result_;
    }
}

export class MemberExpression extends MaybeOptionalExpression {
    static create(object: Expression, property: Expression, kind: MemberExpressionKind, computed: boolean, optional: boolean): MemberExpression {
        let _context_ = global.context;
        let _object_ = object.instance;
        let _property_ = property.instance;
        let _kind_ = kind;
        let _computed_ = computed;
        let _optional_ = optional;
        let _result_ = bridge.es2panda._CreateMemberExpression(_context_, _object_, _property_, _kind_, _computed_, _optional_);
        return new MemberExpression(_result_);
    }

    static update(origin: MemberExpression, object: Expression, property: Expression, kind: MemberExpressionKind, computed: boolean, optional: boolean): MemberExpression {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _object_ = object.instance;
        let _property_ = property.instance;
        let _kind_ = kind;
        let _computed_ = computed;
        let _optional_ = optional;
        let _result_ = bridge.es2panda._UpdateMemberExpression(_context_, _origin_, _object_, _property_, _kind_, _computed_, _optional_);
        return new MemberExpression(_result_);
    }
    protected override dumpMessage(): string {
        return ` <kind: ${this.kind}>`
    }
    get object(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._MemberExpressionObject(_context_, _instance_);
        return new Expression(_result_);
    }

    // get object(): AstNode {
    //     return unpackNonNullableNode(global.generatedEs2panda._MemberExpressionObject(global.context, this.peer))
    // }

    get objectConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._MemberExpressionObjectConst(_context_, _instance_);
        return new Expression(_result_);
    }

    setObject(object: Expression) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _object_ = object.instance;
        bridge.es2panda._MemberExpressionSetObject(_context_, _instance_, _object_);
    }

    setProperty(prop: Expression) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _prop_ = prop.instance;
        bridge.es2panda._MemberExpressionSetProperty(_context_, _instance_, _prop_);
    }

    get property(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._MemberExpressionProperty(_context_, _instance_);
        return new Expression(_result_);
    }

    get propertyConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._MemberExpressionPropertyConst(_context_, _instance_);
        return new Expression(_result_);
    }

    propVar(): LocalVariable {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._MemberExpressionPropVar(_context_, _instance_);
        return new LocalVariable(_result_);
    }

    propVarConst(): LocalVariable {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._MemberExpressionPropVarConst(_context_, _instance_);
        return new LocalVariable(_result_);
    }

    isComputedConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._MemberExpressionIsComputedConst(_context_, _instance_);
        return _result_;
    }

    get kind(): MemberExpressionKind {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._MemberExpressionKindConst(_context_, _instance_);
        return _result_;
    }

    get computed(): boolean {
        return global.generatedEs2panda._MemberExpressionIsComputedConst(global.context, this.peer)
    }

    get optional(): boolean {
        return false // todo: no corresponding method in es2panda
    }

    addMemberKind(kind: MemberExpressionKind) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _kind_ = kind;
        bridge.es2panda._MemberExpressionAddMemberKind(_context_, _instance_, _kind_);
    }

    hasMemberKindConst(kind: MemberExpressionKind): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _kind_ = kind;
        let _result_ = bridge.es2panda._MemberExpressionHasMemberKindConst(_context_, _instance_, _kind_);
        return _result_;
    }

    removeMemberKind(kind: MemberExpressionKind) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _kind_ = kind;
        bridge.es2panda._MemberExpressionRemoveMemberKind(_context_, _instance_, _kind_);
    }

    objTypeConst(): ETSObjectType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._MemberExpressionObjTypeConst(_context_, _instance_);
        return new ETSObjectType(_result_);
    }

    extensionAccessorReturnTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._MemberExpressionExtensionAccessorReturnTypeConst(_context_, _instance_);
        return new Type(_result_);
    }

    setExtensionAccessorReturnType(eaccReturnType: Type) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _eaccReturnType_ = eaccReturnType.instance;
        bridge.es2panda._MemberExpressionSetExtensionAccessorReturnType(_context_, _instance_, _eaccReturnType_);
    }

    setPropVar(propVar: LocalVariable) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _propVar_ = propVar.instance;
        bridge.es2panda._MemberExpressionSetPropVar(_context_, _instance_, _propVar_);
    }

    setObjectType(objType: ETSObjectType) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _objType_ = objType.instance;
        bridge.es2panda._MemberExpressionSetObjectType(_context_, _instance_, _objType_);
    }

    isIgnoreBoxConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._MemberExpressionIsIgnoreBoxConst(_context_, _instance_);
        return _result_;
    }

    setIgnoreBox() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._MemberExpressionSetIgnoreBox(_context_, _instance_);
    }

    uncheckedTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._MemberExpressionUncheckedTypeConst(_context_, _instance_);
        return new Type(_result_);
    }

    isPrivateReferenceConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._MemberExpressionIsPrivateReferenceConst(_context_, _instance_);
        return _result_;
    }

    getExtensionAccessorReturnType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._MemberExpressionGetExtensionAccessorReturnType(_context_, _instance_);
        return new Type(_result_);
    }

    compileToRegConst() {
        throw new Error("Param Type: compiler::PandaGen *");
    }

    compileToRegsConst() {
        throw new Error("Param Type: compiler::PandaGen *");
    }
}

export class ETSFunctionTypeIr extends TypeNode {
    static create() {
        throw new Error("Return Type: ir::ETSFunctionType *");
    }

    static update() {
        throw new Error("Return Type: ir::ETSFunctionType *");
    }

    setScope(scope: Scope) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _scope_ = scope.instance;
        bridge.es2panda._ETSFunctionTypeIrSetScope(_context_, _instance_, _scope_);
    }

    typeParamsConst(): TSTypeParameterDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSFunctionTypeIrTypeParamsConst(_context_, _instance_);
        return new TSTypeParameterDeclaration(_result_);
    }

    typeParams(): TSTypeParameterDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSFunctionTypeIrTypeParams(_context_, _instance_);
        return new TSTypeParameterDeclaration(_result_);
    }

    paramsConst() {
        throw new Error("Return Type: ArenaVector<ir::Expression *>");
    }

    returnTypeConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSFunctionTypeIrReturnTypeConst(_context_, _instance_);
        return new TypeNode(_result_);
    }

    returnType(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSFunctionTypeIrReturnType(_context_, _instance_);
        return new TypeNode(_result_);
    }

    functionalInterface(): TSInterfaceDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSFunctionTypeIrFunctionalInterface(_context_, _instance_);
        return new TSInterfaceDeclaration(_result_);
    }

    functionalInterfaceConst(): TSInterfaceDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSFunctionTypeIrFunctionalInterfaceConst(_context_, _instance_);
        return new TSInterfaceDeclaration(_result_);
    }

    setFunctionalInterface(functionalInterface: TSInterfaceDeclaration) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _functionalInterface_ = functionalInterface.instance;
        bridge.es2panda._ETSFunctionTypeIrSetFunctionalInterface(_context_, _instance_, _functionalInterface_);
    }

    flags(): ScriptFunctionFlags {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSFunctionTypeIrFlags(_context_, _instance_);
        return _result_;
    }

    isThrowingConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSFunctionTypeIrIsThrowingConst(_context_, _instance_);
        return _result_;
    }

    isRethrowingConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSFunctionTypeIrIsRethrowingConst(_context_, _instance_);
        return _result_;
    }

    isExtensionFunctionConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSFunctionTypeIrIsExtensionFunctionConst(_context_, _instance_);
        return _result_;
    }
}

export class ETSNullTypeIr extends TypeNode {
    static create() {
        throw new Error("Return Type: ir::ETSNullType *");
    }

    static update() {
        throw new Error("Return Type: ir::ETSNullType *");
    }
}

export class ETSPrimitiveType extends TypeNode {
    static create(type: PrimitiveType): ETSPrimitiveType {
        let _context_ = global.context;
        let _type_ = type;
        let _result_ = bridge.es2panda._CreateETSPrimitiveType(_context_, _type_);
        return new ETSPrimitiveType(_result_);
    }
    // koala
    // static create(
    //     type: Es2pandaPrimitiveType,
    // ): ETSPrimitiveType {
    //     return new ETSPrimitiveType(
    //         global.generatedEs2panda._CreateETSPrimitiveType(
    //             global.context,
    //             type
    //         )
    //     )
    // }
    static update(origin: ETSPrimitiveType, type: PrimitiveType): ETSPrimitiveType {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _type_ = type;
        let _result_ = bridge.es2panda._UpdateETSPrimitiveType(_context_, _origin_, _type_);
        return new ETSPrimitiveType(_result_);
    }

    get primitiveTypeConst(): PrimitiveType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSPrimitiveTypeGetPrimitiveTypeConst(_context_, _instance_);
        return _result_;
    }
    protected override dumpMessage(): string {
        // return ` <type: ${Es2pandaPrimitiveType[this.type]}>`
        return ""
    }
}

export class ETSTuple extends TypeNode {
    static create(): ETSTuple {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateETSTuple(_context_);
        return new ETSTuple(_result_);
    }

    static update(origin: ETSTuple): ETSTuple {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _result_ = bridge.es2panda._UpdateETSTuple(_context_, _origin_);
        return new ETSTuple(_result_);
    }

    static create1() {
        throw new Error("Param Type: TupleSizeType");
    }

    static update1() {
        throw new Error("Param Type: TupleSizeType");
    }

    static create2() {
        throw new Error("Param Type: ArenaVector<ir::TypeNode *>");
    }

    static update2() {
        throw new Error("Param Type: ArenaVector<ir::TypeNode *>");
    }

    getTupleSizeConst() {
        throw new Error("Return Type: TupleSizeType");
    }

    getTupleTypeAnnotationsListConst() {
        throw new Error("Return Type: ArenaVector<ir::TypeNode *>");
    }

    hasSpreadTypeConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSTupleHasSpreadTypeConst(_context_, _instance_);
        return _result_;
    }

    setSpreadType(newSpreadType: TypeNode) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _newSpreadType_ = newSpreadType.instance;
        bridge.es2panda._ETSTupleSetSpreadType(_context_, _instance_, _newSpreadType_);
    }

    setTypeAnnotationsList() {
        throw new Error("Param Type: ArenaVector<TypeNode *>");
    }

    static calculateLUBForTuple() {
        throw new Error("Param Type: ArenaVector<checker::Type *>");
    }
}

export class ETSTypeReference extends TypeNode {
        static createFromId(
            typeName: Identifier,
        ): ETSTypeReference {
            return new ETSTypeReference(
                global.generatedEs2panda._CreateETSTypeReference(
                    global.context,
                    ETSTypeReferencePart.create(typeName).peer
                )
            )
        }

    static create(part: ETSTypeReferencePart): ETSTypeReference {
        let _context_ = global.context;
        let _part_ = part.instance;
        let _result_ = bridge.es2panda._CreateETSTypeReference(_context_, _part_);
        return new ETSTypeReference(_result_);
    }

    static update(origin: ETSTypeReference, part: ETSTypeReferencePart): ETSTypeReference {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _part_ = part.instance;
        let _result_ = bridge.es2panda._UpdateETSTypeReference(_context_, _origin_, _part_);
        return new ETSTypeReference(_result_);
    }

    part(): ETSTypeReferencePart {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSTypeReferencePart(_context_, _instance_);
        return new ETSTypeReferencePart(_result_);
    }

    partConst(): ETSTypeReferencePart {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSTypeReferencePartConst(_context_, _instance_);
        return new ETSTypeReferencePart(_result_);
    }

    baseNameConst(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSTypeReferenceBaseNameConst(_context_, _instance_);
        return new Identifier(_result_);
    }
}

export class ETSTypeReferencePart extends TypeNode {
    
        // TODO: support type params and prev
        static create(
            typeName: Identifier,
            typeParamsDecl?: AstNode,
        ) {
            // typeName.setReference(true)
            // TODO: support type params and prev
            return new ETSTypeReferencePart(
                global.generatedEs2panda._CreateETSTypeReferencePart(
                    global.context,
                    passNode(typeName),
                    passNode(typeParamsDecl),
                    nullptr
                )
            )
        }

    static create2(name: Expression, typeParams: TSTypeParameterInstantiation, prev: ETSTypeReferencePart): ETSTypeReferencePart {
        let _context_ = global.context;
        let _name_ = name.instance;
        let _typeParams_ = typeParams.instance;
        let _prev_ = prev.instance;
        let _result_ = bridge.es2panda._CreateETSTypeReferencePart(_context_, _name_, _typeParams_, _prev_);
        return new ETSTypeReferencePart(_result_);
    }

    static update2(origin: ETSTypeReferencePart, name: Expression, typeParams: TSTypeParameterInstantiation, prev: ETSTypeReferencePart): ETSTypeReferencePart {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _name_ = name.instance;
        let _typeParams_ = typeParams.instance;
        let _prev_ = prev.instance;
        let _result_ = bridge.es2panda._UpdateETSTypeReferencePart(_context_, _origin_, _name_, _typeParams_, _prev_);
        return new ETSTypeReferencePart(_result_);
    }

    static create1(name: Expression): ETSTypeReferencePart {
        let _context_ = global.context;
        let _name_ = name.instance;
        let _result_ = bridge.es2panda._CreateETSTypeReferencePart1(_context_, _name_);
        return new ETSTypeReferencePart(_result_);
    }

    static update1(origin: ETSTypeReferencePart, name: Expression): ETSTypeReferencePart {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _name_ = name.instance;
        let _result_ = bridge.es2panda._UpdateETSTypeReferencePart1(_context_, _origin_, _name_);
        return new ETSTypeReferencePart(_result_);
    }

    previous(): ETSTypeReferencePart {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSTypeReferencePartPrevious(_context_, _instance_);
        return new ETSTypeReferencePart(_result_);
    }

    previousConst(): ETSTypeReferencePart {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSTypeReferencePartPreviousConst(_context_, _instance_);
        return new ETSTypeReferencePart(_result_);
    }

    eTSTypeReferencePartName(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSTypeReferencePartName(_context_, _instance_);
        return new Expression(_result_);
    }

    typeParams(): TSTypeParameterInstantiation {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSTypeReferencePartTypeParams(_context_, _instance_);
        return new TSTypeParameterInstantiation(_result_);
    }

    // get nameConst(): Expression {
    get typeName(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSTypeReferencePartNameConst(_context_, _instance_);
        return new Identifier(_result_);
    }
}

export class ETSUndefinedTypeIr extends TypeNode {
    static create() {
        throw new Error("Return Type: ir::ETSUndefinedType *");
    }

    static update() {
        throw new Error("Return Type: ir::ETSUndefinedType *");
    }
}

export class ETSUnionTypeIr extends TypeNode {
    static create() {
        throw new Error("Return Type: ir::ETSUnionType *");
    }

    static update() {
        throw new Error("Return Type: ir::ETSUnionType *");
    }

    typesConst() {
        throw new Error("Return Type: ArenaVector<TypeNode *>");
    }
}

export class ETSWildcardType extends TypeNode {
    static create(typeReference: ETSTypeReference, flags: ModifierFlags): ETSWildcardType {
        let _context_ = global.context;
        let _typeReference_ = typeReference.instance;
        let _flags_ = flags;
        let _result_ = bridge.es2panda._CreateETSWildcardType(_context_, _typeReference_, _flags_);
        return new ETSWildcardType(_result_);
    }

    static update(origin: ETSWildcardType, typeReference: ETSTypeReference, flags: ModifierFlags): ETSWildcardType {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _typeReference_ = typeReference.instance;
        let _flags_ = flags;
        let _result_ = bridge.es2panda._UpdateETSWildcardType(_context_, _origin_, _typeReference_, _flags_);
        return new ETSWildcardType(_result_);
    }

    typeReference(): ETSTypeReference {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSWildcardTypeTypeReference(_context_, _instance_);
        return new ETSTypeReference(_result_);
    }

    typeReferenceConst(): ETSTypeReference {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSWildcardTypeTypeReferenceConst(_context_, _instance_);
        return new ETSTypeReference(_result_);
    }
}

export class NamedType extends TypeNode {
    static create(name: Identifier): NamedType {
        let _context_ = global.context;
        let _name_ = name.instance;
        let _result_ = bridge.es2panda._CreateNamedType(_context_, _name_);
        return new NamedType(_result_);
    }

    static update(origin: NamedType, name: Identifier): NamedType {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _name_ = name.instance;
        let _result_ = bridge.es2panda._UpdateNamedType(_context_, _origin_, _name_);
        return new NamedType(_result_);
    }

    nameConst(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._NamedTypeNameConst(_context_, _instance_);
        return new Identifier(_result_);
    }

    typeParamsConst(): TSTypeParameterInstantiation {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._NamedTypeTypeParamsConst(_context_, _instance_);
        return new TSTypeParameterInstantiation(_result_);
    }

    isNullableConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._NamedTypeIsNullableConst(_context_, _instance_);
        return _result_;
    }

    setNullable(nullable: boolean) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _nullable_ = nullable;
        bridge.es2panda._NamedTypeSetNullable(_context_, _instance_, _nullable_);
    }

    setNext(next: NamedType) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _next_ = next.instance;
        bridge.es2panda._NamedTypeSetNext(_context_, _instance_, _next_);
    }

    setTypeParams(typeParams: TSTypeParameterInstantiation) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _typeParams_ = typeParams.instance;
        bridge.es2panda._NamedTypeSetTypeParams(_context_, _instance_, _typeParams_);
    }
}

export class OpaqueTypeNode extends TypeNode {
    static create(type: Type): OpaqueTypeNode {
        let _context_ = global.context;
        let _type_ = type.instance;
        let _result_ = bridge.es2panda._CreateOpaqueTypeNode(_context_, _type_);
        return new OpaqueTypeNode(_result_);
    }

    static update(origin: OpaqueTypeNode, type: Type): OpaqueTypeNode {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _type_ = type.instance;
        let _result_ = bridge.es2panda._UpdateOpaqueTypeNode(_context_, _origin_, _type_);
        return new OpaqueTypeNode(_result_);
    }

    static create1(context: Context): OpaqueTypeNode {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateOpaqueTypeNode1(_context_);
        return new OpaqueTypeNode(_result_);
    }

    static update1(origin: OpaqueTypeNode): OpaqueTypeNode {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _result_ = bridge.es2panda._UpdateOpaqueTypeNode1(_context_, _origin_);
        return new OpaqueTypeNode(_result_);
    }
}

export class TSAnyKeyword extends TypeNode {
    static create(): TSAnyKeyword {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateTSAnyKeyword(_context_);
        return new TSAnyKeyword(_result_);
    }

    static update(origin: TSAnyKeyword): TSAnyKeyword {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _result_ = bridge.es2panda._UpdateTSAnyKeyword(_context_, _origin_);
        return new TSAnyKeyword(_result_);
    }
}

export class TSArrayType extends TypeNode {
    static create(elementType: TypeNode): TSArrayType {
        let _context_ = global.context;
        let _elementType_ = elementType.instance;
        let _result_ = bridge.es2panda._CreateTSArrayType(_context_, _elementType_);
        return new TSArrayType(_result_);
    }

    static update(origin: TSArrayType, elementType: TypeNode): TSArrayType {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _elementType_ = elementType.instance;
        let _result_ = bridge.es2panda._UpdateTSArrayType(_context_, _origin_, _elementType_);
        return new TSArrayType(_result_);
    }

    elementTypeConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSArrayTypeElementTypeConst(_context_, _instance_);
        return new TypeNode(_result_);
    }
}

export class TSBigintKeyword extends TypeNode {
    static create(): TSBigintKeyword {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateTSBigintKeyword(_context_);
        return new TSBigintKeyword(_result_);
    }

    static update(origin: TSBigintKeyword): TSBigintKeyword {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _result_ = bridge.es2panda._UpdateTSBigintKeyword(_context_, _origin_);
        return new TSBigintKeyword(_result_);
    }
}

export class TSBooleanKeyword extends TypeNode {
    static create(): TSBooleanKeyword {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateTSBooleanKeyword(_context_);
        return new TSBooleanKeyword(_result_);
    }

    static update(origin: TSBooleanKeyword): TSBooleanKeyword {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _result_ = bridge.es2panda._UpdateTSBooleanKeyword(_context_, _origin_);
        return new TSBooleanKeyword(_result_);
    }
}

export class TSConditionalType extends TypeNode {
    static create(checkType: Expression, extendsType: Expression, trueType: Expression, falseType: Expression): TSConditionalType {
        let _context_ = global.context;
        let _checkType_ = checkType.instance;
        let _extendsType_ = extendsType.instance;
        let _trueType_ = trueType.instance;
        let _falseType_ = falseType.instance;
        let _result_ = bridge.es2panda._CreateTSConditionalType(_context_, _checkType_, _extendsType_, _trueType_, _falseType_);
        return new TSConditionalType(_result_);
    }

    static update(origin: TSConditionalType, checkType: Expression, extendsType: Expression, trueType: Expression, falseType: Expression): TSConditionalType {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _checkType_ = checkType.instance;
        let _extendsType_ = extendsType.instance;
        let _trueType_ = trueType.instance;
        let _falseType_ = falseType.instance;
        let _result_ = bridge.es2panda._UpdateTSConditionalType(_context_, _origin_, _checkType_, _extendsType_, _trueType_, _falseType_);
        return new TSConditionalType(_result_);
    }

    checkTypeConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSConditionalTypeCheckTypeConst(_context_, _instance_);
        return new Expression(_result_);
    }

    extendsTypeConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSConditionalTypeExtendsTypeConst(_context_, _instance_);
        return new Expression(_result_);
    }

    trueTypeConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSConditionalTypeTrueTypeConst(_context_, _instance_);
        return new Expression(_result_);
    }

    falseTypeConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSConditionalTypeFalseTypeConst(_context_, _instance_);
        return new Expression(_result_);
    }
}

export class TSConstructorType extends TypeNode {
    static create() {
        throw new Error("Param Type: FunctionSignature");
    }

    static update() {
        throw new Error("Param Type: FunctionSignature");
    }

    setScope(scope: Scope) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _scope_ = scope.instance;
        bridge.es2panda._TSConstructorTypeSetScope(_context_, _instance_, _scope_);
    }

    typeParamsConst(): TSTypeParameterDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSConstructorTypeTypeParamsConst(_context_, _instance_);
        return new TSTypeParameterDeclaration(_result_);
    }

    typeParams(): TSTypeParameterDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSConstructorTypeTypeParams(_context_, _instance_);
        return new TSTypeParameterDeclaration(_result_);
    }

    paramsConst() {
        throw new Error("Return Type: ArenaVector<ir::Expression *>");
    }

    returnTypeConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSConstructorTypeReturnTypeConst(_context_, _instance_);
        return new TypeNode(_result_);
    }

    returnType(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSConstructorTypeReturnType(_context_, _instance_);
        return new TypeNode(_result_);
    }

    abstractConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSConstructorTypeAbstractConst(_context_, _instance_);
        return _result_;
    }
}

export class TSFunctionType extends TypeNode {
    static create() {
        throw new Error("Param Type: FunctionSignature");
    }

    static update() {
        throw new Error("Param Type: FunctionSignature");
    }

    setScope(scope: Scope) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _scope_ = scope.instance;
        bridge.es2panda._TSFunctionTypeSetScope(_context_, _instance_, _scope_);
    }

    typeParamsConst(): TSTypeParameterDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSFunctionTypeTypeParamsConst(_context_, _instance_);
        return new TSTypeParameterDeclaration(_result_);
    }

    typeParams(): TSTypeParameterDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSFunctionTypeTypeParams(_context_, _instance_);
        return new TSTypeParameterDeclaration(_result_);
    }

    paramsConst() {
        throw new Error("Return Type: ArenaVector<ir::Expression *>");
    }

    returnTypeConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSFunctionTypeReturnTypeConst(_context_, _instance_);
        return new TypeNode(_result_);
    }

    returnType(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSFunctionTypeReturnType(_context_, _instance_);
        return new TypeNode(_result_);
    }

    setNullable(nullable: boolean) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _nullable_ = nullable;
        bridge.es2panda._TSFunctionTypeSetNullable(_context_, _instance_, _nullable_);
    }
}

export class TSImportType extends TypeNode {
    static create(param: Expression, typeParams: TSTypeParameterInstantiation, qualifier: Expression, isTypeof: boolean): TSImportType {
        let _context_ = global.context;
        let _param_ = param.instance;
        let _typeParams_ = typeParams.instance;
        let _qualifier_ = qualifier.instance;
        let _isTypeof_ = isTypeof;
        let _result_ = bridge.es2panda._CreateTSImportType(_context_, _param_, _typeParams_, _qualifier_, _isTypeof_);
        return new TSImportType(_result_);
    }

    static update(origin: TSImportType, param: Expression, typeParams: TSTypeParameterInstantiation, qualifier: Expression, isTypeof: boolean): TSImportType {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _param_ = param.instance;
        let _typeParams_ = typeParams.instance;
        let _qualifier_ = qualifier.instance;
        let _isTypeof_ = isTypeof;
        let _result_ = bridge.es2panda._UpdateTSImportType(_context_, _origin_, _param_, _typeParams_, _qualifier_, _isTypeof_);
        return new TSImportType(_result_);
    }

    paramConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSImportTypeParamConst(_context_, _instance_);
        return new Expression(_result_);
    }

    typeParamsConst(): TSTypeParameterInstantiation {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSImportTypeTypeParamsConst(_context_, _instance_);
        return new TSTypeParameterInstantiation(_result_);
    }

    qualifierConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSImportTypeQualifierConst(_context_, _instance_);
        return new Expression(_result_);
    }

    isTypeofConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSImportTypeIsTypeofConst(_context_, _instance_);
        return _result_;
    }
}

export class TSIndexedAccessType extends TypeNode {
    static create(objectType: TypeNode, indexType: TypeNode): TSIndexedAccessType {
        let _context_ = global.context;
        let _objectType_ = objectType.instance;
        let _indexType_ = indexType.instance;
        let _result_ = bridge.es2panda._CreateTSIndexedAccessType(_context_, _objectType_, _indexType_);
        return new TSIndexedAccessType(_result_);
    }

    static update(origin: TSIndexedAccessType, objectType: TypeNode, indexType: TypeNode): TSIndexedAccessType {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _objectType_ = objectType.instance;
        let _indexType_ = indexType.instance;
        let _result_ = bridge.es2panda._UpdateTSIndexedAccessType(_context_, _origin_, _objectType_, _indexType_);
        return new TSIndexedAccessType(_result_);
    }

    objectTypeConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSIndexedAccessTypeObjectTypeConst(_context_, _instance_);
        return new TypeNode(_result_);
    }

    indexTypeConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSIndexedAccessTypeIndexTypeConst(_context_, _instance_);
        return new TypeNode(_result_);
    }
}

export class TSInferType extends TypeNode {
    static create(typeParam: TSTypeParameter): TSInferType {
        let _context_ = global.context;
        let _typeParam_ = typeParam.instance;
        let _result_ = bridge.es2panda._CreateTSInferType(_context_, _typeParam_);
        return new TSInferType(_result_);
    }

    static update(origin: TSInferType, typeParam: TSTypeParameter): TSInferType {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _typeParam_ = typeParam.instance;
        let _result_ = bridge.es2panda._UpdateTSInferType(_context_, _origin_, _typeParam_);
        return new TSInferType(_result_);
    }

    typeParamConst(): TSTypeParameter {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSInferTypeTypeParamConst(_context_, _instance_);
        return new TSTypeParameter(_result_);
    }
}

export class TSIntersectionType extends TypeNode {
    static create() {
        throw new Error("Param Type: ArenaVector<Expression *>");
    }

    static update() {
        throw new Error("Param Type: ArenaVector<Expression *>");
    }

    typesConst() {
        throw new Error("Return Type: ArenaVector<Expression *>");
    }
}

export class TSLiteralType extends TypeNode {
    static create(literal: Expression): TSLiteralType {
        let _context_ = global.context;
        let _literal_ = literal.instance;
        let _result_ = bridge.es2panda._CreateTSLiteralType(_context_, _literal_);
        return new TSLiteralType(_result_);
    }

    static update(origin: TSLiteralType, literal: Expression): TSLiteralType {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _literal_ = literal.instance;
        let _result_ = bridge.es2panda._UpdateTSLiteralType(_context_, _origin_, _literal_);
        return new TSLiteralType(_result_);
    }

    literalConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSLiteralTypeLiteralConst(_context_, _instance_);
        return new Expression(_result_);
    }
}

export class TSMappedType extends TypeNode {
    static create(typeParameter: TSTypeParameter, typeAnnotation: TypeNode, readonly: MappedOption, optional: MappedOption): TSMappedType {
        let _context_ = global.context;
        let _typeParameter_ = typeParameter.instance;
        let _typeAnnotation_ = typeAnnotation.instance;
        let _readonly_ = readonly;
        let _optional_ = optional;
        let _result_ = bridge.es2panda._CreateTSMappedType(_context_, _typeParameter_, _typeAnnotation_, _readonly_, _optional_);
        return new TSMappedType(_result_);
    }

    static update(origin: TSMappedType, typeParameter: TSTypeParameter, typeAnnotation: TypeNode, readonly: MappedOption, optional: MappedOption): TSMappedType {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _typeParameter_ = typeParameter.instance;
        let _typeAnnotation_ = typeAnnotation.instance;
        let _readonly_ = readonly;
        let _optional_ = optional;
        let _result_ = bridge.es2panda._UpdateTSMappedType(_context_, _origin_, _typeParameter_, _typeAnnotation_, _readonly_, _optional_);
        return new TSMappedType(_result_);
    }

    typeParameter(): TSTypeParameter {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSMappedTypeTypeParameter(_context_, _instance_);
        return new TSTypeParameter(_result_);
    }

    typeAnnotation(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSMappedTypeTypeAnnotation(_context_, _instance_);
        return new TypeNode(_result_);
    }

    readonly(): MappedOption {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSMappedTypeReadonly(_context_, _instance_);
        return _result_;
    }

    optional(): MappedOption {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSMappedTypeOptional(_context_, _instance_);
        return _result_;
    }
}

export class TSNamedTupleMember extends TypeNode {
    static create(label: Expression, elementType: TypeNode, optional: boolean): TSNamedTupleMember {
        let _context_ = global.context;
        let _label_ = label.instance;
        let _elementType_ = elementType.instance;
        let _optional_ = optional;
        let _result_ = bridge.es2panda._CreateTSNamedTupleMember(_context_, _label_, _elementType_, _optional_);
        return new TSNamedTupleMember(_result_);
    }

    static update(origin: TSNamedTupleMember, label: Expression, elementType: TypeNode, optional: boolean): TSNamedTupleMember {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _label_ = label.instance;
        let _elementType_ = elementType.instance;
        let _optional_ = optional;
        let _result_ = bridge.es2panda._UpdateTSNamedTupleMember(_context_, _origin_, _label_, _elementType_, _optional_);
        return new TSNamedTupleMember(_result_);
    }

    labelConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSNamedTupleMemberLabelConst(_context_, _instance_);
        return new Expression(_result_);
    }

    elementType(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSNamedTupleMemberElementType(_context_, _instance_);
        return new TypeNode(_result_);
    }

    elementTypeConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSNamedTupleMemberElementTypeConst(_context_, _instance_);
        return new TypeNode(_result_);
    }

    isOptionalConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSNamedTupleMemberIsOptionalConst(_context_, _instance_);
        return _result_;
    }
}

export class TSNeverKeyword extends TypeNode {
    static create(): TSNeverKeyword {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateTSNeverKeyword(_context_);
        return new TSNeverKeyword(_result_);
    }

    static update(origin: TSNeverKeyword): TSNeverKeyword {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _result_ = bridge.es2panda._UpdateTSNeverKeyword(_context_, _origin_);
        return new TSNeverKeyword(_result_);
    }
}

export class TSNullKeyword extends TypeNode {
    static create(): TSNullKeyword {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateTSNullKeyword(_context_);
        return new TSNullKeyword(_result_);
    }

    static update(origin: TSNullKeyword): TSNullKeyword {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _result_ = bridge.es2panda._UpdateTSNullKeyword(_context_, _origin_);
        return new TSNullKeyword(_result_);
    }
}

export class TSNumberKeyword extends TypeNode {
    static create(): TSNumberKeyword {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateTSNumberKeyword(_context_);
        return new TSNumberKeyword(_result_);
    }

    static update(origin: TSNumberKeyword): TSNumberKeyword {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _result_ = bridge.es2panda._UpdateTSNumberKeyword(_context_, _origin_);
        return new TSNumberKeyword(_result_);
    }
}

export class TSObjectKeyword extends TypeNode {
    static create(): TSObjectKeyword {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateTSObjectKeyword(_context_);
        return new TSObjectKeyword(_result_);
    }

    static update(origin: TSObjectKeyword): TSObjectKeyword {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _result_ = bridge.es2panda._UpdateTSObjectKeyword(_context_, _origin_);
        return new TSObjectKeyword(_result_);
    }
}

export class TSParenthesizedType extends TypeNode {
    static create(type: TypeNode): TSParenthesizedType {
        let _context_ = global.context;
        let _type_ = type.instance;
        let _result_ = bridge.es2panda._CreateTSParenthesizedType(_context_, _type_);
        return new TSParenthesizedType(_result_);
    }

    static update(origin: TSParenthesizedType, type: TypeNode): TSParenthesizedType {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _type_ = type.instance;
        let _result_ = bridge.es2panda._UpdateTSParenthesizedType(_context_, _origin_, _type_);
        return new TSParenthesizedType(_result_);
    }

    tSParenthesizedTypeTypeConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSParenthesizedTypeTypeConst(_context_, _instance_);
        return new Expression(_result_);
    }
}

export class TSStringKeyword extends TypeNode {
    static create(): TSStringKeyword {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateTSStringKeyword(_context_);
        return new TSStringKeyword(_result_);
    }

    static update(origin: TSStringKeyword): TSStringKeyword {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _result_ = bridge.es2panda._UpdateTSStringKeyword(_context_, _origin_);
        return new TSStringKeyword(_result_);
    }
}

export class TSThisType extends TypeNode {
    static create(): TSThisType {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateTSThisType(_context_);
        return new TSThisType(_result_);
    }

    static update(origin: TSThisType): TSThisType {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _result_ = bridge.es2panda._UpdateTSThisType(_context_, _origin_);
        return new TSThisType(_result_);
    }
}

export class TSTupleType extends TypeNode {
    static create() {
        throw new Error("Param Type: ArenaVector<TypeNode *>");
    }

    static update() {
        throw new Error("Param Type: ArenaVector<TypeNode *>");
    }

    elementTypeConst() {
        throw new Error("Return Type: ArenaVector<TypeNode *>");
    }
}

export class TSTypeLiteral extends TypeNode {
    static create() {
        throw new Error("Param Type: ArenaVector<AstNode *>");
    }

    static update() {
        throw new Error("Param Type: ArenaVector<AstNode *>");
    }

    membersConst() {
        throw new Error("Return Type: ArenaVector<AstNode *>");
    }
}

export class TSTypeOperator extends TypeNode {
    static create(type: TypeNode, operatorType: TSOperatorType): TSTypeOperator {
        let _context_ = global.context;
        let _type_ = type.instance;
        let _operatorType_ = operatorType;
        let _result_ = bridge.es2panda._CreateTSTypeOperator(_context_, _type_, _operatorType_);
        return new TSTypeOperator(_result_);
    }

    static update(origin: TSTypeOperator, type: TypeNode, operatorType: TSOperatorType): TSTypeOperator {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _type_ = type.instance;
        let _operatorType_ = operatorType;
        let _result_ = bridge.es2panda._UpdateTSTypeOperator(_context_, _origin_, _type_, _operatorType_);
        return new TSTypeOperator(_result_);
    }

    tSTypeOperatorTypeConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSTypeOperatorTypeConst(_context_, _instance_);
        return new TypeNode(_result_);
    }

    isReadonlyConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSTypeOperatorIsReadonlyConst(_context_, _instance_);
        return _result_;
    }

    isKeyofConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSTypeOperatorIsKeyofConst(_context_, _instance_);
        return _result_;
    }

    isUniqueConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSTypeOperatorIsUniqueConst(_context_, _instance_);
        return _result_;
    }
}

export class TSTypePredicate extends TypeNode {
    static create(parameterName: Expression, typeAnnotation: TypeNode, asserts: boolean): TSTypePredicate {
        let _context_ = global.context;
        let _parameterName_ = parameterName.instance;
        let _typeAnnotation_ = typeAnnotation.instance;
        let _asserts_ = asserts;
        let _result_ = bridge.es2panda._CreateTSTypePredicate(_context_, _parameterName_, _typeAnnotation_, _asserts_);
        return new TSTypePredicate(_result_);
    }

    static update(origin: TSTypePredicate, parameterName: Expression, typeAnnotation: TypeNode, asserts: boolean): TSTypePredicate {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _parameterName_ = parameterName.instance;
        let _typeAnnotation_ = typeAnnotation.instance;
        let _asserts_ = asserts;
        let _result_ = bridge.es2panda._UpdateTSTypePredicate(_context_, _origin_, _parameterName_, _typeAnnotation_, _asserts_);
        return new TSTypePredicate(_result_);
    }

    parameterNameConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSTypePredicateParameterNameConst(_context_, _instance_);
        return new Expression(_result_);
    }

    typeAnnotationConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSTypePredicateTypeAnnotationConst(_context_, _instance_);
        return new TypeNode(_result_);
    }

    assertsConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSTypePredicateAssertsConst(_context_, _instance_);
        return _result_;
    }
}

export class TSTypeQuery extends TypeNode {
    static create(exprName: Expression): TSTypeQuery {
        let _context_ = global.context;
        let _exprName_ = exprName.instance;
        let _result_ = bridge.es2panda._CreateTSTypeQuery(_context_, _exprName_);
        return new TSTypeQuery(_result_);
    }

    static update(origin: TSTypeQuery, exprName: Expression): TSTypeQuery {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _exprName_ = exprName.instance;
        let _result_ = bridge.es2panda._UpdateTSTypeQuery(_context_, _origin_, _exprName_);
        return new TSTypeQuery(_result_);
    }

    exprNameConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSTypeQueryExprNameConst(_context_, _instance_);
        return new Expression(_result_);
    }
}

export class TSTypeReference extends TypeNode {
    static create(typeName: Expression, typeParams: TSTypeParameterInstantiation): TSTypeReference {
        let _context_ = global.context;
        let _typeName_ = typeName.instance;
        let _typeParams_ = typeParams.instance;
        let _result_ = bridge.es2panda._CreateTSTypeReference(_context_, _typeName_, _typeParams_);
        return new TSTypeReference(_result_);
    }

    static update(origin: TSTypeReference, typeName: Expression, typeParams: TSTypeParameterInstantiation): TSTypeReference {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _typeName_ = typeName.instance;
        let _typeParams_ = typeParams.instance;
        let _result_ = bridge.es2panda._UpdateTSTypeReference(_context_, _origin_, _typeName_, _typeParams_);
        return new TSTypeReference(_result_);
    }

    typeParamsConst(): TSTypeParameterInstantiation {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSTypeReferenceTypeParamsConst(_context_, _instance_);
        return new TSTypeParameterInstantiation(_result_);
    }

    typeNameConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSTypeReferenceTypeNameConst(_context_, _instance_);
        return new Expression(_result_);
    }

    baseNameConst(): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSTypeReferenceBaseNameConst(_context_, _instance_);
        return new Identifier(_result_);
    }
}

export class TSUndefinedKeyword extends TypeNode {
    static create(): TSUndefinedKeyword {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateTSUndefinedKeyword(_context_);
        return new TSUndefinedKeyword(_result_);
    }

    static update(origin: TSUndefinedKeyword): TSUndefinedKeyword {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _result_ = bridge.es2panda._UpdateTSUndefinedKeyword(_context_, _origin_);
        return new TSUndefinedKeyword(_result_);
    }
}

export class TSUnionType extends TypeNode {
    constructor(peer: KPtr) {
        assertValidPeer(peer, Es2pandaAstNodeType.AST_NODE_TYPE_TS_UNION_TYPE)
        super(peer)
        this.types = unpackNodeArray(global.generatedEs2panda._TSUnionTypeTypesConst(global.context, this.peer))
    }

    static create(
        node: undefined | TSUnionType,
        types: AstNode[],
    ): TSUnionType {
        return new TSUnionType(
            updatePeerByNode(
                global.generatedEs2panda._CreateTSUnionType(
                    global.context,
                    passNodeArray(types),
                    types.length
                ),
                node
            )
        )
    }

    readonly types: readonly AstNode[]
}

export class TSUnknownKeyword extends TypeNode {
    static create(): TSUnknownKeyword {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateTSUnknownKeyword(_context_);
        return new TSUnknownKeyword(_result_);
    }

    static update(origin: TSUnknownKeyword): TSUnknownKeyword {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _result_ = bridge.es2panda._UpdateTSUnknownKeyword(_context_, _origin_);
        return new TSUnknownKeyword(_result_);
    }
}

export class TSVoidKeyword extends TypeNode {
    static create(): TSVoidKeyword {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateTSVoidKeyword(_context_);
        return new TSVoidKeyword(_result_);
    }

    static update(origin: TSVoidKeyword): TSVoidKeyword {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _result_ = bridge.es2panda._UpdateTSVoidKeyword(_context_, _origin_);
        return new TSVoidKeyword(_result_);
    }
}

export class ArrayExpression extends AnnotatedExpression {
    static create() {
        throw new Error("Param Type: ArenaVector<Expression *>");
    }

    static update() {
        throw new Error("Param Type: ArenaVector<Expression *>");
    }

    static create1() {
        throw new Error("Param Type: ArenaVector<Expression *>");
    }

    static update1() {
        throw new Error("Param Type: ArenaVector<Expression *>");
    }

    elementsConst() {
        throw new Error("Return Type: ArenaVector<Expression *>");
    }

    elements() {
        throw new Error("Return Type: ArenaVector<Expression *>");
    }

    setElements() {
        throw new Error("Param Type: ArenaVector<Expression *>");
    }

    isDeclarationConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ArrayExpressionIsDeclarationConst(_context_, _instance_);
        return _result_;
    }

    isOptionalConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ArrayExpressionIsOptionalConst(_context_, _instance_);
        return _result_;
    }

    setDeclaration() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._ArrayExpressionSetDeclaration(_context_, _instance_);
    }

    setOptional(optional: boolean) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _optional_ = optional;
        bridge.es2panda._ArrayExpressionSetOptional(_context_, _instance_, _optional_);
    }

    setPreferredType(preferredType: Type) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _preferredType_ = preferredType.instance;
        bridge.es2panda._ArrayExpressionSetPreferredType(_context_, _instance_, _preferredType_);
    }

    getPreferredType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ArrayExpressionGetPreferredType(_context_, _instance_);
        return new Type(_result_);
    }

    getPreferredTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ArrayExpressionGetPreferredTypeConst(_context_, _instance_);
        return new Type(_result_);
    }

    decoratorsConst() {
        throw new Error("Return Type: ArenaVector<Decorator *>");
    }

    convertibleToArrayPattern(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ArrayExpressionConvertibleToArrayPattern(_context_, _instance_);
        return _result_;
    }

    validateExpression(): ValidationInfo {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ArrayExpressionValidateExpression(_context_, _instance_);
        return new ValidationInfo(_result_);
    }

    handleNestedArrayExpression(currentElement: ArrayExpression, isPreferredTuple: boolean, idx: number): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _currentElement_ = currentElement.instance;
        let _isPreferredTuple_ = isPreferredTuple;
        let _idx_ = idx;
        let _result_ = bridge.es2panda._ArrayExpressionHandleNestedArrayExpression(_context_, _instance_, _currentElement_, _isPreferredTuple_, _idx_);
        return _result_;
    }

    getPrefferedTypeFromFuncParam(param: Type, flags: TypeRelationFlag) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _param_ = param.instance;
        let _flags_ = flags;
        bridge.es2panda._ArrayExpressionGetPrefferedTypeFromFuncParam(_context_, _instance_, _param_, _flags_);
    }

    typeAnnotationConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ArrayExpressionTypeAnnotationConst(_context_, _instance_);
        return new TypeNode(_result_);
    }

    setTsTypeAnnotation(typeAnnotation: TypeNode) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _typeAnnotation_ = typeAnnotation.instance;
        bridge.es2panda._ArrayExpressionSetTsTypeAnnotation(_context_, _instance_, _typeAnnotation_);
    }
}

export class Identifier extends AnnotatedExpression {
    // static create(): Identifier {
    //     let _context_ = global.context;
    //     let _result_ = bridge.es2panda._CreateIdentifier(_context_);
    //     return new Identifier(_result_);
    // }

        static create(
            name: string,
            typeAnnotation?: AstNode,
            isAnnotation?: boolean
        ): Identifier {
            if (isAnnotation) {
                return new Identifier(
                    global.es2panda._ETSParserCreateExpression(
                        global.context, 
                        passString(name),
                        Es2pandaExpressionParseFlags.EXPRESSION_PARSE_FLAGS_ACCEPT_COMMA
                    )
                )
            } else if (typeAnnotation === undefined) {
                return new Identifier(
                    global.es2panda._CreateIdentifier1(global.context, passString(name))
                )
            } else {
                return new Identifier(
                    global.es2panda._CreateIdentifier2(global.context, passString(name), typeAnnotation.peer)
                )
            }
        }

    setOptional(optional: boolean): Identifier {
        global.generatedEs2panda._IdentifierSetOptional(global.context, this.peer, optional)
        return this
    }

    setAnnotationUsage(): Identifier {
        global.generatedEs2panda._IdentifierSetAnnotationUsage(global.context, this.peer);
        return this;
    }

    protected override dumpMessage(): string {
        return ` <name: ${this.name}> <identifierFlags: ${this.identifierFlags}>`
    }

    get name(): string {
        return unpackString(global.generatedEs2panda._IdentifierName(global.context, this.peer))
    }

    set name(name: string) {
        global.generatedEs2panda._IdentifierSetName(global.context, this.peer, passString(name))
    }

    get isPrivate(): boolean {
        return global.generatedEs2panda._IdentifierIsPrivateIdentConst(global.context, this.peer)
    }

    get identifierFlags(): Es2pandaIdentifierFlags {
        return global.es2panda._IdentifierIdentifierFlags(global.context, this.peer)
    }


    static update(origin: Identifier): Identifier {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _result_ = bridge.es2panda._UpdateIdentifier(_context_, _origin_);
        return new Identifier(_result_);
    }

    static create1(name: string): Identifier {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _result_ = bridge.es2panda._CreateIdentifier1(_context_, _name_);
        return new Identifier(_result_);
    }

    static update1(origin: Identifier, name: string): Identifier {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _name_ = passString(name);
        let _result_ = bridge.es2panda._UpdateIdentifier1(_context_, _origin_, _name_);
        return new Identifier(_result_);
    }

    static create2(name: string, typeAnnotation: TypeNode): Identifier {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _typeAnnotation_ = typeAnnotation.instance;
        let _result_ = bridge.es2panda._CreateIdentifier2(_context_, _name_, _typeAnnotation_);
        return new Identifier(_result_);
    }

    static update2(origin: Identifier, name: string, typeAnnotation: TypeNode): Identifier {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _name_ = passString(name);
        let _typeAnnotation_ = typeAnnotation.instance;
        let _result_ = bridge.es2panda._UpdateIdentifier2(_context_, _origin_, _name_, _typeAnnotation_);
        return new Identifier(_result_);
    }

    nameConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IdentifierNameConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    identifierName(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IdentifierName(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    setName(newName: string) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _newName_ = passString(newName);
        bridge.es2panda._IdentifierSetName(_context_, _instance_, _newName_);
    }

    decoratorsConst() {
        throw new Error("Return Type: ArenaVector<Decorator *>");
    }

    isErrorPlaceHolderConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IdentifierIsErrorPlaceHolderConst(_context_, _instance_);
        return _result_;
    }

    isOptionalConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IdentifierIsOptionalConst(_context_, _instance_);
        return _result_;
    }

    // setOptional(optional: boolean): Identifier {
    //     let _context_ = this.context;
    //     let _instance_ = this.instance;
    //     let _optional_ = optional;
    //     bridge.es2panda._IdentifierSetOptional(_context_, _instance_, _optional_);
    //     return this
    // }

    isReferenceConst() {
        throw new Error("Param Type: ScriptExtension");
    }

    isTdzConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IdentifierIsTdzConst(_context_, _instance_);
        return _result_;
    }

    setTdz() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._IdentifierSetTdz(_context_, _instance_);
    }

    setAccessor() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._IdentifierSetAccessor(_context_, _instance_);
    }

    isAccessorConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IdentifierIsAccessorConst(_context_, _instance_);
        return _result_;
    }

    setMutator() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._IdentifierSetMutator(_context_, _instance_);
    }

    isMutatorConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IdentifierIsMutatorConst(_context_, _instance_);
        return _result_;
    }

    isReceiverConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IdentifierIsReceiverConst(_context_, _instance_);
        return _result_;
    }

    isPrivateIdentConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IdentifierIsPrivateIdentConst(_context_, _instance_);
        return _result_;
    }

    setPrivate(isPrivate: boolean) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _isPrivate_ = isPrivate;
        bridge.es2panda._IdentifierSetPrivate(_context_, _instance_, _isPrivate_);
    }

    isIgnoreBoxConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IdentifierIsIgnoreBoxConst(_context_, _instance_);
        return _result_;
    }

    setIgnoreBox() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._IdentifierSetIgnoreBox(_context_, _instance_);
    }

    isAnnotationDeclConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IdentifierIsAnnotationDeclConst(_context_, _instance_);
        return _result_;
    }

    setAnnotationDecl() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._IdentifierSetAnnotationDecl(_context_, _instance_);
    }

    isAnnotationUsageConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IdentifierIsAnnotationUsageConst(_context_, _instance_);
        return _result_;
    }

    // setAnnotationUsage() {
    //     let _context_ = this.context;
    //     let _instance_ = this.instance;
    //     bridge.es2panda._IdentifierSetAnnotationUsage(_context_, _instance_);
    // }

    cloneReference(parent: AstNode): Identifier {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _parent_ = parent.instance;
        let _result_ = bridge.es2panda._IdentifierCloneReference(_context_, _instance_, _parent_);
        return new Identifier(_result_);
    }

    validateExpression(): ValidationInfo {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IdentifierValidateExpression(_context_, _instance_);
        return new ValidationInfo(_result_);
    }

    typeAnnotationConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._IdentifierTypeAnnotationConst(_context_, _instance_);
        return new TypeNode(_result_);
    }

    setTsTypeAnnotation(typeAnnotation: TypeNode) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _typeAnnotation_ = typeAnnotation.instance;
        bridge.es2panda._IdentifierSetTsTypeAnnotation(_context_, _instance_, _typeAnnotation_);
    }
}

export class ObjectExpression extends AnnotatedExpression {
    static create() {
        throw new Error("Param Type: ArenaVector<Expression *>");
    }

    static update() {
        throw new Error("Param Type: ArenaVector<Expression *>");
    }

    propertiesConst() {
        throw new Error("Return Type: ArenaVector<Expression *>");
    }

    isDeclarationConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ObjectExpressionIsDeclarationConst(_context_, _instance_);
        return _result_;
    }

    isOptionalConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ObjectExpressionIsOptionalConst(_context_, _instance_);
        return _result_;
    }

    setPreferredType(preferredType: Type) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _preferredType_ = preferredType.instance;
        bridge.es2panda._ObjectExpressionSetPreferredType(_context_, _instance_, _preferredType_);
    }

    preferredTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ObjectExpressionPreferredTypeConst(_context_, _instance_);
        return new Type(_result_);
    }

    decoratorsConst() {
        throw new Error("Return Type: ArenaVector<Decorator *>");
    }

    validateExpression(): ValidationInfo {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ObjectExpressionValidateExpression(_context_, _instance_);
        return new ValidationInfo(_result_);
    }

    convertibleToObjectPattern(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ObjectExpressionConvertibleToObjectPattern(_context_, _instance_);
        return _result_;
    }

    setDeclaration() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._ObjectExpressionSetDeclaration(_context_, _instance_);
    }

    setOptional(optional: boolean) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _optional_ = optional;
        bridge.es2panda._ObjectExpressionSetOptional(_context_, _instance_, _optional_);
    }

    typeAnnotationConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ObjectExpressionTypeAnnotationConst(_context_, _instance_);
        return new TypeNode(_result_);
    }

    setTsTypeAnnotation(typeAnnotation: TypeNode) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _typeAnnotation_ = typeAnnotation.instance;
        bridge.es2panda._ObjectExpressionSetTsTypeAnnotation(_context_, _instance_, _typeAnnotation_);
    }
}

export class SpreadElement extends AnnotatedExpression {
    static create(nodeType: AstNodeType, argument: Expression): SpreadElement {
        let _context_ = global.context;
        let _nodeType_ = nodeType;
        let _argument_ = argument.instance;
        let _result_ = bridge.es2panda._CreateSpreadElement(_context_, _nodeType_, _argument_);
        return new SpreadElement(_result_);
    }

    static update(origin: SpreadElement, nodeType: AstNodeType, argument: Expression): SpreadElement {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _nodeType_ = nodeType;
        let _argument_ = argument.instance;
        let _result_ = bridge.es2panda._UpdateSpreadElement(_context_, _origin_, _nodeType_, _argument_);
        return new SpreadElement(_result_);
    }

    argumentConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SpreadElementArgumentConst(_context_, _instance_);
        return new Expression(_result_);
    }

    argument(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SpreadElementArgument(_context_, _instance_);
        return new Expression(_result_);
    }

    isOptionalConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SpreadElementIsOptionalConst(_context_, _instance_);
        return _result_;
    }

    decoratorsConst() {
        throw new Error("Return Type: ArenaVector<Decorator *>");
    }

    setOptional(optional: boolean) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _optional_ = optional;
        bridge.es2panda._SpreadElementSetOptional(_context_, _instance_, _optional_);
    }

    validateExpression(): ValidationInfo {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SpreadElementValidateExpression(_context_, _instance_);
        return new ValidationInfo(_result_);
    }

    convertibleToRest(isDeclaration: boolean, allowPattern: boolean): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _isDeclaration_ = isDeclaration;
        let _allowPattern_ = allowPattern;
        let _result_ = bridge.es2panda._SpreadElementConvertibleToRest(_context_, _instance_, _isDeclaration_, _allowPattern_);
        return _result_;
    }

    typeAnnotationConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SpreadElementTypeAnnotationConst(_context_, _instance_);
        return new TypeNode(_result_);
    }

    setTsTypeAnnotation(typeAnnotation: TypeNode) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _typeAnnotation_ = typeAnnotation.instance;
        bridge.es2panda._SpreadElementSetTsTypeAnnotation(_context_, _instance_, _typeAnnotation_);
    }
}

export class TSAsExpression extends AnnotatedExpression {
    static create(expression: Expression, typeAnnotation: TypeNode, isConst: boolean): TSAsExpression {
        let _context_ = global.context;
        let _expression_ = expression.instance;
        let _typeAnnotation_ = typeAnnotation.instance;
        let _isConst_ = isConst;
        let _result_ = bridge.es2panda._CreateTSAsExpression(_context_, _expression_, _typeAnnotation_, _isConst_);
        return new TSAsExpression(_result_);
    }

    static update(origin: TSAsExpression, expression: Expression, typeAnnotation: TypeNode, isConst: boolean): TSAsExpression {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _expression_ = expression.instance;
        let _typeAnnotation_ = typeAnnotation.instance;
        let _isConst_ = isConst;
        let _result_ = bridge.es2panda._UpdateTSAsExpression(_context_, _origin_, _expression_, _typeAnnotation_, _isConst_);
        return new TSAsExpression(_result_);
    }

    exprConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSAsExpressionExprConst(_context_, _instance_);
        return new Expression(_result_);
    }

    expr(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSAsExpressionExpr(_context_, _instance_);
        return new Expression(_result_);
    }

    setExpr(expr: Expression) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _expr_ = expr.instance;
        bridge.es2panda._TSAsExpressionSetExpr(_context_, _instance_, _expr_);
    }

    isConstConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSAsExpressionIsConstConst(_context_, _instance_);
        return _result_;
    }

    setUncheckedCast(isUncheckedCast: boolean) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _isUncheckedCast_ = isUncheckedCast;
        bridge.es2panda._TSAsExpressionSetUncheckedCast(_context_, _instance_, _isUncheckedCast_);
    }

    typeAnnotationConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSAsExpressionTypeAnnotationConst(_context_, _instance_);
        return new TypeNode(_result_);
    }

    setTsTypeAnnotation(typeAnnotation: TypeNode) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _typeAnnotation_ = typeAnnotation.instance;
        bridge.es2panda._TSAsExpressionSetTsTypeAnnotation(_context_, _instance_, _typeAnnotation_);
    }
}

export class TSTypeAssertion extends AnnotatedExpression {
    static create(typeAnnotation: TypeNode, expression: Expression): TSTypeAssertion {
        let _context_ = global.context;
        let _typeAnnotation_ = typeAnnotation.instance;
        let _expression_ = expression.instance;
        let _result_ = bridge.es2panda._CreateTSTypeAssertion(_context_, _typeAnnotation_, _expression_);
        return new TSTypeAssertion(_result_);
    }

    static update(origin: TSTypeAssertion, typeAnnotation: TypeNode, expression: Expression): TSTypeAssertion {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _typeAnnotation_ = typeAnnotation.instance;
        let _expression_ = expression.instance;
        let _result_ = bridge.es2panda._UpdateTSTypeAssertion(_context_, _origin_, _typeAnnotation_, _expression_);
        return new TSTypeAssertion(_result_);
    }

    getExpressionConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSTypeAssertionGetExpressionConst(_context_, _instance_);
        return new Expression(_result_);
    }

    typeAnnotationConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TSTypeAssertionTypeAnnotationConst(_context_, _instance_);
        return new TypeNode(_result_);
    }

    setTsTypeAnnotation(typeAnnotation: TypeNode) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _typeAnnotation_ = typeAnnotation.instance;
        bridge.es2panda._TSTypeAssertionSetTsTypeAnnotation(_context_, _instance_, _typeAnnotation_);
    }
}

export class ClassProperty extends AnnotationAllowed_ClassElement {
    constructor(peer: KPtr) {
        assertValidPeer(peer, Es2pandaAstNodeType.AST_NODE_TYPE_CLASS_PROPERTY)
        super(peer)
        this.typeAnnotation = unpackNonNullableNode(global.generatedEs2panda._ClassPropertyTypeAnnotationConst(global.context, this.peer));
    }

    static create(key: Expression, value: Expression, typeAnnotation: TypeNode, modifiers: ModifierFlags, isComputed: boolean): ClassProperty {
        let _context_ = global.context;
        let _key_ = key.instance;
        let _value_ = value.instance;
        let _typeAnnotation_ = typeAnnotation.instance;
        let _modifiers_ = modifiers;
        let _isComputed_ = isComputed;
        let _result_ = bridge.es2panda._CreateClassProperty(_context_, _key_, _value_, _typeAnnotation_, _modifiers_, _isComputed_);
        return new ClassProperty(_result_);
    }

    static update(origin: ClassProperty, key: Expression, value: Expression, typeAnnotation: TypeNode, modifiers: ModifierFlags, isComputed: boolean): ClassProperty {
        let _context_ = global.context;
        let _origin_ = origin.instance;
        let _key_ = key.instance;
        let _value_ = value.instance;
        let _typeAnnotation_ = typeAnnotation.instance;
        let _modifiers_ = modifiers;
        let _isComputed_ = isComputed;
        let _result_ = bridge.es2panda._UpdateClassProperty(_context_, _origin_, _key_, _value_, _typeAnnotation_, _modifiers_, _isComputed_);
        return new ClassProperty(_result_);
    }

    typeAnnotationConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassPropertyTypeAnnotationConst(_context_, _instance_);
        return new TypeNode(_result_);
    }

    setTypeAnnotation(typeAnnotation: TypeNode) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _typeAnnotation_ = typeAnnotation.instance;
        bridge.es2panda._ClassPropertySetTypeAnnotation(_context_, _instance_, _typeAnnotation_);
    }

    get annotations(): AnnotationUsageIr[] {
        return unpackNodeArray(global.es2panda._ScriptFunctionAnnotations(
            global.context, 
            this.peer, 
            nullptr
        )) as AnnotationUsageIr[];
    }

    set annotations(newAnnotations: AnnotationUsageIr[]) {
        global.es2panda._ScriptFunctionSetAnnotations(
            global.context, 
            this.peer, 
            passNodeArray(newAnnotations),
            newAnnotations.length
        );
    }

    readonly typeAnnotation: ETSTypeReference;

    setAnnotations() {
        throw new Error("Param Type: ArenaVector<ir::AnnotationUsage *>");
    }
}

export class DirectEvalExpression extends CallExpression {
    static createDirectEvalExpression() {
        throw new Error("Param Type: ArenaVector<Expression *>");
    }

    static updateDirectEvalExpression() {
        throw new Error("Param Type: ArenaVector<Expression *>");
    }
}

export class BoundContext extends NativeObjectWrapper {
    formRecordNameConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._BoundContextFormRecordNameConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }
}

export class CheckMessage extends NativeObjectWrapper {
    static create(cause: string, node: AstNode): CheckMessage {
        let _context_ = global.context;
        let _cause_ = passString(cause);
        let _node_ = node.instance;
        let _result_ = bridge.es2panda._CreateCheckMessage(_context_, _cause_, _node_);
        return new CheckMessage(_result_);
    }

    toStringConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._CheckMessageToStringConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }
}

export class CheckerContext extends NativeObjectWrapper {
    static create(newStatus: CheckerStatus): CheckerContext {
        let _context_ = global.context;
        let _newStatus_ = newStatus;
        let _result_ = bridge.es2panda._CreateCheckerContext(_context_, _newStatus_);
        return new CheckerContext(_result_);
    }

    static create1(newStatus: CheckerStatus, containingClass: ETSObjectType): CheckerContext {
        let _context_ = global.context;
        let _newStatus_ = newStatus;
        let _containingClass_ = containingClass.instance;
        let _result_ = bridge.es2panda._CreateCheckerContext1(_context_, _newStatus_, _containingClass_);
        return new CheckerContext(_result_);
    }

    static create2(newStatus: CheckerStatus, containingClass: ETSObjectType, containingSignature: Signature): CheckerContext {
        let _context_ = global.context;
        let _newStatus_ = newStatus;
        let _containingClass_ = containingClass.instance;
        let _containingSignature_ = containingSignature.instance;
        let _result_ = bridge.es2panda._CreateCheckerContext2(_context_, _newStatus_, _containingClass_, _containingSignature_);
        return new CheckerContext(_result_);
    }

    capturedVarsConst() {
        throw new Error("Return Type: CapturedVarsMap");
    }

    capturedVars() {
        throw new Error("Return Type: CapturedVarsMap");
    }

    statusConst(): CheckerStatus {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._CheckerContextStatusConst(_context_, _instance_);
        return _result_;
    }

    containingClassConst(): ETSObjectType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._CheckerContextContainingClassConst(_context_, _instance_);
        return new ETSObjectType(_result_);
    }

    containingSignatureConst(): Signature {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._CheckerContextContainingSignatureConst(_context_, _instance_);
        return new Signature(_result_);
    }

    status(): CheckerStatus {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._CheckerContextStatus(_context_, _instance_);
        return _result_;
    }

    setContainingSignature(containingSignature: Signature) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _containingSignature_ = containingSignature.instance;
        bridge.es2panda._CheckerContextSetContainingSignature(_context_, _instance_, _containingSignature_);
    }

    setContainingClass(containingClass: ETSObjectType) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _containingClass_ = containingClass.instance;
        bridge.es2panda._CheckerContextSetContainingClass(_context_, _instance_, _containingClass_);
    }

    addCapturedVar() {
        throw new Error("Param Type: lexer::SourcePosition");
    }

    containingLambdaConst(): ArrowFunctionExpression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._CheckerContextContainingLambdaConst(_context_, _instance_);
        return new ArrowFunctionExpression(_result_);
    }

    setContainingLambda(containingLambda: ArrowFunctionExpression) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _containingLambda_ = containingLambda.instance;
        bridge.es2panda._CheckerContextSetContainingLambda(_context_, _instance_, _containingLambda_);
    }

    clearSmartCasts() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._CheckerContextClearSmartCasts(_context_, _instance_);
    }

    removeSmartCast(variable: Variable) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _variable_ = variable.instance;
        bridge.es2panda._CheckerContextRemoveSmartCast(_context_, _instance_, _variable_);
    }

    setSmartCast(variable: Variable, smartType: Type) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _variable_ = variable.instance;
        let _smartType_ = smartType.instance;
        bridge.es2panda._CheckerContextSetSmartCast(_context_, _instance_, _variable_, _smartType_);
    }

    getSmartCastConst(variable: Variable): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _variable_ = variable.instance;
        let _result_ = bridge.es2panda._CheckerContextGetSmartCastConst(_context_, _instance_, _variable_);
        return new Type(_result_);
    }

    isInTestExpressionConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._CheckerContextIsInTestExpressionConst(_context_, _instance_);
        return _result_;
    }

    isInLoopConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._CheckerContextIsInLoopConst(_context_, _instance_);
        return _result_;
    }

    enterPath() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._CheckerContextEnterPath(_context_, _instance_);
    }

    exitPath(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._CheckerContextExitPath(_context_, _instance_);
        return _result_;
    }

    checkTestSmartCastCondition(operatorType: TokenType) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _operatorType_ = operatorType;
        bridge.es2panda._CheckerContextCheckTestSmartCastCondition(_context_, _instance_, _operatorType_);
    }

    checkIdentifierSmartCastCondition(identifier: Identifier) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _identifier_ = identifier.instance;
        bridge.es2panda._CheckerContextCheckIdentifierSmartCastCondition(_context_, _instance_, _identifier_);
    }

    checkUnarySmartCastCondition(unaryExpression: UnaryExpression) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _unaryExpression_ = unaryExpression.instance;
        bridge.es2panda._CheckerContextCheckUnarySmartCastCondition(_context_, _instance_, _unaryExpression_);
    }

    checkBinarySmartCastCondition(binaryExpression: BinaryExpression) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _binaryExpression_ = binaryExpression.instance;
        bridge.es2panda._CheckerContextCheckBinarySmartCastCondition(_context_, _instance_, _binaryExpression_);
    }

    onBreakStatement(breakStatement: BreakStatement) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _breakStatement_ = breakStatement.instance;
        bridge.es2panda._CheckerContextOnBreakStatement(_context_, _instance_, _breakStatement_);
    }

    combineBreakSmartCasts(targetStatement: Statement) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _targetStatement_ = targetStatement.instance;
        bridge.es2panda._CheckerContextCombineBreakSmartCasts(_context_, _instance_, _targetStatement_);
    }
}

export class CodeGen extends NativeObjectWrapper {}

export class ETSGen extends CodeGen {}

export class PandaGen extends CodeGen {}

export class Decl extends NativeObjectWrapper {
    typeConst(): DeclType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._DeclTypeConst(_context_, _instance_);
        return _result_;
    }

    nameConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._DeclNameConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    node(): AstNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._DeclNode(_context_, _instance_);
        return new AstNode(_result_);
    }

    nodeConst(): AstNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._DeclNodeConst(_context_, _instance_);
        return new AstNode(_result_);
    }

    bindNode(node: AstNode) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _node_ = node.instance;
        bridge.es2panda._DeclBindNode(_context_, _instance_, _node_);
    }

    isLetOrConstDeclConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._DeclIsLetOrConstDeclConst(_context_, _instance_);
        return _result_;
    }

    possibleTDZConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._DeclPossibleTDZConst(_context_, _instance_);
        return _result_;
    }
}

export class AnnotationDecl extends Decl {
    static create(name: string): AnnotationDecl {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _result_ = bridge.es2panda._CreateAnnotationDecl(_context_, _name_);
        return new AnnotationDecl(_result_);
    }

    static create1(name: string, node: AstNode): AnnotationDecl {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _node_ = node.instance;
        let _result_ = bridge.es2panda._CreateAnnotationDecl1(_context_, _name_, _node_);
        return new AnnotationDecl(_result_);
    }
}

export class AnnotationUsageVarbinder extends Decl {
    static create() {
        throw new Error("Return Type: varbinder::AnnotationUsage *");
    }

    static create1() {
        throw new Error("Return Type: varbinder::AnnotationUsage *");
    }
}

export class ClassDecl extends Decl {
    static create(name: string): ClassDecl {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _result_ = bridge.es2panda._CreateClassDecl(_context_, _name_);
        return new ClassDecl(_result_);
    }

    static create1(name: string, node: AstNode): ClassDecl {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _node_ = node.instance;
        let _result_ = bridge.es2panda._CreateClassDecl1(_context_, _name_, _node_);
        return new ClassDecl(_result_);
    }
}

export class ConstDecl extends Decl {
    static create(name: string): ConstDecl {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _result_ = bridge.es2panda._CreateConstDecl(_context_, _name_);
        return new ConstDecl(_result_);
    }

    static create1(name: string, declNode: AstNode): ConstDecl {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _declNode_ = declNode.instance;
        let _result_ = bridge.es2panda._CreateConstDecl1(_context_, _name_, _declNode_);
        return new ConstDecl(_result_);
    }
}

export class EnumDecl extends Decl {
    static create(name: string): EnumDecl {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _result_ = bridge.es2panda._CreateEnumDecl(_context_, _name_);
        return new EnumDecl(_result_);
    }
}

export class EnumLiteralDecl extends Decl {
    static create(name: string, isConst: boolean): EnumLiteralDecl {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _isConst_ = isConst;
        let _result_ = bridge.es2panda._CreateEnumLiteralDecl(_context_, _name_, _isConst_);
        return new EnumLiteralDecl(_result_);
    }

    static create1(name: string, declNode: AstNode, isConst: boolean): EnumLiteralDecl {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _declNode_ = declNode.instance;
        let _isConst_ = isConst;
        let _result_ = bridge.es2panda._CreateEnumLiteralDecl1(_context_, _name_, _declNode_, _isConst_);
        return new EnumLiteralDecl(_result_);
    }

    isConstConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._EnumLiteralDeclIsConstConst(_context_, _instance_);
        return _result_;
    }

    bindScope(scope: LocalScope) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _scope_ = scope.instance;
        bridge.es2panda._EnumLiteralDeclBindScope(_context_, _instance_, _scope_);
    }

    scope(): LocalScope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._EnumLiteralDeclScope(_context_, _instance_);
        return new LocalScope(_result_);
    }
}

export class ExportDecl extends Decl {
    static create(exportName: string, localName: string): ExportDecl {
        let _context_ = global.context;
        let _exportName_ = passString(exportName);
        let _localName_ = passString(localName);
        let _result_ = bridge.es2panda._CreateExportDecl(_context_, _exportName_, _localName_);
        return new ExportDecl(_result_);
    }

    static create1(exportName: string, localName: string, node: AstNode): ExportDecl {
        let _context_ = global.context;
        let _exportName_ = passString(exportName);
        let _localName_ = passString(localName);
        let _node_ = node.instance;
        let _result_ = bridge.es2panda._CreateExportDecl1(_context_, _exportName_, _localName_, _node_);
        return new ExportDecl(_result_);
    }

    exportNameConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExportDeclExportNameConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    localNameConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ExportDeclLocalNameConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }
}

export class ImportDecl extends Decl {
    static create(importName: string, localName: string): ImportDecl {
        let _context_ = global.context;
        let _importName_ = passString(importName);
        let _localName_ = passString(localName);
        let _result_ = bridge.es2panda._CreateImportDecl(_context_, _importName_, _localName_);
        return new ImportDecl(_result_);
    }

    static create1(importName: string, localName: string, node: AstNode): ImportDecl {
        let _context_ = global.context;
        let _importName_ = passString(importName);
        let _localName_ = passString(localName);
        let _node_ = node.instance;
        let _result_ = bridge.es2panda._CreateImportDecl1(_context_, _importName_, _localName_, _node_);
        return new ImportDecl(_result_);
    }

    importNameConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ImportDeclImportNameConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    localNameConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ImportDeclLocalNameConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }
}

export class LabelDecl extends Decl {
    static create(name: string): LabelDecl {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _result_ = bridge.es2panda._CreateLabelDecl(_context_, _name_);
        return new LabelDecl(_result_);
    }

    static create1(name: string, declNode: AstNode): LabelDecl {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _declNode_ = declNode.instance;
        let _result_ = bridge.es2panda._CreateLabelDecl1(_context_, _name_, _declNode_);
        return new LabelDecl(_result_);
    }
}

export class LetDecl extends Decl {
    static create(name: string): LetDecl {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _result_ = bridge.es2panda._CreateLetDecl(_context_, _name_);
        return new LetDecl(_result_);
    }

    static create1(name: string, declNode: AstNode): LetDecl {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _declNode_ = declNode.instance;
        let _result_ = bridge.es2panda._CreateLetDecl1(_context_, _name_, _declNode_);
        return new LetDecl(_result_);
    }
}

export class MethodDecl extends Decl {
    static create(name: string): MethodDecl {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _result_ = bridge.es2panda._CreateMethodDecl(_context_, _name_);
        return new MethodDecl(_result_);
    }
}

export class MultiDecl_ScriptFunction extends Decl {}

export class MultiDecl_TSInterfaceDeclaration extends Decl {}

export class NameSpaceDecl extends Decl {
    static create(name: string): NameSpaceDecl {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _result_ = bridge.es2panda._CreateNameSpaceDecl(_context_, _name_);
        return new NameSpaceDecl(_result_);
    }
}

export class ParameterDecl extends Decl {
    static create(name: string): ParameterDecl {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _result_ = bridge.es2panda._CreateParameterDecl(_context_, _name_);
        return new ParameterDecl(_result_);
    }
}

export class PropertyDecl extends Decl {
    static create(name: string): PropertyDecl {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _result_ = bridge.es2panda._CreatePropertyDecl(_context_, _name_);
        return new PropertyDecl(_result_);
    }
}

export class ReadonlyDecl extends Decl {
    static create(name: string): ReadonlyDecl {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _result_ = bridge.es2panda._CreateReadonlyDecl(_context_, _name_);
        return new ReadonlyDecl(_result_);
    }

    static create1(name: string, declNode: AstNode): ReadonlyDecl {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _declNode_ = declNode.instance;
        let _result_ = bridge.es2panda._CreateReadonlyDecl1(_context_, _name_, _declNode_);
        return new ReadonlyDecl(_result_);
    }
}

export class TypeAliasDecl extends Decl {
    static create(name: string): TypeAliasDecl {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _result_ = bridge.es2panda._CreateTypeAliasDecl(_context_, _name_);
        return new TypeAliasDecl(_result_);
    }

    static create1(name: string, node: AstNode): TypeAliasDecl {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _node_ = node.instance;
        let _result_ = bridge.es2panda._CreateTypeAliasDecl1(_context_, _name_, _node_);
        return new TypeAliasDecl(_result_);
    }
}

export class TypeParameterDecl extends Decl {
    static create(name: string): TypeParameterDecl {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _result_ = bridge.es2panda._CreateTypeParameterDecl(_context_, _name_);
        return new TypeParameterDecl(_result_);
    }
}

export class VarDecl extends Decl {
    static create(name: string): VarDecl {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _result_ = bridge.es2panda._CreateVarDecl(_context_, _name_);
        return new VarDecl(_result_);
    }
}

export class FunctionDecl extends MultiDecl_ScriptFunction {
    static create(name: string, node: AstNode): FunctionDecl {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _node_ = node.instance;
        let _result_ = bridge.es2panda._CreateFunctionDecl(_context_, _name_, _node_);
        return new FunctionDecl(_result_);
    }
}

export class InterfaceDecl extends MultiDecl_TSInterfaceDeclaration {
    static create(name: string): InterfaceDecl {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _result_ = bridge.es2panda._CreateInterfaceDecl(_context_, _name_);
        return new InterfaceDecl(_result_);
    }

    static create1(name: string, declNode: AstNode): InterfaceDecl {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _declNode_ = declNode.instance;
        let _result_ = bridge.es2panda._CreateInterfaceDecl1(_context_, _name_, _declNode_);
        return new InterfaceDecl(_result_);
    }
}

export class ETSBinder extends NativeObjectWrapper {
    static resolveReferenceForScope(node: AstNode, scope: Scope) {
        let _context_ = global.context;
        let _node_ = node.instance;
        let _scope_ = scope.instance;
        bridge.es2panda._ETSBinderResolveReferenceForScope(_context_, _node_, _scope_);
    }

    static resolveReferencesForScope(parent: AstNode, scope: Scope) {
        let _context_ = global.context;
        let _parent_ = parent.instance;
        let _scope_ = scope.instance;
        bridge.es2panda._ETSBinderResolveReferencesForScope(_context_, _parent_, _scope_);
    }

    static resolveReferencesForScopeWithContext(node: AstNode, scope: Scope) {
        let _context_ = global.context;
        let _node_ = node.instance;
        let _scope_ = scope.instance;
        bridge.es2panda._ETSBinderResolveReferencesForScopeWithContext(_context_, _node_, _scope_);
    }
}

export class ETSChecker extends NativeObjectWrapper {}

export class ETSParser extends NativeObjectWrapper {
    static getGlobalProgramAbsName(context: Context): string {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._ETSParserGetGlobalProgramAbsName(_context_);
        return acceptStringResult(_result_);
    }

    static addDirectImportsToDirectExternalSourcesConst() {
        throw new Error("Param Type: ArenaVector<util::StringView>");
    }

    static parseDefaultSources() {
        throw new Error("Return Type: ArenaVector<ir::ETSImportDeclaration *>");
    }

    static formattingFileName(context: Context): string {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._ETSParserFormattingFileName(_context_);
        return acceptStringResult(_result_);
    }

    static createExpression(sourceCode: string, flags: ExpressionParseFlags): Expression {
        let _context_ = global.context;
        let _sourceCode_ = passString(sourceCode);
        let _flags_ = flags;
        let _result_ = bridge.es2panda._ETSParserCreateExpression(_context_, _sourceCode_, _flags_);
        return new Expression(_result_);
    }

    static createFormattedExpression() {
        throw new Error("Param Type: std::vector<ir::AstNode *>");
    }

    static createFormattedExpression1() {
        throw new Error("Param Type: ArenaVector<ir::Expression *>");
    }

    static createFormattedStatement() {
        throw new Error("Param Type: std::vector<ir::AstNode *>");
    }

    static createStatements() {
        throw new Error("Return Type: ArenaVector<ir::Statement *>");
    }

    static createFormattedStatements() {
        throw new Error("Return Type: ArenaVector<ir::Statement *>");
    }

    static parseTopLevelAnnotation(memberModifiers: ModifierFlags): Statement {
        let _context_ = global.context;
        let _memberModifiers_ = memberModifiers;
        let _result_ = bridge.es2panda._ETSParserParseTopLevelAnnotation(_context_, _memberModifiers_);
        return new Statement(_result_);
    }

    static parseAnnotations() {
        throw new Error("Return Type: ArenaVector<ir::AnnotationUsage *>");
    }

    static createFormattedClassDeclaration() {
        throw new Error("Param Type: std::vector<ir::AstNode *>");
    }

    static createFormattedClassElement() {
        throw new Error("Param Type: std::vector<ir::AstNode *>");
    }

    static createFormattedClassFieldDefinition() {
        throw new Error("Param Type: std::vector<ir::AstNode *>");
    }

    static createFormattedClassMethodDefinition() {
        throw new Error("Param Type: std::vector<ir::AstNode *>");
    }

    static createFormattedTopLevelStatement() {
        throw new Error("Param Type: std::vector<ir::AstNode *>");
    }

    static getNamespaceNestedRank(context: Context): number {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._ETSParserGetNamespaceNestedRank(_context_);
        return _result_;
    }

    static incrementNamespaceNestedRank(context: Context) {
        let _context_ = global.context;
        bridge.es2panda._ETSParserIncrementNamespaceNestedRank(_context_);
    }

    static decrementNamespaceNestedRank(context: Context) {
        let _context_ = global.context;
        bridge.es2panda._ETSParserDecrementNamespaceNestedRank(_context_);
    }
}

export class FunctionSignature extends NativeObjectWrapper {
    static create(
        typeParamsDecl: TSTypeParameterDeclaration | undefined,
        params: readonly AstNode[],
        returnTypeAnnotation: AstNode | undefined,
    ): FunctionSignature {
        return new FunctionSignature(
            global.es2panda._CreateFunctionSignature(
                global.context,
                passNode(typeParamsDecl),
                passNodeArray(params),
                params.length,
                passNode(returnTypeAnnotation),
                false
            )
        )
    }

    paramsConst() {
        throw new Error("Return Type: ArenaVector<ir::Expression *>");
    }

    params() {
        throw new Error("Return Type: ArenaVector<ir::Expression *>");
    }

    typeParams(): TSTypeParameterDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._FunctionSignatureTypeParams(_context_, _instance_);
        return new TSTypeParameterDeclaration(_result_);
    }

    typeParamsConst(): TSTypeParameterDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._FunctionSignatureTypeParamsConst(_context_, _instance_);
        return new TSTypeParameterDeclaration(_result_);
    }

    returnType(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._FunctionSignatureReturnType(_context_, _instance_);
        return new TypeNode(_result_);
    }

    setReturnType(type: TypeNode) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _type_ = type.instance;
        bridge.es2panda._FunctionSignatureSetReturnType(_context_, _instance_, _type_);
    }

    returnTypeConst(): TypeNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._FunctionSignatureReturnTypeConst(_context_, _instance_);
        return new TypeNode(_result_);
    }

    iterateConst() {
        throw new Error("Param Type: NodeTraverser");
    }

    transformChildren() {
        throw new Error("Param Type: NodeTransformer");
    }

    clone(): FunctionSignature {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._FunctionSignatureClone(_context_, _instance_);
        return new FunctionSignature(_result_);
    }

    hasReceiverConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._FunctionSignatureHasReceiverConst(_context_, _instance_);
        return _result_;
    }
}

export class GlobalTypesHolder extends NativeObjectWrapper {
    static create(): GlobalTypesHolder {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateGlobalTypesHolder(_context_);
        return new GlobalTypesHolder(_result_);
    }

    addETSEscompatLayer() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._GlobalTypesHolderAddETSEscompatLayer(_context_, _instance_);
    }

    addEtsSpecificTypes() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._GlobalTypesHolderAddEtsSpecificTypes(_context_, _instance_);
    }

    addEtsSpecificBuiltinTypes() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._GlobalTypesHolderAddEtsSpecificBuiltinTypes(_context_, _instance_);
    }

    addTSSpecificTypes() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._GlobalTypesHolderAddTSSpecificTypes(_context_, _instance_);
    }

    addFunctionTypes() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._GlobalTypesHolderAddFunctionTypes(_context_, _instance_);
    }

    globalNumberType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalNumberType(_context_, _instance_);
        return new Type(_result_);
    }

    globalAnyType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalAnyType(_context_, _instance_);
        return new Type(_result_);
    }

    globalStringType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalStringType(_context_, _instance_);
        return new Type(_result_);
    }

    globalBooleanType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalBooleanType(_context_, _instance_);
        return new Type(_result_);
    }

    globalVoidType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalVoidType(_context_, _instance_);
        return new Type(_result_);
    }

    globalNullType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalNullType(_context_, _instance_);
        return new Type(_result_);
    }

    globalUndefinedType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalUndefinedType(_context_, _instance_);
        return new Type(_result_);
    }

    globalUnknownType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalUnknownType(_context_, _instance_);
        return new Type(_result_);
    }

    globalNeverType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalNeverType(_context_, _instance_);
        return new Type(_result_);
    }

    globalNonPrimitiveType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalNonPrimitiveType(_context_, _instance_);
        return new Type(_result_);
    }

    globalBigintType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalBigintType(_context_, _instance_);
        return new Type(_result_);
    }

    globalFalseType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalFalseType(_context_, _instance_);
        return new Type(_result_);
    }

    globalTrueType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalTrueType(_context_, _instance_);
        return new Type(_result_);
    }

    globalNumberOrBigintType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalNumberOrBigintType(_context_, _instance_);
        return new Type(_result_);
    }

    globalStringOrNumberType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalStringOrNumberType(_context_, _instance_);
        return new Type(_result_);
    }

    globalZeroType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalZeroType(_context_, _instance_);
        return new Type(_result_);
    }

    globalEmptyStringType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalEmptyStringType(_context_, _instance_);
        return new Type(_result_);
    }

    globalZeroBigintType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalZeroBigintType(_context_, _instance_);
        return new Type(_result_);
    }

    globalPrimitiveType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalPrimitiveType(_context_, _instance_);
        return new Type(_result_);
    }

    globalEmptyTupleType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalEmptyTupleType(_context_, _instance_);
        return new Type(_result_);
    }

    globalEmptyObjectType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalEmptyObjectType(_context_, _instance_);
        return new Type(_result_);
    }

    globalResolvingReturnType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalResolvingReturnType(_context_, _instance_);
        return new Type(_result_);
    }

    globalErrorType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalErrorType(_context_, _instance_);
        return new Type(_result_);
    }

    globalByteType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalByteType(_context_, _instance_);
        return new Type(_result_);
    }

    globalShortType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalShortType(_context_, _instance_);
        return new Type(_result_);
    }

    globalIntType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalIntType(_context_, _instance_);
        return new Type(_result_);
    }

    globalLongType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalLongType(_context_, _instance_);
        return new Type(_result_);
    }

    globalFloatType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalFloatType(_context_, _instance_);
        return new Type(_result_);
    }

    globalDoubleType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalDoubleType(_context_, _instance_);
        return new Type(_result_);
    }

    globalCharType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalCharType(_context_, _instance_);
        return new Type(_result_);
    }

    globalETSBooleanType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalETSBooleanType(_context_, _instance_);
        return new Type(_result_);
    }

    globalETSStringLiteralType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalETSStringLiteralType(_context_, _instance_);
        return new Type(_result_);
    }

    globalETSVoidType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalETSVoidType(_context_, _instance_);
        return new Type(_result_);
    }

    globalETSObjectType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalETSObjectType(_context_, _instance_);
        return new Type(_result_);
    }

    globalETSNullType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalETSNullType(_context_, _instance_);
        return new Type(_result_);
    }

    globalETSUndefinedType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalETSUndefinedType(_context_, _instance_);
        return new Type(_result_);
    }

    globalETSNeverType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalETSNeverType(_context_, _instance_);
        return new Type(_result_);
    }

    globalETSNullishType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalETSNullishType(_context_, _instance_);
        return new Type(_result_);
    }

    globalETSNullishObjectType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalETSNullishObjectType(_context_, _instance_);
        return new Type(_result_);
    }

    globalWildcardType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalWildcardType(_context_, _instance_);
        return new Type(_result_);
    }

    globalETSBooleanBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalETSBooleanBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalByteBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalByteBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalCharBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalCharBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalComparableBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalComparableBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalConsoleBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalConsoleBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalDoubleBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalDoubleBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalExceptionBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalExceptionBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalFloatBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalFloatBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalFloatingBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalFloatingBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalIntegerBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalIntegerBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalIntegralBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalIntegralBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalLongBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalLongBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalErrorBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalErrorBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalRuntimeBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalRuntimeBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalShortBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalShortBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalStackTraceElementBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalStackTraceElementBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalStackTraceBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalStackTraceBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalArrayIndexOutOfBoundsErrorBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalArrayIndexOutOfBoundsErrorBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalArithmeticErrorBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalArithmeticErrorBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalClassCastErrorBuiltinTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalClassCastErrorBuiltinTypeConst(_context_, _instance_);
        return new Type(_result_);
    }

    globalETSStringBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalETSStringBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalETSBigIntBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalETSBigIntBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalETSBigIntLiteralType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalETSBigIntLiteralType(_context_, _instance_);
        return new Type(_result_);
    }

    globalStringBuilderBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalStringBuilderBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalTypeBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalTypeBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalTypesBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalTypesBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalPromiseBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalPromiseBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalBoxBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalBoxBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalBooleanBoxBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalBooleanBoxBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalByteBoxBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalByteBoxBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalCharBoxBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalCharBoxBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalShortBoxBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalShortBoxBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalIntBoxBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalIntBoxBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalLongBoxBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalLongBoxBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalFloatBoxBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalFloatBoxBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalDoubleBoxBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalDoubleBoxBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    variadicFunctionTypeThreshold(): number {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderVariadicFunctionTypeThreshold(_context_, _instance_);
        return _result_;
    }

    globalFunctionBuiltinType(nargs: number, flags: ScriptFunctionFlags): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _nargs_ = nargs;
        let _flags_ = flags;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalFunctionBuiltinType(_context_, _instance_, _nargs_, _flags_);
        return new Type(_result_);
    }

    globalArrayBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalArrayBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalAssertionErrorBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalAssertionErrorBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalDivideByZeroErrorBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalDivideByZeroErrorBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalNullPointerErrorBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalNullPointerErrorBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalUncaughtExceptionErrorBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalUncaughtExceptionErrorBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalMapBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalMapBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalRegExpBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalRegExpBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalSetBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalSetBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalJSRuntimeBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalJSRuntimeBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalJSValueBuiltinType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalJSValueBuiltinType(_context_, _instance_);
        return new Type(_result_);
    }

    globalTypeError(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._GlobalTypesHolderGlobalTypeError(_context_, _instance_);
        return new Type(_result_);
    }

    initializeBuiltin(name: string, type: Type) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _name_ = passString(name);
        let _type_ = type.instance;
        bridge.es2panda._GlobalTypesHolderInitializeBuiltin(_context_, _instance_, _name_, _type_);
    }
}

export class ImportSource extends NativeObjectWrapper {
    static create(
        source: StringLiteral,
        hasDecl: boolean,
    ): ImportSource {
        return new ImportSource(
            global.es2panda._CreateImportSource(
                global.context,
                source.peer,
                resolveSource(source).peer,
                hasDecl
            )
        )
    }

    sourceConst(): StringLiteral {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ImportSourceSourceConst(_context_, _instance_);
        return new StringLiteral(_result_);
    }

    source(): StringLiteral {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ImportSourceSource(_context_, _instance_);
        return new StringLiteral(_result_);
    }

    resolvedSourceConst(): StringLiteral {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ImportSourceResolvedSourceConst(_context_, _instance_);
        return new StringLiteral(_result_);
    }

    resolvedSource(): StringLiteral {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ImportSourceResolvedSource(_context_, _instance_);
        return new StringLiteral(_result_);
    }

    hasDeclConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ImportSourceHasDeclConst(_context_, _instance_);
        return _result_;
    }
}

export class RecordTable extends NativeObjectWrapper {
    static create(flags: RecordTableFlags): RecordTable {
        let _context_ = global.context;
        let _flags_ = flags;
        let _result_ = bridge.es2panda._CreateRecordTable(_context_, _flags_);
        return new RecordTable(_result_);
    }

    isExternalConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._RecordTableIsExternalConst(_context_, _instance_);
        return _result_;
    }

    classDefinitions() {
        throw new Error("Return Type: ArenaSet<ir::ClassDefinition *>");
    }

    classDefinitionsConst() {
        throw new Error("Return Type: ArenaSet<ir::ClassDefinition *>");
    }

    interfaceDeclarations() {
        throw new Error("Return Type: ArenaSet<ir::TSInterfaceDeclaration *>");
    }

    interfaceDeclarationsConst() {
        throw new Error("Return Type: ArenaSet<ir::TSInterfaceDeclaration *>");
    }

    annotationDeclarations() {
        throw new Error("Return Type: ArenaSet<ir::AnnotationDeclaration *>");
    }

    annotationDeclarationsConst() {
        throw new Error("Return Type: ArenaSet<ir::AnnotationDeclaration *>");
    }

    signatures() {
        throw new Error("Return Type: ArenaVector<FunctionScope *>");
    }

    signaturesConst() {
        throw new Error("Return Type: ArenaVector<FunctionScope *>");
    }

    setClassDefinition(classDefinition: ClassDefinition) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _classDefinition_ = classDefinition.instance;
        bridge.es2panda._RecordTableSetClassDefinition(_context_, _instance_, _classDefinition_);
    }

    classDefinition(): ClassDefinition {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._RecordTableClassDefinition(_context_, _instance_);
        return new ClassDefinition(_result_);
    }

    classDefinitionConst(): ClassDefinition {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._RecordTableClassDefinitionConst(_context_, _instance_);
        return new ClassDefinition(_result_);
    }

    setInterfaceDeclaration(interfaceDeclaration: TSInterfaceDeclaration) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _interfaceDeclaration_ = interfaceDeclaration.instance;
        bridge.es2panda._RecordTableSetInterfaceDeclaration(_context_, _instance_, _interfaceDeclaration_);
    }

    interfaceDeclaration(): TSInterfaceDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._RecordTableInterfaceDeclaration(_context_, _instance_);
        return new TSInterfaceDeclaration(_result_);
    }

    interfaceDeclarationConst(): TSInterfaceDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._RecordTableInterfaceDeclarationConst(_context_, _instance_);
        return new TSInterfaceDeclaration(_result_);
    }

    setAnnotationDeclaration(annotationDeclaration: AnnotationDeclaration) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _annotationDeclaration_ = annotationDeclaration.instance;
        bridge.es2panda._RecordTableSetAnnotationDeclaration(_context_, _instance_, _annotationDeclaration_);
    }

    annotationDeclaration(): AnnotationDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._RecordTableAnnotationDeclaration(_context_, _instance_);
        return new AnnotationDeclaration(_result_);
    }

    annotationDeclarationConst(): AnnotationDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._RecordTableAnnotationDeclarationConst(_context_, _instance_);
        return new AnnotationDeclaration(_result_);
    }

    setProgram() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._RecordTableSetProgram(_context_, _instance_);
    }

    recordNameConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._RecordTableRecordNameConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }
}

export class ResolveResult extends NativeObjectWrapper {
    static create(v: Variable, kind: ResolvedKind): ResolveResult {
        let _context_ = global.context;
        let _v_ = v.instance;
        let _kind_ = kind;
        let _result_ = bridge.es2panda._CreateResolveResult(_context_, _v_, _kind_);
        return new ResolveResult(_result_);
    }

    variable(): Variable {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ResolveResultVariable(_context_, _instance_);
        return new Variable(_result_);
    }

    kind(): ResolvedKind {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ResolveResultKind(_context_, _instance_);
        return _result_;
    }
}

export class Scope extends NativeObjectWrapper {
    typeConst(): ScopeType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeTypeConst(_context_, _instance_);
        return _result_;
    }

    isVariableScopeConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeIsVariableScopeConst(_context_, _instance_);
        return _result_;
    }

    isFunctionVariableScopeConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeIsFunctionVariableScopeConst(_context_, _instance_);
        return _result_;
    }

    asFunctionVariableScope(): FunctionScope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeAsFunctionVariableScope(_context_, _instance_);
        return new FunctionScope(_result_);
    }

    asFunctionVariableScopeConst(): FunctionScope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeAsFunctionVariableScopeConst(_context_, _instance_);
        return new FunctionScope(_result_);
    }

    asVariableScope(): VariableScope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeAsVariableScope(_context_, _instance_);
        return new VariableScope(_result_);
    }

    asVariableScopeConst(): VariableScope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeAsVariableScopeConst(_context_, _instance_);
        return new VariableScope(_result_);
    }

    enclosingVariableScope(): VariableScope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeEnclosingVariableScope(_context_, _instance_);
        return new VariableScope(_result_);
    }

    enclosingVariableScopeConst(): VariableScope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeEnclosingVariableScopeConst(_context_, _instance_);
        return new VariableScope(_result_);
    }

    enclosingClassScope(): ClassScope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeEnclosingClassScope(_context_, _instance_);
        return new ClassScope(_result_);
    }

    enclosingClassScopeConst(): ClassScope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeEnclosingClassScopeConst(_context_, _instance_);
        return new ClassScope(_result_);
    }

    addFlag(flag: ScopeFlags) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _flag_ = flag;
        bridge.es2panda._ScopeAddFlag(_context_, _instance_, _flag_);
    }

    clearFlag(flag: ScopeFlags) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _flag_ = flag;
        bridge.es2panda._ScopeClearFlag(_context_, _instance_, _flag_);
    }

    hasFlagConst(flag: ScopeFlags): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _flag_ = flag;
        let _result_ = bridge.es2panda._ScopeHasFlagConst(_context_, _instance_, _flag_);
        return _result_;
    }

    decls() {
        throw new Error("Return Type: ArenaVector<Decl *>");
    }

    declsConst() {
        throw new Error("Return Type: ArenaVector<Decl *>");
    }

    setParent(parent: Scope) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _parent_ = parent.instance;
        bridge.es2panda._ScopeSetParent(_context_, _instance_, _parent_);
    }

    parent(): Scope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeParent(_context_, _instance_);
        return new Scope(_result_);
    }

    parentConst(): Scope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeParentConst(_context_, _instance_);
        return new Scope(_result_);
    }

    scopeStartConst(): IRNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeScopeStartConst(_context_, _instance_);
        return new IRNode(_result_);
    }

    scopeEndConst(): IRNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeScopeEndConst(_context_, _instance_);
        return new IRNode(_result_);
    }

    setScopeStart(ins: IRNode) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _ins_ = ins.instance;
        bridge.es2panda._ScopeSetScopeStart(_context_, _instance_, _ins_);
    }

    setScopeEnd(ins: IRNode) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _ins_ = ins.instance;
        bridge.es2panda._ScopeSetScopeEnd(_context_, _instance_, _ins_);
    }

    node(): AstNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeNode(_context_, _instance_);
        return new AstNode(_result_);
    }

    nodeConst(): AstNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeNodeConst(_context_, _instance_);
        return new AstNode(_result_);
    }

    bindNode(node: AstNode) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _node_ = node.instance;
        bridge.es2panda._ScopeBindNode(_context_, _instance_, _node_);
    }

    addDecl() {
        throw new Error("Param Type: ScriptExtension");
    }

    addTsDecl() {
        throw new Error("Param Type: ScriptExtension");
    }

    mergeBindings() {
        throw new Error("Param Type: VariableMap");
    }

    eraseBinding() {
        throw new Error("Return Type: VariableMap::size_type");
    }

    bindingsConst() {
        throw new Error("Return Type: VariableMap");
    }

    orderedBindingsConst() {
        throw new Error("Return Type: ArenaMap<util::StringView, Variable *>");
    }

    addBinding() {
        throw new Error("Param Type: ScriptExtension");
    }

    findLocalConst(name: string, options: ResolveBindingOptions): Variable {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _name_ = passString(name);
        let _options_ = options;
        let _result_ = bridge.es2panda._ScopeFindLocalConst(_context_, _instance_, _name_, _options_);
        return new Variable(_result_);
    }

    isSuperscopeOfConst(subscope: Scope): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _subscope_ = subscope.instance;
        let _result_ = bridge.es2panda._ScopeIsSuperscopeOfConst(_context_, _instance_, _subscope_);
        return _result_;
    }

    findConst() {
        throw new Error("Return Type: ConstScopeFindResult");
    }

    find(name: string, options: ResolveBindingOptions): ScopeFindResult {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _name_ = passString(name);
        let _options_ = options;
        let _result_ = bridge.es2panda._ScopeFind(_context_, _instance_, _name_, _options_);
        return new ScopeFindResult(_result_);
    }

    findInGlobalConst() {
        throw new Error("Return Type: ConstScopeFindResult");
    }

    findInFunctionScopeConst() {
        throw new Error("Return Type: ConstScopeFindResult");
    }

    findDeclConst(name: string): Decl {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _name_ = passString(name);
        let _result_ = bridge.es2panda._ScopeFindDeclConst(_context_, _instance_, _name_);
        return new Decl(_result_);
    }

    isVariableScope(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeIsVariableScope(_instance_);
        return _result_;
    }

    isParamScope(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeIsParamScope(_instance_);
        return _result_;
    }

    isCatchParamScope(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeIsCatchParamScope(_instance_);
        return _result_;
    }

    isFunctionParamScope(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeIsFunctionParamScope(_instance_);
        return _result_;
    }

    isCatchScope(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeIsCatchScope(_instance_);
        return _result_;
    }

    isClassScope(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeIsClassScope(_instance_);
        return _result_;
    }

    isAnnotationScope(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeIsAnnotationScope(_instance_);
        return _result_;
    }

    isAnnotationParamScope(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeIsAnnotationParamScope(_instance_);
        return _result_;
    }

    isLocalScope(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeIsLocalScope(_instance_);
        return _result_;
    }

    isLocalScopeWithTypeAlias(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeIsLocalScopeWithTypeAlias(_instance_);
        return _result_;
    }

    isLoopScope(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeIsLoopScope(_instance_);
        return _result_;
    }

    isLoopDeclarationScope(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeIsLoopDeclarationScope(_instance_);
        return _result_;
    }

    isFunctionScope(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeIsFunctionScope(_instance_);
        return _result_;
    }

    isGlobalScope(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeIsGlobalScope(_instance_);
        return _result_;
    }

    isModuleScope(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ScopeIsModuleScope(_instance_);
        return _result_;
    }
}

export class LocalScope extends Scope {
    static create(parent: Scope): LocalScope {
        let _context_ = global.context;
        let _parent_ = parent.instance;
        let _result_ = bridge.es2panda._CreateLocalScope(_context_, _parent_);
        return new LocalScope(_result_);
    }

    static create1(parent: Scope, flags: ScopeFlags): LocalScope {
        let _context_ = global.context;
        let _parent_ = parent.instance;
        let _flags_ = flags;
        let _result_ = bridge.es2panda._CreateLocalScope1(_context_, _parent_, _flags_);
        return new LocalScope(_result_);
    }
}

export class ParamScope extends Scope {
    params() {
        throw new Error("Return Type: ArenaVector<LocalVariable *>");
    }

    paramsConst() {
        throw new Error("Return Type: ArenaVector<LocalVariable *>");
    }
}

export class VariableScope extends Scope {
    nextSlot(): number {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._VariableScopeNextSlot(_context_, _instance_);
        return _result_;
    }

    lexicalSlotsConst(): number {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._VariableScopeLexicalSlotsConst(_context_, _instance_);
        return _result_;
    }

    needLexEnvConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._VariableScopeNeedLexEnvConst(_context_, _instance_);
        return _result_;
    }

    evalBindingsConst(): number {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._VariableScopeEvalBindingsConst(_context_, _instance_);
        return _result_;
    }

    checkDirectEval() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._VariableScopeCheckDirectEval(_context_, _instance_);
    }
}

export class LocalScopeWithTypeAlias extends LocalScope {
    static createLocalScopeWithTypeAlias(parent: Scope): LocalScopeWithTypeAlias {
        let _context_ = global.context;
        let _parent_ = parent.instance;
        let _result_ = bridge.es2panda._CreateLocalScopeWithTypeAlias(_context_, _parent_);
        return new LocalScopeWithTypeAlias(_result_);
    }

    static createLocalScopeWithTypeAlias1(parent: Scope, flags: ScopeFlags): LocalScopeWithTypeAlias {
        let _context_ = global.context;
        let _parent_ = parent.instance;
        let _flags_ = flags;
        let _result_ = bridge.es2panda._CreateLocalScopeWithTypeAlias1(_context_, _parent_, _flags_);
        return new LocalScopeWithTypeAlias(_result_);
    }

    typeAliasScopeConst(): LocalScope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._LocalScopeWithTypeAliasTypeAliasScopeConst(_context_, _instance_);
        return new LocalScope(_result_);
    }

    typeAliasScope(): LocalScope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._LocalScopeWithTypeAliasTypeAliasScope(_context_, _instance_);
        return new LocalScope(_result_);
    }
}

export class AnnotationParamScope extends ParamScope {
    static create(parent: Scope): AnnotationParamScope {
        let _context_ = global.context;
        let _parent_ = parent.instance;
        let _result_ = bridge.es2panda._CreateAnnotationParamScope(_context_, _parent_);
        return new AnnotationParamScope(_result_);
    }
}

export class CatchParamScope extends ParamScope {
    static create(parent: Scope): CatchParamScope {
        let _context_ = global.context;
        let _parent_ = parent.instance;
        let _result_ = bridge.es2panda._CreateCatchParamScope(_context_, _parent_);
        return new CatchParamScope(_result_);
    }
}

export class FunctionParamScope extends ParamScope {
    static create(parent: Scope): FunctionParamScope {
        let _context_ = global.context;
        let _parent_ = parent.instance;
        let _result_ = bridge.es2panda._CreateFunctionParamScope(_context_, _parent_);
        return new FunctionParamScope(_result_);
    }

    getFunctionScopeConst(): FunctionScope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._FunctionParamScopeGetFunctionScopeConst(_context_, _instance_);
        return new FunctionScope(_result_);
    }

    bindFunctionScope(funcScope: FunctionScope) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _funcScope_ = funcScope.instance;
        bridge.es2panda._FunctionParamScopeBindFunctionScope(_context_, _instance_, _funcScope_);
    }

    nameVarConst(): LocalVariable {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._FunctionParamScopeNameVarConst(_context_, _instance_);
        return new LocalVariable(_result_);
    }

    bindName(name: string) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _name_ = passString(name);
        bridge.es2panda._FunctionParamScopeBindName(_context_, _instance_, _name_);
    }
}

export class LoopDeclarationScope extends VariableScope {
    static create(parent: Scope): LoopDeclarationScope {
        let _context_ = global.context;
        let _parent_ = parent.instance;
        let _result_ = bridge.es2panda._CreateLoopDeclarationScope(_context_, _parent_);
        return new LoopDeclarationScope(_result_);
    }

    initScope(): Scope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._LoopDeclarationScopeInitScope(_context_, _instance_);
        return new Scope(_result_);
    }

    convertToVariableScope() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._LoopDeclarationScopeConvertToVariableScope(_context_, _instance_);
    }
}

export class LoopScope extends VariableScope {
    static create(parent: Scope): LoopScope {
        let _context_ = global.context;
        let _parent_ = parent.instance;
        let _result_ = bridge.es2panda._CreateLoopScope(_context_, _parent_);
        return new LoopScope(_result_);
    }

    declScope(): LoopDeclarationScope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._LoopScopeDeclScope(_context_, _instance_);
        return new LoopDeclarationScope(_result_);
    }

    bindDecls(declScope: LoopDeclarationScope) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _declScope_ = declScope.instance;
        bridge.es2panda._LoopScopeBindDecls(_context_, _instance_, _declScope_);
    }

    convertToVariableScope() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._LoopScopeConvertToVariableScope(_context_, _instance_);
    }
}

export class ScopeWithParamScope_LocalScopeWithTypeAlias_CatchParamScope extends CatchParamScope {}

export class ScopeWithParamScope_VariableScope_FunctionParamScope extends FunctionParamScope {}

export class ClassScope extends LocalScopeWithTypeAlias {
    static createClassScope(parent: Scope): ClassScope {
        let _context_ = global.context;
        let _parent_ = parent.instance;
        let _result_ = bridge.es2panda._CreateClassScope(_context_, _parent_);
        return new ClassScope(_result_);
    }

    staticDeclScope(): LocalScope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassScopeStaticDeclScope(_context_, _instance_);
        return new LocalScope(_result_);
    }

    staticDeclScopeConst(): LocalScope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassScopeStaticDeclScopeConst(_context_, _instance_);
        return new LocalScope(_result_);
    }

    staticFieldScope(): LocalScope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassScopeStaticFieldScope(_context_, _instance_);
        return new LocalScope(_result_);
    }

    staticFieldScopeConst(): LocalScope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassScopeStaticFieldScopeConst(_context_, _instance_);
        return new LocalScope(_result_);
    }

    staticMethodScope(): LocalScope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassScopeStaticMethodScope(_context_, _instance_);
        return new LocalScope(_result_);
    }

    staticMethodScopeConst(): LocalScope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassScopeStaticMethodScopeConst(_context_, _instance_);
        return new LocalScope(_result_);
    }

    instanceFieldScope(): LocalScope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassScopeInstanceFieldScope(_context_, _instance_);
        return new LocalScope(_result_);
    }

    instanceFieldScopeConst(): LocalScope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassScopeInstanceFieldScopeConst(_context_, _instance_);
        return new LocalScope(_result_);
    }

    instanceMethodScope(): LocalScope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassScopeInstanceMethodScope(_context_, _instance_);
        return new LocalScope(_result_);
    }

    instanceMethodScopeConst(): LocalScope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassScopeInstanceMethodScopeConst(_context_, _instance_);
        return new LocalScope(_result_);
    }

    instanceDeclScope(): LocalScope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassScopeInstanceDeclScope(_context_, _instance_);
        return new LocalScope(_result_);
    }

    instanceDeclScopeConst(): LocalScope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassScopeInstanceDeclScopeConst(_context_, _instance_);
        return new LocalScope(_result_);
    }

    getAndIncrementAnonymousClassIdxConst(): number {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ClassScopeGetAndIncrementAnonymousClassIdxConst(_context_, _instance_);
        return _result_;
    }

    setBindingProps(newDecl: Decl, props: BindingProps, isStatic: boolean) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _newDecl_ = newDecl.instance;
        let _props_ = props.instance;
        let _isStatic_ = isStatic;
        bridge.es2panda._ClassScopeSetBindingProps(_context_, _instance_, _newDecl_, _props_, _isStatic_);
    }
}

export class AnnotationScope extends ClassScope {
    static createAnnotationScope(parent: Scope): AnnotationScope {
        let _context_ = global.context;
        let _parent_ = parent.instance;
        let _result_ = bridge.es2panda._CreateAnnotationScope(_context_, _parent_);
        return new AnnotationScope(_result_);
    }
}

export class CatchScope extends ScopeWithParamScope_LocalScopeWithTypeAlias_CatchParamScope {
    static create(parent: Scope): CatchScope {
        let _context_ = global.context;
        let _parent_ = parent.instance;
        let _result_ = bridge.es2panda._CreateCatchScope(_context_, _parent_);
        return new CatchScope(_result_);
    }
}

export class FunctionScope extends ScopeWithParamScope_VariableScope_FunctionParamScope {
    static create(parent: Scope): FunctionScope {
        let _context_ = global.context;
        let _parent_ = parent.instance;
        let _result_ = bridge.es2panda._CreateFunctionScope(_context_, _parent_);
        return new FunctionScope(_result_);
    }

    bindName(name: string) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _name_ = passString(name);
        bridge.es2panda._FunctionScopeBindName(_context_, _instance_, _name_);
    }

    bindInternalName(internalName: string) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _internalName_ = passString(internalName);
        bridge.es2panda._FunctionScopeBindInternalName(_context_, _instance_, _internalName_);
    }

    nameConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._FunctionScopeNameConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    internalNameConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._FunctionScopeInternalNameConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    typeAliasScopeConst(): LocalScope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._FunctionScopeTypeAliasScopeConst(_context_, _instance_);
        return new LocalScope(_result_);
    }

    insertBindingIfAbsentInScope() {
        throw new Error("Param Type: VariableFlags");
    }
}

export class GlobalScope extends FunctionScope {
    static createGlobalScope(context: Context): GlobalScope {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateGlobalScope(_context_);
        return new GlobalScope(_result_);
    }

    isForeignBindingConst(name: string): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _name_ = passString(name);
        let _result_ = bridge.es2panda._GlobalScopeIsForeignBindingConst(_context_, _instance_, _name_);
        return _result_;
    }
}

export class ModuleScope extends GlobalScope {
    static createModuleScope(context: Context): ModuleScope {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateModuleScope(_context_);
        return new ModuleScope(_result_);
    }

    localExportsConst() {
        throw new Error("Return Type: LocalExportNameMap");
    }

    addImportDecl() {
        throw new Error("Param Type: ImportDeclList");
    }

    addExportDecl(exportDecl: AstNode, decl: ExportDecl) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _exportDecl_ = exportDecl.instance;
        let _decl_ = decl.instance;
        bridge.es2panda._ModuleScopeAddExportDecl(_context_, _instance_, _exportDecl_, _decl_);
    }

    addExportDecl1() {
        throw new Error("Param Type: ExportDeclList");
    }

    exportAnalysis(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ModuleScopeExportAnalysis(_context_, _instance_);
        return _result_;
    }
}

export class Signature extends NativeObjectWrapper {
    static create(signatureInfo: SignatureInfo, returnType: Type): Signature {
        let _context_ = global.context;
        let _signatureInfo_ = signatureInfo.instance;
        let _returnType_ = returnType.instance;
        let _result_ = bridge.es2panda._CreateSignature(_context_, _signatureInfo_, _returnType_);
        return new Signature(_result_);
    }

    static create1(signatureInfo: SignatureInfo, returnType: Type, internalName: string): Signature {
        let _context_ = global.context;
        let _signatureInfo_ = signatureInfo.instance;
        let _returnType_ = returnType.instance;
        let _internalName_ = passString(internalName);
        let _result_ = bridge.es2panda._CreateSignature1(_context_, _signatureInfo_, _returnType_, _internalName_);
        return new Signature(_result_);
    }

    static create2(signatureInfo: SignatureInfo, returnType: Type, func: ScriptFunction): Signature {
        let _context_ = global.context;
        let _signatureInfo_ = signatureInfo.instance;
        let _returnType_ = returnType.instance;
        let _func_ = func.instance;
        let _result_ = bridge.es2panda._CreateSignature2(_context_, _signatureInfo_, _returnType_, _func_);
        return new Signature(_result_);
    }

    getSignatureInfoConst(): SignatureInfo {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SignatureGetSignatureInfoConst(_context_, _instance_);
        return new SignatureInfo(_result_);
    }

    getSignatureInfo(): SignatureInfo {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SignatureGetSignatureInfo(_context_, _instance_);
        return new SignatureInfo(_result_);
    }

    typeParamsConst() {
        throw new Error("Return Type: ArenaVector<Type *>");
    }

    typeParams() {
        throw new Error("Return Type: ArenaVector<Type *>");
    }

    paramsConst() {
        throw new Error("Return Type: ArenaVector<varbinder::LocalVariable *>");
    }

    params() {
        throw new Error("Return Type: ArenaVector<varbinder::LocalVariable *>");
    }

    returnTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SignatureReturnTypeConst(_context_, _instance_);
        return new Type(_result_);
    }

    returnType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SignatureReturnType(_context_, _instance_);
        return new Type(_result_);
    }

    minArgCountConst(): number {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SignatureMinArgCountConst(_context_, _instance_);
        return _result_;
    }

    minArgCount(count: number) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _count_ = count;
        bridge.es2panda._SignatureMinArgCount(_context_, _instance_, _count_);
    }

    optionalArgCountConst(): number {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SignatureOptionalArgCountConst(_context_, _instance_);
        return _result_;
    }

    setReturnType(type: Type) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _type_ = type.instance;
        bridge.es2panda._SignatureSetReturnType(_context_, _instance_, _type_);
    }

    setOwner(owner: ETSObjectType) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _owner_ = owner.instance;
        bridge.es2panda._SignatureSetOwner(_context_, _instance_, _owner_);
    }

    setOwnerVar(owner: Variable) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _owner_ = owner.instance;
        bridge.es2panda._SignatureSetOwnerVar(_context_, _instance_, _owner_);
    }

    setFunction(_function_: ScriptFunction) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let __function__ = _function_.instance;
        bridge.es2panda._SignatureSetFunction(_context_, _instance_, __function__);
    }

    function(): ScriptFunction {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SignatureFunction(_context_, _instance_);
        return new ScriptFunction(_result_);
    }

    owner(): ETSObjectType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SignatureOwner(_context_, _instance_);
        return new ETSObjectType(_result_);
    }

    ownerConst(): ETSObjectType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SignatureOwnerConst(_context_, _instance_);
        return new ETSObjectType(_result_);
    }

    ownerVar(): Variable {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SignatureOwnerVar(_context_, _instance_);
        return new Variable(_result_);
    }

    functionConst(): ScriptFunction {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SignatureFunctionConst(_context_, _instance_);
        return new ScriptFunction(_result_);
    }

    restVarConst(): LocalVariable {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SignatureRestVarConst(_context_, _instance_);
        return new LocalVariable(_result_);
    }

    protectionFlagConst(): number {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SignatureProtectionFlagConst(_context_, _instance_);
        return _result_;
    }

    flagsConst(): SignatureFlags {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SignatureFlagsConst(_context_, _instance_);
        return _result_;
    }

    addSignatureFlag(flag: SignatureFlags) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _flag_ = flag;
        bridge.es2panda._SignatureAddSignatureFlag(_context_, _instance_, _flag_);
    }

    removeSignatureFlag(flag: SignatureFlags) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _flag_ = flag;
        bridge.es2panda._SignatureRemoveSignatureFlag(_context_, _instance_, _flag_);
    }

    hasSignatureFlagConst(flag: SignatureFlags): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _flag_ = flag;
        let _result_ = bridge.es2panda._SignatureHasSignatureFlagConst(_context_, _instance_, _flag_);
        return _result_;
    }

    hasRestParameterConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SignatureHasRestParameterConst(_context_, _instance_);
        return _result_;
    }

    isFinalConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SignatureIsFinalConst(_context_, _instance_);
        return _result_;
    }

    isTypeAnnotationConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SignatureIsTypeAnnotationConst(_context_, _instance_);
        return _result_;
    }

    throwsConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SignatureThrowsConst(_context_, _instance_);
        return _result_;
    }

    rethrowsConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SignatureRethrowsConst(_context_, _instance_);
        return _result_;
    }

    throwingConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SignatureThrowingConst(_context_, _instance_);
        return _result_;
    }

    internalNameConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SignatureInternalNameConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    copy(relation: TypeRelation, globalTypes: GlobalTypesHolder): Signature {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _relation_ = relation.instance;
        let _globalTypes_ = globalTypes.instance;
        let _result_ = bridge.es2panda._SignatureCopy(_context_, _instance_, _relation_, _globalTypes_);
        return new Signature(_result_);
    }

    substitute() {
        throw new Error("Param Type: Substitution *");
    }

    clone(): Signature {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SignatureClone(_context_, _instance_);
        return new Signature(_result_);
    }

    toStringConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SignatureToStringConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    compatible(relation: TypeRelation, other: Signature) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _relation_ = relation.instance;
        let _other_ = other.instance;
        bridge.es2panda._SignatureCompatible(_context_, _instance_, _relation_, _other_);
    }

    assignmentTarget(relation: TypeRelation, source: Signature) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _relation_ = relation.instance;
        let _source_ = source.instance;
        bridge.es2panda._SignatureAssignmentTarget(_context_, _instance_, _relation_, _source_);
    }

    boxPrimitives(): Signature {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SignatureBoxPrimitives(_context_, _instance_);
        return new Signature(_result_);
    }
}

export class SrcDumper extends NativeObjectWrapper {
    static create(node: AstNode): SrcDumper {
        let _context_ = global.context;
        let _node_ = node.instance;
        let _result_ = bridge.es2panda._CreateSrcDumper(_context_, _node_);
        return new SrcDumper(_result_);
    }

    add(str: string) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _str_ = passString(str);
        bridge.es2panda._SrcDumperAdd(_context_, _instance_, _str_);
    }

    add1(i: number) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _i_ = i;
        bridge.es2panda._SrcDumperAdd1(_context_, _instance_, _i_);
    }

    add2(l: number) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _l_ = l;
        bridge.es2panda._SrcDumperAdd2(_context_, _instance_, _l_);
    }

    add3(f: number) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _f_ = f;
        bridge.es2panda._SrcDumperAdd3(_context_, _instance_, _f_);
    }

    add4(d: number) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _d_ = d;
        bridge.es2panda._SrcDumperAdd4(_context_, _instance_, _d_);
    }

    strConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._SrcDumperStrConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    incrIndent() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._SrcDumperIncrIndent(_context_, _instance_);
    }

    decrIndent() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._SrcDumperDecrIndent(_context_, _instance_);
    }

    endl(num: number) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _num_ = num;
        bridge.es2panda._SrcDumperEndl(_context_, _instance_, _num_);
    }
}

export class Type extends NativeObjectWrapper {
    isETSStringTypeConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsETSStringTypeConst(_context_, _instance_);
        return _result_;
    }

    isETSBigIntTypeConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsETSBigIntTypeConst(_context_, _instance_);
        return _result_;
    }

    isETSArrowTypeConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsETSArrowTypeConst(_context_, _instance_);
        return _result_;
    }

    isETSPrimitiveTypeConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsETSPrimitiveTypeConst(_context_, _instance_);
        return _result_;
    }

    isETSReferenceTypeConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsETSReferenceTypeConst(_context_, _instance_);
        return _result_;
    }

    isETSAsyncFuncReturnTypeConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsETSAsyncFuncReturnTypeConst(_context_, _instance_);
        return _result_;
    }

    isETSUnboxableObjectConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsETSUnboxableObjectConst(_context_, _instance_);
        return _result_;
    }

    possiblyETSNullConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypePossiblyETSNullConst(_context_, _instance_);
        return _result_;
    }

    possiblyETSUndefinedConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypePossiblyETSUndefinedConst(_context_, _instance_);
        return _result_;
    }

    possiblyETSNullishConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypePossiblyETSNullishConst(_context_, _instance_);
        return _result_;
    }

    definitelyETSNullishConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeDefinitelyETSNullishConst(_context_, _instance_);
        return _result_;
    }

    definitelyNotETSNullishConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeDefinitelyNotETSNullishConst(_context_, _instance_);
        return _result_;
    }

    possiblyETSStringConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypePossiblyETSStringConst(_context_, _instance_);
        return _result_;
    }

    possiblyETSValueTypedConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypePossiblyETSValueTypedConst(_context_, _instance_);
        return _result_;
    }

    possiblyETSValueTypedExceptNullishConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypePossiblyETSValueTypedExceptNullishConst(_context_, _instance_);
        return _result_;
    }

    asETSStringType(): ETSStringType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeAsETSStringType(_context_, _instance_);
        return new ETSStringType(_result_);
    }

    asETSStringTypeConst(): ETSStringType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeAsETSStringTypeConst(_context_, _instance_);
        return new ETSStringType(_result_);
    }

    asETSBigIntTypeConst(): ETSBigIntType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeAsETSBigIntTypeConst(_context_, _instance_);
        return new ETSBigIntType(_result_);
    }

    isETSDynamicTypeConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsETSDynamicTypeConst(_context_, _instance_);
        return _result_;
    }

    asETSDynamicType(): ETSDynamicType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeAsETSDynamicType(_context_, _instance_);
        return new ETSDynamicType(_result_);
    }

    asETSDynamicTypeConst(): ETSDynamicType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeAsETSDynamicTypeConst(_context_, _instance_);
        return new ETSDynamicType(_result_);
    }

    asETSAsyncFuncReturnType(): ETSAsyncFuncReturnType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeAsETSAsyncFuncReturnType(_context_, _instance_);
        return new ETSAsyncFuncReturnType(_result_);
    }

    asETSAsyncFuncReturnTypeConst(): ETSAsyncFuncReturnType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeAsETSAsyncFuncReturnTypeConst(_context_, _instance_);
        return new ETSAsyncFuncReturnType(_result_);
    }

    isETSDynamicFunctionTypeConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsETSDynamicFunctionTypeConst(_context_, _instance_);
        return _result_;
    }

    asETSDynamicFunctionType(): ETSDynamicFunctionType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeAsETSDynamicFunctionType(_context_, _instance_);
        return new ETSDynamicFunctionType(_result_);
    }

    asETSDynamicFunctionTypeConst(): ETSDynamicFunctionType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeAsETSDynamicFunctionTypeConst(_context_, _instance_);
        return new ETSDynamicFunctionType(_result_);
    }

    isConditionalExprTypeConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsConditionalExprTypeConst(_context_, _instance_);
        return _result_;
    }

    isConstantTypeConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsConstantTypeConst(_context_, _instance_);
        return _result_;
    }

    typeFlagsConst() {
        throw new Error("Return Type: TypeFlag");
    }

    hasTypeFlagConst() {
        throw new Error("Param Type: TypeFlag");
    }

    addTypeFlag() {
        throw new Error("Param Type: TypeFlag");
    }

    removeTypeFlag() {
        throw new Error("Param Type: TypeFlag");
    }

    idConst(): number {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIdConst(_context_, _instance_);
        return _result_;
    }

    setVariable(variable: Variable) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _variable_ = variable.instance;
        bridge.es2panda._TypeSetVariable(_context_, _instance_, _variable_);
    }

    variable(): Variable {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeVariable(_context_, _instance_);
        return new Variable(_result_);
    }

    variableConst(): Variable {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeVariableConst(_context_, _instance_);
        return new Variable(_result_);
    }

    toAssemblerTypeViewConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeToAssemblerTypeViewConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    isLambdaObjectConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsLambdaObjectConst(_context_, _instance_);
        return _result_;
    }

    toStringConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeToStringConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    toStringPreciseConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeToStringPreciseConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    toStringAsSrcConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeToStringAsSrcConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    getTypeFactsConst(): TypeFacts {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeGetTypeFactsConst(_context_, _instance_);
        return _result_;
    }

    rankConst(): number {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeRankConst(_context_, _instance_);
        return _result_;
    }

    identical(relation: TypeRelation, other: Type) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _relation_ = relation.instance;
        let _other_ = other.instance;
        bridge.es2panda._TypeIdentical(_context_, _instance_, _relation_, _other_);
    }

    assignmentTarget(relation: TypeRelation, source: Type) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _relation_ = relation.instance;
        let _source_ = source.instance;
        bridge.es2panda._TypeAssignmentTarget(_context_, _instance_, _relation_, _source_);
    }

    assignmentSource(relation: TypeRelation, target: Type): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _relation_ = relation.instance;
        let _target_ = target.instance;
        let _result_ = bridge.es2panda._TypeAssignmentSource(_context_, _instance_, _relation_, _target_);
        return _result_;
    }

    compare(relation: TypeRelation, other: Type) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _relation_ = relation.instance;
        let _other_ = other.instance;
        bridge.es2panda._TypeCompare(_context_, _instance_, _relation_, _other_);
    }

    cast(relation: TypeRelation, target: Type) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _relation_ = relation.instance;
        let _target_ = target.instance;
        bridge.es2panda._TypeCast(_context_, _instance_, _relation_, _target_);
    }

    castTarget(relation: TypeRelation, source: Type) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _relation_ = relation.instance;
        let _source_ = source.instance;
        bridge.es2panda._TypeCastTarget(_context_, _instance_, _relation_, _source_);
    }

    isSupertypeOf(relation: TypeRelation, source: Type) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _relation_ = relation.instance;
        let _source_ = source.instance;
        bridge.es2panda._TypeIsSupertypeOf(_context_, _instance_, _relation_, _source_);
    }

    isSubtypeOf(relation: TypeRelation, target: Type) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _relation_ = relation.instance;
        let _target_ = target.instance;
        bridge.es2panda._TypeIsSubtypeOf(_context_, _instance_, _relation_, _target_);
    }

    asSuper(sourceVar: Variable): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _sourceVar_ = sourceVar.instance;
        let _result_ = bridge.es2panda._TypeAsSuper(_context_, _instance_, _sourceVar_);
        return new Type(_result_);
    }

    static getPrecedence(type: Type): number {
        let _context_ = global.context;
        let _type_ = type.instance;
        let _result_ = bridge.es2panda._TypeGetPrecedence(_context_, _type_);
        return _result_;
    }

    instantiate(relation: TypeRelation, globalTypes: GlobalTypesHolder): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _relation_ = relation.instance;
        let _globalTypes_ = globalTypes.instance;
        let _result_ = bridge.es2panda._TypeInstantiate(_context_, _instance_, _relation_, _globalTypes_);
        return new Type(_result_);
    }

    clone(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeClone(_context_, _instance_);
        return new Type(_result_);
    }

    substitute() {
        throw new Error("Param Type: Substitution *");
    }

    isArrayType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsArrayType(_instance_);
        return _result_;
    }

    isAnyType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsAnyType(_instance_);
        return _result_;
    }

    isBigintLiteralType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsBigintLiteralType(_instance_);
        return _result_;
    }

    isNumberType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsNumberType(_instance_);
        return _result_;
    }

    isStringType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsStringType(_instance_);
        return _result_;
    }

    isBooleanType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsBooleanType(_instance_);
        return _result_;
    }

    isVoidType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsVoidType(_instance_);
        return _result_;
    }

    isNullType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsNullType(_instance_);
        return _result_;
    }

    isUndefinedType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsUndefinedType(_instance_);
        return _result_;
    }

    isUnknownType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsUnknownType(_instance_);
        return _result_;
    }

    isNeverType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsNeverType(_instance_);
        return _result_;
    }

    isUnionType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsUnionType(_instance_);
        return _result_;
    }

    isObjectType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsObjectType(_instance_);
        return _result_;
    }

    isBigintType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsBigintType(_instance_);
        return _result_;
    }

    isBooleanLiteralType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsBooleanLiteralType(_instance_);
        return _result_;
    }

    isNumberLiteralType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsNumberLiteralType(_instance_);
        return _result_;
    }

    isStringLiteralType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsStringLiteralType(_instance_);
        return _result_;
    }

    isEnumType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsEnumType(_instance_);
        return _result_;
    }

    isEnumLiteralType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsEnumLiteralType(_instance_);
        return _result_;
    }

    isTypeParameter(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsTypeParameter(_instance_);
        return _result_;
    }

    isTypeReference(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsTypeReference(_instance_);
        return _result_;
    }

    isByteType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsByteType(_instance_);
        return _result_;
    }

    isShortType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsShortType(_instance_);
        return _result_;
    }

    isIntType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsIntType(_instance_);
        return _result_;
    }

    isLongType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsLongType(_instance_);
        return _result_;
    }

    isFloatType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsFloatType(_instance_);
        return _result_;
    }

    isDoubleType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsDoubleType(_instance_);
        return _result_;
    }

    isCharType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsCharType(_instance_);
        return _result_;
    }

    isETSBooleanType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsETSBooleanType(_instance_);
        return _result_;
    }

    isETSVoidType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsETSVoidType(_instance_);
        return _result_;
    }

    isETSNullType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsETSNullType(_instance_);
        return _result_;
    }

    isETSUndefinedType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsETSUndefinedType(_instance_);
        return _result_;
    }

    isETSNeverType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsETSNeverType(_instance_);
        return _result_;
    }

    isETSFunctionType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsETSFunctionType(_instance_);
        return _result_;
    }

    isETSObjectType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsETSObjectType(_instance_);
        return _result_;
    }

    isETSArrayType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsETSArrayType(_instance_);
        return _result_;
    }

    isETSUnionType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsETSUnionType(_instance_);
        return _result_;
    }

    isNonPrimitiveType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsNonPrimitiveType(_instance_);
        return _result_;
    }

    isWildcardType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsWildcardType(_instance_);
        return _result_;
    }

    isETSTypeParameter(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsETSTypeParameter(_instance_);
        return _result_;
    }

    isETSNonNullishType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsETSNonNullishType(_instance_);
        return _result_;
    }

    isETSReadonlyType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsETSReadonlyType(_instance_);
        return _result_;
    }

    isETSIntEnumType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsETSIntEnumType(_instance_);
        return _result_;
    }

    isETSStringEnumType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsETSStringEnumType(_instance_);
        return _result_;
    }

    isETSEnumType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsETSEnumType(_instance_);
        return _result_;
    }

    isETSExtensionFuncHelperType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsETSExtensionFuncHelperType(_instance_);
        return _result_;
    }

    isETSTupleType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsETSTupleType(_instance_);
        return _result_;
    }

    isETSPartialTypeParameter(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsETSPartialTypeParameter(_instance_);
        return _result_;
    }

    isTypeError(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsTypeError(_instance_);
        return _result_;
    }

    isETSTypeAliasType(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeIsETSTypeAliasType(_instance_);
        return _result_;
    }
}

export class AnyType extends Type {
    static create(): AnyType {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateAnyType(_context_);
        return new AnyType(_result_);
    }
}

export class ArrayType extends Type {
    static create(elementType: Type): ArrayType {
        let _context_ = global.context;
        let _elementType_ = elementType.instance;
        let _result_ = bridge.es2panda._CreateArrayType(_context_, _elementType_);
        return new ArrayType(_result_);
    }

    elementType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ArrayTypeElementType(_context_, _instance_);
        return new Type(_result_);
    }

    elementTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ArrayTypeElementTypeConst(_context_, _instance_);
        return new Type(_result_);
    }
}

export class BigintLiteralType extends Type {
    static create(value: string, negative: boolean): BigintLiteralType {
        let _context_ = global.context;
        let _value_ = passString(value);
        let _negative_ = negative;
        let _result_ = bridge.es2panda._CreateBigintLiteralType(_context_, _value_, _negative_);
        return new BigintLiteralType(_result_);
    }

    valueConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._BigintLiteralTypeValueConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    negativeConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._BigintLiteralTypeNegativeConst(_context_, _instance_);
        return _result_;
    }
}

export class BigintType extends Type {
    static create(): BigintType {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateBigintType(_context_);
        return new BigintType(_result_);
    }
}

export class BooleanLiteralType extends Type {
    static create(value: boolean): BooleanLiteralType {
        let _context_ = global.context;
        let _value_ = value;
        let _result_ = bridge.es2panda._CreateBooleanLiteralType(_context_, _value_);
        return new BooleanLiteralType(_result_);
    }

    valueConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._BooleanLiteralTypeValueConst(_context_, _instance_);
        return _result_;
    }
}

export class BooleanType extends Type {
    static create(): BooleanType {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateBooleanType(_context_);
        return new BooleanType(_result_);
    }
}

export class ByteType extends Type {
    static create(): ByteType {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateByteType(_context_);
        return new ByteType(_result_);
    }

    static create1() {
        throw new Error("Param Type: UType");
    }

    getValueConst() {
        throw new Error("Return Type: UType");
    }
}

export class CharType extends Type {
    static create(): CharType {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateCharType(_context_);
        return new CharType(_result_);
    }

    static create1() {
        throw new Error("Param Type: UType");
    }

    getValueConst() {
        throw new Error("Return Type: UType");
    }
}

export class DoubleType extends Type {
    static create(): DoubleType {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateDoubleType(_context_);
        return new DoubleType(_result_);
    }

    static create1() {
        throw new Error("Param Type: UType");
    }

    getValueConst() {
        throw new Error("Return Type: UType");
    }
}

export class ETSArrayType extends Type {
    static create(elementType: Type): ETSArrayType {
        let _context_ = global.context;
        let _elementType_ = elementType.instance;
        let _result_ = bridge.es2panda._CreateETSArrayType(_context_, _elementType_);
        return new ETSArrayType(_result_);
    }

    elementType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSArrayTypeElementType(_context_, _instance_);
        return new Type(_result_);
    }

    elementTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSArrayTypeElementTypeConst(_context_, _instance_);
        return new Type(_result_);
    }
}

export class ETSBooleanType extends Type {
    static create(): ETSBooleanType {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateETSBooleanType(_context_);
        return new ETSBooleanType(_result_);
    }

    static create1() {
        throw new Error("Param Type: UType");
    }

    getValueConst() {
        throw new Error("Return Type: UType");
    }
}

export class ETSEnumType extends Type {
    static create() {
        throw new Error("Param Type: UType");
    }

    getDeclConst(): TSEnumDeclaration {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSEnumTypeGetDeclConst(_context_, _instance_);
        return new TSEnumDeclaration(_result_);
    }

    boxedTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSEnumTypeBoxedTypeConst(_context_, _instance_);
        return new Type(_result_);
    }

    getMembersConst() {
        throw new Error("Return Type: ArenaVector<ir::AstNode *>");
    }

    getMemberVarConst(): LocalVariable {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSEnumTypeGetMemberVarConst(_context_, _instance_);
        return new LocalVariable(_result_);
    }

    getNameConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSEnumTypeGetNameConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    getOrdinalConst() {
        throw new Error("Return Type: UType");
    }

    lookupConstantConst(expression: Expression, prop: Identifier): ETSEnumType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _expression_ = expression.instance;
        let _prop_ = prop.instance;
        let _result_ = bridge.es2panda._ETSEnumTypeLookupConstantConst(_context_, _instance_, _expression_, _prop_);
        return new ETSEnumType(_result_);
    }

    lookupMethodConst() {
        throw new Error("Return Type: ETSFunctionType *");
    }

    isLiteralTypeConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSEnumTypeIsLiteralTypeConst(_context_, _instance_);
        return _result_;
    }

    isSameEnumTypeConst(other: ETSEnumType): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _other_ = other.instance;
        let _result_ = bridge.es2panda._ETSEnumTypeIsSameEnumTypeConst(_context_, _instance_, _other_);
        return _result_;
    }

    isSameEnumLiteralTypeConst(other: ETSEnumType): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _other_ = other.instance;
        let _result_ = bridge.es2panda._ETSEnumTypeIsSameEnumLiteralTypeConst(_context_, _instance_, _other_);
        return _result_;
    }

    isEnumInstanceExpressionConst(expression: Expression): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _expression_ = expression.instance;
        let _result_ = bridge.es2panda._ETSEnumTypeIsEnumInstanceExpressionConst(_context_, _instance_, _expression_);
        return _result_;
    }

    isEnumLiteralExpressionConst(expression: Expression): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _expression_ = expression.instance;
        let _result_ = bridge.es2panda._ETSEnumTypeIsEnumLiteralExpressionConst(_context_, _instance_, _expression_);
        return _result_;
    }

    isEnumTypeExpressionConst(expression: Expression): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _expression_ = expression.instance;
        let _result_ = bridge.es2panda._ETSEnumTypeIsEnumTypeExpressionConst(_context_, _instance_, _expression_);
        return _result_;
    }

    toStringMethodConst() {
        throw new Error("Return Type: Method");
    }

    setToStringMethod() {
        throw new Error("Param Type: Method");
    }

    valueOfMethodConst() {
        throw new Error("Return Type: Method");
    }

    setValueOfMethod() {
        throw new Error("Param Type: Method");
    }

    getNameMethodConst() {
        throw new Error("Return Type: Method");
    }

    setGetNameMethod() {
        throw new Error("Param Type: Method");
    }

    getValueOfMethodConst() {
        throw new Error("Return Type: Method");
    }

    setGetValueOfMethod() {
        throw new Error("Param Type: Method");
    }

    valuesMethodConst() {
        throw new Error("Return Type: Method");
    }

    setValuesMethod() {
        throw new Error("Param Type: Method");
    }

    fromIntMethodConst() {
        throw new Error("Return Type: Method");
    }

    setFromIntMethod() {
        throw new Error("Param Type: Method");
    }

    boxedFromIntMethodConst() {
        throw new Error("Return Type: Method");
    }

    setBoxedFromIntMethod() {
        throw new Error("Param Type: Method");
    }

    unboxMethodConst() {
        throw new Error("Return Type: Method");
    }

    setUnboxMethod() {
        throw new Error("Param Type: Method");
    }
}

export class ETSExtensionFuncHelperType extends Type {
    static create() {
        throw new Error("Param Type: ETSFunctionType *");
    }

    classMethodType() {
        throw new Error("Return Type: ETSFunctionType *");
    }

    extensionMethodType() {
        throw new Error("Return Type: ETSFunctionType *");
    }
}

export class ETSFunctionTypeChecker extends Type {
    static create() {
        throw new Error("Return Type: checker::ETSFunctionType *");
    }

    static create1() {
        throw new Error("Return Type: checker::ETSFunctionType *");
    }

    static create2() {
        throw new Error("Return Type: checker::ETSFunctionType *");
    }

    static create3() {
        throw new Error("Return Type: checker::ETSFunctionType *");
    }

    callSignatureConst(): Signature {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSFunctionTypeCheckerCallSignatureConst(_context_, _instance_);
        return new Signature(_result_);
    }

    callSignatures() {
        throw new Error("Return Type: ArenaVector<Signature *>");
    }

    callSignaturesConst() {
        throw new Error("Return Type: ArenaVector<Signature *>");
    }

    nameConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSFunctionTypeCheckerNameConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    hasFunctionalInterfaceConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSFunctionTypeCheckerHasFunctionalInterfaceConst(_context_, _instance_);
        return _result_;
    }

    functionalInterfaceConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSFunctionTypeCheckerFunctionalInterfaceConst(_context_, _instance_);
        return new Type(_result_);
    }

    addCallSignature(signature: Signature) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _signature_ = signature.instance;
        bridge.es2panda._ETSFunctionTypeCheckerAddCallSignature(_context_, _instance_, _signature_);
    }

    findSignatureConst(func: ScriptFunction): Signature {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _func_ = func.instance;
        let _result_ = bridge.es2panda._ETSFunctionTypeCheckerFindSignatureConst(_context_, _instance_, _func_);
        return new Signature(_result_);
    }

    findGetterConst(): Signature {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSFunctionTypeCheckerFindGetterConst(_context_, _instance_);
        return new Signature(_result_);
    }

    findSetterConst(): Signature {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSFunctionTypeCheckerFindSetterConst(_context_, _instance_);
        return new Signature(_result_);
    }

    firstAbstractSignatureConst(): Signature {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSFunctionTypeCheckerFirstAbstractSignatureConst(_context_, _instance_);
        return new Signature(_result_);
    }

    castFunctionParamsConst(relation: TypeRelation, targetInvokeSig: Signature): RelationResult {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _relation_ = relation.instance;
        let _targetInvokeSig_ = targetInvokeSig.instance;
        let _result_ = bridge.es2panda._ETSFunctionTypeCheckerCastFunctionParamsConst(_context_, _instance_, _relation_, _targetInvokeSig_);
        return _result_;
    }

    boxPrimitivesConst() {
        throw new Error("Return Type: ETSFunctionType *");
    }
}

export class ETSNonNullishType extends Type {
    static create(tparam: ETSTypeParameter): ETSNonNullishType {
        let _context_ = global.context;
        let _tparam_ = tparam.instance;
        let _result_ = bridge.es2panda._CreateETSNonNullishType(_context_, _tparam_);
        return new ETSNonNullishType(_result_);
    }

    getUnderlyingConst(): ETSTypeParameter {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSNonNullishTypeGetUnderlyingConst(_context_, _instance_);
        return new ETSTypeParameter(_result_);
    }
}

export class ETSNullTypeChecker extends Type {
    static create() {
        throw new Error("Return Type: checker::ETSNullType *");
    }
}

export class ETSObjectType extends Type {
    static create(name: string, internalName: string, declNode: AstNode, flags: ETSObjectFlags): ETSObjectType {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _internalName_ = passString(internalName);
        let _declNode_ = declNode.instance;
        let _flags_ = flags;
        let _result_ = bridge.es2panda._CreateETSObjectType(_context_, _name_, _internalName_, _declNode_, _flags_);
        return new ETSObjectType(_result_);
    }

    addConstructSignature(signature: Signature) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _signature_ = signature.instance;
        bridge.es2panda._ETSObjectTypeAddConstructSignature(_context_, _instance_, _signature_);
    }

    addConstructSignatureConst() {
        throw new Error("Param Type: ArenaVector<Signature *>");
    }

    addInterface(_interface_: ETSObjectType) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let __interface__ = _interface_.instance;
        bridge.es2panda._ETSObjectTypeAddInterface(_context_, _instance_, __interface__);
    }

    setSuperType(_super_: ETSObjectType) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let __super__ = _super_.instance;
        bridge.es2panda._ETSObjectTypeSetSuperType(_context_, _instance_, __super__);
    }

    setTypeArguments() {
        throw new Error("Param Type: ArenaVector<Type *>");
    }

    setEnclosingType(enclosingType: ETSObjectType) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _enclosingType_ = enclosingType.instance;
        bridge.es2panda._ETSObjectTypeSetEnclosingType(_context_, _instance_, _enclosingType_);
    }

    setRelation(relation: TypeRelation) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _relation_ = relation.instance;
        bridge.es2panda._ETSObjectTypeSetRelation(_context_, _instance_, _relation_);
    }

    getRelationConst(): TypeRelation {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeGetRelationConst(_context_, _instance_);
        return new TypeRelation(_result_);
    }

    instanceMethodsConst() {
        throw new Error("Return Type: PropertyMap");
    }

    instanceFieldsConst() {
        throw new Error("Return Type: PropertyMap");
    }

    instanceDeclsConst() {
        throw new Error("Return Type: PropertyMap");
    }

    staticMethodsConst() {
        throw new Error("Return Type: PropertyMap");
    }

    staticFieldsConst() {
        throw new Error("Return Type: PropertyMap");
    }

    staticDeclsConst() {
        throw new Error("Return Type: PropertyMap");
    }

    typeArgumentsConst() {
        throw new Error("Return Type: ArenaVector<Type *>");
    }

    constructSignaturesConst() {
        throw new Error("Return Type: ArenaVector<Signature *>");
    }

    constructSignatures() {
        throw new Error("Return Type: ArenaVector<Signature *>");
    }

    interfacesConst() {
        throw new Error("Return Type: ArenaVector<ETSObjectType *>");
    }

    interfaces() {
        throw new Error("Return Type: ArenaVector<ETSObjectType *>");
    }

    getDeclNodeConst(): AstNode {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeGetDeclNodeConst(_context_, _instance_);
        return new AstNode(_result_);
    }

    superTypeConst(): ETSObjectType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeSuperTypeConst(_context_, _instance_);
        return new ETSObjectType(_result_);
    }

    superType(): ETSObjectType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeSuperType(_context_, _instance_);
        return new ETSObjectType(_result_);
    }

    enclosingTypeConst(): ETSObjectType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeEnclosingTypeConst(_context_, _instance_);
        return new ETSObjectType(_result_);
    }

    enclosingType(): ETSObjectType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeEnclosingType(_context_, _instance_);
        return new ETSObjectType(_result_);
    }

    outermostClass(): ETSObjectType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeOutermostClass(_context_, _instance_);
        return new ETSObjectType(_result_);
    }

    setBaseType(baseType: ETSObjectType) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _baseType_ = baseType.instance;
        bridge.es2panda._ETSObjectTypeSetBaseType(_context_, _instance_, _baseType_);
    }

    getBaseType(): ETSObjectType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeGetBaseType(_context_, _instance_);
        return new ETSObjectType(_result_);
    }

    getBaseTypeConst(): ETSObjectType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeGetBaseTypeConst(_context_, _instance_);
        return new ETSObjectType(_result_);
    }

    getConstOriginalBaseTypeConst(): ETSObjectType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeGetConstOriginalBaseTypeConst(_context_, _instance_);
        return new ETSObjectType(_result_);
    }

    getOriginalBaseTypeConst(): ETSObjectType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeGetOriginalBaseTypeConst(_context_, _instance_);
        return new ETSObjectType(_result_);
    }

    isGlobalETSObjectTypeConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeIsGlobalETSObjectTypeConst(_context_, _instance_);
        return _result_;
    }

    isPropertyInherited(_var_: Variable): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let __var__ = _var_.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeIsPropertyInherited(_context_, _instance_, __var__);
        return _result_;
    }

    isPropertyOfAscendantConst(_var_: Variable): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let __var__ = _var_.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeIsPropertyOfAscendantConst(_context_, _instance_, __var__);
        return _result_;
    }

    isSignatureInherited(signature: Signature): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _signature_ = signature.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeIsSignatureInherited(_context_, _instance_, _signature_);
        return _result_;
    }

    isDescendantOfConst(ascendant: ETSObjectType): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _ascendant_ = ascendant.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeIsDescendantOfConst(_context_, _instance_, _ascendant_);
        return _result_;
    }

    nameConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeNameConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    assemblerNameConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeAssemblerNameConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    objectFlagsConst(): ETSObjectFlags {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeObjectFlagsConst(_context_, _instance_);
        return _result_;
    }

    addObjectFlag(flag: ETSObjectFlags) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _flag_ = flag;
        bridge.es2panda._ETSObjectTypeAddObjectFlag(_context_, _instance_, _flag_);
    }

    removeObjectFlag(flag: ETSObjectFlags) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _flag_ = flag;
        bridge.es2panda._ETSObjectTypeRemoveObjectFlag(_context_, _instance_, _flag_);
    }

    hasObjectFlagConst(flag: ETSObjectFlags): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _flag_ = flag;
        let _result_ = bridge.es2panda._ETSObjectTypeHasObjectFlagConst(_context_, _instance_, _flag_);
        return _result_;
    }

    getFunctionalInterfaceInvokeTypeConst() {
        throw new Error("Return Type: ETSFunctionType *");
    }

    builtInKindConst(): ETSObjectFlags {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeBuiltInKindConst(_context_, _instance_);
        return _result_;
    }

    unboxableKindConst(): ETSObjectFlags {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeUnboxableKindConst(_context_, _instance_);
        return _result_;
    }

    getUnboxedEnumTypeConst(): ETSEnumType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeGetUnboxedEnumTypeConst(_context_, _instance_);
        return new ETSEnumType(_result_);
    }

    getInstantiatedType(hash: string): ETSObjectType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _hash_ = passString(hash);
        let _result_ = bridge.es2panda._ETSObjectTypeGetInstantiatedType(_context_, _instance_, _hash_);
        return new ETSObjectType(_result_);
    }

    getTypeArgumentScopeConst(): Scope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeGetTypeArgumentScopeConst(_context_, _instance_);
        return new Scope(_result_);
    }

    getInstantiationMap() {
        throw new Error("Return Type: InstantiationMap");
    }

    isGenericConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeIsGenericConst(_context_, _instance_);
        return _result_;
    }

    isPartialConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeIsPartialConst(_context_, _instance_);
        return _result_;
    }

    foreignPropertiesConst() {
        throw new Error("Return Type: std::vector<varbinder::LocalVariable *>");
    }

    getPropertyConst(name: string, flags: PropertySearchFlags): LocalVariable {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _name_ = passString(name);
        let _flags_ = flags;
        let _result_ = bridge.es2panda._ETSObjectTypeGetPropertyConst(_context_, _instance_, _name_, _flags_);
        return new LocalVariable(_result_);
    }

    getAllPropertiesConst() {
        throw new Error("Return Type: std::vector<varbinder::LocalVariable *>");
    }

    copyProperty(prop: LocalVariable, relation: TypeRelation, globalTypes: GlobalTypesHolder): LocalVariable {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _prop_ = prop.instance;
        let _relation_ = relation.instance;
        let _globalTypes_ = globalTypes.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeCopyProperty(_context_, _instance_, _prop_, _relation_, _globalTypes_);
        return new LocalVariable(_result_);
    }

    methodsConst() {
        throw new Error("Return Type: std::vector<varbinder::LocalVariable *>");
    }

    fieldsConst() {
        throw new Error("Return Type: std::vector<varbinder::LocalVariable *>");
    }

    createSyntheticVarFromEverySignatureConst(name: string, flags: PropertySearchFlags): LocalVariable {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _name_ = passString(name);
        let _flags_ = flags;
        let _result_ = bridge.es2panda._ETSObjectTypeCreateSyntheticVarFromEverySignatureConst(_context_, _instance_, _name_, _flags_);
        return new LocalVariable(_result_);
    }

    collectSignaturesForSyntheticTypeConst() {
        throw new Error("Param Type: ETSFunctionType *");
    }

    checkIdenticalFlagsConst(other: ETSObjectType): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _other_ = other.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeCheckIdenticalFlagsConst(_context_, _instance_, _other_);
        return _result_;
    }

    iterateConst() {
        throw new Error("Param Type: PropertyTraverser");
    }

    isBoxedPrimitiveConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeIsBoxedPrimitiveConst(_context_, _instance_);
        return _result_;
    }

    updateTypeProperties() {
        throw new Error("Param Type: PropertyProcesser");
    }

    eTSObjectTypeSubstitute() {
        throw new Error("Param Type: Substitution *");
    }

    substituteArguments() {
        throw new Error("Param Type: ArenaVector<Type *>");
    }

    castNumericObject(relation: TypeRelation, target: Type): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _relation_ = relation.instance;
        let _target_ = target.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeCastNumericObject(_context_, _instance_, _relation_, _target_);
        return _result_;
    }

    defaultObjectTypeChecks(relation: TypeRelation, source: Type): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _relation_ = relation.instance;
        let _source_ = source.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeDefaultObjectTypeChecks(_context_, _instance_, _relation_, _source_);
        return _result_;
    }

    static nameToDescriptor(name: string): string {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _result_ = bridge.es2panda._ETSObjectTypeNameToDescriptor(_context_, _name_);
        return acceptStringResult(_result_);
    }

    addReExports(reExport: ETSObjectType) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _reExport_ = reExport.instance;
        bridge.es2panda._ETSObjectTypeAddReExports(_context_, _instance_, _reExport_);
    }

    addReExportAlias(value: string, key: string) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _value_ = passString(value);
        let _key_ = passString(key);
        bridge.es2panda._ETSObjectTypeAddReExportAlias(_context_, _instance_, _value_, _key_);
    }

    getReExportAliasValueConst(key: string): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _key_ = passString(key);
        let _result_ = bridge.es2panda._ETSObjectTypeGetReExportAliasValueConst(_context_, _instance_, _key_);
        return acceptStringResult(_result_);
    }

    isReExportHaveAliasValueConst(key: string): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _key_ = passString(key);
        let _result_ = bridge.es2panda._ETSObjectTypeIsReExportHaveAliasValueConst(_context_, _instance_, _key_);
        return _result_;
    }

    reExportsConst() {
        throw new Error("Return Type: ArenaVector<ETSObjectType *>");
    }

    isSameBasedGenericConst(relation: TypeRelation, other: Type): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _relation_ = relation.instance;
        let _other_ = other.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeIsSameBasedGenericConst(_context_, _instance_, _relation_, _other_);
        return _result_;
    }

    static eTSObjectTypeGetPrecedence(type: ETSObjectType): number {
        let _context_ = global.context;
        let _type_ = type.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeGetPrecedence(_context_, _type_);
        return _result_;
    }

    isPropertiesInstantiatedConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSObjectTypeIsPropertiesInstantiatedConst(_context_, _instance_);
        return _result_;
    }
}

export class ETSTypeParameter extends Type {
    static create(): ETSTypeParameter {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateETSTypeParameter(_context_);
        return new ETSTypeParameter(_result_);
    }

    static create1(defaultType: Type, constraintType: Type): ETSTypeParameter {
        let _context_ = global.context;
        let _defaultType_ = defaultType.instance;
        let _constraintType_ = constraintType.instance;
        let _result_ = bridge.es2panda._CreateETSTypeParameter1(_context_, _defaultType_, _constraintType_);
        return new ETSTypeParameter(_result_);
    }

    setDeclNode(decl: TSTypeParameter) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _decl_ = decl.instance;
        bridge.es2panda._ETSTypeParameterSetDeclNode(_context_, _instance_, _decl_);
    }

    getDeclNodeConst(): TSTypeParameter {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSTypeParameterGetDeclNodeConst(_context_, _instance_);
        return new TSTypeParameter(_result_);
    }

    getOriginalConst(): ETSTypeParameter {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSTypeParameterGetOriginalConst(_context_, _instance_);
        return new ETSTypeParameter(_result_);
    }

    nameConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSTypeParameterNameConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    setDefaultType(type: Type) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _type_ = type.instance;
        bridge.es2panda._ETSTypeParameterSetDefaultType(_context_, _instance_, _type_);
    }

    getDefaultTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSTypeParameterGetDefaultTypeConst(_context_, _instance_);
        return new Type(_result_);
    }

    setConstraintType(type: Type) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _type_ = type.instance;
        bridge.es2panda._ETSTypeParameterSetConstraintType(_context_, _instance_, _type_);
    }

    getConstraintTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSTypeParameterGetConstraintTypeConst(_context_, _instance_);
        return new Type(_result_);
    }
}

export class ETSUndefinedTypeChecker extends Type {
    static create() {
        throw new Error("Return Type: checker::ETSUndefinedType *");
    }
}

export class ETSUnionTypeChecker extends Type {
    static create() {
        throw new Error("Return Type: checker::ETSUnionType *");
    }

    constituentTypesConst() {
        throw new Error("Return Type: ArenaVector<Type *>");
    }

    findTypeIsCastableToThisConst(node: Expression, relation: TypeRelation, source: Type): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _node_ = node.instance;
        let _relation_ = relation.instance;
        let _source_ = source.instance;
        let _result_ = bridge.es2panda._ETSUnionTypeCheckerFindTypeIsCastableToThisConst(_context_, _instance_, _node_, _relation_, _source_);
        return new Type(_result_);
    }

    findTypeIsCastableToSomeTypeConst(node: Expression, relation: TypeRelation, target: Type): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _node_ = node.instance;
        let _relation_ = relation.instance;
        let _target_ = target.instance;
        let _result_ = bridge.es2panda._ETSUnionTypeCheckerFindTypeIsCastableToSomeTypeConst(_context_, _instance_, _node_, _relation_, _target_);
        return new Type(_result_);
    }

    findUnboxableTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSUnionTypeCheckerFindUnboxableTypeConst(_context_, _instance_);
        return new Type(_result_);
    }

    hasObjectTypeConst(flag: ETSObjectFlags): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _flag_ = flag;
        let _result_ = bridge.es2panda._ETSUnionTypeCheckerHasObjectTypeConst(_context_, _instance_, _flag_);
        return _result_;
    }

    hasTypeConst(type: Type): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _type_ = type.instance;
        let _result_ = bridge.es2panda._ETSUnionTypeCheckerHasTypeConst(_context_, _instance_, _type_);
        return _result_;
    }

    isOverlapWith(relation: TypeRelation, type: Type): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _relation_ = relation.instance;
        let _type_ = type.instance;
        let _result_ = bridge.es2panda._ETSUnionTypeCheckerIsOverlapWith(_context_, _instance_, _relation_, _type_);
        return _result_;
    }

    findExactOrBoxedTypeConst(type: Type): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _type_ = type.instance;
        let _result_ = bridge.es2panda._ETSUnionTypeCheckerFindExactOrBoxedTypeConst(_context_, _instance_, _type_);
        return new Type(_result_);
    }

    static normalizeTypes() {
        throw new Error("Param Type: ArenaVector<Type *>");
    }

    static getNonConstantTypes() {
        throw new Error("Return Type: ArenaVector<Type *>");
    }

    getAssemblerLUBConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSUnionTypeCheckerGetAssemblerLUBConst(_context_, _instance_);
        return new Type(_result_);
    }

    getAssignableTypeConst(sourceType: Type): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _sourceType_ = sourceType.instance;
        let _result_ = bridge.es2panda._ETSUnionTypeCheckerGetAssignableTypeConst(_context_, _instance_, _sourceType_);
        return new Type(_result_);
    }

    getComplimentaryType() {
        throw new Error("Return Type: std::pair<checker::Type *, checker::Type *>");
    }
}

export class ETSVoidType extends Type {
    static create(): ETSVoidType {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateETSVoidType(_context_);
        return new ETSVoidType(_result_);
    }
}

export class EnumLiteralType extends Type {
    static create(name: string, scope: Scope, kind: EnumLiteralTypeKind): EnumLiteralType {
        let _context_ = global.context;
        let _name_ = passString(name);
        let _scope_ = scope.instance;
        let _kind_ = kind;
        let _result_ = bridge.es2panda._CreateEnumLiteralType(_context_, _name_, _scope_, _kind_);
        return new EnumLiteralType(_result_);
    }

    scope(): Scope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._EnumLiteralTypeScope(_context_, _instance_);
        return new Scope(_result_);
    }

    scopeConst(): Scope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._EnumLiteralTypeScopeConst(_context_, _instance_);
        return new Scope(_result_);
    }

    kindConst(): EnumLiteralTypeKind {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._EnumLiteralTypeKindConst(_context_, _instance_);
        return _result_;
    }
}

export class EnumType extends Type {
    static create(enumLiteralVar: Variable, enumVar: EnumVariable): EnumType {
        let _context_ = global.context;
        let _enumLiteralVar_ = enumLiteralVar.instance;
        let _enumVar_ = enumVar.instance;
        let _result_ = bridge.es2panda._CreateEnumType(_context_, _enumLiteralVar_, _enumVar_);
        return new EnumType(_result_);
    }

    enumLiteralVarConst(): Variable {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._EnumTypeEnumLiteralVarConst(_context_, _instance_);
        return new Variable(_result_);
    }

    enumVarConst(): EnumVariable {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._EnumTypeEnumVarConst(_context_, _instance_);
        return new EnumVariable(_result_);
    }
}

export class FloatType extends Type {
    static create(): FloatType {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateFloatType(_context_);
        return new FloatType(_result_);
    }

    static create1() {
        throw new Error("Param Type: UType");
    }

    getValueConst() {
        throw new Error("Return Type: UType");
    }
}

export class IntType extends Type {
    static create(): IntType {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateIntType(_context_);
        return new IntType(_result_);
    }

    static create1() {
        throw new Error("Param Type: UType");
    }

    getValueConst() {
        throw new Error("Return Type: UType");
    }
}

export class LongType extends Type {
    static create(): LongType {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateLongType(_context_);
        return new LongType(_result_);
    }

    static create1() {
        throw new Error("Param Type: UType");
    }

    getValueConst() {
        throw new Error("Return Type: UType");
    }
}

export class NeverType extends Type {
    static create(): NeverType {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateNeverType(_context_);
        return new NeverType(_result_);
    }
}

export class NonPrimitiveType extends Type {
    static create(): NonPrimitiveType {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateNonPrimitiveType(_context_);
        return new NonPrimitiveType(_result_);
    }
}

export class NullType extends Type {
    static create(): NullType {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateNullType(_context_);
        return new NullType(_result_);
    }
}

export class NumberLiteralType extends Type {
    static create(value: number): NumberLiteralType {
        let _context_ = global.context;
        let _value_ = value;
        let _result_ = bridge.es2panda._CreateNumberLiteralType(_context_, _value_);
        return new NumberLiteralType(_result_);
    }

    valueConst(): number {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._NumberLiteralTypeValueConst(_context_, _instance_);
        return _result_;
    }
}

export class NumberType extends Type {
    static create(): NumberType {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateNumberType(_context_);
        return new NumberType(_result_);
    }
}

export class ObjectType extends Type {
    kindConst(): ObjectTypeKind {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ObjectTypeKindConst(_context_, _instance_);
        return _result_;
    }

    callSignatures() {
        throw new Error("Return Type: ArenaVector<Signature *>");
    }

    constructSignatures() {
        throw new Error("Return Type: ArenaVector<Signature *>");
    }

    stringIndexInfoConst(): IndexInfo {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ObjectTypeStringIndexInfoConst(_context_, _instance_);
        return new IndexInfo(_result_);
    }

    numberIndexInfoConst(): IndexInfo {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ObjectTypeNumberIndexInfoConst(_context_, _instance_);
        return new IndexInfo(_result_);
    }

    stringIndexInfo(): IndexInfo {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ObjectTypeStringIndexInfo(_context_, _instance_);
        return new IndexInfo(_result_);
    }

    numberIndexInfo(): IndexInfo {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ObjectTypeNumberIndexInfo(_context_, _instance_);
        return new IndexInfo(_result_);
    }

    properties() {
        throw new Error("Return Type: ArenaVector<varbinder::LocalVariable *>");
    }

    desc(): ObjectDescriptor {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ObjectTypeDesc(_context_, _instance_);
        return new ObjectDescriptor(_result_);
    }

    descConst(): ObjectDescriptor {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ObjectTypeDescConst(_context_, _instance_);
        return new ObjectDescriptor(_result_);
    }

    addProperty(prop: LocalVariable) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _prop_ = prop.instance;
        bridge.es2panda._ObjectTypeAddProperty(_context_, _instance_, _prop_);
    }

    getPropertyConst(name: string, searchInBase: boolean): LocalVariable {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _name_ = passString(name);
        let _searchInBase_ = searchInBase;
        let _result_ = bridge.es2panda._ObjectTypeGetPropertyConst(_context_, _instance_, _name_, _searchInBase_);
        return new LocalVariable(_result_);
    }

    addCallSignature(signature: Signature) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _signature_ = signature.instance;
        bridge.es2panda._ObjectTypeAddCallSignature(_context_, _instance_, _signature_);
    }

    addConstructSignature(signature: Signature) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _signature_ = signature.instance;
        bridge.es2panda._ObjectTypeAddConstructSignature(_context_, _instance_, _signature_);
    }

    addObjectFlag(flag: ObjectFlags) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _flag_ = flag;
        bridge.es2panda._ObjectTypeAddObjectFlag(_context_, _instance_, _flag_);
    }

    removeObjectFlag(flag: ObjectFlags) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _flag_ = flag;
        bridge.es2panda._ObjectTypeRemoveObjectFlag(_context_, _instance_, _flag_);
    }

    hasObjectFlagConst(flag: ObjectFlags): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _flag_ = flag;
        let _result_ = bridge.es2panda._ObjectTypeHasObjectFlagConst(_context_, _instance_, _flag_);
        return _result_;
    }

    static signatureRelatedToSomeSignature() {
        throw new Error("Param Type: ArenaVector<Signature *> *");
    }

    static eachSignatureRelatedToSomeSignature() {
        throw new Error("Param Type: ArenaVector<Signature *>");
    }

    findPropertyAndCheckIdentical(relation: TypeRelation, otherObj: ObjectType): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _relation_ = relation.instance;
        let _otherObj_ = otherObj.instance;
        let _result_ = bridge.es2panda._ObjectTypeFindPropertyAndCheckIdentical(_context_, _instance_, _relation_, _otherObj_);
        return _result_;
    }

    identicalPropertiesHelper(relation: TypeRelation, otherObj: ObjectType): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _relation_ = relation.instance;
        let _otherObj_ = otherObj.instance;
        let _result_ = bridge.es2panda._ObjectTypeIdenticalPropertiesHelper(_context_, _instance_, _relation_, _otherObj_);
        return _result_;
    }

    checkExcessProperties(relation: TypeRelation, source: ObjectType) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _relation_ = relation.instance;
        let _source_ = source.instance;
        bridge.es2panda._ObjectTypeCheckExcessProperties(_context_, _instance_, _relation_, _source_);
    }

    assignProperties(relation: TypeRelation, source: ObjectType) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _relation_ = relation.instance;
        let _source_ = source.instance;
        bridge.es2panda._ObjectTypeAssignProperties(_context_, _instance_, _relation_, _source_);
    }

    assignSignatures(relation: TypeRelation, source: ObjectType, assignCallSignatures: boolean) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _relation_ = relation.instance;
        let _source_ = source.instance;
        let _assignCallSignatures_ = assignCallSignatures;
        bridge.es2panda._ObjectTypeAssignSignatures(_context_, _instance_, _relation_, _source_, _assignCallSignatures_);
    }

    assignIndexInfo(relation: TypeRelation, source: ObjectType, assignNumberInfo: boolean) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _relation_ = relation.instance;
        let _source_ = source.instance;
        let _assignNumberInfo_ = assignNumberInfo;
        bridge.es2panda._ObjectTypeAssignIndexInfo(_context_, _instance_, _relation_, _source_, _assignNumberInfo_);
    }
}

export class ShortType extends Type {
    static create(): ShortType {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateShortType(_context_);
        return new ShortType(_result_);
    }

    static create1() {
        throw new Error("Param Type: UType");
    }

    getValueConst() {
        throw new Error("Return Type: UType");
    }
}

export class StringLiteralType extends Type {
    static create(value: string): StringLiteralType {
        let _context_ = global.context;
        let _value_ = passString(value);
        let _result_ = bridge.es2panda._CreateStringLiteralType(_context_, _value_);
        return new StringLiteralType(_result_);
    }

    valueConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._StringLiteralTypeValueConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }
}

export class StringType extends Type {
    static create(): StringType {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateStringType(_context_);
        return new StringType(_result_);
    }
}

export class TypeParameter extends Type {
    static create(constraint: Type, defaultType: Type): TypeParameter {
        let _context_ = global.context;
        let _constraint_ = constraint.instance;
        let _defaultType_ = defaultType.instance;
        let _result_ = bridge.es2panda._CreateTypeParameter(_context_, _constraint_, _defaultType_);
        return new TypeParameter(_result_);
    }

    constraintTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeParameterConstraintTypeConst(_context_, _instance_);
        return new Type(_result_);
    }

    defaultType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeParameterDefaultType(_context_, _instance_);
        return new Type(_result_);
    }

    defaultTypeRef(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeParameterDefaultTypeRef(_context_, _instance_);
        return new Type(_result_);
    }

    setDefaultType(type: Type) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _type_ = type.instance;
        bridge.es2panda._TypeParameterSetDefaultType(_context_, _instance_, _type_);
    }
}

export class TypeReference extends Type {
    static create() {
        throw new Error("Param Type: Type **");
    }

    ref(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeReferenceRef(_context_, _instance_);
        return new Type(_result_);
    }

    refConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeReferenceRefConst(_context_, _instance_);
        return new Type(_result_);
    }
}

export class UndefinedType extends Type {
    static create(): UndefinedType {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateUndefinedType(_context_);
        return new UndefinedType(_result_);
    }
}

export class UnionType extends Type {
    static create() {
        throw new Error("Param Type: ArenaVector<Type *>");
    }

    static create1() {
        throw new Error("Param Type: ArenaVector<Type *>");
    }

    constituentTypesConst() {
        throw new Error("Return Type: ArenaVector<Type *>");
    }

    constituentTypes() {
        throw new Error("Return Type: ArenaVector<Type *>");
    }

    addConstituentType(type: Type, relation: TypeRelation) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _type_ = type.instance;
        let _relation_ = relation.instance;
        bridge.es2panda._UnionTypeAddConstituentType(_context_, _instance_, _type_, _relation_);
    }

    addConstituentFlag() {
        throw new Error("Param Type: TypeFlag");
    }

    removeConstituentFlag() {
        throw new Error("Param Type: TypeFlag");
    }

    hasConstituentFlagConst() {
        throw new Error("Param Type: TypeFlag");
    }

    cachedSyntheticProperties() {
        throw new Error("Return Type: ArenaUnorderedMap<util::StringView, varbinder::Variable *>");
    }

    mergedObjectType(): ObjectType {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._UnionTypeMergedObjectType(_context_, _instance_);
        return new ObjectType(_result_);
    }

    setMergedObjectType(type: ObjectType) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _type_ = type.instance;
        bridge.es2panda._UnionTypeSetMergedObjectType(_context_, _instance_, _type_);
    }

    static removeDuplicatedTypes() {
        throw new Error("Param Type: ArenaVector<Type *>");
    }

    static handleUnionType(unionType: UnionType, globalTypesHolder: GlobalTypesHolder): Type {
        let _context_ = global.context;
        let _unionType_ = unionType.instance;
        let _globalTypesHolder_ = globalTypesHolder.instance;
        let _result_ = bridge.es2panda._UnionTypeHandleUnionType(_context_, _unionType_, _globalTypesHolder_);
        return new Type(_result_);
    }

    static removeRedundantLiteralTypesFromUnion(type: UnionType) {
        let _context_ = global.context;
        let _type_ = type.instance;
        bridge.es2panda._UnionTypeRemoveRedundantLiteralTypesFromUnion(_context_, _type_);
    }
}

export class UnknownType extends Type {
    static create(): UnknownType {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateUnknownType(_context_);
        return new UnknownType(_result_);
    }
}

export class VoidType extends Type {
    static create(): VoidType {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateVoidType(_context_);
        return new VoidType(_result_);
    }
}

export class WildcardType extends Type {
    static create(): WildcardType {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateWildcardType(_context_);
        return new WildcardType(_result_);
    }
}

export class ETSTupleType extends ETSArrayType {
    static createETSTupleType(elementType: Type, spreadType: Type): ETSTupleType {
        let _context_ = global.context;
        let _elementType_ = elementType.instance;
        let _spreadType_ = spreadType.instance;
        let _result_ = bridge.es2panda._CreateETSTupleType(_context_, _elementType_, _spreadType_);
        return new ETSTupleType(_result_);
    }

    static create1() {
        throw new Error("Param Type: TupleSizeType");
    }

    static create2() {
        throw new Error("Param Type: ArenaVector<Type *>");
    }

    getTupleSizeConst() {
        throw new Error("Return Type: TupleSizeType");
    }

    getMinTupleSizeConst() {
        throw new Error("Return Type: TupleSizeType");
    }

    getTupleTypesListConst() {
        throw new Error("Return Type: ArenaVector<Type *>");
    }

    hasSpreadTypeConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSTupleTypeHasSpreadTypeConst(_context_, _instance_);
        return _result_;
    }

    getSpreadTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSTupleTypeGetSpreadTypeConst(_context_, _instance_);
        return new Type(_result_);
    }

    setSpreadType(newSpreadType: Type) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _newSpreadType_ = newSpreadType.instance;
        bridge.es2panda._ETSTupleTypeSetSpreadType(_context_, _instance_, _newSpreadType_);
    }

    getTypeAtIndexConst(index: number): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _index_ = index;
        let _result_ = bridge.es2panda._ETSTupleTypeGetTypeAtIndexConst(_context_, _instance_, _index_);
        return new Type(_result_);
    }
}

export class ETSIntEnumType extends ETSEnumType {
    static createETSIntEnumType() {
        throw new Error("Param Type: UType");
    }
}

export class ETSStringEnumType extends ETSEnumType {
    static createETSStringEnumType() {
        throw new Error("Param Type: UType");
    }
}

export class ETSDynamicFunctionType extends ETSFunctionTypeChecker {
    static createETSDynamicFunctionType() {
        throw new Error("Param Type: Language");
    }

    static createETSDynamicFunctionType1() {
        throw new Error("Param Type: Language");
    }
}

export class ETSAsyncFuncReturnType extends ETSObjectType {
    static createETSAsyncFuncReturnType(relation: TypeRelation, promiseType: ETSObjectType): ETSAsyncFuncReturnType {
        let _context_ = global.context;
        let _relation_ = relation.instance;
        let _promiseType_ = promiseType.instance;
        let _result_ = bridge.es2panda._CreateETSAsyncFuncReturnType(_context_, _relation_, _promiseType_);
        return new ETSAsyncFuncReturnType(_result_);
    }

    getPromiseTypeArgConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSAsyncFuncReturnTypeGetPromiseTypeArgConst(_context_, _instance_);
        return new Type(_result_);
    }

    getPromiseTypeArg(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSAsyncFuncReturnTypeGetPromiseTypeArg(_context_, _instance_);
        return new Type(_result_);
    }

    promiseTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSAsyncFuncReturnTypePromiseTypeConst(_context_, _instance_);
        return new Type(_result_);
    }

    promiseType(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSAsyncFuncReturnTypePromiseType(_context_, _instance_);
        return new Type(_result_);
    }
}

export class ETSBigIntType extends ETSObjectType {
    static createETSBigIntType(_super_: ETSObjectType): ETSBigIntType {
        let _context_ = global.context;
        let __super__ = _super_.instance;
        let _result_ = bridge.es2panda._CreateETSBigIntType(_context_, __super__);
        return new ETSBigIntType(_result_);
    }

    static create1(_super_: ETSObjectType, relation: TypeRelation, value: string): ETSBigIntType {
        let _context_ = global.context;
        let __super__ = _super_.instance;
        let _relation_ = relation.instance;
        let _value_ = passString(value);
        let _result_ = bridge.es2panda._CreateETSBigIntType1(_context_, __super__, _relation_, _value_);
        return new ETSBigIntType(_result_);
    }

    getValueConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSBigIntTypeGetValueConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }
}

export class ETSDynamicType extends ETSObjectType {
    getPropertyDynamicConst(name: string): LocalVariable {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _name_ = passString(name);
        let _result_ = bridge.es2panda._ETSDynamicTypeGetPropertyDynamicConst(_context_, _instance_, _name_);
        return new LocalVariable(_result_);
    }

    hasDeclConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSDynamicTypeHasDeclConst(_context_, _instance_);
        return _result_;
    }

    static isConvertible(target: Type): boolean {
        let _context_ = global.context;
        let _target_ = target.instance;
        let _result_ = bridge.es2panda._ETSDynamicTypeIsConvertible(_context_, _target_);
        return _result_;
    }
}

export class ETSStringType extends ETSObjectType {
    static createETSStringType(_super_: ETSObjectType): ETSStringType {
        let _context_ = global.context;
        let __super__ = _super_.instance;
        let _result_ = bridge.es2panda._CreateETSStringType(_context_, __super__);
        return new ETSStringType(_result_);
    }

    static create1(_super_: ETSObjectType, relation: TypeRelation): ETSStringType {
        let _context_ = global.context;
        let __super__ = _super_.instance;
        let _relation_ = relation.instance;
        let _result_ = bridge.es2panda._CreateETSStringType1(_context_, __super__, _relation_);
        return new ETSStringType(_result_);
    }

    static create2(_super_: ETSObjectType, relation: TypeRelation, value: string): ETSStringType {
        let _context_ = global.context;
        let __super__ = _super_.instance;
        let _relation_ = relation.instance;
        let _value_ = passString(value);
        let _result_ = bridge.es2panda._CreateETSStringType2(_context_, __super__, _relation_, _value_);
        return new ETSStringType(_result_);
    }

    getValueConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ETSStringTypeGetValueConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    isConvertibleToConst(to: Type): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _to_ = to.instance;
        let _result_ = bridge.es2panda._ETSStringTypeIsConvertibleToConst(_context_, _instance_, _to_);
        return _result_;
    }
}

export class TypeRelation extends NativeObjectWrapper {
    static create(): TypeRelation {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateTypeRelation(_context_);
        return new TypeRelation(_result_);
    }

    isTrueConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeRelationIsTrueConst(_context_, _instance_);
        return _result_;
    }

    isErrorConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeRelationIsErrorConst(_context_, _instance_);
        return _result_;
    }

    applyNarrowingConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeRelationApplyNarrowingConst(_context_, _instance_);
        return _result_;
    }

    applyWideningConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeRelationApplyWideningConst(_context_, _instance_);
        return _result_;
    }

    applyBoxingConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeRelationApplyBoxingConst(_context_, _instance_);
        return _result_;
    }

    applyUnboxingConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeRelationApplyUnboxingConst(_context_, _instance_);
        return _result_;
    }

    applyStringToCharConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeRelationApplyStringToCharConst(_context_, _instance_);
        return _result_;
    }

    noReturnTypeCheckConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeRelationNoReturnTypeCheckConst(_context_, _instance_);
        return _result_;
    }

    directReturnConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeRelationDirectReturnConst(_context_, _instance_);
        return _result_;
    }

    inAssignmentContextConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeRelationInAssignmentContextConst(_context_, _instance_);
        return _result_;
    }

    onlyCheckWideningConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeRelationOnlyCheckWideningConst(_context_, _instance_);
        return _result_;
    }

    onlyCheckBoxingUnboxingConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeRelationOnlyCheckBoxingUnboxingConst(_context_, _instance_);
        return _result_;
    }

    ignoreTypeParametersConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeRelationIgnoreTypeParametersConst(_context_, _instance_);
        return _result_;
    }

    inCastingContextConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeRelationInCastingContextConst(_context_, _instance_);
        return _result_;
    }

    uncheckedCastConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeRelationUncheckedCastConst(_context_, _instance_);
        return _result_;
    }

    noThrowConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeRelationNoThrowConst(_context_, _instance_);
        return _result_;
    }

    noThrowGenericTypeAliasConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeRelationNoThrowGenericTypeAliasConst(_context_, _instance_);
        return _result_;
    }

    isOverridingCheckConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeRelationIsOverridingCheckConst(_context_, _instance_);
        return _result_;
    }

    isBridgeCheckConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeRelationIsBridgeCheckConst(_context_, _instance_);
        return _result_;
    }

    getTypeRelationFlagsConst(): TypeRelationFlag {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeRelationGetTypeRelationFlagsConst(_context_, _instance_);
        return _result_;
    }

    getNodeConst(): Expression {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._TypeRelationGetNodeConst(_context_, _instance_);
        return new Expression(_result_);
    }

    increaseTypeRecursionCount(type: Type) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _type_ = type.instance;
        bridge.es2panda._TypeRelationIncreaseTypeRecursionCount(_context_, _instance_, _type_);
    }

    isAtTypeDepthLimit(type: Type): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _type_ = type.instance;
        let _result_ = bridge.es2panda._TypeRelationIsAtTypeDepthLimit(_context_, _instance_, _type_);
        return _result_;
    }

    decreaseTypeRecursionCount(type: Type) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _type_ = type.instance;
        bridge.es2panda._TypeRelationDecreaseTypeRecursionCount(_context_, _instance_, _type_);
    }

    isIdenticalTo(source: Type, target: Type): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _source_ = source.instance;
        let _target_ = target.instance;
        let _result_ = bridge.es2panda._TypeRelationIsIdenticalTo(_context_, _instance_, _source_, _target_);
        return _result_;
    }

    isIdenticalTo1(source: Type, target: Type): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _source_ = source.instance;
        let _target_ = target.instance;
        let _result_ = bridge.es2panda._TypeRelationIsIdenticalTo1(_context_, _instance_, _source_, _target_);
        return _result_;
    }

    isIdenticalTo2(source: IndexInfo, target: IndexInfo): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _source_ = source.instance;
        let _target_ = target.instance;
        let _result_ = bridge.es2panda._TypeRelationIsIdenticalTo2(_context_, _instance_, _source_, _target_);
        return _result_;
    }

    isCompatibleTo(source: Signature, target: Signature): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _source_ = source.instance;
        let _target_ = target.instance;
        let _result_ = bridge.es2panda._TypeRelationIsCompatibleTo(_context_, _instance_, _source_, _target_);
        return _result_;
    }

    isAssignableTo(source: Type, target: Type): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _source_ = source.instance;
        let _target_ = target.instance;
        let _result_ = bridge.es2panda._TypeRelationIsAssignableTo(_context_, _instance_, _source_, _target_);
        return _result_;
    }

    isAssignableTo1(source: Type, target: Type): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _source_ = source.instance;
        let _target_ = target.instance;
        let _result_ = bridge.es2panda._TypeRelationIsAssignableTo1(_context_, _instance_, _source_, _target_);
        return _result_;
    }

    isComparableTo(source: Type, target: Type): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _source_ = source.instance;
        let _target_ = target.instance;
        let _result_ = bridge.es2panda._TypeRelationIsComparableTo(_context_, _instance_, _source_, _target_);
        return _result_;
    }

    isCastableTo(source: Type, target: Type): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _source_ = source.instance;
        let _target_ = target.instance;
        let _result_ = bridge.es2panda._TypeRelationIsCastableTo(_context_, _instance_, _source_, _target_);
        return _result_;
    }

    isSupertypeOf(_super_: Type, sub: Type): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let __super__ = _super_.instance;
        let _sub_ = sub.instance;
        let _result_ = bridge.es2panda._TypeRelationIsSupertypeOf(_context_, _instance_, __super__, _sub_);
        return _result_;
    }

    isLegalBoxedPrimitiveConversion(target: Type, source: Type): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _target_ = target.instance;
        let _source_ = source.instance;
        let _result_ = bridge.es2panda._TypeRelationIsLegalBoxedPrimitiveConversion(_context_, _instance_, _target_, _source_);
        return _result_;
    }

    isSupertypeOf1(_super_: Type, sub: Type): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let __super__ = _super_.instance;
        let _sub_ = sub.instance;
        let _result_ = bridge.es2panda._TypeRelationIsSupertypeOf1(_context_, _instance_, __super__, _sub_);
        return _result_;
    }

    raiseErrorConst() {
        throw new Error("Param Type: lexer::SourcePosition");
    }

    result(res: boolean): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _res_ = res;
        let _result_ = bridge.es2panda._TypeRelationResult(_context_, _instance_, _res_);
        return _result_;
    }

    result1(res: RelationResult) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _res_ = res;
        bridge.es2panda._TypeRelationResult1(_context_, _instance_, _res_);
    }

    setNode(node: Expression) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _node_ = node.instance;
        bridge.es2panda._TypeRelationSetNode(_context_, _instance_, _node_);
    }

    setFlags(flags: TypeRelationFlag) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _flags_ = flags;
        bridge.es2panda._TypeRelationSetFlags(_context_, _instance_, _flags_);
    }

    removeFlags(flags: TypeRelationFlag) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _flags_ = flags;
        bridge.es2panda._TypeRelationRemoveFlags(_context_, _instance_, _flags_);
    }
}

export class ValidationInfo extends NativeObjectWrapper {
    static create(): ValidationInfo {
        let _context_ = global.context;
        let _result_ = bridge.es2panda._CreateValidationInfo(_context_);
        return new ValidationInfo(_result_);
    }

    static create1() {
        throw new Error("Param Type: lexer::SourcePosition");
    }

    failConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ValidationInfoFailConst(_context_, _instance_);
        return _result_;
    }
}

export class Variable extends NativeObjectWrapper {
    declarationConst(): Decl {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._VariableDeclarationConst(_context_, _instance_);
        return new Decl(_result_);
    }

    declaration(): Decl {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._VariableDeclaration(_context_, _instance_);
        return new Decl(_result_);
    }

    flagsConst() {
        throw new Error("Return Type: VariableFlags");
    }

    tsTypeConst(): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._VariableTsTypeConst(_context_, _instance_);
        return new Type(_result_);
    }

    getScopeConst(): Scope {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._VariableGetScopeConst(_context_, _instance_);
        return new Scope(_result_);
    }

    setTsType(tsType: Type): Type {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _tsType_ = tsType.instance;
        let _result_ = bridge.es2panda._VariableSetTsType(_context_, _instance_, _tsType_);
        return new Type(_result_);
    }

    setScope(scope: Scope) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _scope_ = scope.instance;
        bridge.es2panda._VariableSetScope(_context_, _instance_, _scope_);
    }

    addFlag() {
        throw new Error("Param Type: VariableFlags");
    }

    hasFlagConst() {
        throw new Error("Param Type: VariableFlags");
    }

    removeFlag() {
        throw new Error("Param Type: VariableFlags");
    }

    reset() {
        throw new Error("Param Type: VariableFlags");
    }

    lexicalBoundConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._VariableLexicalBoundConst(_context_, _instance_);
        return _result_;
    }

    nameConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._VariableNameConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    setLexical(scope: Scope) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _scope_ = scope.instance;
        bridge.es2panda._VariableSetLexical(_context_, _instance_, _scope_);
    }

    isLocalVariable(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._VariableIsLocalVariable(_instance_);
        return _result_;
    }

    isGlobalVariable(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._VariableIsGlobalVariable(_instance_);
        return _result_;
    }

    isModuleVariable(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._VariableIsModuleVariable(_instance_);
        return _result_;
    }

    isEnumVariable(): boolean {
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._VariableIsEnumVariable(_instance_);
        return _result_;
    }
}

export class EnumVariable extends Variable {
    static create(decl: Decl, backReference: boolean): EnumVariable {
        let _context_ = global.context;
        let _decl_ = decl.instance;
        let _backReference_ = backReference;
        let _result_ = bridge.es2panda._CreateEnumVariable(_context_, _decl_, _backReference_);
        return new EnumVariable(_result_);
    }

    setValue() {
        throw new Error("Param Type: EnumMemberResult");
    }

    valueConst() {
        throw new Error("Return Type: EnumMemberResult");
    }

    backReferenceConst(): boolean {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._EnumVariableBackReferenceConst(_context_, _instance_);
        return _result_;
    }

    setBackReference() {
        let _context_ = this.context;
        let _instance_ = this.instance;
        bridge.es2panda._EnumVariableSetBackReference(_context_, _instance_);
    }

    resetDecl(decl: Decl) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _decl_ = decl.instance;
        bridge.es2panda._EnumVariableResetDecl(_context_, _instance_, _decl_);
    }
}

export class GlobalVariable extends Variable {
    static create() {
        throw new Error("Param Type: VariableFlags");
    }
}

export class LocalVariable extends Variable {
    static create() {
        throw new Error("Param Type: VariableFlags");
    }

    static create1() {
        throw new Error("Param Type: VariableFlags");
    }

    bindVReg() {
        throw new Error("Param Type: compiler::VReg");
    }

    bindLexEnvSlot(slot: number) {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _slot_ = slot;
        bridge.es2panda._LocalVariableBindLexEnvSlot(_context_, _instance_, _slot_);
    }

    vregConst(): VReg {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._LocalVariableVregConst(_context_, _instance_);
        return new VReg(_result_);
    }

    vreg(): VReg {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._LocalVariableVreg(_context_, _instance_);
        return new VReg(_result_);
    }

    lexIdxConst(): number {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._LocalVariableLexIdxConst(_context_, _instance_);
        return _result_;
    }

    copyConst(decl: Decl): LocalVariable {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _decl_ = decl.instance;
        let _result_ = bridge.es2panda._LocalVariableCopyConst(_context_, _instance_, _decl_);
        return new LocalVariable(_result_);
    }
}

export class ModuleVariable extends Variable {
    static create() {
        throw new Error("Param Type: VariableFlags");
    }

    moduleReg(): VReg {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ModuleVariableModuleReg(_context_, _instance_);
        return new VReg(_result_);
    }

    moduleRegConst(): VReg {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ModuleVariableModuleRegConst(_context_, _instance_);
        return new VReg(_result_);
    }

    exoticNameConst(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ModuleVariableExoticNameConst(_context_, _instance_);
        return acceptStringResult(_result_);
    }

    exoticName(): string {
        let _context_ = this.context;
        let _instance_ = this.instance;
        let _result_ = bridge.es2panda._ModuleVariableExoticName(_context_, _instance_);
        return acceptStringResult(_result_);
    }
}
