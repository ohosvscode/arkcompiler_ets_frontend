"use strict";
Object.defineProperty(exports, "__esModule", { value: true });
exports.AnnotationDeclaration = exports.UndefinedLiteral = exports.TSInterfaceDeclaration = exports.TSTypeParameterInstantiation = exports.ImportSpecifier = exports.EtsImportDeclaration = exports.ImportSource = exports.SuperExpression = exports.ETSUndefinedType = exports.VariableDeclarator = exports.VariableDeclaration = exports.ClassProperty = exports.ClassElement = exports.MethodDefinition = exports.ClassStaticBlock = exports.ClassDefinition = exports.ClassDeclaration = exports.StructDeclaration = exports.IfStatement = exports.ReturnStatement = exports.TSTypeParameter = exports.TSTypeParameterDeclaration = exports.ETSParameterExpression = exports.BlockStatement = exports.FunctionExpression = exports.FunctionDeclaration = exports.ArrowFunctionExpression = exports.ScriptFunction = exports.FunctionSignature = exports.NumberLiteral = exports.StringLiteral = exports.Identifier = exports.ETSFunctionType = exports.ETSUnionType = exports.TSUnionType = exports.ETSTypeReferencePart = exports.ETSTypeReference = exports.ETSPrimitiveType = exports.BinaryExpression = exports.AssignmentExpression = exports.CallExpression = exports.ExpressionStatement = exports.EtsScript = void 0;
/*
 * Copyright (c) 2022-2023 Huawei Device Co., Ltd.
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
const global_1 = require("./static/global");
const interop_1 = require("@koalaui/interop");
const Es2pandaEnums_1 = require("../generated/Es2pandaEnums");
const private_1 = require("./utilities/private");
const public_1 = require("./utilities/public");
const Es2pandaEnums_2 = require("../Es2pandaEnums");
const AstNode_1 = require("./peers/AstNode");
const ArktsObject_1 = require("./peers/ArktsObject");
const Config_1 = require("./peers/Config");
const Context_1 = require("./peers/Context");
const path = require("node:path");
const class_by_peer_1 = require("./class-by-peer");
const MemberExpression_1 = require("./to-be-generated/MemberExpression");
const generated_1 = require("../generated");
class EtsScript extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_ETS_MODULE);
        super(peer);
    }
    // TODO:
    // static create(
    //     statementList: Statement[]
    // ): EtsScript {
    // }
    static fromContext() {
        return new EtsScript(global_1.global.es2panda._ProgramAst(global_1.global.es2panda._ContextProgram(global_1.global.context)));
    }
    /**
     * @deprecated
     */
    static createFromSource(source, state = Es2pandaEnums_1.Es2pandaContextState.ES2PANDA_STATE_PARSED) {
        if (!global_1.global.configIsInitialized()) {
            global_1.global.config = Config_1.Config.createDefault().peer;
        }
        global_1.global.context = Context_1.Context.createFromString(source).peer;
        (0, public_1.proceedToState)(state);
        return new EtsScript(global_1.global.es2panda._ProgramAst(global_1.global.es2panda._ContextProgram(global_1.global.context)));
    }
    /**
     * @deprecated
     */
    static updateByStatements(node, statements) {
        global_1.global.generatedEs2panda._BlockStatementSetStatements(global_1.global.context, node.peer, (0, private_1.passNodeArray)(statements), statements.length);
        return node;
    }
    get statements() {
        return (0, private_1.unpackNodeArray)(global_1.global.generatedEs2panda._BlockStatementStatements(global_1.global.context, this.peer));
    }
    set statements(nodes) {
        global_1.global.generatedEs2panda._BlockStatementSetStatements(global_1.global.context, this.peer, (0, private_1.passNodeArray)(nodes), nodes.length);
    }
}
exports.EtsScript = EtsScript;
class ExpressionStatement extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_EXPRESSION_STATEMENT);
        super(peer);
        this.expression = (0, private_1.unpackNonNullableNode)(global_1.global.generatedEs2panda._ExpressionStatementGetExpression(global_1.global.context, this.peer));
    }
    static create(expression) {
        return new ExpressionStatement(global_1.global.generatedEs2panda._CreateExpressionStatement(global_1.global.context, expression.peer));
    }
}
exports.ExpressionStatement = ExpressionStatement;
// TODO: the CallExpression idl Create signature doesn't include
// the trailing block at all.
// Need to clarify with the compiler people if they will provide
// create signature with a trailing block argument.
class CallExpression extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_CALL_EXPRESSION);
        super(peer);
        this.expression = (0, private_1.unpackNonNullableNode)(global_1.global.generatedEs2panda._CallExpressionCallee(global_1.global.context, this.peer));
        const tsTypeParameterInstantiation = (0, private_1.unpackNode)(global_1.global.generatedEs2panda._CallExpressionTypeParams(global_1.global.context, this.peer));
        this.typeArguments = tsTypeParameterInstantiation ?
            (0, private_1.unpackNodeArray)(global_1.global.generatedEs2panda._TSTypeParameterInstantiationParamsConst(global_1.global.context, tsTypeParameterInstantiation.peer)) : undefined;
        this.arguments = (0, private_1.unpackNodeArray)(global_1.global.generatedEs2panda._CallExpressionArguments(global_1.global.context, this.peer));
        this.trailingBlock = (0, private_1.unpackNode)(global_1.global.generatedEs2panda._CallExpressionTrailingBlockConst(global_1.global.context, this.peer));
    }
    static create(expression, typeArguments, args, trailingBlock = undefined) {
        var _a;
        const peer = global_1.global.generatedEs2panda._CreateCallExpression(global_1.global.context, (0, private_1.passNode)(expression), (0, private_1.passNodeArray)(args), (_a = args === null || args === void 0 ? void 0 : args.length) !== null && _a !== void 0 ? _a : 0, typeArguments ? (0, private_1.passNode)(TSTypeParameterInstantiation.create(typeArguments)) : interop_1.nullptr, false, false);
        const call = new CallExpression(peer);
        if (trailingBlock) {
            global_1.global.generatedEs2panda._CallExpressionSetTrailingBlock(global_1.global.context, peer, trailingBlock === null || trailingBlock === void 0 ? void 0 : trailingBlock.peer);
        }
        return call;
    }
}
exports.CallExpression = CallExpression;
class AssignmentExpression extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_ASSIGNMENT_EXPRESSION);
        super(peer);
    }
    static create(left, assignmentOperator, right) {
        return new AssignmentExpression(global_1.global.generatedEs2panda._CreateAssignmentExpression(global_1.global.context, (0, private_1.passNode)(left), (0, private_1.passNode)(right), assignmentOperator));
    }
}
exports.AssignmentExpression = AssignmentExpression;
class BinaryExpression extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_BINARY_EXPRESSION);
        super(peer);
    }
    static create(left, operatorType, right) {
        return new BinaryExpression(global_1.global.generatedEs2panda._CreateBinaryExpression(global_1.global.context, (0, private_1.passNode)(left), (0, private_1.passNode)(right), operatorType));
    }
}
exports.BinaryExpression = BinaryExpression;
class ETSPrimitiveType extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_ETS_PRIMITIVE_TYPE);
        super(peer);
        this.primitiveType = global_1.global.generatedEs2panda._ETSPrimitiveTypeGetPrimitiveTypeConst(global_1.global.context, this.peer);
    }
    static create(type) {
        return new ETSPrimitiveType(global_1.global.generatedEs2panda._CreateETSPrimitiveType(global_1.global.context, type));
    }
}
exports.ETSPrimitiveType = ETSPrimitiveType;
class ETSTypeReference extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_ETS_TYPE_REFERENCE);
        super(peer);
    }
    static create(part) {
        return new ETSTypeReference(global_1.global.generatedEs2panda._CreateETSTypeReference(global_1.global.context, (0, private_1.passNode)(part)));
    }
    static createFromId(typeName) {
        return new ETSTypeReference(global_1.global.generatedEs2panda._CreateETSTypeReference(global_1.global.context, ETSTypeReferencePart.create(typeName).peer));
    }
}
exports.ETSTypeReference = ETSTypeReference;
class ETSTypeReferencePart extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_ETS_TYPE_REFERENCE_PART);
        super(peer);
        this.typeName = (0, private_1.unpackNonNullableNode)(global_1.global.generatedEs2panda._ETSTypeReferencePartName(global_1.global.context, this.peer));
    }
    // TODO: support type params and prev
    static create(typeName, typeParamsDecl) {
        // typeName.setReference(true)
        // TODO: support type params and prev
        return new ETSTypeReferencePart(global_1.global.generatedEs2panda._CreateETSTypeReferencePart(global_1.global.context, (0, private_1.passNode)(typeName), (0, private_1.passNode)(typeParamsDecl), interop_1.nullptr));
    }
}
exports.ETSTypeReferencePart = ETSTypeReferencePart;
class TSUnionType extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_TS_UNION_TYPE);
        super(peer);
        this.types = (0, private_1.unpackNodeArray)(global_1.global.generatedEs2panda._TSUnionTypeTypesConst(global_1.global.context, this.peer));
    }
    static create(node, types) {
        return new TSUnionType((0, private_1.updatePeerByNode)(global_1.global.generatedEs2panda._CreateTSUnionType(global_1.global.context, (0, private_1.passNodeArray)(types), types.length), node));
    }
}
exports.TSUnionType = TSUnionType;
class ETSUnionType extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_ETS_UNION_TYPE);
        super(peer);
        this.types = (0, private_1.unpackNodeArray)(global_1.global.generatedEs2panda._TSUnionTypeTypesConst(global_1.global.context, this.peer));
    }
    static create(types) {
        return new ETSUnionType(global_1.global.es2panda._CreateETSUnionTypeIr(global_1.global.context, (0, private_1.passNodeArray)(types), types.length));
    }
}
exports.ETSUnionType = ETSUnionType;
class ETSFunctionType extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_ETS_FUNCTION_TYPE);
        super(peer);
        this.params = (0, private_1.unpackNodeArray)(global_1.global.generatedEs2panda._ETSFunctionTypeIrParamsConst(global_1.global.context, this.peer));
        this.returnType = (0, private_1.unpackNonNullableNode)(global_1.global.generatedEs2panda._ETSFunctionTypeIrReturnType(global_1.global.context, this.peer));
    }
    static create(signature, scriptFunctionFlags) {
        return new ETSFunctionType(global_1.global.es2panda._CreateETSFunctionTypeIr(global_1.global.context, signature.peer, scriptFunctionFlags));
    }
    get flags() {
        return global_1.global.generatedEs2panda._ETSFunctionTypeIrFlags(global_1.global.context, this.peer);
    }
}
exports.ETSFunctionType = ETSFunctionType;
class Identifier extends generated_1.Expression {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_IDENTIFIER);
        super(peer);
        this.typeAnnotation = (0, private_1.unpackNode)(global_1.global.generatedEs2panda._IdentifierTypeAnnotationConst(global_1.global.context, this.peer));
    }
    static create(name, typeAnnotation, isAnnotation) {
        if (isAnnotation) {
            return new Identifier(global_1.global.es2panda._ETSParserCreateExpression(global_1.global.context, (0, private_1.passString)(name), Es2pandaEnums_1.Es2pandaExpressionParseFlags.EXPRESSION_PARSE_FLAGS_ACCEPT_COMMA));
        }
        else if (typeAnnotation === undefined) {
            return new Identifier(global_1.global.es2panda._CreateIdentifier1(global_1.global.context, (0, private_1.passString)(name)));
        }
        else {
            return new Identifier(global_1.global.es2panda._CreateIdentifier2(global_1.global.context, (0, private_1.passString)(name), typeAnnotation.peer));
        }
    }
    setOptional(optional) {
        global_1.global.generatedEs2panda._IdentifierSetOptional(global_1.global.context, this.peer, optional);
        return this;
    }
    setAnnotationUsage() {
        global_1.global.generatedEs2panda._IdentifierSetAnnotationUsage(global_1.global.context, this.peer);
        return this;
    }
    dumpMessage() {
        return ` <name: ${this.name}> <identifierFlags: ${this.identifierFlags}>`;
    }
    get name() {
        return (0, private_1.unpackString)(global_1.global.generatedEs2panda._IdentifierName(global_1.global.context, this.peer));
    }
    set name(name) {
        global_1.global.generatedEs2panda._IdentifierSetName(global_1.global.context, this.peer, (0, private_1.passString)(name));
    }
    get isPrivate() {
        return global_1.global.generatedEs2panda._IdentifierIsPrivateIdentConst(global_1.global.context, this.peer);
    }
    get identifierFlags() {
        return global_1.global.es2panda._IdentifierIdentifierFlags(global_1.global.context, this.peer);
    }
}
exports.Identifier = Identifier;
class StringLiteral extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_STRING_LITERAL);
        super(peer);
        this.str = (0, private_1.unpackString)(global_1.global.generatedEs2panda._StringLiteralStrConst(global_1.global.context, this.peer));
    }
    static create(str) {
        return new StringLiteral(global_1.global.es2panda._CreateStringLiteral(global_1.global.context, (0, private_1.passString)(str)));
    }
    dumpMessage() {
        return ` <str: ${this.str}>`;
    }
}
exports.StringLiteral = StringLiteral;
class NumberLiteral extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_NUMBER_LITERAL);
        super(peer);
        this.value = 0.0;
        this.value = 0.0;
    }
    static create(value) {
        return new NumberLiteral(global_1.global.es2panda._CreateNumberLiteral(global_1.global.context, value));
    }
    dumpMessage() {
        return ` <value: ${this.value}>`;
    }
}
exports.NumberLiteral = NumberLiteral;
class FunctionSignature extends ArktsObject_1.ArktsObject {
    constructor(peer) {
        super(peer);
        // TODO:
        // there is some weird behavior with FunctionSignature, so properties unavailable now
        // in class constructor (typeParamsDecl maybe NULLPTR in ScriptFunction, but not NULLPTR in its signature)
        // this.typeParamsDecl = unpackNode(nativeModule._FunctionSignatureTypeParams(global.context, this.peer))
        // this.parameters = unpackNodeArray(nativeModule._FunctionSignatureParamsConst(global.context, this.peer, NULLPTR))
        // this.returnTypeAnnotation = unpackNode(nativeModule._FunctionSignatureReturnType(global.context, this.peer))
    }
    static create(typeParamsDecl, params, returnTypeAnnotation) {
        var _a;
        return new FunctionSignature(global_1.global.es2panda._CreateFunctionSignature(global_1.global.context, (0, private_1.passNode)(typeParamsDecl), (0, private_1.passNodeArray)(params), (_a = params === null || params === void 0 ? void 0 : params.length) !== null && _a !== void 0 ? _a : 0, (0, private_1.passNode)(returnTypeAnnotation), false));
    }
}
exports.FunctionSignature = FunctionSignature;
class ScriptFunction extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_SCRIPT_FUNCTION);
        super(peer);
        this.parameters = (0, private_1.unpackNodeArray)(global_1.global.generatedEs2panda._ScriptFunctionParams(global_1.global.context, this.peer));
        this.typeParamsDecl = (0, private_1.unpackNode)(global_1.global.generatedEs2panda._ScriptFunctionTypeParams(global_1.global.context, this.peer));
        this.returnTypeAnnotation = (0, private_1.unpackNode)(global_1.global.generatedEs2panda._ScriptFunctionReturnTypeAnnotation(global_1.global.context, this.peer));
        this.body = (0, private_1.unpackNode)(global_1.global.generatedEs2panda._ScriptFunctionBody(global_1.global.context, this.peer));
        // this.signature = unpackNode(global.generatedEs2panda._ScriptFunctionSignature(global.context, this.peer))
        // this.declare = global.generatedEs2panda._ScriptFunctionDeclareConst(global.context, this.peer)
        this.ident = (0, private_1.unpackNode)(global_1.global.generatedEs2panda._ScriptFunctionId(global_1.global.context, this.peer));
        this.scriptFunctionFlags = this._correctScriptFunctionFlags();
    }
    static create(body, functionFlags, modifierFlags, declare, ident, parameters, typeParamsDecl, returnTypeAnnotation) {
        const peer = global_1.global.generatedEs2panda._CreateScriptFunction(global_1.global.context, (0, private_1.passNode)(body), FunctionSignature.create(typeParamsDecl, parameters, returnTypeAnnotation).peer, functionFlags, modifierFlags);
        if (ident !== undefined) {
            global_1.global.generatedEs2panda._ScriptFunctionSetIdent(global_1.global.context, peer, ident.peer);
        }
        return new ScriptFunction(peer);
    }
    setIdent(id) {
        (0, private_1.assertValidPeer)(id.peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_IDENTIFIER);
        global_1.global.generatedEs2panda._ScriptFunctionSetIdent(global_1.global.context, this.peer, id.peer);
        return this;
    }
    dumpMessage() {
        const scriptFunctionFlags = global_1.global.generatedEs2panda._ScriptFunctionFlagsConst(global_1.global.context, this.peer);
        return ` <scriptFunctionFlags: ${scriptFunctionFlags} (${scriptFunctionFlags.toString(2).split("").reverse().join("")})>`;
    }
    _correctScriptFunctionFlags() {
        let flags = global_1.global.generatedEs2panda._ScriptFunctionFlagsConst(global_1.global.context, this.peer);
        if (this._hasReturn()) {
            flags |= Es2pandaEnums_1.Es2pandaScriptFunctionFlags.SCRIPT_FUNCTION_FLAGS_HAS_RETURN;
            global_1.global.generatedEs2panda._ScriptFunctionAddFlag(global_1.global.context, this.peer, Es2pandaEnums_1.Es2pandaScriptFunctionFlags.SCRIPT_FUNCTION_FLAGS_HAS_RETURN);
        }
        if (this._isAsync()) {
            flags |= Es2pandaEnums_1.Es2pandaScriptFunctionFlags.SCRIPT_FUNCTION_FLAGS_ASYNC;
            global_1.global.generatedEs2panda._ScriptFunctionAddFlag(global_1.global.context, this.peer, Es2pandaEnums_1.Es2pandaScriptFunctionFlags.SCRIPT_FUNCTION_FLAGS_ASYNC);
        }
        return flags;
    }
    _hasReturn() {
        if (this.body === undefined) {
            return false;
        }
        let hasReturn = false;
        // TODO: goes through whole subtree, optimizable (unnecessary now)
        this.body.getSubtree().forEach((node) => {
            hasReturn = hasReturn || (0, private_1.nodeType)(node) === Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_RETURN_STATEMENT;
        });
        return hasReturn;
    }
    _isAsync() {
        return (this.modifiers & Es2pandaEnums_1.Es2pandaModifierFlags.MODIFIER_FLAGS_ASYNC) !== 0;
    }
    get annotations() {
        const a = (0, private_1.unpackNodeArray)(global_1.global.es2panda._ScriptFunctionAnnotations(global_1.global.context, this.peer, interop_1.nullptr));
        console.log("Script function annotations: ", a.length);
        return a;
    }
    set annotations(newAnnotations) {
        global_1.global.es2panda._ScriptFunctionSetAnnotations(global_1.global.context, this.peer, (0, private_1.passNodeArray)(newAnnotations), newAnnotations.length);
    }
}
exports.ScriptFunction = ScriptFunction;
class ArrowFunctionExpression extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_ARROW_FUNCTION_EXPRESSION);
        super(peer);
        this.scriptFunction = (0, private_1.unpackNonNullableNode)(global_1.global.generatedEs2panda._ArrowFunctionExpressionFunction(global_1.global.context, this.peer));
    }
    static create(func) {
        return new ArrowFunctionExpression(global_1.global.generatedEs2panda._CreateArrowFunctionExpression(global_1.global.context, (0, private_1.passNode)(func)));
    }
}
exports.ArrowFunctionExpression = ArrowFunctionExpression;
class FunctionDeclaration extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_FUNCTION_DECLARATION);
        super(peer);
        this.scriptFunction = (0, private_1.unpackNonNullableNode)(global_1.global.generatedEs2panda._FunctionDeclarationFunction(global_1.global.context, this.peer));
        this.parameters = (0, private_1.unpackNodeArray)(global_1.global.generatedEs2panda._ScriptFunctionParams(global_1.global.context, this.scriptFunction.peer));
        this.name = (0, private_1.unpackNode)(global_1.global.generatedEs2panda._ScriptFunctionId(global_1.global.context, this.scriptFunction.peer));
        this.body = (0, private_1.unpackNode)(global_1.global.generatedEs2panda._ScriptFunctionBody(global_1.global.context, this.scriptFunction.peer));
        this.typeParamsDecl = (0, private_1.unpackNode)(global_1.global.generatedEs2panda._ScriptFunctionTypeParams(global_1.global.context, this.scriptFunction.peer));
        this.returnType = (0, private_1.unpackNode)(global_1.global.generatedEs2panda._ScriptFunctionReturnTypeAnnotation(global_1.global.context, this.scriptFunction.peer));
        this.isAnon = global_1.global.generatedEs2panda._FunctionDeclarationIsAnonymousConst(global_1.global.context, this.peer);
    }
    static create(scriptFunction, isAnon) {
        const res = new FunctionDeclaration(global_1.global.es2panda._CreateFunctionDeclaration(global_1.global.context, scriptFunction.peer, 
        // TODO: support annotations
        private_1.arrayOfNullptr, 0, isAnon));
        // TODO: maybe wrong
        res.modifiers = scriptFunction.modifiers;
        return res;
    }
}
exports.FunctionDeclaration = FunctionDeclaration;
class FunctionExpression extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_FUNCTION_EXPRESSION);
        super(peer);
        this.scriptFunction = (0, private_1.unpackNonNullableNode)(global_1.global.generatedEs2panda._FunctionExpressionFunction(global_1.global.context, this.peer));
    }
    static create(expression) {
        return new FunctionExpression(global_1.global.generatedEs2panda._CreateFunctionExpression(global_1.global.context, (0, private_1.passNode)(expression)));
    }
}
exports.FunctionExpression = FunctionExpression;
class BlockStatement extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_BLOCK_STATEMENT);
        super(peer);
        this.statements = (0, private_1.unpackNodeArray)(global_1.global.generatedEs2panda._BlockStatementStatements(global_1.global.context, this.peer));
    }
    static create(statements) {
        return new BlockStatement(global_1.global.generatedEs2panda._CreateBlockStatement(global_1.global.context, (0, private_1.passNodeArray)(statements), statements.length));
    }
}
exports.BlockStatement = BlockStatement;
class ETSParameterExpression extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_ETS_PARAMETER_EXPRESSION);
        super(peer);
        this.identifier = (0, private_1.unpackNonNullableNode)(global_1.global.generatedEs2panda._ETSParameterExpressionIdent(global_1.global.context, this.peer));
    }
    static create(identifier, initializer) {
        return new ETSParameterExpression(global_1.global.generatedEs2panda._CreateETSParameterExpression(global_1.global.context, (0, private_1.passNode)(identifier), (0, private_1.passNode)(initializer)));
    }
    get annotations() {
        return (0, private_1.unpackNodeArray)(global_1.global.es2panda._ETSParameterExpressionAnnotations(global_1.global.context, this.peer, interop_1.nullptr));
    }
    set annotations(newAnnotations) {
        global_1.global.es2panda._ETSParameterExpressionSetAnnotations(global_1.global.context, this.peer, (0, private_1.passNodeArray)(newAnnotations), newAnnotations.length);
    }
}
exports.ETSParameterExpression = ETSParameterExpression;
class TSTypeParameterDeclaration extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_TS_TYPE_PARAMETER_DECLARATION);
        super(peer);
        this.parameters = (0, private_1.unpackNodeArray)(global_1.global.generatedEs2panda._TSTypeParameterDeclarationParamsConst(global_1.global.context, this.peer));
    }
    // TODO: think about valid type of parameters
    static create(parameters) {
        return new TSTypeParameterDeclaration(global_1.global.generatedEs2panda._CreateTSTypeParameterDeclaration(global_1.global.context, (0, private_1.passNodeArray)(parameters), parameters.length, 
        // TODO: fix
        parameters.length));
    }
}
exports.TSTypeParameterDeclaration = TSTypeParameterDeclaration;
class TSTypeParameter extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_TS_TYPE_PARAMETER);
        super(peer);
        this.name = (0, private_1.unpackNonNullableNode)(global_1.global.generatedEs2panda._TSTypeParameterName(global_1.global.context, this.peer));
    }
    static create(name, constraint, defaultType, modifierFlags) {
        const peer = global_1.global.generatedEs2panda._CreateTSTypeParameter(global_1.global.context, (0, private_1.passNode)(name), (0, private_1.passNode)(constraint), (0, private_1.passNode)(defaultType));
        global_1.global.generatedEs2panda._AstNodeClearModifier(global_1.global.context, peer, private_1.allFlags);
        global_1.global.generatedEs2panda._AstNodeAddModifier(global_1.global.context, peer, modifierFlags);
        return new TSTypeParameter(peer);
    }
}
exports.TSTypeParameter = TSTypeParameter;
class ReturnStatement extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_RETURN_STATEMENT);
        super(peer);
        this.argument = (0, private_1.unpackNode)(global_1.global.generatedEs2panda._ReturnStatementArgument(global_1.global.context, this.peer));
    }
    static create(argument) {
        if (argument === undefined) {
            return new ReturnStatement(global_1.global.generatedEs2panda._CreateReturnStatement(global_1.global.context));
        }
        return new ReturnStatement(global_1.global.es2panda._CreateReturnStatement1(global_1.global.context, (0, private_1.passNode)(argument)));
    }
}
exports.ReturnStatement = ReturnStatement;
class IfStatement extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_IF_STATEMENT);
        super(peer);
        this.test = (0, private_1.unpackNonNullableNode)(global_1.global.generatedEs2panda._IfStatementTest(global_1.global.context, this.peer));
        this.consequent = (0, private_1.unpackNonNullableNode)(global_1.global.generatedEs2panda._IfStatementConsequent(global_1.global.context, this.peer));
        this.alternate = (0, private_1.unpackNode)(global_1.global.generatedEs2panda._IfStatementAlternate(global_1.global.context, this.peer));
    }
    static create(test, consequent, alternate) {
        return new IfStatement(global_1.global.generatedEs2panda._CreateIfStatement(global_1.global.context, (0, private_1.passNode)(test), (0, private_1.passNode)(consequent), (0, private_1.passNode)(alternate)));
    }
}
exports.IfStatement = IfStatement;
class StructDeclaration extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_STRUCT_DECLARATION);
        super(peer);
        // TODO: is struct definition the same as struct definition?
        this.definition = (0, private_1.unpackNonNullableNode)(global_1.global.generatedEs2panda._ClassDeclarationDefinition(global_1.global.context, this.peer));
    }
    static create(definition) {
        return new StructDeclaration(global_1.global.generatedEs2panda._CreateETSStructDeclaration(global_1.global.context, (0, private_1.passNode)(definition)));
    }
}
exports.StructDeclaration = StructDeclaration;
class ClassDeclaration extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_CLASS_DECLARATION);
        super(peer);
        this.definition = (0, private_1.unpackNonNullableNode)(global_1.global.generatedEs2panda._ClassDeclarationDefinition(global_1.global.context, this.peer));
    }
    static create(definition) {
        return new ClassDeclaration(global_1.global.generatedEs2panda._CreateClassDeclaration(global_1.global.context, (0, private_1.passNode)(definition)));
    }
}
exports.ClassDeclaration = ClassDeclaration;
class ClassDefinition extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_CLASS_DEFINITION);
        super(peer);
        this.name = (0, private_1.unpackNonNullableNode)(global_1.global.generatedEs2panda._ClassDefinitionIdent(global_1.global.context, this.peer));
        this.members = (0, private_1.unpackNodeArray)(global_1.global.generatedEs2panda._ClassDefinitionBody(global_1.global.context, this.peer));
        this.typeParamsDecl = (0, private_1.unpackNode)(global_1.global.generatedEs2panda._ClassDefinitionTypeParamsConst(global_1.global.context, this.peer));
        this.superClass = (0, private_1.unpackNode)(global_1.global.generatedEs2panda._ClassDefinitionSuper(global_1.global.context, this.peer));
        this.modifiers = global_1.global.generatedEs2panda._ClassDefinitionModifiersConst(global_1.global.context, this.peer);
    }
    static create(name, members, modifiers, classFlags, typeParamsDecl, superClass) {
        const peer = global_1.global.es2panda._CreateClassDefinition1(global_1.global.context, (0, private_1.passNode)(name), (0, private_1.passNodeArray)(members), members.length, classFlags, modifiers);
        global_1.global.generatedEs2panda._ClassDefinitionSetTypeParams(global_1.global.context, peer, (0, private_1.passNode)(typeParamsDecl));
        global_1.global.generatedEs2panda._ClassDefinitionSetSuper(global_1.global.context, peer, (0, private_1.passNode)(superClass));
        return new ClassDefinition(peer);
    }
}
exports.ClassDefinition = ClassDefinition;
class ClassStaticBlock extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_CLASS_STATIC_BLOCK);
        super(peer);
    }
}
exports.ClassStaticBlock = ClassStaticBlock;
class MethodDefinition extends AstNode_1.AstNode {
    constructor(peer, key) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_METHOD_DEFINITION);
        super(peer);
        this.kind = global_1.global.generatedEs2panda._MethodDefinitionKindConst(global_1.global.context, this.peer);
        this.scriptFunction = (0, private_1.unpackNonNullableNode)(global_1.global.generatedEs2panda._MethodDefinitionFunction(global_1.global.context, this.peer));
        (0, private_1.assertValidPeer)(this.scriptFunction.peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_SCRIPT_FUNCTION);
        // Somehow the scriptFunction cannot attach method's key to its ident after checker
        if (key) {
            (0, private_1.assertValidPeer)(key, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_IDENTIFIER);
            const _name = (0, private_1.unpackNonNullableNode)(key);
            this.scriptFunction = this.scriptFunction.setIdent(_name);
        }
        this.name = (0, private_1.unpackNonNullableNode)(global_1.global.generatedEs2panda._ScriptFunctionId(global_1.global.context, this.scriptFunction.peer));
        this.kind = global_1.global.generatedEs2panda._MethodDefinitionKindConst(global_1.global.context, this.peer);
    }
    static create(kind, key, value, modifiers, isComputed) {
        return new MethodDefinition(global_1.global.generatedEs2panda._CreateMethodDefinition(global_1.global.context, kind, (0, private_1.passNode)(key), (0, private_1.passNode)(value), modifiers, isComputed), key.peer);
    }
    // TODO: does not work
    isConstructor() {
        return global_1.global.generatedEs2panda._MethodDefinitionIsConstructorConst(global_1.global.context, this.peer);
    }
}
exports.MethodDefinition = MethodDefinition;
class ClassElement extends AstNode_1.AstNode {
    constructor(peer) {
        super(peer);
        this.key = (0, private_1.unpackNonNullableNode)(global_1.global.generatedEs2panda._ClassElementKey(global_1.global.context, this.peer));
        this.value = (0, private_1.unpackNode)(global_1.global.generatedEs2panda._ClassElementValue(global_1.global.context, this.peer));
    }
}
exports.ClassElement = ClassElement;
class ClassProperty extends ClassElement {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_CLASS_PROPERTY);
        super(peer);
        this.typeAnnotation = (0, private_1.unpackNonNullableNode)(global_1.global.generatedEs2panda._ClassPropertyTypeAnnotationConst(global_1.global.context, this.peer));
    }
    static create(key, value, typeAnnotation, modifiers, isComputed) {
        return new ClassProperty(global_1.global.generatedEs2panda._CreateClassProperty(global_1.global.context, (0, private_1.passNode)(key), (0, private_1.passNode)(value), (0, private_1.passNode)(typeAnnotation), modifiers, isComputed));
    }
    // get annotations(): AnnotationUsage[] {
    //     return unpackNodeArray(
    //         global.es2panda._ScriptFunctionAnnotations(
    //             global.context,
    //             this.peer,
    //             nullptr
    //         )
    //     )
    // }
    // set annotations(newAnnotations: AnnotationUsage[]) {
    //     global.es2panda._ScriptFunctionSetAnnotations(
    //         global.context,
    //         this.peer,
    //         passNodeArray(newAnnotations),
    //         newAnnotations.length
    //     );
    // }
    // from old version, need to double check
    get annotations() {
        return (0, private_1.unpackNodeArray)(global_1.global.es2panda._ClassPropertyAnnotations(global_1.global.context, this.peer, interop_1.nullptr));
    }
    set annotations(newAnnotations) {
        global_1.global.es2panda._ClassPropertySetAnnotations(global_1.global.context, this.peer, (0, private_1.passNodeArray)(newAnnotations), newAnnotations.length);
    }
}
exports.ClassProperty = ClassProperty;
class VariableDeclaration extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_VARIABLE_DECLARATION);
        super(peer);
        this.declarationKind = global_1.global.generatedEs2panda._VariableDeclarationKindConst(global_1.global.context, this.peer);
        this.declarators = (0, private_1.unpackNodeArray)(global_1.global.generatedEs2panda._VariableDeclarationDeclaratorsConst(global_1.global.context, this.peer));
    }
    static create(modifiers, kind, declarators) {
        const peer = global_1.global.generatedEs2panda._CreateVariableDeclaration(global_1.global.context, kind, (0, private_1.passNodeArray)(declarators), declarators.length);
        global_1.global.generatedEs2panda._AstNodeClearModifier(global_1.global.context, peer, private_1.allFlags);
        global_1.global.generatedEs2panda._AstNodeAddModifier(global_1.global.context, peer, modifiers);
        return new VariableDeclaration(peer);
    }
}
exports.VariableDeclaration = VariableDeclaration;
class VariableDeclarator extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_VARIABLE_DECLARATOR);
        super(peer);
        this.name = (0, private_1.unpackNonNullableNode)(global_1.global.generatedEs2panda._VariableDeclaratorId(global_1.global.context, this.peer));
    }
    static create(flag, name, initializer) {
        const peer = global_1.global.generatedEs2panda._CreateVariableDeclarator(global_1.global.context, flag, (0, private_1.passNode)(name));
        if (initializer !== undefined) {
            global_1.global.generatedEs2panda._VariableDeclaratorSetInit(global_1.global.context, peer, initializer.peer);
        }
        return new VariableDeclarator(peer);
    }
}
exports.VariableDeclarator = VariableDeclarator;
class ETSUndefinedType extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_ETS_UNDEFINED_TYPE);
        super(peer);
    }
}
exports.ETSUndefinedType = ETSUndefinedType;
class SuperExpression extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_SUPER_EXPRESSION);
        super(peer);
        this.id = (0, private_1.unpackNonNullableNode)(global_1.global.generatedEs2panda._TSInterfaceDeclarationId(global_1.global.context, this.peer));
    }
    static create() {
        return new SuperExpression(global_1.global.generatedEs2panda._CreateSuperExpression(global_1.global.context));
    }
}
exports.SuperExpression = SuperExpression;
class ImportSource extends ArktsObject_1.ArktsObject {
    constructor(peer) {
        super(peer);
    }
    static create(source, hasDecl) {
        return new ImportSource(global_1.global.es2panda._CreateImportSource(global_1.global.context, source.peer, StringLiteral.create(path.resolve(source.str).toString()).peer, hasDecl));
    }
}
exports.ImportSource = ImportSource;
class EtsImportDeclaration extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_ETS_IMPORT_DECLARATION);
        super(peer);
        this.importSource = (0, private_1.unpackNonNullableNode)(global_1.global.generatedEs2panda._ETSImportDeclarationSourceConst(global_1.global.context, this.peer));
        this.importSpecifiers = (0, private_1.unpackNodeArray)(global_1.global.generatedEs2panda._ImportDeclarationSpecifiersConst(global_1.global.context, this.peer));
        this.resolvedSource = (0, private_1.unpackNonNullableNode)(global_1.global.generatedEs2panda._ETSImportDeclarationResolvedSource(global_1.global.context, this.peer));
        this.importKind = global_1.global.generatedEs2panda._ImportDeclarationIsTypeKindConst(global_1.global.context, this.peer);
        this.hasDecl = global_1.global.generatedEs2panda._ETSImportDeclarationHasDeclConst(global_1.global.context, this.peer);
    }
    static create(source, specifiers, importKind, hasDecl) {
        return new EtsImportDeclaration(global_1.global.generatedEs2panda._CreateETSImportDeclaration(global_1.global.context, ImportSource.create(source, hasDecl).peer, (0, private_1.passNodeArray)(specifiers), specifiers.length, +importKind));
    }
}
exports.EtsImportDeclaration = EtsImportDeclaration;
class ImportSpecifier extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_IMPORT_SPECIFIER);
        super(peer);
    }
    static create(imported, local) {
        return new ImportSpecifier(global_1.global.generatedEs2panda._CreateImportSpecifier(global_1.global.context, (0, private_1.passNode)(imported), (0, private_1.passNode)(local)));
    }
}
exports.ImportSpecifier = ImportSpecifier;
class TSTypeParameterInstantiation extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_TS_TYPE_PARAMETER_INSTANTIATION);
        super(peer);
    }
    static create(parameters) {
        return new TSTypeParameterInstantiation(global_1.global.generatedEs2panda._CreateTSTypeParameterInstantiation(global_1.global.context, (0, private_1.passNodeArray)(parameters), parameters.length));
    }
}
exports.TSTypeParameterInstantiation = TSTypeParameterInstantiation;
class TSInterfaceDeclaration extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_TS_INTERFACE_DECLARATION);
        super(peer);
    }
    static create(extendsParams, id, typeParams, body, isStatic, isExternal) {
        return new TSInterfaceDeclaration(global_1.global.generatedEs2panda._CreateTSInterfaceDeclaration(global_1.global.context, (0, private_1.passNodeArray)(extendsParams), extendsParams.length, (0, private_1.passNode)(id), (0, private_1.passNode)(typeParams), (0, private_1.passNode)(body), isStatic, isExternal));
    }
}
exports.TSInterfaceDeclaration = TSInterfaceDeclaration;
class UndefinedLiteral extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_UNDEFINED_LITERAL);
        super(peer);
    }
    static create() {
        return new UndefinedLiteral(global_1.global.generatedEs2panda._CreateUndefinedLiteral(global_1.global.context));
    }
}
exports.UndefinedLiteral = UndefinedLiteral;
class AnnotationDeclaration extends AstNode_1.AstNode {
    constructor(peer) {
        (0, private_1.assertValidPeer)(peer, Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_ANNOTATION_DECLARATION);
        super(peer);
    }
    static create(expr) {
        return new AnnotationDeclaration(global_1.global.generatedEs2panda._CreateAnnotationDeclaration(global_1.global.context, (0, private_1.passNode)(expr)));
    }
}
exports.AnnotationDeclaration = AnnotationDeclaration;
const pairs = [
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_ETS_MODULE, EtsScript],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_IDENTIFIER, Identifier],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_STRING_LITERAL, StringLiteral],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_NUMBER_LITERAL, NumberLiteral],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_EXPRESSION_STATEMENT, ExpressionStatement],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_FUNCTION_DECLARATION, FunctionDeclaration],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_SCRIPT_FUNCTION, ScriptFunction],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_BLOCK_STATEMENT, BlockStatement],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_RETURN_STATEMENT, ReturnStatement],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_ETS_PARAMETER_EXPRESSION, ETSParameterExpression],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_ETS_TYPE_REFERENCE, ETSTypeReference],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_ETS_TYPE_REFERENCE_PART, ETSTypeReferencePart],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_TS_TYPE_PARAMETER_DECLARATION, TSTypeParameterDeclaration],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_ETS_PRIMITIVE_TYPE, ETSPrimitiveType],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_CALL_EXPRESSION, CallExpression],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_MEMBER_EXPRESSION, MemberExpression_1.MemberExpression],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_TS_TYPE_PARAMETER, TSTypeParameter],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_IF_STATEMENT, IfStatement],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_BINARY_EXPRESSION, BinaryExpression],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_ETS_UNION_TYPE, ETSUnionType],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_ARROW_FUNCTION_EXPRESSION, ArrowFunctionExpression],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_STRUCT_DECLARATION, StructDeclaration],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_CLASS_DECLARATION, ClassDeclaration],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_CLASS_DEFINITION, ClassDefinition],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_METHOD_DEFINITION, MethodDefinition],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_CLASS_PROPERTY, ClassProperty],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_ASSIGNMENT_EXPRESSION, AssignmentExpression],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_VARIABLE_DECLARATION, VariableDeclaration],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_VARIABLE_DECLARATOR, VariableDeclarator],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_FUNCTION_EXPRESSION, FunctionExpression],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_ETS_FUNCTION_TYPE, ETSFunctionType],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_CLASS_STATIC_BLOCK, ClassStaticBlock],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_ETS_UNDEFINED_TYPE, ETSUndefinedType],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_UNDEFINED_LITERAL, UndefinedLiteral],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_SUPER_EXPRESSION, SuperExpression],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_ETS_IMPORT_DECLARATION, EtsImportDeclaration],
    [Es2pandaEnums_2.Es2pandaAstNodeType.AST_NODE_TYPE_IMPORT_SPECIFIER, ImportSpecifier],
];
pairs.forEach(([tp, cctor]) => class_by_peer_1.nodeByType.set(tp, cctor));
//# sourceMappingURL=types.js.map