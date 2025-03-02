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

import { global } from "../static/global"
import {
    AnnotationDeclaration,
    AnnotationUsageIr,
    ArrowFunctionExpression,
    BlockStatement,
    CallExpression,
    ClassDeclaration,
    ClassDefinition,
    ETSParameterExpression,
    EtsScript,
    ExpressionStatement,
    FunctionDeclaration,
    FunctionExpression,
    Identifier,
    MethodDefinition,
    ScriptFunction,
    StringLiteral,
    StructDeclaration,
    TSInterfaceDeclaration,
    VariableDeclaration,
    ClassProperty,
    MemberExpression,
    AstNode
} from "../../../generated/ets2panda"

export function isClassProperty(node: AstNode): node is ClassProperty {
    return global.es2panda._IsClassProperty(node.peer);
}

export function isAnnotationUsage(node: AstNode): node is AnnotationUsageIr {
    return global.es2panda._IsAnnotationUsage(node.peer);
}

export function isAnnotationDeclaration(node: AstNode): node is AnnotationDeclaration {
    return global.es2panda._IsAnnotationDeclaration(node.peer);
}

export function isTSInterfaceDeclaration(node: AstNode): node is TSInterfaceDeclaration {
    return global.es2panda._IsTSInterfaceDeclaration(node.peer);
}

export function isIdentifier(node: AstNode): node is Identifier {
    return node instanceof Identifier
}

export function isCallExpression(node: AstNode): node is CallExpression {
    return node instanceof CallExpression
}

export function isMemberExpression(node: AstNode): node is MemberExpression {
    return node instanceof MemberExpression
}

export function isFunctionDeclaration(node: AstNode): node is FunctionDeclaration {
    return node instanceof FunctionDeclaration
}

export function isMethodDefinition(node: AstNode): node is MethodDefinition {
    return node instanceof MethodDefinition
}

export function isEtsScript(node: AstNode): node is EtsScript {
    return node instanceof EtsScript
}

export function isExpressionStatement(node: AstNode): node is ExpressionStatement {
    return node instanceof ExpressionStatement
}

export function isArrowFunctionExpression(node: AstNode): node is ArrowFunctionExpression {
    return node instanceof ArrowFunctionExpression
}

export function isClassDeclaration(node: AstNode): node is ClassDeclaration {
    return node instanceof ClassDeclaration
}

export function isStructDeclaration(node: AstNode): node is StructDeclaration {
    return node instanceof StructDeclaration
}

export function isBlockStatement(node: AstNode): node is BlockStatement {
    return node instanceof BlockStatement
}

export function isFunctionExpression(node: AstNode): node is FunctionExpression {
    return node instanceof FunctionExpression
}

export function isEtsParameterExpression(node: AstNode): node is ETSParameterExpression {
    return node instanceof ETSParameterExpression
}

export function isVariableDeclaration(node: AstNode): node is VariableDeclaration {
    return node instanceof VariableDeclaration
}

export function isScriptFunction(node: AstNode): node is ScriptFunction {
    return node instanceof ScriptFunction
}

export function isStringLiteral(node: AstNode): node is StringLiteral {
    return node instanceof StringLiteral
}

export function isClassDefinition(node: AstNode): node is ClassDefinition {
    return node instanceof ClassDefinition
}
