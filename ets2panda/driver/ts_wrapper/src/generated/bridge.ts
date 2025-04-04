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
    KInt,
    KUInt,
    KLong,
    KDouble,
    KFloat,
    KBoolean,
    KNativePointer,
    KStringPtr as KString,
    KStringArrayPtr as KStringArray,
    KNativePointer as KPtr,
    // KPtrArray
} from '@koalaui/interop';
// TODO: this type should be in interop
export type KPtrArray = BigUint64Array

export class Es2panda {

    _CreateConfig(argv: KStringArray): KNativePointer {
        throw new Error("Not implemented");
    }
    // _CreateConfig(argc: number, argv: string[]): KPtr {
    //     throw new Error("Not implemented")
    // }
    _DestroyConfig(config: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CreateContextFromFile(config: KNativePointer, fileName: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateContextFromString(config: KNativePointer, source: KString, fileName: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _ProceedToState(context: KNativePointer, state: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _DestroyContext(context: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ContextState(context: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _ContextErrorMessage(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ContextProgram(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ProgramAst(instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ProgramExternalSources(instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ExternalSourceName(instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ExternalSourcePrograms(instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateSourcePosition(context: KNativePointer, index: KUInt, line: KUInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _SourcePositionIndex(context: KNativePointer, instance: KNativePointer): KUInt {
        throw new Error("Not implemented");
    }

    _SourcePositionLine(context: KNativePointer, instance: KNativePointer): KUInt {
        throw new Error("Not implemented");
    }

    _CreateSourceRange(context: KNativePointer, start: KNativePointer, end: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SourceRangeStart(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SourceRangeEnd(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AllocMemory(context: KNativePointer, numberOfElements: KUInt, sizeOfElement: KUInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _LogTypeError(context: KNativePointer, errorMsg: KString, pos: KNativePointer) {
        throw new Error("Not implemented");
    }

    _LogWarning(context: KNativePointer, warnMsg: KString, pos: KNativePointer) {
        throw new Error("Not implemented");
    }

    _LogSyntaxError(context: KNativePointer, errorMsg: KString, pos: KNativePointer) {
        throw new Error("Not implemented");
    }

    _Es2pandaEnumFromString(context: KNativePointer, str: KString): KInt {
        throw new Error("Not implemented");
    }

    _Es2pandaEnumToString(context: KNativePointer, id: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _DeclarationFromIdentifier(context: KNativePointer, node: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateASTVerifier(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ASTVerifierVerify(context: KNativePointer, instance: KNativePointer, phaseName: KString) {
        throw new Error("Not implemented");
    }

    _ASTVerifierIntroduceNewInvariants(context: KNativePointer, instance: KNativePointer, occurredPhaseName: KString) {
        throw new Error("Not implemented");
    }

    _ASTVerifierSuppress(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ASTVerifierDumpMessagesConst(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ASTVerifierHasErrorsConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ASTVerifierHasWarningsConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateAstDumper(context: KNativePointer, node: KNativePointer, sourceCode: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _AstDumperStrConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AstNodeIsProgramConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeIsStatementConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeIsExpressionConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeIsTypedConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeAsTyped(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AstNodeAsTypedConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AstNodeIsBrokenStatementConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeAsExpression(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AstNodeAsExpressionConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AstNodeAsStatement(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AstNodeAsStatementConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AstNodeStartConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AstNodeEndConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AstNodeRangeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AstNodeTypeConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _AstNodeParent(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AstNodeParentConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AstNodeSetParent(context: KNativePointer, instance: KNativePointer, parent: KNativePointer) {
        throw new Error("Not implemented");
    }

    _AstNodeVariableConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AstNodeSetVariable(context: KNativePointer, instance: KNativePointer, variable: KNativePointer) {
        throw new Error("Not implemented");
    }

    _AstNodeCanHaveDecoratorConst(context: KNativePointer, instance: KNativePointer, inTs: KBoolean): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeIsReadonlyConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeIsReadonlyTypeConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeIsOptionalDeclarationConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeIsDefiniteConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeIsConstructorConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeIsOverrideConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeSetOverride(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _AstNodeIsAsyncConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeIsSynchronizedConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeIsNativeConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeIsConstConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeIsStaticConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeIsFinalConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeIsAbstractConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeIsPublicConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeIsProtectedConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeIsPrivateConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeIsInternalConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeIsExportedConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeIsDefaultExportedConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeIsExportedTypeConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeIsDeclareConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeIsInConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeIsOutConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeIsSetterConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeAddModifier(context: KNativePointer, instance: KNativePointer, flags: KInt) {
        throw new Error("Not implemented");
    }

    _AstNodeClearModifier(context: KNativePointer, instance: KNativePointer, flags: KInt) {
        throw new Error("Not implemented");
    }

    _AstNodeModifiers(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _AstNodeModifiersConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _AstNodeHasExportAliasConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeAsClassElement(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AstNodeAsClassElementConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AstNodeEnclosingScope(context: KNativePointer, expr: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AstNodeIsScopeBearerConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeScopeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AstNodeClearScope(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _AstNodeGetTopStatement(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AstNodeGetTopStatementConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AstNodeClone(context: KNativePointer, instance: KNativePointer, parent: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AstNodeDumpJSONConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AstNodeDumpEtsSrcConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AstNodeDumpConst(context: KNativePointer, instance: KNativePointer, dumper: KNativePointer) {
        throw new Error("Not implemented");
    }

    _AstNodeDumpConst1(context: KNativePointer, instance: KNativePointer, dumper: KNativePointer) {
        throw new Error("Not implemented");
    }

    _AstNodeSetTransformedNode(context: KNativePointer, instance: KNativePointer, transformationName: KString, transformedNode: KNativePointer) {
        throw new Error("Not implemented");
    }

    _AstNodeSetOriginalNode(context: KNativePointer, instance: KNativePointer, originalNode: KNativePointer) {
        throw new Error("Not implemented");
    }

    _AstNodeOriginalNodeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AstNodeFindNearestScope(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AstNodeRebind(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AstNodeRecheck(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _IsExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsStatement(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsArrowFunctionExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsAnnotationDeclaration(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsAnnotationUsage(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsAssertStatement(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsAwaitExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsBigIntLiteral(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsBinaryExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsBlockStatement(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsBooleanLiteral(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsBreakStatement(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsCallExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsCatchClause(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsChainExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsCharLiteral(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsClassDefinition(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsClassDeclaration(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsClassExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsClassProperty(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsClassStaticBlock(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsConditionalExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsContinueStatement(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsDebuggerStatement(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsDecorator(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsDirectEvalExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsDoWhileStatement(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsEmptyStatement(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsExportAllDeclaration(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsExportDefaultDeclaration(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsExportNamedDeclaration(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsExportSpecifier(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsExpressionStatement(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsForInStatement(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsForOfStatement(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsForUpdateStatement(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsFunctionDeclaration(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsFunctionExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsIdentifier(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsDummyNode(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsIfStatement(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsImportDeclaration(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsImportExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsImportDefaultSpecifier(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsImportNamespaceSpecifier(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsImportSpecifier(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsLabelledStatement(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsMemberExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsMetaProperty(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsMethodDefinition(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsNamedType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsNewExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsNullLiteral(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsUndefinedLiteral(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsNumberLiteral(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsOmittedExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsPrefixAssertionExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsProperty(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsRegExpLiteral(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsETSReExportDeclaration(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsReturnStatement(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsScriptFunction(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsSequenceExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsStringLiteral(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsETSNullType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsETSUndefinedType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsETSNeverType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsETSStringLiteralType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsETSFunctionType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsETSWildcardType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsETSPrimitiveType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsETSPackageDeclaration(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsETSClassLiteral(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsETSTypeReference(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsETSTypeReferencePart(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsETSUnionType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsETSLaunchExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsETSNewArrayInstanceExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsETSNewMultiDimArrayInstanceExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsETSNewClassInstanceExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsETSImportDeclaration(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsETSParameterExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsETSTuple(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsETSModule(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsSuperExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsETSStructDeclaration(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsSwitchCaseStatement(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsSwitchStatement(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSEnumDeclaration(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSEnumMember(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSExternalModuleReference(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSNumberKeyword(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSAnyKeyword(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSStringKeyword(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSBooleanKeyword(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSVoidKeyword(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSUndefinedKeyword(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSUnknownKeyword(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSObjectKeyword(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSBigintKeyword(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSNeverKeyword(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSNonNullExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSNullKeyword(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSArrayType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSUnionType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSTypeLiteral(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSPropertySignature(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSMethodSignature(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSSignatureDeclaration(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSParenthesizedType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSLiteralType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSInferType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSConditionalType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSImportType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSIntersectionType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSMappedType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSModuleBlock(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSThisType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSTypeOperator(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSTypeParameter(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSTypeParameterDeclaration(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSTypeParameterInstantiation(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSTypePredicate(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSParameterProperty(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSModuleDeclaration(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSImportEqualsDeclaration(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSFunctionType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSConstructorType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSTypeAliasDeclaration(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSTypeReference(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSQualifiedName(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSIndexedAccessType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSInterfaceDeclaration(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSInterfaceBody(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSInterfaceHeritage(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSTupleType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSNamedTupleMember(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSIndexSignature(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSTypeQuery(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSAsExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSClassImplements(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTSTypeAssertion(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTaggedTemplateExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTemplateElement(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTemplateLiteral(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsThisExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTypeofExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsThrowStatement(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsTryStatement(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsUnaryExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsUpdateExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsVariableDeclaration(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsVariableDeclarator(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsWhileStatement(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsYieldExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsOpaqueTypeNode(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsBlockExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsBrokenTypeNode(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsArrayExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsArrayPattern(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsAssignmentExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsAssignmentPattern(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsObjectExpression(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsObjectPattern(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsSpreadElement(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IsRestElement(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AstNodeName(instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _StatementSetReturnType(context: KNativePointer, instance: KNativePointer, type: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TSMethodSignatureSetScope(context: KNativePointer, instance: KNativePointer, scope: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TSMethodSignatureKeyConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSMethodSignatureKey(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSMethodSignatureTypeParamsConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSMethodSignatureTypeParams(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSMethodSignatureReturnTypeAnnotationConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSMethodSignatureReturnTypeAnnotation(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSMethodSignatureComputedConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TSMethodSignatureOptionalConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypedTsTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypedTsType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypedSetTsType(context: KNativePointer, instance: KNativePointer, tsType: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ScriptFunctionIdConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ScriptFunctionId(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ScriptFunctionSignatureConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ScriptFunctionSignature(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ScriptFunctionTypeParamsConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ScriptFunctionTypeParams(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ScriptFunctionBodyConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ScriptFunctionBody(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ScriptFunctionAddReturnStatement(context: KNativePointer, instance: KNativePointer, returnStatement: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ScriptFunctionSetBody(context: KNativePointer, instance: KNativePointer, body: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ScriptFunctionReturnTypeAnnotationConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ScriptFunctionReturnTypeAnnotation(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ScriptFunctionSetReturnTypeAnnotation(context: KNativePointer, instance: KNativePointer, node: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ScriptFunctionIsEntryPointConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScriptFunctionIsGeneratorConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScriptFunctionIsAsyncFuncConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScriptFunctionIsAsyncImplFuncConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScriptFunctionIsArrowConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScriptFunctionIsOverloadConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScriptFunctionIsExternalOverloadConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScriptFunctionIsConstructorConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScriptFunctionIsGetterConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScriptFunctionIsSetterConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScriptFunctionIsExtensionAccessorConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScriptFunctionIsMethodConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScriptFunctionIsProxyConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScriptFunctionIsStaticBlockConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScriptFunctionIsEnumConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScriptFunctionIsHiddenConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScriptFunctionIsExternalConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScriptFunctionIsImplicitSuperCallNeededConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScriptFunctionHasBodyConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScriptFunctionHasRestParameterConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScriptFunctionHasReturnStatementConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScriptFunctionHasThrowStatementConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScriptFunctionIsThrowingConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScriptFunctionIsRethrowingConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScriptFunctionIsDynamicConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScriptFunctionIsExtensionMethodConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScriptFunctionFlagsConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _ScriptFunctionHasReceiverConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScriptFunctionSetIdent(context: KNativePointer, instance: KNativePointer, id: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ScriptFunctionSetSignature(context: KNativePointer, instance: KNativePointer, signature: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ScriptFunctionAddFlag(context: KNativePointer, instance: KNativePointer, flags: KInt) {
        throw new Error("Not implemented");
    }

    _ScriptFunctionAddModifier(context: KNativePointer, instance: KNativePointer, flags: KInt) {
        throw new Error("Not implemented");
    }

    _ScriptFunctionFormalParamsLengthConst(context: KNativePointer, instance: KNativePointer): KUInt {
        throw new Error("Not implemented");
    }

    _ScriptFunctionSetScope(context: KNativePointer, instance: KNativePointer, scope: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CreateAnnotationDeclaration(context: KNativePointer, expr: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateAnnotationDeclaration(context: KNativePointer, origin: KNativePointer, expr: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AnnotationDeclarationInternalNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AnnotationDeclarationSetInternalName(context: KNativePointer, instance: KNativePointer, internalName: KString) {
        throw new Error("Not implemented");
    }

    _AnnotationDeclarationExprConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AnnotationDeclarationExpr(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AnnotationDeclarationSetScope(context: KNativePointer, instance: KNativePointer, scope: KNativePointer) {
        throw new Error("Not implemented");
    }

    _AnnotationDeclarationGetBaseNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AnnotationUsageIrExpr(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AnnotationUsageIrAddProperty(context: KNativePointer, instance: KNativePointer, property: KNativePointer) {
        throw new Error("Not implemented");
    }

    _AnnotationUsageIrSetScope(context: KNativePointer, instance: KNativePointer, scope: KNativePointer) {
        throw new Error("Not implemented");
    }

    _AnnotationUsageIrGetBaseNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateAssertStatement(context: KNativePointer, test: KNativePointer, second: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateAssertStatement(context: KNativePointer, origin: KNativePointer, test: KNativePointer, second: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AssertStatementTestConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AssertStatementTest(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AssertStatementSecondConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _BlockStatementSetScope(context: KNativePointer, instance: KNativePointer, scope: KNativePointer) {
        throw new Error("Not implemented");
    }

    _BlockStatementAddTrailingBlock(context: KNativePointer, instance: KNativePointer, stmt: KNativePointer, trailingBlock: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CreateBreakStatement(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateBreakStatement(context: KNativePointer, origin: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateBreakStatement1(context: KNativePointer, ident: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateBreakStatement1(context: KNativePointer, origin: KNativePointer, ident: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _BreakStatementIdentConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _BreakStatementIdent(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _BreakStatementTargetConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _BreakStatementSetTarget(context: KNativePointer, instance: KNativePointer, target: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CreateClassDeclaration(context: KNativePointer, def: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateClassDeclaration(context: KNativePointer, origin: KNativePointer, def: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassDeclarationDefinition(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassDeclarationDefinitionConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateContinueStatement(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateContinueStatement(context: KNativePointer, origin: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateContinueStatement1(context: KNativePointer, ident: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateContinueStatement1(context: KNativePointer, origin: KNativePointer, ident: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ContinueStatementIdentConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ContinueStatementIdent(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ContinueStatementTargetConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ContinueStatementSetTarget(context: KNativePointer, instance: KNativePointer, target: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CreateDebuggerStatement(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateDebuggerStatement(context: KNativePointer, origin: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateDecorator(context: KNativePointer, expr: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateDecorator(context: KNativePointer, origin: KNativePointer, expr: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _DecoratorExprConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateETSPackageDeclaration(context: KNativePointer, name: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateETSPackageDeclaration(context: KNativePointer, origin: KNativePointer, name: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSReExportDeclarationGetETSImportDeclarationsConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSReExportDeclarationGetETSImportDeclarations(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSReExportDeclarationGetProgramPathConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateETSStructDeclaration(context: KNativePointer, def: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateETSStructDeclaration(context: KNativePointer, origin: KNativePointer, def: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateEmptyStatement(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateEmptyStatement(context: KNativePointer, origin: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateExportAllDeclaration(context: KNativePointer, source: KNativePointer, exported: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateExportAllDeclaration(context: KNativePointer, origin: KNativePointer, source: KNativePointer, exported: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ExportAllDeclarationSourceConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ExportAllDeclarationExportedConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateExportDefaultDeclaration(context: KNativePointer, decl: KNativePointer, exportEquals: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateExportDefaultDeclaration(context: KNativePointer, origin: KNativePointer, decl: KNativePointer, exportEquals: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _ExportDefaultDeclarationDecl(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ExportDefaultDeclarationDeclConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ExportDefaultDeclarationIsExportEqualsConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateExportNamedDeclaration2(context: KNativePointer, decl: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateExportNamedDeclaration2(context: KNativePointer, origin: KNativePointer, decl: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ExportNamedDeclarationDeclConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ExportNamedDeclarationSourceConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateExportSpecifier(context: KNativePointer, local: KNativePointer, exported: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateExportSpecifier(context: KNativePointer, origin: KNativePointer, local: KNativePointer, exported: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ExportSpecifierLocalConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ExportSpecifierExportedConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateExpressionStatement(context: KNativePointer, expr: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateExpressionStatement(context: KNativePointer, origin: KNativePointer, expr: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ExpressionStatementGetExpressionConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ExpressionStatementGetExpression(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ExpressionStatementSetExpression(context: KNativePointer, instance: KNativePointer, expr: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CreateIfStatement(context: KNativePointer, test: KNativePointer, consequent: KNativePointer, alternate: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateIfStatement(context: KNativePointer, origin: KNativePointer, test: KNativePointer, consequent: KNativePointer, alternate: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _IfStatementTestConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _IfStatementTest(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _IfStatementConsequentConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _IfStatementConsequent(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _IfStatementAlternate(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _IfStatementAlternateConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ImportDeclarationSourceConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ImportDeclarationSource(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ImportDeclarationIsTypeKindConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateImportDefaultSpecifier(context: KNativePointer, local: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateImportDefaultSpecifier(context: KNativePointer, origin: KNativePointer, local: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ImportDefaultSpecifierLocalConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ImportDefaultSpecifierLocal(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateImportNamespaceSpecifier(context: KNativePointer, local: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateImportNamespaceSpecifier(context: KNativePointer, origin: KNativePointer, local: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ImportNamespaceSpecifierLocal(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ImportNamespaceSpecifierLocalConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateImportSpecifier(context: KNativePointer, imported: KNativePointer, local: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateImportSpecifier(context: KNativePointer, origin: KNativePointer, imported: KNativePointer, local: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ImportSpecifierImported(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ImportSpecifierImportedConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ImportSpecifierLocal(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ImportSpecifierLocalConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateLabelledStatement(context: KNativePointer, ident: KNativePointer, body: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateLabelledStatement(context: KNativePointer, origin: KNativePointer, ident: KNativePointer, body: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _LabelledStatementBodyConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _LabelledStatementIdentConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _LabelledStatementIdent(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _LabelledStatementGetReferencedStatementConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _LoopStatementScopeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _LoopStatementSetScope(context: KNativePointer, instance: KNativePointer, scope: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CreateReturnStatement(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateReturnStatement(context: KNativePointer, origin: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateReturnStatement1(context: KNativePointer, argument: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateReturnStatement1(context: KNativePointer, origin: KNativePointer, argument: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ReturnStatementArgument(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ReturnStatementArgumentConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ReturnStatementReturnType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ReturnStatementReturnTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ReturnStatementSetArgument(context: KNativePointer, instance: KNativePointer, arg: KNativePointer) {
        throw new Error("Not implemented");
    }

    _SwitchCaseStatementTest(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SwitchCaseStatementTestConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SwitchCaseStatementCheckAndTestCase(context: KNativePointer, instance: KNativePointer, comparedExprType: KNativePointer, unboxedDiscType: KNativePointer, node: KNativePointer, isDefaultCase: KBoolean) {
        throw new Error("Not implemented");
    }

    _SwitchStatementDiscriminantConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SwitchStatementDiscriminant(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SwitchStatementSetScope(context: KNativePointer, instance: KNativePointer, scope: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CreateTSEnumMember(context: KNativePointer, key: KNativePointer, init: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSEnumMember(context: KNativePointer, origin: KNativePointer, key: KNativePointer, init: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSEnumMember1(context: KNativePointer, key: KNativePointer, init: KNativePointer, isGenerated: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSEnumMember1(context: KNativePointer, origin: KNativePointer, key: KNativePointer, init: KNativePointer, isGenerated: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSEnumMemberKeyConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSEnumMemberKey(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSEnumMemberInitConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSEnumMemberInit(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSEnumMemberIsGeneratedConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TSEnumMemberNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSImportEqualsDeclaration(context: KNativePointer, id: KNativePointer, moduleReference: KNativePointer, isExport: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSImportEqualsDeclaration(context: KNativePointer, origin: KNativePointer, id: KNativePointer, moduleReference: KNativePointer, isExport: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSImportEqualsDeclarationIdConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSImportEqualsDeclarationModuleReferenceConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSImportEqualsDeclarationIsExportConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TSModuleBlockSetScope(context: KNativePointer, instance: KNativePointer, scope: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TSModuleDeclarationSetScope(context: KNativePointer, instance: KNativePointer, scope: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TSModuleDeclarationNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSModuleDeclarationBodyConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSModuleDeclarationGlobalConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TSModuleDeclarationIsExternalOrAmbientConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateThrowStatement(context: KNativePointer, argument: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateThrowStatement(context: KNativePointer, origin: KNativePointer, argument: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ThrowStatementArgumentConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TryStatementFinallyBlockConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TryStatementBlockConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TryStatementHasFinalizerConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TryStatementHasDefaultCatchClauseConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TryStatementFinallyCanCompleteNormallyConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TryStatementSetFinallyCanCompleteNormally(context: KNativePointer, instance: KNativePointer, finallyCanCompleteNormally: KBoolean) {
        throw new Error("Not implemented");
    }

    _CreateTSPropertySignature(context: KNativePointer, key: KNativePointer, typeAnnotation: KNativePointer, computed: KBoolean, optional: KBoolean, readonly: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSPropertySignature(context: KNativePointer, origin: KNativePointer, key: KNativePointer, typeAnnotation: KNativePointer, computed: KBoolean, optional: KBoolean, readonly: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSPropertySignatureKeyConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSPropertySignatureKey(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSPropertySignatureComputedConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TSPropertySignatureOptionalConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TSPropertySignatureReadonlyConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TSPropertySignatureTypeAnnotationConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSPropertySignatureSetTsTypeAnnotation(context: KNativePointer, instance: KNativePointer, typeAnnotation: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CreateFunctionDeclaration1(context: KNativePointer, func: KNativePointer, isAnonymous: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateFunctionDeclaration1(context: KNativePointer, origin: KNativePointer, func: KNativePointer, isAnonymous: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _FunctionDeclarationFunction(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _FunctionDeclarationIsAnonymousConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _FunctionDeclarationFunctionConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _VariableDeclarationKindConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _ETSImportDeclarationHasDeclConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSImportDeclarationIsPureDynamicConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSImportDeclarationAssemblerName(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSImportDeclarationAssemblerNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSImportDeclarationSourceConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSImportDeclarationResolvedSource(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSImportDeclarationResolvedSourceConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateDoWhileStatement(context: KNativePointer, body: KNativePointer, test: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateDoWhileStatement(context: KNativePointer, origin: KNativePointer, body: KNativePointer, test: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _DoWhileStatementBodyConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _DoWhileStatementBody(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _DoWhileStatementTestConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _DoWhileStatementTest(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateForInStatement(context: KNativePointer, left: KNativePointer, right: KNativePointer, body: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateForInStatement(context: KNativePointer, origin: KNativePointer, left: KNativePointer, right: KNativePointer, body: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ForInStatementLeft(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ForInStatementLeftConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ForInStatementRight(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ForInStatementRightConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ForInStatementBody(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ForInStatementBodyConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateForOfStatement(context: KNativePointer, left: KNativePointer, right: KNativePointer, body: KNativePointer, isAwait: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateForOfStatement(context: KNativePointer, origin: KNativePointer, left: KNativePointer, right: KNativePointer, body: KNativePointer, isAwait: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _ForOfStatementLeft(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ForOfStatementLeftConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ForOfStatementRight(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ForOfStatementRightConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ForOfStatementBody(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ForOfStatementBodyConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ForOfStatementIsAwaitConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateForUpdateStatement(context: KNativePointer, init: KNativePointer, test: KNativePointer, update: KNativePointer, body: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateForUpdateStatement(context: KNativePointer, origin: KNativePointer, init: KNativePointer, test: KNativePointer, update: KNativePointer, body: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ForUpdateStatementInit(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ForUpdateStatementInitConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ForUpdateStatementTest(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ForUpdateStatementTestConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ForUpdateStatementUpdate(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ForUpdateStatementUpdateConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ForUpdateStatementBody(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ForUpdateStatementBodyConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateWhileStatement(context: KNativePointer, test: KNativePointer, body: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateWhileStatement(context: KNativePointer, origin: KNativePointer, test: KNativePointer, body: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _WhileStatementTestConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _WhileStatementTest(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _WhileStatementBodyConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _WhileStatementBody(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ExpressionIsGroupedConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ExpressionSetGrouped(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ExpressionAsLiteralConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ExpressionAsLiteral(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ExpressionIsLiteralConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ExpressionIsTypeNodeConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ExpressionIsAnnotatedExpressionConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ExpressionAsTypeNode(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ExpressionAsTypeNodeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ExpressionAsAnnotatedExpression(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ExpressionAsAnnotatedExpressionConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ExpressionIsBrokenExpressionConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ExpressionToStringConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ExpressionTsTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ExpressionTsType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ExpressionSetTsType(context: KNativePointer, instance: KNativePointer, tsType: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSIndexSignature(context: KNativePointer, param: KNativePointer, typeAnnotation: KNativePointer, readonly: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSIndexSignature(context: KNativePointer, origin: KNativePointer, param: KNativePointer, typeAnnotation: KNativePointer, readonly: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSIndexSignatureParamConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSIndexSignatureTypeAnnotationConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSIndexSignatureReadonlyConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TSIndexSignatureKindConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _TSIndexSignatureTsTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSIndexSignatureTsType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSIndexSignatureSetTsType(context: KNativePointer, instance: KNativePointer, tsType: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSSignatureDeclarationSetScope(context: KNativePointer, instance: KNativePointer, scope: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TSSignatureDeclarationTypeParamsConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSSignatureDeclarationTypeParams(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSSignatureDeclarationReturnTypeAnnotationConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSSignatureDeclarationReturnTypeAnnotation(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSSignatureDeclarationKindConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _TSSignatureDeclarationTsTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSSignatureDeclarationTsType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSSignatureDeclarationSetTsType(context: KNativePointer, instance: KNativePointer, tsType: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSTypeAliasDeclaration(context: KNativePointer, id: KNativePointer, typeParams: KNativePointer, typeAnnotation: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSTypeAliasDeclaration(context: KNativePointer, origin: KNativePointer, id: KNativePointer, typeParams: KNativePointer, typeAnnotation: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSTypeAliasDeclaration1(context: KNativePointer, id: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSTypeAliasDeclaration1(context: KNativePointer, origin: KNativePointer, id: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSTypeAliasDeclarationId(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSTypeAliasDeclarationIdConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSTypeAliasDeclarationTypeParamsConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSTypeAliasDeclarationSetTypeParameters(context: KNativePointer, instance: KNativePointer, typeParams: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TSTypeAliasDeclarationTypeAnnotationConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSTypeAliasDeclarationSetTsTypeAnnotation(context: KNativePointer, instance: KNativePointer, typeAnnotation: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ETSModuleIdent(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSModuleIdentConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSModuleIsETSScriptConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSModuleIsNamespaceConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSModuleIsNamespaceChainLastNodeConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSModuleSetNamespaceChainLastNode(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ClassDefinitionSetScope(context: KNativePointer, instance: KNativePointer, scope: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ClassDefinitionIdentConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassDefinitionIdent(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassDefinitionSetIdent(context: KNativePointer, instance: KNativePointer, ident: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ClassDefinitionInternalNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassDefinitionSetInternalName(context: KNativePointer, instance: KNativePointer, internalName: KString) {
        throw new Error("Not implemented");
    }

    _ClassDefinitionSuper(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassDefinitionSuperConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassDefinitionSetSuper(context: KNativePointer, instance: KNativePointer, superClass: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ClassDefinitionIsGlobalConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ClassDefinitionIsLocalConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ClassDefinitionIsExternConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ClassDefinitionIsFromExternalConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ClassDefinitionIsInnerConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ClassDefinitionIsGlobalInitializedConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ClassDefinitionIsClassDefinitionCheckedConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ClassDefinitionIsAnonymousConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ClassDefinitionIsNamespaceTransformedConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ClassDefinitionIsModuleConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ClassDefinitionSetGlobalInitialized(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ClassDefinitionSetInnerModifier(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ClassDefinitionSetClassDefinitionChecked(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ClassDefinitionSetAnonymousModifier(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ClassDefinitionSetNamespaceTransformed(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ClassDefinitionModifiersConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _ClassDefinitionSetModifiers(context: KNativePointer, instance: KNativePointer, modifiers: KInt) {
        throw new Error("Not implemented");
    }

    _ClassDefinitionCtor(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassDefinitionSetCtor(context: KNativePointer, instance: KNativePointer, ctor: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ClassDefinitionTypeParamsConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassDefinitionTypeParams(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassDefinitionSetTypeParams(context: KNativePointer, instance: KNativePointer, typeParams: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ClassDefinitionSuperTypeParamsConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassDefinitionSuperTypeParams(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassDefinitionLocalTypeCounter(context: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _ClassDefinitionLocalIndexConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _ClassDefinitionLocalPrefixConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassDefinitionCaptureVariable(context: KNativePointer, instance: KNativePointer, _var_: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ClassDefinitionAddToLocalVariableIsNeeded(context: KNativePointer, instance: KNativePointer, _var_: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ClassDefinitionIsLocalVariableNeededConst(context: KNativePointer, instance: KNativePointer, _var_: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ClassDefinitionEraseCapturedVariable(context: KNativePointer, instance: KNativePointer, _var_: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ClassDefinitionSetOrigEnumDecl(context: KNativePointer, instance: KNativePointer, enumDecl: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ClassDefinitionOrigEnumDeclConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassDefinitionGetAnonClass(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassDefinitionSetAnonClass(context: KNativePointer, instance: KNativePointer, anonClass: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ClassDefinitionCtorConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassDefinitionHasPrivateMethodConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ClassDefinitionHasComputedInstanceFieldConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ClassDefinitionHasMatchingPrivateKeyConst(context: KNativePointer, instance: KNativePointer, name: KString): KBoolean {
        throw new Error("Not implemented");
    }

    _ClassDefinitionTsTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassDefinitionTsType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassDefinitionSetTsType(context: KNativePointer, instance: KNativePointer, tsType: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateAssignmentExpression(context: KNativePointer, left: KNativePointer, right: KNativePointer, assignmentOperator: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateAssignmentExpression(context: KNativePointer, origin: KNativePointer, left: KNativePointer, right: KNativePointer, assignmentOperator: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateAssignmentExpression1(context: KNativePointer, type: KInt, left: KNativePointer, right: KNativePointer, assignmentOperator: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateAssignmentExpression1(context: KNativePointer, origin: KNativePointer, type: KInt, left: KNativePointer, right: KNativePointer, assignmentOperator: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _AssignmentExpressionLeftConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AssignmentExpressionLeft(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AssignmentExpressionRight(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AssignmentExpressionRightConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AssignmentExpressionSetRight(context: KNativePointer, instance: KNativePointer, expr: KNativePointer) {
        throw new Error("Not implemented");
    }

    _AssignmentExpressionSetLeft(context: KNativePointer, instance: KNativePointer, expr: KNativePointer) {
        throw new Error("Not implemented");
    }

    _AssignmentExpressionResultConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AssignmentExpressionResult(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AssignmentExpressionOperatorTypeConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _AssignmentExpressionSetOperatorType(context: KNativePointer, instance: KNativePointer, tokenType: KInt): KInt {
        throw new Error("Not implemented");
    }

    _AssignmentExpressionSetResult(context: KNativePointer, instance: KNativePointer, expr: KNativePointer) {
        throw new Error("Not implemented");
    }

    _AssignmentExpressionIsLogicalExtendedConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AssignmentExpressionTarget(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AssignmentExpressionTargetConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AssignmentExpressionSetIgnoreConstAssign(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _AssignmentExpressionIsIgnoreConstAssignConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AssignmentExpressionConvertibleToAssignmentPatternLeft(context: KNativePointer, instance: KNativePointer, mustBePattern: KBoolean): KBoolean {
        throw new Error("Not implemented");
    }

    _AssignmentExpressionConvertibleToAssignmentPatternRight(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _AssignmentExpressionConvertibleToAssignmentPattern(context: KNativePointer, instance: KNativePointer, mustBePattern: KBoolean): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateAwaitExpression(context: KNativePointer, argument: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateAwaitExpression(context: KNativePointer, origin: KNativePointer, argument: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AwaitExpressionArgumentConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateBinaryExpression(context: KNativePointer, left: KNativePointer, right: KNativePointer, operatorType: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateBinaryExpression(context: KNativePointer, origin: KNativePointer, left: KNativePointer, right: KNativePointer, operatorType: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _BinaryExpressionLeftConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _BinaryExpressionLeft(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _BinaryExpressionRightConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _BinaryExpressionRight(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _BinaryExpressionResultConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _BinaryExpressionResult(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _BinaryExpressionOperatorTypeConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _BinaryExpressionIsLogicalConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _BinaryExpressionIsLogicalExtendedConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _BinaryExpressionIsBitwiseConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _BinaryExpressionIsArithmeticConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _BinaryExpressionSetLeft(context: KNativePointer, instance: KNativePointer, expr: KNativePointer) {
        throw new Error("Not implemented");
    }

    _BinaryExpressionSetRight(context: KNativePointer, instance: KNativePointer, expr: KNativePointer) {
        throw new Error("Not implemented");
    }

    _BinaryExpressionSetResult(context: KNativePointer, instance: KNativePointer, expr: KNativePointer) {
        throw new Error("Not implemented");
    }

    _BinaryExpressionSetOperator(context: KNativePointer, instance: KNativePointer, operatorType: KInt) {
        throw new Error("Not implemented");
    }

    _BinaryExpressionOperationType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _BinaryExpressionSetOperationType(context: KNativePointer, instance: KNativePointer, operationType: KNativePointer) {
        throw new Error("Not implemented");
    }

    _BinaryExpressionOperationTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _BlockExpressionAddStatement(context: KNativePointer, instance: KNativePointer, statement: KNativePointer) {
        throw new Error("Not implemented");
    }

    _BlockExpressionSetScope(context: KNativePointer, instance: KNativePointer, scope: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CreateChainExpression(context: KNativePointer, expression: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateChainExpression(context: KNativePointer, origin: KNativePointer, expression: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ChainExpressionGetExpressionConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ChainExpressionGetExpression(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateClassExpression(context: KNativePointer, def: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateClassExpression(context: KNativePointer, origin: KNativePointer, def: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassExpressionDefinitionConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateConditionalExpression(context: KNativePointer, test: KNativePointer, consequent: KNativePointer, alternate: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateConditionalExpression(context: KNativePointer, origin: KNativePointer, test: KNativePointer, consequent: KNativePointer, alternate: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ConditionalExpressionTestConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ConditionalExpressionTest(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ConditionalExpressionSetTest(context: KNativePointer, instance: KNativePointer, expr: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ConditionalExpressionConsequentConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ConditionalExpressionConsequent(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ConditionalExpressionSetConsequent(context: KNativePointer, instance: KNativePointer, expr: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ConditionalExpressionAlternateConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ConditionalExpressionAlternate(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ConditionalExpressionSetAlternate(context: KNativePointer, instance: KNativePointer, expr: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CreateETSClassLiteral(context: KNativePointer, expr: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateETSClassLiteral(context: KNativePointer, origin: KNativePointer, expr: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSClassLiteralExprConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateETSLaunchExpression(context: KNativePointer, expr: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateETSLaunchExpression(context: KNativePointer, origin: KNativePointer, expr: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSLaunchExpressionIsStaticCallConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSLaunchExpressionCallConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateETSNewArrayInstanceExpression(context: KNativePointer, typeReference: KNativePointer, dimension: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateETSNewArrayInstanceExpression(context: KNativePointer, origin: KNativePointer, typeReference: KNativePointer, dimension: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSNewArrayInstanceExpressionTypeReference(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSNewArrayInstanceExpressionTypeReferenceConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSNewArrayInstanceExpressionDimension(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSNewArrayInstanceExpressionDimensionConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSNewArrayInstanceExpressionSignatureConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSNewArrayInstanceExpressionSignature(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSNewArrayInstanceExpressionSetDimension(context: KNativePointer, instance: KNativePointer, dimension: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ETSNewArrayInstanceExpressionSetSignature(context: KNativePointer, instance: KNativePointer, signature: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ETSNewClassInstanceExpressionGetTypeRefConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSNewClassInstanceExpressionGetSignatureConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSNewClassInstanceExpressionSetSignature(context: KNativePointer, instance: KNativePointer, signature: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ETSNewClassInstanceExpressionAddToArgumentsFront(context: KNativePointer, instance: KNativePointer, expr: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ETSNewClassInstanceExpressionTypeIsAllowedForInstantiation(context: KNativePointer, type: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSNewMultiDimArrayInstanceExpressionTypeReference(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSNewMultiDimArrayInstanceExpressionTypeReferenceConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSNewMultiDimArrayInstanceExpressionSignature(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSNewMultiDimArrayInstanceExpressionSignatureConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSNewMultiDimArrayInstanceExpressionSetSignature(context: KNativePointer, instance: KNativePointer, signature: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CreateFunctionExpression(context: KNativePointer, func: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateFunctionExpression(context: KNativePointer, origin: KNativePointer, func: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateFunctionExpression1(context: KNativePointer, namedExpr: KNativePointer, func: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateFunctionExpression1(context: KNativePointer, origin: KNativePointer, namedExpr: KNativePointer, func: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _FunctionExpressionFunctionConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _FunctionExpressionFunction(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _FunctionExpressionIsAnonymousConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _FunctionExpressionId(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateImportExpression(context: KNativePointer, source: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateImportExpression(context: KNativePointer, origin: KNativePointer, source: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ImportExpressionSource(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ImportExpressionSourceConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _MaybeOptionalExpressionIsOptionalConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _MaybeOptionalExpressionClearOptional(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CreateMetaProperty(context: KNativePointer, kind: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateMetaProperty(context: KNativePointer, origin: KNativePointer, kind: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _MetaPropertyKindConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _NewExpressionCalleeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateOmittedExpression(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateOmittedExpression(context: KNativePointer, origin: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreatePrefixAssertionExpression(context: KNativePointer, expr: KNativePointer, type: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdatePrefixAssertionExpression(context: KNativePointer, origin: KNativePointer, expr: KNativePointer, type: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _PrefixAssertionExpressionExprConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _PrefixAssertionExpressionTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateProperty(context: KNativePointer, key: KNativePointer, value: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateProperty(context: KNativePointer, origin: KNativePointer, key: KNativePointer, value: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateProperty1(context: KNativePointer, kind: KInt, key: KNativePointer, value: KNativePointer, isMethod: KBoolean, isComputed: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateProperty1(context: KNativePointer, origin: KNativePointer, kind: KInt, key: KNativePointer, value: KNativePointer, isMethod: KBoolean, isComputed: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _PropertyKey(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _PropertyKeyConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _PropertyValueConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _PropertyValue(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _PropertyKindConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _PropertyIsMethodConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _PropertyIsShorthandConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _PropertyIsComputedConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _PropertyIsAccessorConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _PropertyIsAccessorKind(context: KNativePointer, kind: KInt): KBoolean {
        throw new Error("Not implemented");
    }

    _PropertyConvertibleToPatternProperty(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _PropertyValidateExpression(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateSuperExpression(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateSuperExpression(context: KNativePointer, origin: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSClassImplements(context: KNativePointer, expression: KNativePointer, typeParameters: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSClassImplements(context: KNativePointer, origin: KNativePointer, expression: KNativePointer, typeParameters: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSClassImplements1(context: KNativePointer, expression: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSClassImplements1(context: KNativePointer, origin: KNativePointer, expression: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSClassImplementsExpr(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSClassImplementsExprConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSClassImplementsTypeParametersConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSExternalModuleReference(context: KNativePointer, expr: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSExternalModuleReference(context: KNativePointer, origin: KNativePointer, expr: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSExternalModuleReferenceExprConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSInterfaceHeritage(context: KNativePointer, expr: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSInterfaceHeritage(context: KNativePointer, origin: KNativePointer, expr: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSInterfaceHeritageExpr(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSInterfaceHeritageExprConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSNonNullExpression(context: KNativePointer, expr: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSNonNullExpression(context: KNativePointer, origin: KNativePointer, expr: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSNonNullExpressionExprConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSNonNullExpressionExpr(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSNonNullExpressionSetExpr(context: KNativePointer, instance: KNativePointer, expr: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TSNonNullExpressionOriginalTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSNonNullExpressionSetOriginalType(context: KNativePointer, instance: KNativePointer, type: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CreateTSParameterProperty(context: KNativePointer, accessibility: KInt, parameter: KNativePointer, readonly: KBoolean, isStatic: KBoolean, isExport: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSParameterProperty(context: KNativePointer, origin: KNativePointer, accessibility: KInt, parameter: KNativePointer, readonly: KBoolean, isStatic: KBoolean, isExport: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSParameterPropertyAccessibilityConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _TSParameterPropertyReadonlyConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TSParameterPropertyIsStaticConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TSParameterPropertyIsExportConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TSParameterPropertyParameterConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSQualifiedName(context: KNativePointer, left: KNativePointer, right: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSQualifiedName(context: KNativePointer, origin: KNativePointer, left: KNativePointer, right: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSQualifiedNameLeftConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSQualifiedNameLeft(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSQualifiedNameRightConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSQualifiedNameRight(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSQualifiedNameNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSQualifiedNameResolveLeftMostQualifiedName(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSQualifiedNameResolveLeftMostQualifiedNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSTypeParameter(context: KNativePointer, name: KNativePointer, constraint: KNativePointer, defaultType: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSTypeParameter(context: KNativePointer, origin: KNativePointer, name: KNativePointer, constraint: KNativePointer, defaultType: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSTypeParameter1(context: KNativePointer, name: KNativePointer, constraint: KNativePointer, defaultType: KNativePointer, flags: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSTypeParameter1(context: KNativePointer, origin: KNativePointer, name: KNativePointer, constraint: KNativePointer, defaultType: KNativePointer, flags: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSTypeParameterNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSTypeParameterName(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSTypeParameterConstraint(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSTypeParameterConstraintConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSTypeParameterSetConstraint(context: KNativePointer, instance: KNativePointer, constraint: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TSTypeParameterDefaultTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSTypeParameterSetDefaultType(context: KNativePointer, instance: KNativePointer, defaultType: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TSTypeParameterDeclarationSetScope(context: KNativePointer, instance: KNativePointer, scope: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TSTypeParameterDeclarationAddParam(context: KNativePointer, instance: KNativePointer, param: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TSTypeParameterDeclarationRequiredParamsConst(context: KNativePointer, instance: KNativePointer): KUInt {
        throw new Error("Not implemented");
    }

    _CreateTaggedTemplateExpression(context: KNativePointer, tag: KNativePointer, quasi: KNativePointer, typeParams: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTaggedTemplateExpression(context: KNativePointer, origin: KNativePointer, tag: KNativePointer, quasi: KNativePointer, typeParams: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TaggedTemplateExpressionTagConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TaggedTemplateExpressionQuasiConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TaggedTemplateExpressionTypeParamsConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTemplateElement(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTemplateElement(context: KNativePointer, origin: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTemplateElement1(context: KNativePointer, raw: KString, cooked: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTemplateElement1(context: KNativePointer, origin: KNativePointer, raw: KString, cooked: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _TemplateElementRawConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TemplateElementCookedConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TemplateLiteralGetMultilineStringConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateThisExpression(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateThisExpression(context: KNativePointer, origin: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypeNodeGetType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTypeofExpression(context: KNativePointer, argument: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTypeofExpression(context: KNativePointer, origin: KNativePointer, argument: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypeofExpressionArgumentConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateUnaryExpression(context: KNativePointer, argument: KNativePointer, unaryOperator: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateUnaryExpression(context: KNativePointer, origin: KNativePointer, argument: KNativePointer, unaryOperator: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _UnaryExpressionOperatorTypeConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _UnaryExpressionArgument(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UnaryExpressionArgumentConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateUpdateExpression(context: KNativePointer, argument: KNativePointer, updateOperator: KInt, isPrefix: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateUpdateExpression(context: KNativePointer, origin: KNativePointer, argument: KNativePointer, updateOperator: KInt, isPrefix: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateExpressionOperatorTypeConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _UpdateExpressionArgument(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateExpressionArgumentConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateExpressionIsPrefixConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateYieldExpression(context: KNativePointer, argument: KNativePointer, isDelegate: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateYieldExpression(context: KNativePointer, origin: KNativePointer, argument: KNativePointer, isDelegate: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _YieldExpressionHasDelegateConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _YieldExpressionArgumentConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateCatchClause(context: KNativePointer, param: KNativePointer, body: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateCatchClause(context: KNativePointer, origin: KNativePointer, param: KNativePointer, body: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CatchClauseParam(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CatchClauseParamConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CatchClauseBody(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CatchClauseBodyConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CatchClauseSetScope(context: KNativePointer, instance: KNativePointer, scope: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CatchClauseIsDefaultCatchClauseConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CatchClauseTsTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CatchClauseTsType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CatchClauseSetTsType(context: KNativePointer, instance: KNativePointer, tsType: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassElementId(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassElementIdConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassElementKey(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassElementKeyConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassElementValue(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassElementSetValue(context: KNativePointer, instance: KNativePointer, value: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ClassElementValueConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassElementIsPrivateElementConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ClassElementIsComputedConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ClassElementAddDecorator(context: KNativePointer, instance: KNativePointer, decorator: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ClassElementToPrivateFieldKindConst(context: KNativePointer, instance: KNativePointer, isStatic: KBoolean): KInt {
        throw new Error("Not implemented");
    }

    _ClassElementTsTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassElementTsType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassElementSetTsType(context: KNativePointer, instance: KNativePointer, tsType: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSEnumDeclarationSetScope(context: KNativePointer, instance: KNativePointer, scope: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TSEnumDeclarationKeyConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSEnumDeclarationKey(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSEnumDeclarationInternalNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSEnumDeclarationSetInternalName(context: KNativePointer, instance: KNativePointer, internalName: KString) {
        throw new Error("Not implemented");
    }

    _TSEnumDeclarationBoxedClassConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSEnumDeclarationSetBoxedClass(context: KNativePointer, instance: KNativePointer, wrapperClass: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TSEnumDeclarationIsConstConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TSEnumDeclarationTsTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSEnumDeclarationTsType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSEnumDeclarationSetTsType(context: KNativePointer, instance: KNativePointer, tsType: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateVariableDeclarator(context: KNativePointer, flag: KInt, ident: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateVariableDeclarator(context: KNativePointer, origin: KNativePointer, flag: KInt, ident: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateVariableDeclarator1(context: KNativePointer, flag: KInt, ident: KNativePointer, init: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateVariableDeclarator1(context: KNativePointer, origin: KNativePointer, flag: KInt, ident: KNativePointer, init: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _VariableDeclaratorInit(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _VariableDeclaratorInitConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _VariableDeclaratorSetInit(context: KNativePointer, instance: KNativePointer, init: KNativePointer) {
        throw new Error("Not implemented");
    }

    _VariableDeclaratorId(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _VariableDeclaratorIdConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _VariableDeclaratorFlag(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _VariableDeclaratorTsTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _VariableDeclaratorTsType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _VariableDeclaratorSetTsType(context: KNativePointer, instance: KNativePointer, tsType: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AnnotatedExpressionTypeAnnotationConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _AnnotatedExpressionSetTsTypeAnnotation(context: KNativePointer, instance: KNativePointer, typeAnnotation: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CreateArrowFunctionExpression(context: KNativePointer, func: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateArrowFunctionExpression(context: KNativePointer, origin: KNativePointer, func: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ArrowFunctionExpressionFunctionConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ArrowFunctionExpressionFunction(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ArrowFunctionExpressionCreateTypeAnnotation(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ArrowFunctionExpressionCreateReturnNodeFromType(context: KNativePointer, instance: KNativePointer, returnType: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ArrowFunctionExpressionIsVarFromSubscopeConst(context: KNativePointer, instance: KNativePointer, _var_: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateETSParameterExpression(context: KNativePointer, identOrSpread: KNativePointer, initializer: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateETSParameterExpression(context: KNativePointer, origin: KNativePointer, identOrSpread: KNativePointer, initializer: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSParameterExpressionNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSParameterExpressionIdentConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSParameterExpressionIdent(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSParameterExpressionRestParameterConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSParameterExpressionRestParameter(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSParameterExpressionInitializerConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSParameterExpressionInitializer(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSParameterExpressionSetLexerSaved(context: KNativePointer, instance: KNativePointer, s: KString) {
        throw new Error("Not implemented");
    }

    _ETSParameterExpressionLexerSavedConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSParameterExpressionVariableConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSParameterExpressionSetVariable(context: KNativePointer, instance: KNativePointer, variable: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ETSParameterExpressionTypeAnnotationConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSParameterExpressionTypeAnnotation(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSParameterExpressionSetTsTypeAnnotation(context: KNativePointer, instance: KNativePointer, typeAnnotation: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ETSParameterExpressionIsDefaultConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSParameterExpressionIsRestParameterConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSParameterExpressionGetRequiredParamsConst(context: KNativePointer, instance: KNativePointer): KUInt {
        throw new Error("Not implemented");
    }

    _ETSParameterExpressionSetRequiredParams(context: KNativePointer, instance: KNativePointer, value: KUInt) {
        throw new Error("Not implemented");
    }

    _ETSParameterExpressionSetInitializer(context: KNativePointer, instance: KNativePointer, initExpr: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TSInterfaceDeclarationSetScope(context: KNativePointer, instance: KNativePointer, scope: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TSInterfaceDeclarationBody(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSInterfaceDeclarationBodyConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSInterfaceDeclarationId(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSInterfaceDeclarationIdConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSInterfaceDeclarationInternalNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSInterfaceDeclarationSetInternalName(context: KNativePointer, instance: KNativePointer, internalName: KString) {
        throw new Error("Not implemented");
    }

    _TSInterfaceDeclarationIsStaticConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TSInterfaceDeclarationIsFromExternalConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TSInterfaceDeclarationTypeParamsConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSInterfaceDeclarationTypeParams(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSInterfaceDeclarationGetAnonClass(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSInterfaceDeclarationGetAnonClassConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSInterfaceDeclarationSetAnonClass(context: KNativePointer, instance: KNativePointer, anonClass: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TSInterfaceDeclarationTsTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSInterfaceDeclarationTsType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSInterfaceDeclarationSetTsType(context: KNativePointer, instance: KNativePointer, tsType: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateClassStaticBlock(context: KNativePointer, value: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateClassStaticBlock(context: KNativePointer, origin: KNativePointer, value: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassStaticBlockFunction(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassStaticBlockFunctionConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassStaticBlockNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateMethodDefinition(context: KNativePointer, kind: KInt, key: KNativePointer, value: KNativePointer, modifiers: KInt, isComputed: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateMethodDefinition(context: KNativePointer, origin: KNativePointer, kind: KInt, key: KNativePointer, value: KNativePointer, modifiers: KInt, isComputed: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _MethodDefinitionKindConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _MethodDefinitionIsConstructorConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _MethodDefinitionIsExtensionMethodConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _MethodDefinitionBaseOverloadMethodConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _MethodDefinitionBaseOverloadMethod(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _MethodDefinitionAsyncPairMethodConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _MethodDefinitionAsyncPairMethod(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _MethodDefinitionClearOverloads(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _MethodDefinitionAddOverload(context: KNativePointer, instance: KNativePointer, overload: KNativePointer) {
        throw new Error("Not implemented");
    }

    _MethodDefinitionSetBaseOverloadMethod(context: KNativePointer, instance: KNativePointer, baseOverloadMethod: KNativePointer) {
        throw new Error("Not implemented");
    }

    _MethodDefinitionSetAsyncPairMethod(context: KNativePointer, instance: KNativePointer, method: KNativePointer) {
        throw new Error("Not implemented");
    }

    _MethodDefinitionHasOverload(context: KNativePointer, instance: KNativePointer, overload: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _MethodDefinitionFunction(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _MethodDefinitionFunctionConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateBigIntLiteral(context: KNativePointer, src: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateBigIntLiteral(context: KNativePointer, origin: KNativePointer, src: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _BigIntLiteralStrConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateBooleanLiteral(context: KNativePointer, value: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateBooleanLiteral(context: KNativePointer, origin: KNativePointer, value: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _BooleanLiteralValueConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateCharLiteral(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateCharLiteral(context: KNativePointer, origin: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateCharLiteral1(context: KNativePointer, character: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateCharLiteral1(context: KNativePointer, origin: KNativePointer, character: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _CharLiteralCharConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _CreateNullLiteral(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateNullLiteral(context: KNativePointer, origin: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _NumberLiteralStrConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SetNumberLiteralInt(instance: KNativePointer, new_value: KInt): KBoolean {
        throw new Error("Not implemented");
    }

    _SetNumberLiteralLong(instance: KNativePointer, new_value: KLong): KBoolean {
        throw new Error("Not implemented");
    }

    _SetNumberLiteralDouble(instance: KNativePointer, new_value: KFloat): KBoolean {
        throw new Error("Not implemented");
    }

    _SetNumberLiteralFloat(instance: KNativePointer, new_value: KFloat): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateNumberLiteral(context: KNativePointer, value: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateNumberLiteral1(context: KNativePointer, value: KLong): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateNumberLiteral2(context: KNativePointer, value: KFloat): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateNumberLiteral3(context: KNativePointer, value: KFloat): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateNumberLiteral(context: KNativePointer, original: KNativePointer, value: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateNumberLiteral1(context: KNativePointer, original: KNativePointer, value: KLong): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateNumberLiteral2(context: KNativePointer, original: KNativePointer, value: KFloat): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateNumberLiteral3(context: KNativePointer, original: KNativePointer, value: KFloat): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateRegExpLiteral(context: KNativePointer, pattern: KString, flags: KInt, flagsStr: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateRegExpLiteral(context: KNativePointer, origin: KNativePointer, pattern: KString, flags: KInt, flagsStr: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _RegExpLiteralPatternConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _RegExpLiteralFlagsConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _CreateStringLiteral(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateStringLiteral(context: KNativePointer, origin: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateStringLiteral1(context: KNativePointer, str: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateStringLiteral1(context: KNativePointer, origin: KNativePointer, str: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _StringLiteralStrConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateUndefinedLiteral(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateUndefinedLiteral(context: KNativePointer, origin: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CallExpressionCalleeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CallExpressionCallee(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CallExpressionSetCallee(context: KNativePointer, instance: KNativePointer, callee: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CallExpressionTypeParamsConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CallExpressionTypeParams(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CallExpressionHasTrailingCommaConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CallExpressionSignature(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CallExpressionSignatureConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CallExpressionSetSignature(context: KNativePointer, instance: KNativePointer, signature: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CallExpressionSetTypeParams(context: KNativePointer, instance: KNativePointer, typeParams: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CallExpressionUncheckedTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CallExpressionSetUncheckedType(context: KNativePointer, instance: KNativePointer, type: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CallExpressionSetTrailingBlock(context: KNativePointer, instance: KNativePointer, block: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CallExpressionIsExtensionAccessorCall(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CallExpressionTrailingBlockConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CallExpressionSetIsTrailingBlockInNewLine(context: KNativePointer, instance: KNativePointer, isNewLine: KBoolean) {
        throw new Error("Not implemented");
    }

    _CallExpressionIsTrailingBlockInNewLineConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateMemberExpression(context: KNativePointer, object: KNativePointer, property: KNativePointer, kind: KInt, computed: KBoolean, optional: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateMemberExpression(context: KNativePointer, origin: KNativePointer, object: KNativePointer, property: KNativePointer, kind: KInt, computed: KBoolean, optional: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _MemberExpressionObject(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _MemberExpressionObjectConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _MemberExpressionSetObject(context: KNativePointer, instance: KNativePointer, object: KNativePointer) {
        throw new Error("Not implemented");
    }

    _MemberExpressionSetProperty(context: KNativePointer, instance: KNativePointer, prop: KNativePointer) {
        throw new Error("Not implemented");
    }

    _MemberExpressionProperty(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _MemberExpressionPropertyConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _MemberExpressionPropVar(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _MemberExpressionPropVarConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _MemberExpressionIsComputedConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _MemberExpressionKindConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _MemberExpressionAddMemberKind(context: KNativePointer, instance: KNativePointer, kind: KInt) {
        throw new Error("Not implemented");
    }

    _MemberExpressionHasMemberKindConst(context: KNativePointer, instance: KNativePointer, kind: KInt): KBoolean {
        throw new Error("Not implemented");
    }

    _MemberExpressionRemoveMemberKind(context: KNativePointer, instance: KNativePointer, kind: KInt) {
        throw new Error("Not implemented");
    }

    _MemberExpressionObjTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _MemberExpressionExtensionAccessorReturnTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _MemberExpressionSetExtensionAccessorReturnType(context: KNativePointer, instance: KNativePointer, eaccReturnType: KNativePointer) {
        throw new Error("Not implemented");
    }

    _MemberExpressionSetPropVar(context: KNativePointer, instance: KNativePointer, propVar: KNativePointer) {
        throw new Error("Not implemented");
    }

    _MemberExpressionSetObjectType(context: KNativePointer, instance: KNativePointer, objType: KNativePointer) {
        throw new Error("Not implemented");
    }

    _MemberExpressionIsIgnoreBoxConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _MemberExpressionSetIgnoreBox(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _MemberExpressionUncheckedTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _MemberExpressionIsPrivateReferenceConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _MemberExpressionGetExtensionAccessorReturnType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSFunctionTypeIrSetScope(context: KNativePointer, instance: KNativePointer, scope: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ETSFunctionTypeIrTypeParamsConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSFunctionTypeIrTypeParams(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSFunctionTypeIrReturnTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSFunctionTypeIrReturnType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSFunctionTypeIrFunctionalInterface(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSFunctionTypeIrFunctionalInterfaceConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSFunctionTypeIrSetFunctionalInterface(context: KNativePointer, instance: KNativePointer, functionalInterface: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ETSFunctionTypeIrFlags(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _ETSFunctionTypeIrIsThrowingConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSFunctionTypeIrIsRethrowingConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSFunctionTypeIrIsExtensionFunctionConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateETSPrimitiveType(context: KNativePointer, type: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateETSPrimitiveType(context: KNativePointer, origin: KNativePointer, type: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSPrimitiveTypeGetPrimitiveTypeConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _CreateETSTuple(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateETSTuple(context: KNativePointer, origin: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSTupleHasSpreadTypeConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSTupleSetSpreadType(context: KNativePointer, instance: KNativePointer, newSpreadType: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CreateETSTypeReference(context: KNativePointer, part: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateETSTypeReference(context: KNativePointer, origin: KNativePointer, part: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSTypeReferencePart(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSTypeReferencePartConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSTypeReferenceBaseNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateETSTypeReferencePart(context: KNativePointer, name: KNativePointer, typeParams: KNativePointer, prev: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateETSTypeReferencePart(context: KNativePointer, origin: KNativePointer, name: KNativePointer, typeParams: KNativePointer, prev: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateETSTypeReferencePart1(context: KNativePointer, name: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateETSTypeReferencePart1(context: KNativePointer, origin: KNativePointer, name: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSTypeReferencePartPrevious(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSTypeReferencePartPreviousConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSTypeReferencePartName(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSTypeReferencePartTypeParams(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSTypeReferencePartNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateETSWildcardType(context: KNativePointer, typeReference: KNativePointer, flags: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateETSWildcardType(context: KNativePointer, origin: KNativePointer, typeReference: KNativePointer, flags: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSWildcardTypeTypeReference(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSWildcardTypeTypeReferenceConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateNamedType(context: KNativePointer, name: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateNamedType(context: KNativePointer, origin: KNativePointer, name: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _NamedTypeNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _NamedTypeTypeParamsConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _NamedTypeIsNullableConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _NamedTypeSetNullable(context: KNativePointer, instance: KNativePointer, nullable: KBoolean) {
        throw new Error("Not implemented");
    }

    _NamedTypeSetNext(context: KNativePointer, instance: KNativePointer, next: KNativePointer) {
        throw new Error("Not implemented");
    }

    _NamedTypeSetTypeParams(context: KNativePointer, instance: KNativePointer, typeParams: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CreateOpaqueTypeNode(context: KNativePointer, type: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateOpaqueTypeNode(context: KNativePointer, origin: KNativePointer, type: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateOpaqueTypeNode1(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateOpaqueTypeNode1(context: KNativePointer, origin: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSAnyKeyword(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSAnyKeyword(context: KNativePointer, origin: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSArrayType(context: KNativePointer, elementType: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSArrayType(context: KNativePointer, origin: KNativePointer, elementType: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSArrayTypeElementTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSBigintKeyword(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSBigintKeyword(context: KNativePointer, origin: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSBooleanKeyword(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSBooleanKeyword(context: KNativePointer, origin: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSConditionalType(context: KNativePointer, checkType: KNativePointer, extendsType: KNativePointer, trueType: KNativePointer, falseType: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSConditionalType(context: KNativePointer, origin: KNativePointer, checkType: KNativePointer, extendsType: KNativePointer, trueType: KNativePointer, falseType: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSConditionalTypeCheckTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSConditionalTypeExtendsTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSConditionalTypeTrueTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSConditionalTypeFalseTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSConstructorTypeSetScope(context: KNativePointer, instance: KNativePointer, scope: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TSConstructorTypeTypeParamsConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSConstructorTypeTypeParams(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSConstructorTypeReturnTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSConstructorTypeReturnType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSConstructorTypeAbstractConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TSFunctionTypeSetScope(context: KNativePointer, instance: KNativePointer, scope: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TSFunctionTypeTypeParamsConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSFunctionTypeTypeParams(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSFunctionTypeReturnTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSFunctionTypeReturnType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSFunctionTypeSetNullable(context: KNativePointer, instance: KNativePointer, nullable: KBoolean) {
        throw new Error("Not implemented");
    }

    _CreateTSImportType(context: KNativePointer, param: KNativePointer, typeParams: KNativePointer, qualifier: KNativePointer, isTypeof: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSImportType(context: KNativePointer, origin: KNativePointer, param: KNativePointer, typeParams: KNativePointer, qualifier: KNativePointer, isTypeof: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSImportTypeParamConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSImportTypeTypeParamsConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSImportTypeQualifierConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSImportTypeIsTypeofConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateTSIndexedAccessType(context: KNativePointer, objectType: KNativePointer, indexType: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSIndexedAccessType(context: KNativePointer, origin: KNativePointer, objectType: KNativePointer, indexType: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSIndexedAccessTypeObjectTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSIndexedAccessTypeIndexTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSInferType(context: KNativePointer, typeParam: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSInferType(context: KNativePointer, origin: KNativePointer, typeParam: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSInferTypeTypeParamConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSLiteralType(context: KNativePointer, literal: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSLiteralType(context: KNativePointer, origin: KNativePointer, literal: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSLiteralTypeLiteralConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSMappedType(context: KNativePointer, typeParameter: KNativePointer, typeAnnotation: KNativePointer, readonly: KInt, optional: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSMappedType(context: KNativePointer, origin: KNativePointer, typeParameter: KNativePointer, typeAnnotation: KNativePointer, readonly: KInt, optional: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSMappedTypeTypeParameter(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSMappedTypeTypeAnnotation(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSMappedTypeReadonly(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _TSMappedTypeOptional(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _CreateTSNamedTupleMember(context: KNativePointer, label: KNativePointer, elementType: KNativePointer, optional: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSNamedTupleMember(context: KNativePointer, origin: KNativePointer, label: KNativePointer, elementType: KNativePointer, optional: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSNamedTupleMemberLabelConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSNamedTupleMemberElementType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSNamedTupleMemberElementTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSNamedTupleMemberIsOptionalConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateTSNeverKeyword(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSNeverKeyword(context: KNativePointer, origin: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSNullKeyword(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSNullKeyword(context: KNativePointer, origin: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSNumberKeyword(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSNumberKeyword(context: KNativePointer, origin: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSObjectKeyword(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSObjectKeyword(context: KNativePointer, origin: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSParenthesizedType(context: KNativePointer, type: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSParenthesizedType(context: KNativePointer, origin: KNativePointer, type: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSParenthesizedTypeTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSStringKeyword(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSStringKeyword(context: KNativePointer, origin: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSThisType(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSThisType(context: KNativePointer, origin: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSTypeOperator(context: KNativePointer, type: KNativePointer, operatorType: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSTypeOperator(context: KNativePointer, origin: KNativePointer, type: KNativePointer, operatorType: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSTypeOperatorTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSTypeOperatorIsReadonlyConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TSTypeOperatorIsKeyofConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TSTypeOperatorIsUniqueConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateTSTypePredicate(context: KNativePointer, parameterName: KNativePointer, typeAnnotation: KNativePointer, asserts: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSTypePredicate(context: KNativePointer, origin: KNativePointer, parameterName: KNativePointer, typeAnnotation: KNativePointer, asserts: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSTypePredicateParameterNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSTypePredicateTypeAnnotationConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSTypePredicateAssertsConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateTSTypeQuery(context: KNativePointer, exprName: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSTypeQuery(context: KNativePointer, origin: KNativePointer, exprName: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSTypeQueryExprNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSTypeReference(context: KNativePointer, typeName: KNativePointer, typeParams: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSTypeReference(context: KNativePointer, origin: KNativePointer, typeName: KNativePointer, typeParams: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSTypeReferenceTypeParamsConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSTypeReferenceTypeNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSTypeReferenceBaseNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSUndefinedKeyword(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSUndefinedKeyword(context: KNativePointer, origin: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSUnknownKeyword(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSUnknownKeyword(context: KNativePointer, origin: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTSVoidKeyword(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSVoidKeyword(context: KNativePointer, origin: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ArrayExpressionIsDeclarationConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ArrayExpressionIsOptionalConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ArrayExpressionSetDeclaration(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ArrayExpressionSetOptional(context: KNativePointer, instance: KNativePointer, optional: KBoolean) {
        throw new Error("Not implemented");
    }

    _ArrayExpressionSetPreferredType(context: KNativePointer, instance: KNativePointer, preferredType: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ArrayExpressionGetPreferredType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ArrayExpressionGetPreferredTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ArrayExpressionConvertibleToArrayPattern(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ArrayExpressionValidateExpression(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ArrayExpressionHandleNestedArrayExpression(context: KNativePointer, instance: KNativePointer, currentElement: KNativePointer, isPreferredTuple: KBoolean, idx: KUInt): KBoolean {
        throw new Error("Not implemented");
    }

    _ArrayExpressionGetPrefferedTypeFromFuncParam(context: KNativePointer, instance: KNativePointer, param: KNativePointer, flags: KInt) {
        throw new Error("Not implemented");
    }

    _ArrayExpressionTypeAnnotationConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ArrayExpressionSetTsTypeAnnotation(context: KNativePointer, instance: KNativePointer, typeAnnotation: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CreateIdentifier(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateIdentifier(context: KNativePointer, origin: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateIdentifier1(context: KNativePointer, name: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateIdentifier1(context: KNativePointer, origin: KNativePointer, name: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateIdentifier2(context: KNativePointer, name: KString, typeAnnotation: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateIdentifier2(context: KNativePointer, origin: KNativePointer, name: KString, typeAnnotation: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _IdentifierNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _IdentifierName(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _IdentifierSetName(context: KNativePointer, instance: KNativePointer, newName: KString) {
        throw new Error("Not implemented");
    }

    _IdentifierIsErrorPlaceHolderConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IdentifierIsOptionalConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IdentifierSetOptional(context: KNativePointer, instance: KNativePointer, optional: KBoolean) {
        throw new Error("Not implemented");
    }

    _IdentifierIsTdzConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IdentifierSetTdz(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _IdentifierSetAccessor(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _IdentifierIsAccessorConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IdentifierSetMutator(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _IdentifierIsMutatorConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IdentifierIsReceiverConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IdentifierIsPrivateIdentConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IdentifierSetPrivate(context: KNativePointer, instance: KNativePointer, isPrivate: KBoolean) {
        throw new Error("Not implemented");
    }

    _IdentifierIsIgnoreBoxConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IdentifierSetIgnoreBox(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _IdentifierIsAnnotationDeclConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IdentifierSetAnnotationDecl(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _IdentifierIsAnnotationUsageConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _IdentifierSetAnnotationUsage(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _IdentifierCloneReference(context: KNativePointer, instance: KNativePointer, parent: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _IdentifierValidateExpression(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _IdentifierTypeAnnotationConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _IdentifierSetTsTypeAnnotation(context: KNativePointer, instance: KNativePointer, typeAnnotation: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ObjectExpressionIsDeclarationConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ObjectExpressionIsOptionalConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ObjectExpressionSetPreferredType(context: KNativePointer, instance: KNativePointer, preferredType: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ObjectExpressionPreferredTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ObjectExpressionValidateExpression(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ObjectExpressionConvertibleToObjectPattern(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ObjectExpressionSetDeclaration(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ObjectExpressionSetOptional(context: KNativePointer, instance: KNativePointer, optional: KBoolean) {
        throw new Error("Not implemented");
    }

    _ObjectExpressionTypeAnnotationConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ObjectExpressionSetTsTypeAnnotation(context: KNativePointer, instance: KNativePointer, typeAnnotation: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CreateSpreadElement(context: KNativePointer, nodeType: KInt, argument: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateSpreadElement(context: KNativePointer, origin: KNativePointer, nodeType: KInt, argument: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SpreadElementArgumentConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SpreadElementArgument(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SpreadElementIsOptionalConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _SpreadElementSetOptional(context: KNativePointer, instance: KNativePointer, optional: KBoolean) {
        throw new Error("Not implemented");
    }

    _SpreadElementValidateExpression(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SpreadElementConvertibleToRest(context: KNativePointer, instance: KNativePointer, isDeclaration: KBoolean, allowPattern: KBoolean): KBoolean {
        throw new Error("Not implemented");
    }

    _SpreadElementTypeAnnotationConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SpreadElementSetTsTypeAnnotation(context: KNativePointer, instance: KNativePointer, typeAnnotation: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CreateTSAsExpression(context: KNativePointer, expression: KNativePointer, typeAnnotation: KNativePointer, isConst: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSAsExpression(context: KNativePointer, origin: KNativePointer, expression: KNativePointer, typeAnnotation: KNativePointer, isConst: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSAsExpressionExprConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSAsExpressionExpr(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSAsExpressionSetExpr(context: KNativePointer, instance: KNativePointer, expr: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TSAsExpressionIsConstConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TSAsExpressionSetUncheckedCast(context: KNativePointer, instance: KNativePointer, isUncheckedCast: KBoolean) {
        throw new Error("Not implemented");
    }

    _TSAsExpressionTypeAnnotationConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSAsExpressionSetTsTypeAnnotation(context: KNativePointer, instance: KNativePointer, typeAnnotation: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CreateTSTypeAssertion(context: KNativePointer, typeAnnotation: KNativePointer, expression: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateTSTypeAssertion(context: KNativePointer, origin: KNativePointer, typeAnnotation: KNativePointer, expression: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSTypeAssertionGetExpressionConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSTypeAssertionTypeAnnotationConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TSTypeAssertionSetTsTypeAnnotation(context: KNativePointer, instance: KNativePointer, typeAnnotation: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CreateClassProperty(context: KNativePointer, key: KNativePointer, value: KNativePointer, typeAnnotation: KNativePointer, modifiers: KInt, isComputed: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _UpdateClassProperty(context: KNativePointer, origin: KNativePointer, key: KNativePointer, value: KNativePointer, typeAnnotation: KNativePointer, modifiers: KInt, isComputed: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassPropertyTypeAnnotationConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassPropertySetTypeAnnotation(context: KNativePointer, instance: KNativePointer, typeAnnotation: KNativePointer) {
        throw new Error("Not implemented");
    }

    _BoundContextFormRecordNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateCheckMessage(context: KNativePointer, cause: KString, node: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CheckMessageToStringConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateCheckerContext(context: KNativePointer, newStatus: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateCheckerContext1(context: KNativePointer, newStatus: KInt, containingClass: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateCheckerContext2(context: KNativePointer, newStatus: KInt, containingClass: KNativePointer, containingSignature: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CheckerContextStatusConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _CheckerContextContainingClassConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CheckerContextContainingSignatureConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CheckerContextStatus(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _CheckerContextSetContainingSignature(context: KNativePointer, instance: KNativePointer, containingSignature: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CheckerContextSetContainingClass(context: KNativePointer, instance: KNativePointer, containingClass: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CheckerContextContainingLambdaConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CheckerContextSetContainingLambda(context: KNativePointer, instance: KNativePointer, containingLambda: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CheckerContextClearSmartCasts(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CheckerContextRemoveSmartCast(context: KNativePointer, instance: KNativePointer, variable: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CheckerContextSetSmartCast(context: KNativePointer, instance: KNativePointer, variable: KNativePointer, smartType: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CheckerContextGetSmartCastConst(context: KNativePointer, instance: KNativePointer, variable: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CheckerContextIsInTestExpressionConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CheckerContextIsInLoopConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CheckerContextEnterPath(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CheckerContextExitPath(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CheckerContextCheckTestSmartCastCondition(context: KNativePointer, instance: KNativePointer, operatorType: KInt) {
        throw new Error("Not implemented");
    }

    _CheckerContextCheckIdentifierSmartCastCondition(context: KNativePointer, instance: KNativePointer, identifier: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CheckerContextCheckUnarySmartCastCondition(context: KNativePointer, instance: KNativePointer, unaryExpression: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CheckerContextCheckBinarySmartCastCondition(context: KNativePointer, instance: KNativePointer, binaryExpression: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CheckerContextOnBreakStatement(context: KNativePointer, instance: KNativePointer, breakStatement: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CheckerContextCombineBreakSmartCasts(context: KNativePointer, instance: KNativePointer, targetStatement: KNativePointer) {
        throw new Error("Not implemented");
    }

    _DeclTypeConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _DeclNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _DeclNode(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _DeclNodeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _DeclBindNode(context: KNativePointer, instance: KNativePointer, node: KNativePointer) {
        throw new Error("Not implemented");
    }

    _DeclIsLetOrConstDeclConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _DeclPossibleTDZConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateAnnotationDecl(context: KNativePointer, name: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateAnnotationDecl1(context: KNativePointer, name: KString, node: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateClassDecl(context: KNativePointer, name: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateClassDecl1(context: KNativePointer, name: KString, node: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateConstDecl(context: KNativePointer, name: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateConstDecl1(context: KNativePointer, name: KString, declNode: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateEnumDecl(context: KNativePointer, name: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateEnumLiteralDecl(context: KNativePointer, name: KString, isConst: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateEnumLiteralDecl1(context: KNativePointer, name: KString, declNode: KNativePointer, isConst: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _EnumLiteralDeclIsConstConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _EnumLiteralDeclBindScope(context: KNativePointer, instance: KNativePointer, scope: KNativePointer) {
        throw new Error("Not implemented");
    }

    _EnumLiteralDeclScope(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateExportDecl(context: KNativePointer, exportName: KString, localName: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateExportDecl1(context: KNativePointer, exportName: KString, localName: KString, node: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ExportDeclExportNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ExportDeclLocalNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateImportDecl(context: KNativePointer, importName: KString, localName: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateImportDecl1(context: KNativePointer, importName: KString, localName: KString, node: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ImportDeclImportNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ImportDeclLocalNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateLabelDecl(context: KNativePointer, name: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateLabelDecl1(context: KNativePointer, name: KString, declNode: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateLetDecl(context: KNativePointer, name: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateLetDecl1(context: KNativePointer, name: KString, declNode: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateMethodDecl(context: KNativePointer, name: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateNameSpaceDecl(context: KNativePointer, name: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateParameterDecl(context: KNativePointer, name: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreatePropertyDecl(context: KNativePointer, name: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateReadonlyDecl(context: KNativePointer, name: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateReadonlyDecl1(context: KNativePointer, name: KString, declNode: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTypeAliasDecl(context: KNativePointer, name: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTypeAliasDecl1(context: KNativePointer, name: KString, node: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTypeParameterDecl(context: KNativePointer, name: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateVarDecl(context: KNativePointer, name: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateFunctionDecl(context: KNativePointer, name: KString, node: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateInterfaceDecl(context: KNativePointer, name: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateInterfaceDecl1(context: KNativePointer, name: KString, declNode: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSBinderResolveReferenceForScope(context: KNativePointer, node: KNativePointer, scope: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ETSBinderResolveReferencesForScope(context: KNativePointer, parent: KNativePointer, scope: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ETSBinderResolveReferencesForScopeWithContext(context: KNativePointer, node: KNativePointer, scope: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ETSParserGetGlobalProgramAbsName(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSParserFormattingFileName(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSParserCreateExpression(context: KNativePointer, sourceCode: KString, flags: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSParserParseTopLevelAnnotation(context: KNativePointer, memberModifiers: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSParserGetNamespaceNestedRank(context: KNativePointer): KUInt {
        throw new Error("Not implemented");
    }

    _ETSParserIncrementNamespaceNestedRank(context: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ETSParserDecrementNamespaceNestedRank(context: KNativePointer) {
        throw new Error("Not implemented");
    }

    _FunctionSignatureTypeParams(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _FunctionSignatureTypeParamsConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _FunctionSignatureReturnType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _FunctionSignatureSetReturnType(context: KNativePointer, instance: KNativePointer, type: KNativePointer) {
        throw new Error("Not implemented");
    }

    _FunctionSignatureReturnTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _FunctionSignatureClone(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _FunctionSignatureHasReceiverConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateGlobalTypesHolder(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderAddETSEscompatLayer(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderAddEtsSpecificTypes(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderAddEtsSpecificBuiltinTypes(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderAddTSSpecificTypes(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderAddFunctionTypes(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalNumberType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalAnyType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalStringType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalBooleanType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalVoidType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalNullType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalUndefinedType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalUnknownType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalNeverType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalNonPrimitiveType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalBigintType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalFalseType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalTrueType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalNumberOrBigintType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalStringOrNumberType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalZeroType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalEmptyStringType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalZeroBigintType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalPrimitiveType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalEmptyTupleType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalEmptyObjectType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalResolvingReturnType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalErrorType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalByteType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalShortType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalIntType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalLongType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalFloatType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalDoubleType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalCharType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalETSBooleanType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalETSStringLiteralType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalETSVoidType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalETSObjectType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalETSNullType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalETSUndefinedType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalETSNeverType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalETSNullishType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalETSNullishObjectType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalWildcardType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalETSBooleanBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalByteBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalCharBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalComparableBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalConsoleBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalDoubleBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalExceptionBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalFloatBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalFloatingBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalIntegerBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalIntegralBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalLongBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalErrorBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalRuntimeBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalShortBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalStackTraceElementBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalStackTraceBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalArrayIndexOutOfBoundsErrorBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalArithmeticErrorBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalClassCastErrorBuiltinTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalETSStringBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalETSBigIntBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalETSBigIntLiteralType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalStringBuilderBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalTypeBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalTypesBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalPromiseBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalBoxBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalBooleanBoxBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalByteBoxBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalCharBoxBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalShortBoxBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalIntBoxBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalLongBoxBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalFloatBoxBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalDoubleBoxBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderVariadicFunctionTypeThreshold(context: KNativePointer, instance: KNativePointer): KUInt {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalFunctionBuiltinType(context: KNativePointer, instance: KNativePointer, nargs: KUInt, flags: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalArrayBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalAssertionErrorBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalDivideByZeroErrorBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalNullPointerErrorBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalUncaughtExceptionErrorBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalMapBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalRegExpBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalSetBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalJSRuntimeBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalJSValueBuiltinType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderGlobalTypeError(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalTypesHolderInitializeBuiltin(context: KNativePointer, instance: KNativePointer, name: KString, type: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ImportSourceSourceConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ImportSourceSource(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ImportSourceResolvedSourceConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ImportSourceResolvedSource(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ImportSourceHasDeclConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateRecordTable(context: KNativePointer, flags: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _RecordTableIsExternalConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _RecordTableSetClassDefinition(context: KNativePointer, instance: KNativePointer, classDefinition: KNativePointer) {
        throw new Error("Not implemented");
    }

    _RecordTableClassDefinition(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _RecordTableClassDefinitionConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _RecordTableSetInterfaceDeclaration(context: KNativePointer, instance: KNativePointer, interfaceDeclaration: KNativePointer) {
        throw new Error("Not implemented");
    }

    _RecordTableInterfaceDeclaration(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _RecordTableInterfaceDeclarationConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _RecordTableSetAnnotationDeclaration(context: KNativePointer, instance: KNativePointer, annotationDeclaration: KNativePointer) {
        throw new Error("Not implemented");
    }

    _RecordTableAnnotationDeclaration(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _RecordTableAnnotationDeclarationConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _RecordTableSetProgram(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _RecordTableRecordNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateResolveResult(context: KNativePointer, v: KNativePointer, kind: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _ResolveResultVariable(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ResolveResultKind(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _ScopeTypeConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _ScopeIsVariableScopeConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScopeIsFunctionVariableScopeConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScopeAsFunctionVariableScope(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ScopeAsFunctionVariableScopeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ScopeAsVariableScope(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ScopeAsVariableScopeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ScopeEnclosingVariableScope(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ScopeEnclosingVariableScopeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ScopeEnclosingClassScope(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ScopeEnclosingClassScopeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ScopeAddFlag(context: KNativePointer, instance: KNativePointer, flag: KInt) {
        throw new Error("Not implemented");
    }

    _ScopeClearFlag(context: KNativePointer, instance: KNativePointer, flag: KInt) {
        throw new Error("Not implemented");
    }

    _ScopeHasFlagConst(context: KNativePointer, instance: KNativePointer, flag: KInt): KBoolean {
        throw new Error("Not implemented");
    }

    _ScopeSetParent(context: KNativePointer, instance: KNativePointer, parent: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ScopeParent(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ScopeParentConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ScopeScopeStartConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ScopeScopeEndConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ScopeSetScopeStart(context: KNativePointer, instance: KNativePointer, ins: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ScopeSetScopeEnd(context: KNativePointer, instance: KNativePointer, ins: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ScopeNode(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ScopeNodeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ScopeBindNode(context: KNativePointer, instance: KNativePointer, node: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ScopeFindLocalConst(context: KNativePointer, instance: KNativePointer, name: KString, options: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _ScopeIsSuperscopeOfConst(context: KNativePointer, instance: KNativePointer, subscope: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScopeFind(context: KNativePointer, instance: KNativePointer, name: KString, options: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _ScopeFindDeclConst(context: KNativePointer, instance: KNativePointer, name: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _ScopeIsVariableScope(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScopeIsParamScope(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScopeIsCatchParamScope(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScopeIsFunctionParamScope(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScopeIsCatchScope(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScopeIsClassScope(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScopeIsAnnotationScope(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScopeIsAnnotationParamScope(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScopeIsLocalScope(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScopeIsLocalScopeWithTypeAlias(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScopeIsLoopScope(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScopeIsLoopDeclarationScope(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScopeIsFunctionScope(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScopeIsGlobalScope(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ScopeIsModuleScope(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateLocalScope(context: KNativePointer, parent: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateLocalScope1(context: KNativePointer, parent: KNativePointer, flags: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _VariableScopeNextSlot(context: KNativePointer, instance: KNativePointer): KUInt {
        throw new Error("Not implemented");
    }

    _VariableScopeLexicalSlotsConst(context: KNativePointer, instance: KNativePointer): KUInt {
        throw new Error("Not implemented");
    }

    _VariableScopeNeedLexEnvConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _VariableScopeEvalBindingsConst(context: KNativePointer, instance: KNativePointer): KUInt {
        throw new Error("Not implemented");
    }

    _VariableScopeCheckDirectEval(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CreateLocalScopeWithTypeAlias(context: KNativePointer, parent: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateLocalScopeWithTypeAlias1(context: KNativePointer, parent: KNativePointer, flags: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _LocalScopeWithTypeAliasTypeAliasScopeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _LocalScopeWithTypeAliasTypeAliasScope(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateAnnotationParamScope(context: KNativePointer, parent: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateCatchParamScope(context: KNativePointer, parent: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateFunctionParamScope(context: KNativePointer, parent: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _FunctionParamScopeGetFunctionScopeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _FunctionParamScopeBindFunctionScope(context: KNativePointer, instance: KNativePointer, funcScope: KNativePointer) {
        throw new Error("Not implemented");
    }

    _FunctionParamScopeNameVarConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _FunctionParamScopeBindName(context: KNativePointer, instance: KNativePointer, name: KString) {
        throw new Error("Not implemented");
    }

    _CreateLoopDeclarationScope(context: KNativePointer, parent: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _LoopDeclarationScopeInitScope(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _LoopDeclarationScopeConvertToVariableScope(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CreateLoopScope(context: KNativePointer, parent: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _LoopScopeDeclScope(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _LoopScopeBindDecls(context: KNativePointer, instance: KNativePointer, declScope: KNativePointer) {
        throw new Error("Not implemented");
    }

    _LoopScopeConvertToVariableScope(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CreateClassScope(context: KNativePointer, parent: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassScopeStaticDeclScope(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassScopeStaticDeclScopeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassScopeStaticFieldScope(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassScopeStaticFieldScopeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassScopeStaticMethodScope(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassScopeStaticMethodScopeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassScopeInstanceFieldScope(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassScopeInstanceFieldScopeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassScopeInstanceMethodScope(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassScopeInstanceMethodScopeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassScopeInstanceDeclScope(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassScopeInstanceDeclScopeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ClassScopeGetAndIncrementAnonymousClassIdxConst(context: KNativePointer, instance: KNativePointer): KUInt {
        throw new Error("Not implemented");
    }

    _ClassScopeSetBindingProps(context: KNativePointer, instance: KNativePointer, newDecl: KNativePointer, props: KNativePointer, isStatic: KBoolean) {
        throw new Error("Not implemented");
    }

    _CreateAnnotationScope(context: KNativePointer, parent: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateCatchScope(context: KNativePointer, parent: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateFunctionScope(context: KNativePointer, parent: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _FunctionScopeBindName(context: KNativePointer, instance: KNativePointer, name: KString) {
        throw new Error("Not implemented");
    }

    _FunctionScopeBindInternalName(context: KNativePointer, instance: KNativePointer, internalName: KString) {
        throw new Error("Not implemented");
    }

    _FunctionScopeNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _FunctionScopeInternalNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _FunctionScopeTypeAliasScopeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateGlobalScope(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _GlobalScopeIsForeignBindingConst(context: KNativePointer, instance: KNativePointer, name: KString): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateModuleScope(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ModuleScopeAddExportDecl(context: KNativePointer, instance: KNativePointer, exportDecl: KNativePointer, decl: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ModuleScopeExportAnalysis(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateSignature(context: KNativePointer, signatureInfo: KNativePointer, returnType: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateSignature1(context: KNativePointer, signatureInfo: KNativePointer, returnType: KNativePointer, internalName: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateSignature2(context: KNativePointer, signatureInfo: KNativePointer, returnType: KNativePointer, func: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SignatureGetSignatureInfoConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SignatureGetSignatureInfo(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SignatureReturnTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SignatureReturnType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SignatureMinArgCountConst(context: KNativePointer, instance: KNativePointer): KUInt {
        throw new Error("Not implemented");
    }

    _SignatureMinArgCount(context: KNativePointer, instance: KNativePointer, count: KUInt) {
        throw new Error("Not implemented");
    }

    _SignatureOptionalArgCountConst(context: KNativePointer, instance: KNativePointer): KUInt {
        throw new Error("Not implemented");
    }

    _SignatureSetReturnType(context: KNativePointer, instance: KNativePointer, type: KNativePointer) {
        throw new Error("Not implemented");
    }

    _SignatureSetOwner(context: KNativePointer, instance: KNativePointer, owner: KNativePointer) {
        throw new Error("Not implemented");
    }

    _SignatureSetOwnerVar(context: KNativePointer, instance: KNativePointer, owner: KNativePointer) {
        throw new Error("Not implemented");
    }

    _SignatureSetFunction(context: KNativePointer, instance: KNativePointer, _function_: KNativePointer) {
        throw new Error("Not implemented");
    }

    _SignatureFunction(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SignatureOwner(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SignatureOwnerConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SignatureOwnerVar(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SignatureFunctionConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SignatureRestVarConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SignatureProtectionFlagConst(context: KNativePointer, instance: KNativePointer): KUInt {
        throw new Error("Not implemented");
    }

    _SignatureFlagsConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _SignatureAddSignatureFlag(context: KNativePointer, instance: KNativePointer, flag: KInt) {
        throw new Error("Not implemented");
    }

    _SignatureRemoveSignatureFlag(context: KNativePointer, instance: KNativePointer, flag: KInt) {
        throw new Error("Not implemented");
    }

    _SignatureHasSignatureFlagConst(context: KNativePointer, instance: KNativePointer, flag: KInt): KBoolean {
        throw new Error("Not implemented");
    }

    _SignatureHasRestParameterConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _SignatureIsFinalConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _SignatureIsTypeAnnotationConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _SignatureThrowsConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _SignatureRethrowsConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _SignatureThrowingConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _SignatureInternalNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SignatureCopy(context: KNativePointer, instance: KNativePointer, relation: KNativePointer, globalTypes: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SignatureClone(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SignatureToStringConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SignatureCompatible(context: KNativePointer, instance: KNativePointer, relation: KNativePointer, other: KNativePointer) {
        throw new Error("Not implemented");
    }

    _SignatureAssignmentTarget(context: KNativePointer, instance: KNativePointer, relation: KNativePointer, source: KNativePointer) {
        throw new Error("Not implemented");
    }

    _SignatureBoxPrimitives(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateSrcDumper(context: KNativePointer, node: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SrcDumperAdd(context: KNativePointer, instance: KNativePointer, str: KString) {
        throw new Error("Not implemented");
    }

    _SrcDumperAdd1(context: KNativePointer, instance: KNativePointer, i: KInt) {
        throw new Error("Not implemented");
    }

    _SrcDumperAdd2(context: KNativePointer, instance: KNativePointer, l: KLong) {
        throw new Error("Not implemented");
    }

    _SrcDumperAdd3(context: KNativePointer, instance: KNativePointer, f: KFloat) {
        throw new Error("Not implemented");
    }

    _SrcDumperAdd4(context: KNativePointer, instance: KNativePointer, d: KFloat) {
        throw new Error("Not implemented");
    }

    _SrcDumperStrConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _SrcDumperIncrIndent(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _SrcDumperDecrIndent(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _SrcDumperEndl(context: KNativePointer, instance: KNativePointer, num: KUInt) {
        throw new Error("Not implemented");
    }

    _TypeIsETSStringTypeConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsETSBigIntTypeConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsETSArrowTypeConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsETSPrimitiveTypeConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsETSReferenceTypeConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsETSAsyncFuncReturnTypeConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsETSUnboxableObjectConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypePossiblyETSNullConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypePossiblyETSUndefinedConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypePossiblyETSNullishConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeDefinitelyETSNullishConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeDefinitelyNotETSNullishConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypePossiblyETSStringConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypePossiblyETSValueTypedConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypePossiblyETSValueTypedExceptNullishConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeAsETSStringType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypeAsETSStringTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypeAsETSBigIntTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypeIsETSDynamicTypeConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeAsETSDynamicType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypeAsETSDynamicTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypeAsETSAsyncFuncReturnType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypeAsETSAsyncFuncReturnTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypeIsETSDynamicFunctionTypeConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeAsETSDynamicFunctionType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypeAsETSDynamicFunctionTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypeIsConditionalExprTypeConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsConstantTypeConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIdConst(context: KNativePointer, instance: KNativePointer): KUInt {
        throw new Error("Not implemented");
    }

    _TypeSetVariable(context: KNativePointer, instance: KNativePointer, variable: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TypeVariable(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypeVariableConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypeToAssemblerTypeViewConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypeIsLambdaObjectConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeToStringConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypeToStringPreciseConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypeToStringAsSrcConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypeGetTypeFactsConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _TypeRankConst(context: KNativePointer, instance: KNativePointer): KUInt {
        throw new Error("Not implemented");
    }

    _TypeIdentical(context: KNativePointer, instance: KNativePointer, relation: KNativePointer, other: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TypeAssignmentTarget(context: KNativePointer, instance: KNativePointer, relation: KNativePointer, source: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TypeAssignmentSource(context: KNativePointer, instance: KNativePointer, relation: KNativePointer, target: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeCompare(context: KNativePointer, instance: KNativePointer, relation: KNativePointer, other: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TypeCast(context: KNativePointer, instance: KNativePointer, relation: KNativePointer, target: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TypeCastTarget(context: KNativePointer, instance: KNativePointer, relation: KNativePointer, source: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TypeIsSupertypeOf(context: KNativePointer, instance: KNativePointer, relation: KNativePointer, source: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TypeIsSubtypeOf(context: KNativePointer, instance: KNativePointer, relation: KNativePointer, target: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TypeAsSuper(context: KNativePointer, instance: KNativePointer, sourceVar: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypeGetPrecedence(context: KNativePointer, type: KNativePointer): KUInt {
        throw new Error("Not implemented");
    }

    _TypeInstantiate(context: KNativePointer, instance: KNativePointer, relation: KNativePointer, globalTypes: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypeClone(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypeIsArrayType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsAnyType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsBigintLiteralType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsNumberType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsStringType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsBooleanType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsVoidType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsNullType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsUndefinedType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsUnknownType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsNeverType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsUnionType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsObjectType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsBigintType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsBooleanLiteralType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsNumberLiteralType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsStringLiteralType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsEnumType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsEnumLiteralType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsTypeParameter(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsTypeReference(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsByteType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsShortType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsIntType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsLongType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsFloatType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsDoubleType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsCharType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsETSBooleanType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsETSVoidType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsETSNullType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsETSUndefinedType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsETSNeverType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsETSFunctionType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsETSObjectType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsETSArrayType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsETSUnionType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsNonPrimitiveType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsWildcardType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsETSTypeParameter(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsETSNonNullishType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsETSReadonlyType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsETSIntEnumType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsETSStringEnumType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsETSEnumType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsETSExtensionFuncHelperType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsETSTupleType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsETSPartialTypeParameter(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsTypeError(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeIsETSTypeAliasType(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateAnyType(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateArrayType(context: KNativePointer, elementType: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ArrayTypeElementType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ArrayTypeElementTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateBigintLiteralType(context: KNativePointer, value: KString, negative: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _BigintLiteralTypeValueConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _BigintLiteralTypeNegativeConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateBigintType(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateBooleanLiteralType(context: KNativePointer, value: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _BooleanLiteralTypeValueConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateBooleanType(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateByteType(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateCharType(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateDoubleType(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateETSArrayType(context: KNativePointer, elementType: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSArrayTypeElementType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSArrayTypeElementTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateETSBooleanType(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSEnumTypeGetDeclConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSEnumTypeBoxedTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSEnumTypeGetMemberVarConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSEnumTypeGetNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSEnumTypeLookupConstantConst(context: KNativePointer, instance: KNativePointer, expression: KNativePointer, prop: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSEnumTypeIsLiteralTypeConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSEnumTypeIsSameEnumTypeConst(context: KNativePointer, instance: KNativePointer, other: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSEnumTypeIsSameEnumLiteralTypeConst(context: KNativePointer, instance: KNativePointer, other: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSEnumTypeIsEnumInstanceExpressionConst(context: KNativePointer, instance: KNativePointer, expression: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSEnumTypeIsEnumLiteralExpressionConst(context: KNativePointer, instance: KNativePointer, expression: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSEnumTypeIsEnumTypeExpressionConst(context: KNativePointer, instance: KNativePointer, expression: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSFunctionTypeCheckerCallSignatureConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSFunctionTypeCheckerNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSFunctionTypeCheckerHasFunctionalInterfaceConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSFunctionTypeCheckerFunctionalInterfaceConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSFunctionTypeCheckerAddCallSignature(context: KNativePointer, instance: KNativePointer, signature: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ETSFunctionTypeCheckerFindSignatureConst(context: KNativePointer, instance: KNativePointer, func: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSFunctionTypeCheckerFindGetterConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSFunctionTypeCheckerFindSetterConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSFunctionTypeCheckerFirstAbstractSignatureConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSFunctionTypeCheckerCastFunctionParamsConst(context: KNativePointer, instance: KNativePointer, relation: KNativePointer, targetInvokeSig: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _CreateETSNonNullishType(context: KNativePointer, tparam: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSNonNullishTypeGetUnderlyingConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateETSObjectType(context: KNativePointer, name: KString, internalName: KString, declNode: KNativePointer, flags: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeAddConstructSignature(context: KNativePointer, instance: KNativePointer, signature: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeAddInterface(context: KNativePointer, instance: KNativePointer, _interface_: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeSetSuperType(context: KNativePointer, instance: KNativePointer, _super_: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeSetEnclosingType(context: KNativePointer, instance: KNativePointer, enclosingType: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeSetRelation(context: KNativePointer, instance: KNativePointer, relation: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeGetRelationConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeGetDeclNodeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeSuperTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeSuperType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeEnclosingTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeEnclosingType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeOutermostClass(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeSetBaseType(context: KNativePointer, instance: KNativePointer, baseType: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeGetBaseType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeGetBaseTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeGetConstOriginalBaseTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeGetOriginalBaseTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeIsGlobalETSObjectTypeConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeIsPropertyInherited(context: KNativePointer, instance: KNativePointer, _var_: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeIsPropertyOfAscendantConst(context: KNativePointer, instance: KNativePointer, _var_: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeIsSignatureInherited(context: KNativePointer, instance: KNativePointer, signature: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeIsDescendantOfConst(context: KNativePointer, instance: KNativePointer, ascendant: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeAssemblerNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeObjectFlagsConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeAddObjectFlag(context: KNativePointer, instance: KNativePointer, flag: KInt) {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeRemoveObjectFlag(context: KNativePointer, instance: KNativePointer, flag: KInt) {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeHasObjectFlagConst(context: KNativePointer, instance: KNativePointer, flag: KInt): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeBuiltInKindConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeUnboxableKindConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeGetUnboxedEnumTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeGetInstantiatedType(context: KNativePointer, instance: KNativePointer, hash: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeGetTypeArgumentScopeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeIsGenericConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeIsPartialConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeGetPropertyConst(context: KNativePointer, instance: KNativePointer, name: KString, flags: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeCopyProperty(context: KNativePointer, instance: KNativePointer, prop: KNativePointer, relation: KNativePointer, globalTypes: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeCreateSyntheticVarFromEverySignatureConst(context: KNativePointer, instance: KNativePointer, name: KString, flags: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeCheckIdenticalFlagsConst(context: KNativePointer, instance: KNativePointer, other: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeIsBoxedPrimitiveConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeCastNumericObject(context: KNativePointer, instance: KNativePointer, relation: KNativePointer, target: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeDefaultObjectTypeChecks(context: KNativePointer, instance: KNativePointer, relation: KNativePointer, source: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeNameToDescriptor(context: KNativePointer, name: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeAddReExports(context: KNativePointer, instance: KNativePointer, reExport: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeAddReExportAlias(context: KNativePointer, instance: KNativePointer, value: KString, key: KString) {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeGetReExportAliasValueConst(context: KNativePointer, instance: KNativePointer, key: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeIsReExportHaveAliasValueConst(context: KNativePointer, instance: KNativePointer, key: KString): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeIsSameBasedGenericConst(context: KNativePointer, instance: KNativePointer, relation: KNativePointer, other: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeGetPrecedence(context: KNativePointer, type: KNativePointer): KUInt {
        throw new Error("Not implemented");
    }

    _ETSObjectTypeIsPropertiesInstantiatedConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateETSTypeParameter(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateETSTypeParameter1(context: KNativePointer, defaultType: KNativePointer, constraintType: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSTypeParameterSetDeclNode(context: KNativePointer, instance: KNativePointer, decl: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ETSTypeParameterGetDeclNodeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSTypeParameterGetOriginalConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSTypeParameterNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSTypeParameterSetDefaultType(context: KNativePointer, instance: KNativePointer, type: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ETSTypeParameterGetDefaultTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSTypeParameterSetConstraintType(context: KNativePointer, instance: KNativePointer, type: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ETSTypeParameterGetConstraintTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSUnionTypeCheckerFindTypeIsCastableToThisConst(context: KNativePointer, instance: KNativePointer, node: KNativePointer, relation: KNativePointer, source: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSUnionTypeCheckerFindTypeIsCastableToSomeTypeConst(context: KNativePointer, instance: KNativePointer, node: KNativePointer, relation: KNativePointer, target: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSUnionTypeCheckerFindUnboxableTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSUnionTypeCheckerHasObjectTypeConst(context: KNativePointer, instance: KNativePointer, flag: KInt): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSUnionTypeCheckerHasTypeConst(context: KNativePointer, instance: KNativePointer, type: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSUnionTypeCheckerIsOverlapWith(context: KNativePointer, instance: KNativePointer, relation: KNativePointer, type: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSUnionTypeCheckerFindExactOrBoxedTypeConst(context: KNativePointer, instance: KNativePointer, type: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSUnionTypeCheckerGetAssemblerLUBConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSUnionTypeCheckerGetAssignableTypeConst(context: KNativePointer, instance: KNativePointer, sourceType: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateETSVoidType(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateEnumLiteralType(context: KNativePointer, name: KString, scope: KNativePointer, kind: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _EnumLiteralTypeScope(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _EnumLiteralTypeScopeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _EnumLiteralTypeKindConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _CreateEnumType(context: KNativePointer, enumLiteralVar: KNativePointer, enumVar: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _EnumTypeEnumLiteralVarConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _EnumTypeEnumVarConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateFloatType(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateIntType(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateLongType(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateNeverType(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateNonPrimitiveType(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateNullType(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateNumberLiteralType(context: KNativePointer, value: KFloat): KNativePointer {
        throw new Error("Not implemented");
    }

    _NumberLiteralTypeValueConst(context: KNativePointer, instance: KNativePointer): KFloat {
        throw new Error("Not implemented");
    }

    _CreateNumberType(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ObjectTypeKindConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _ObjectTypeStringIndexInfoConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ObjectTypeNumberIndexInfoConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ObjectTypeStringIndexInfo(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ObjectTypeNumberIndexInfo(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ObjectTypeDesc(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ObjectTypeDescConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ObjectTypeAddProperty(context: KNativePointer, instance: KNativePointer, prop: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ObjectTypeGetPropertyConst(context: KNativePointer, instance: KNativePointer, name: KString, searchInBase: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _ObjectTypeAddCallSignature(context: KNativePointer, instance: KNativePointer, signature: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ObjectTypeAddConstructSignature(context: KNativePointer, instance: KNativePointer, signature: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ObjectTypeAddObjectFlag(context: KNativePointer, instance: KNativePointer, flag: KInt) {
        throw new Error("Not implemented");
    }

    _ObjectTypeRemoveObjectFlag(context: KNativePointer, instance: KNativePointer, flag: KInt) {
        throw new Error("Not implemented");
    }

    _ObjectTypeHasObjectFlagConst(context: KNativePointer, instance: KNativePointer, flag: KInt): KBoolean {
        throw new Error("Not implemented");
    }

    _ObjectTypeFindPropertyAndCheckIdentical(context: KNativePointer, instance: KNativePointer, relation: KNativePointer, otherObj: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ObjectTypeIdenticalPropertiesHelper(context: KNativePointer, instance: KNativePointer, relation: KNativePointer, otherObj: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ObjectTypeCheckExcessProperties(context: KNativePointer, instance: KNativePointer, relation: KNativePointer, source: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ObjectTypeAssignProperties(context: KNativePointer, instance: KNativePointer, relation: KNativePointer, source: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ObjectTypeAssignSignatures(context: KNativePointer, instance: KNativePointer, relation: KNativePointer, source: KNativePointer, assignCallSignatures: KBoolean) {
        throw new Error("Not implemented");
    }

    _ObjectTypeAssignIndexInfo(context: KNativePointer, instance: KNativePointer, relation: KNativePointer, source: KNativePointer, assignNumberInfo: KBoolean) {
        throw new Error("Not implemented");
    }

    _CreateShortType(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateStringLiteralType(context: KNativePointer, value: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _StringLiteralTypeValueConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateStringType(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateTypeParameter(context: KNativePointer, constraint: KNativePointer, defaultType: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypeParameterConstraintTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypeParameterDefaultType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypeParameterDefaultTypeRef(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypeParameterSetDefaultType(context: KNativePointer, instance: KNativePointer, type: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TypeReferenceRef(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypeReferenceRefConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateUndefinedType(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UnionTypeAddConstituentType(context: KNativePointer, instance: KNativePointer, type: KNativePointer, relation: KNativePointer) {
        throw new Error("Not implemented");
    }

    _UnionTypeMergedObjectType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UnionTypeSetMergedObjectType(context: KNativePointer, instance: KNativePointer, type: KNativePointer) {
        throw new Error("Not implemented");
    }

    _UnionTypeHandleUnionType(context: KNativePointer, unionType: KNativePointer, globalTypesHolder: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _UnionTypeRemoveRedundantLiteralTypesFromUnion(context: KNativePointer, type: KNativePointer) {
        throw new Error("Not implemented");
    }

    _CreateUnknownType(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateVoidType(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateWildcardType(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateETSTupleType(context: KNativePointer, elementType: KNativePointer, spreadType: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSTupleTypeHasSpreadTypeConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSTupleTypeGetSpreadTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSTupleTypeSetSpreadType(context: KNativePointer, instance: KNativePointer, newSpreadType: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ETSTupleTypeGetTypeAtIndexConst(context: KNativePointer, instance: KNativePointer, index: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateETSAsyncFuncReturnType(context: KNativePointer, relation: KNativePointer, promiseType: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSAsyncFuncReturnTypeGetPromiseTypeArgConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSAsyncFuncReturnTypeGetPromiseTypeArg(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSAsyncFuncReturnTypePromiseTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSAsyncFuncReturnTypePromiseType(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateETSBigIntType(context: KNativePointer, _super_: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateETSBigIntType1(context: KNativePointer, _super_: KNativePointer, relation: KNativePointer, value: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSBigIntTypeGetValueConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSDynamicTypeGetPropertyDynamicConst(context: KNativePointer, instance: KNativePointer, name: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSDynamicTypeHasDeclConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _ETSDynamicTypeIsConvertible(context: KNativePointer, target: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateETSStringType(context: KNativePointer, _super_: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateETSStringType1(context: KNativePointer, _super_: KNativePointer, relation: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateETSStringType2(context: KNativePointer, _super_: KNativePointer, relation: KNativePointer, value: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSStringTypeGetValueConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ETSStringTypeIsConvertibleToConst(context: KNativePointer, instance: KNativePointer, to: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateTypeRelation(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypeRelationIsTrueConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationIsErrorConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationApplyNarrowingConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationApplyWideningConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationApplyBoxingConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationApplyUnboxingConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationApplyStringToCharConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationNoReturnTypeCheckConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationDirectReturnConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationInAssignmentContextConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationOnlyCheckWideningConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationOnlyCheckBoxingUnboxingConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationIgnoreTypeParametersConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationInCastingContextConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationUncheckedCastConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationNoThrowConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationNoThrowGenericTypeAliasConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationIsOverridingCheckConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationIsBridgeCheckConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationGetTypeRelationFlagsConst(context: KNativePointer, instance: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _TypeRelationGetNodeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _TypeRelationIncreaseTypeRecursionCount(context: KNativePointer, instance: KNativePointer, type: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TypeRelationIsAtTypeDepthLimit(context: KNativePointer, instance: KNativePointer, type: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationDecreaseTypeRecursionCount(context: KNativePointer, instance: KNativePointer, type: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TypeRelationIsIdenticalTo(context: KNativePointer, instance: KNativePointer, source: KNativePointer, target: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationIsIdenticalTo1(context: KNativePointer, instance: KNativePointer, source: KNativePointer, target: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationIsIdenticalTo2(context: KNativePointer, instance: KNativePointer, source: KNativePointer, target: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationIsCompatibleTo(context: KNativePointer, instance: KNativePointer, source: KNativePointer, target: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationIsAssignableTo(context: KNativePointer, instance: KNativePointer, source: KNativePointer, target: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationIsAssignableTo1(context: KNativePointer, instance: KNativePointer, source: KNativePointer, target: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationIsComparableTo(context: KNativePointer, instance: KNativePointer, source: KNativePointer, target: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationIsCastableTo(context: KNativePointer, instance: KNativePointer, source: KNativePointer, target: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationIsSupertypeOf(context: KNativePointer, instance: KNativePointer, _super_: KNativePointer, sub: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationIsLegalBoxedPrimitiveConversion(context: KNativePointer, instance: KNativePointer, target: KNativePointer, source: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationIsSupertypeOf1(context: KNativePointer, instance: KNativePointer, _super_: KNativePointer, sub: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationResult(context: KNativePointer, instance: KNativePointer, res: KBoolean): KBoolean {
        throw new Error("Not implemented");
    }

    _TypeRelationResult1(context: KNativePointer, instance: KNativePointer, res: KInt) {
        throw new Error("Not implemented");
    }

    _TypeRelationSetNode(context: KNativePointer, instance: KNativePointer, node: KNativePointer) {
        throw new Error("Not implemented");
    }

    _TypeRelationSetFlags(context: KNativePointer, instance: KNativePointer, flags: KInt) {
        throw new Error("Not implemented");
    }

    _TypeRelationRemoveFlags(context: KNativePointer, instance: KNativePointer, flags: KInt) {
        throw new Error("Not implemented");
    }

    _CreateValidationInfo(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ValidationInfoFailConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _VariableDeclarationConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _VariableDeclaration(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _VariableTsTypeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _VariableGetScopeConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _VariableSetTsType(context: KNativePointer, instance: KNativePointer, tsType: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _VariableSetScope(context: KNativePointer, instance: KNativePointer, scope: KNativePointer) {
        throw new Error("Not implemented");
    }

    _VariableLexicalBoundConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _VariableNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _VariableSetLexical(context: KNativePointer, instance: KNativePointer, scope: KNativePointer) {
        throw new Error("Not implemented");
    }

    _VariableIsLocalVariable(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _VariableIsGlobalVariable(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _VariableIsModuleVariable(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _VariableIsEnumVariable(instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _CreateEnumVariable(context: KNativePointer, decl: KNativePointer, backReference: KBoolean): KNativePointer {
        throw new Error("Not implemented");
    }

    _EnumVariableBackReferenceConst(context: KNativePointer, instance: KNativePointer): KBoolean {
        throw new Error("Not implemented");
    }

    _EnumVariableSetBackReference(context: KNativePointer, instance: KNativePointer) {
        throw new Error("Not implemented");
    }

    _EnumVariableResetDecl(context: KNativePointer, instance: KNativePointer, decl: KNativePointer) {
        throw new Error("Not implemented");
    }

    _LocalVariableBindLexEnvSlot(context: KNativePointer, instance: KNativePointer, slot: KUInt) {
        throw new Error("Not implemented");
    }

    _LocalVariableVregConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _LocalVariableVreg(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _LocalVariableLexIdxConst(context: KNativePointer, instance: KNativePointer): KUInt {
        throw new Error("Not implemented");
    }

    _LocalVariableCopyConst(context: KNativePointer, instance: KNativePointer, decl: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ModuleVariableModuleReg(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ModuleVariableModuleRegConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ModuleVariableExoticNameConst(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ModuleVariableExoticName(context: KNativePointer, instance: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    // to be genrated
    _CreateImportSource(context: KPtr, source: KPtr, resolvedSource: KPtr, hasDecl: KBoolean): KNativePointer {
        throw new Error("Not implemented")
    }

    _AstNodeChildren(context: KPtr, node: KPtr): KPtr {
        throw new Error("Not implemented")
    }

    _AstNodeUpdateChildren(context: KPtr, node: KPtr): void {
        throw new Error("Not implemented")
    }

    // NOT FOUND
    _AstNodeDumpModifiers(context: KPtr, node: KPtr): KPtr {
        throw new Error("Not implemented")
    }

    _BlockStatementStatements(context: KPtr, node: KPtr): KPtr {
        throw new Error("Not implemented")
    }

    _BlockStatementSetStatements(context: KPtr, node: KPtr, statements: KPtrArray, statementsLen: KInt): void {
        throw new Error("Not implemented")
    }

    _TSUnionTypeTypesConst(context: KPtr, node: KPtr): KPtr {
        throw new Error("Not implemented")
    }
    _CreateETSUnionTypeIr(context: KPtr, types: KPtrArray, typesLen: KInt): KPtr {
        throw new Error("Not implemented")
    }
    _CreateETSFunctionTypeIr(context: KPtr, signature: KPtr, funcFlags: KInt): KPtr {
        throw new Error("Not implemented")
    }
    _ImportDeclarationSpecifiersConst(context: KNativePointer, receiver: KNativePointer): KNativePointer {
        throw new Error("This methods was not overloaded by native module initialization")
    }
    _CreateETSImportDeclaration(context: KPtr, source: KPtr, specifiers: KPtrArray, specifiersLen: KInt, importKind: KInt): KNativePointer {
        throw new Error("Not implemented")
    }
    _ScriptFunctionParams(context: KPtr, node: KPtr): KPtr {
        throw new Error("Not implemented")
    }
    _CreateScriptFunction(context: KPtr, databody: KPtr, datasignature: KPtr, datafuncFlags: KInt, dataflags: KInt): KPtr {
        throw new Error("Not implemented")
    }
    _ScriptFunctionAnnotations(context: KPtr, node: KPtr, returnLen: KPtr): KPtr {
        throw new Error("Not implemented")
    }
    _ScriptFunctionSetAnnotations(context: KPtr, ast: KPtr, annotations: KPtrArray, annotationsLen: KInt): KPtr {
        throw new Error("Not implemented")
    }
    _AnnotationUsageIrPropertiesConst(context: KPtr, node: KPtr): KPtr {
        throw new Error("Not implemented")
    }
    _CreateAnnotationUsageIr(context: KPtr, ast: KPtr): KPtr {
        throw new Error("Not implemented")
    }
    _CreateBlockStatement(context: KPtr, statementList: KPtrArray, statementListLen: KInt): KPtr {
        throw new Error("Not implemented")
    }
    _CreateFunctionDeclaration(context: KPtr, func: KPtr, annotations: KPtrArray, annotationsLen: KInt, isAnon: KBoolean): KPtr {
        throw new Error("Not implemented")
    }
    _VariableDeclarationDeclaratorsConst(context: KPtr, node: KPtr): KPtr {
        throw new Error("Not implemented")
    }
    _CreateVariableDeclaration(context: KPtr, kind: KInt, declarators: KPtrArray, declaratorsLen: KInt): KPtr {
        throw new Error("Not implemented")
    }
    _UpdateAnnotationUsageIr(context: KNativePointer, original: KNativePointer, expr: KNativePointer): KNativePointer {
        throw new Error("This methods was not overloaded by native module initialization")
    }
    _CreateAnnotationUsageIr1(context: KNativePointer, expr: KNativePointer, properties: BigUint64Array, propertiesLen: KUInt): KNativePointer {
        throw new Error("This methods was not overloaded by native module initialization")
    }
    _UpdateAnnotationUsageIr1(context: KNativePointer, original: KNativePointer, expr: KNativePointer, properties: BigUint64Array, propertiesLen: KUInt): KNativePointer {
        throw new Error("This methods was not overloaded by native module initialization")
    }
    _AnnotationUsageIrProperties(context: KNativePointer, receiver: KNativePointer): KNativePointer {
        throw new Error("This methods was not overloaded by native module initialization")
    }
    _AnnotationUsageIrPropertiesPtrConst(context: KNativePointer, receiver: KNativePointer): KNativePointer {
        throw new Error("This methods was not overloaded by native module initialization")
    }
    _ClassDefinitionBody(context: KNativePointer, receiver: KNativePointer): KNativePointer {
        throw new Error("This methods was not overloaded by native module initialization")
    }
    _CreateClassDefinition1(context: KNativePointer, ident: KNativePointer, body: BigUint64Array, bodyLen: KUInt, modifiers: KInt, flags: KInt): KNativePointer {
        throw new Error("This methods was not overloaded by native module initialization")
    }
    _TSTypeParameterDeclarationParamsConst(context: KNativePointer, receiver: KNativePointer): KNativePointer {
        throw new Error("This methods was not overloaded by native module initialization")
    }
    _CreateTSTypeParameterDeclaration(context: KNativePointer, params: BigUint64Array, paramsLen: KUInt, requiredParams: KUInt): KNativePointer {
        throw new Error("This methods was not overloaded by native module initialization")
    }
    _CreateTSTypeParameterInstantiation(context: KNativePointer, params: BigUint64Array, paramsLen: KUInt): KNativePointer {
        throw new Error("This methods was not overloaded by native module initialization")
    }
    _CreateETSNullTypeIr(context: KNativePointer): KNativePointer {
        throw new Error("This methods was not overloaded by native module initialization")
    }
    _UpdateETSNullTypeIr(context: KNativePointer, original: KNativePointer): KNativePointer {
        throw new Error("This methods was not overloaded by native module initialization")
    }
    _ETSParameterExpressionAnnotations(context: KPtr, node: KPtr, returnLen: KPtr): KPtr {
        throw new Error("Not implemented")
    }
    _ETSParameterExpressionSetAnnotations(context: KNativePointer, receiver: KNativePointer, annotations: BigUint64Array, annotationsLen: KUInt): void {
        throw new Error("This methods was not overloaded by native module initialization")
    }
    _CreateTSInterfaceDeclaration(context: KNativePointer, _extends: BigUint64Array, extendsLen: KUInt, id: KNativePointer, typeParams: KNativePointer, body: KNativePointer, isStatic: KBoolean, isExternal: KBoolean): KNativePointer {
        throw new Error("This methods was not overloaded by native module initialization")
    }
    _CallExpressionArguments(context: KNativePointer, receiver: KNativePointer): KNativePointer {
        throw new Error("This methods was not overloaded by native module initialization")
    }
    _CreateCallExpression(context: KNativePointer, callee: KNativePointer, _arguments: BigUint64Array, argumentsLen: KUInt, typeParams: KNativePointer, optional_arg: KBoolean, trailingComma: KBoolean): KNativePointer {
        throw new Error("This methods was not overloaded by native module initialization")
    }
    _CreateTSUnionType(context: KNativePointer, types: BigUint64Array, typesLen: KUInt): KNativePointer {
        throw new Error("This methods was not overloaded by native module initialization")
    }
    _IdentifierIdentifierFlags(context: KPtr, node: KPtr): KInt {
        throw new Error("Not implemented")
    }
    _CreateFunctionSignature(context: KPtr, typeParams: KPtr, params: KPtrArray, paramsLen: KInt, returnTypeAnnotation: KPtr, hasReceiver: KBoolean): KPtr {
        throw new Error("Not implemented")
    }
    _CheckerStartChecker(context: KPtr): KBoolean {
        throw new Error("Not implemented")
    }
    _AnnotationAllowedAnnotations(context: KPtr, node: KPtr, returnLen: KPtr): KPtr {
        throw new Error("Not implemented")
    }
    _AstNodeUpdateAll(context: KPtr, node: KPtr): void {
        throw new Error("Not implemented")
    }
}
