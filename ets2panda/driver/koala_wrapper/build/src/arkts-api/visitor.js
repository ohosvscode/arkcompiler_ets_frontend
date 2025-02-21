"use strict";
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
Object.defineProperty(exports, "__esModule", { value: true });
exports.visitEachChild = exports.GlobalInfo = exports.StructInfo = void 0;
const nodeFactory_1 = require("./factory/nodeFactory");
const types_1 = require("./types");
const Es2pandaEnums_1 = require("../generated/Es2pandaEnums");
const MemberExpression_1 = require("./to-be-generated/MemberExpression");
const generated_1 = require("../generated");
class StructInfo {
    constructor() {
        this.stateVariables = new Set();
    }
}
exports.StructInfo = StructInfo;
class GlobalInfo {
    constructor() {
        this._structCollection = new Set();
        this._structMap = new Map();
    }
    static getInfoInstance() {
        if (!this.instance) {
            this.instance = new GlobalInfo();
        }
        return this.instance;
    }
    add(str) {
        this._structCollection.add(str);
    }
    getStructCollection() {
        return this._structCollection;
    }
    getStructInfo(structName) {
        const structInfo = this._structMap.get(structName);
        if (!structInfo) {
            return new StructInfo();
        }
        return structInfo;
    }
    setStructInfo(structName, info) {
        this._structMap.set(structName, info);
    }
}
exports.GlobalInfo = GlobalInfo;
// TODO: rethink (remove as)
function nodeVisitor(node, visitor) {
    if (node === undefined) {
        return node;
    }
    return visitor(node);
}
// TODO: rethink (remove as)
function nodesVisitor(nodes, visitor) {
    if (nodes === undefined) {
        return nodes;
    }
    return nodes.map(node => visitor(node));
}
function visitEachChild(node, visitor) {
    if (node instanceof types_1.EtsScript) {
        return nodeFactory_1.factory.updateEtsScript(node, nodesVisitor(node.statements, visitor));
    }
    if (node instanceof types_1.CallExpression) {
        return nodeFactory_1.factory.updateCallExpression(node, nodeVisitor(node.expression, visitor), nodesVisitor(node.typeArguments, visitor), nodesVisitor(node.arguments, visitor), nodeVisitor(node.trailingBlock, visitor));
    }
    if (node instanceof types_1.FunctionDeclaration) {
        return nodeFactory_1.factory.updateFunctionDeclaration(node, nodeVisitor(node.scriptFunction, visitor), node.isAnon);
    }
    if (node instanceof types_1.BlockStatement) {
        return nodeFactory_1.factory.updateBlock(node, nodesVisitor(node.statements, visitor));
    }
    if (node instanceof types_1.ExpressionStatement) {
        return nodeFactory_1.factory.updateExpressionStatement(node, nodeVisitor(node.expression, visitor));
    }
    if (node instanceof types_1.ClassDeclaration) {
        return nodeFactory_1.factory.updateClassDeclaration(node, nodeVisitor(node.definition, visitor));
    }
    if (node instanceof types_1.StructDeclaration) {
        return nodeFactory_1.factory.updateStructDeclaration(node, nodeVisitor(node.definition, visitor));
    }
    if (node instanceof types_1.ClassDefinition) {
        // TODO: fix
        return nodeFactory_1.factory.updateClassDefinition(node, nodeVisitor(node.name, visitor), nodesVisitor(node.members, visitor), 
        // passModifiers(modifiers) | es2panda_ModifierFlags.MODIFIER_FLAGS_PUBLIC | es2panda_ModifierFlags.MODIFIER_FLAGS_STATIC,
        node.modifiers, 
        // TODO: pass through modifiers
        // Passing NONE causes failure when proceeding to CHECKED.
        Es2pandaEnums_1.Es2pandaClassDefinitionModifiers.CLASS_DEFINITION_MODIFIERS_CLASS_DECL, nodeVisitor(node.typeParamsDecl, visitor), nodeVisitor(node.superClass, visitor));
    }
    if (node instanceof types_1.MethodDefinition) {
        // TODO: fix
        return nodeFactory_1.factory.updateMethodDefinition(node, node.kind, node.name, nodeFactory_1.factory.createFunctionExpression(
        // TODO: maybe fix
        nodeFactory_1.factory.updateScriptFunction(node.scriptFunction, nodeVisitor(node.scriptFunction.body, visitor), 0, node.modifiers | Es2pandaEnums_1.Es2pandaModifierFlags.MODIFIER_FLAGS_PUBLIC || Es2pandaEnums_1.Es2pandaModifierFlags.MODIFIER_FLAGS_STATIC, false, node.name, node.scriptFunction.parameters, node.scriptFunction.typeParamsDecl, node.scriptFunction.returnTypeAnnotation)), node.modifiers, false);
    }
    if (node instanceof types_1.ScriptFunction) {
        return nodeFactory_1.factory.updateScriptFunction(node, nodeVisitor(node.body, visitor), node.scriptFunctionFlags, Es2pandaEnums_1.Es2pandaModifierFlags.MODIFIER_FLAGS_NONE, false, nodeVisitor(node.ident, visitor), nodesVisitor(node.parameters, visitor), nodeVisitor(node.typeParamsDecl, visitor), nodeVisitor(node.returnTypeAnnotation, visitor));
    }
    if (node instanceof types_1.EtsImportDeclaration) {
        return nodeFactory_1.factory.updateImportDeclaration(node, nodeVisitor(node.importSource, visitor), nodesVisitor(node.importSpecifiers, visitor), node.importKind, node.hasDecl);
    }
    if (node instanceof MemberExpression_1.MemberExpression) {
        return nodeFactory_1.factory.updateMemberExpression(node, nodeVisitor(node.object, visitor), nodeVisitor(node.property, visitor), node.kind, node.computed, node.optional);
    }
    if (node instanceof generated_1.TSInterfaceDeclaration) {
        return nodeFactory_1.factory.updateInterfaceDeclaration(node, nodesVisitor(node.extends, visitor), node.extends.length, nodeVisitor(node.id, visitor), nodeVisitor(node.typeParams, visitor), nodeVisitor(node.body, visitor), node.isStaticConst, 
        // TODO: how do I get it?
        true);
    }
    if (node instanceof generated_1.TSInterfaceBody) {
        return nodeFactory_1.factory.updateInterfaceBody(node, nodesVisitor(node.body, visitor), node.body.length);
    }
    if (node instanceof types_1.IfStatement) {
        return nodeFactory_1.factory.updateIfStatement(node, nodeVisitor(node.test, visitor), nodeVisitor(node.consequent, visitor), nodeVisitor(node.alternate, visitor));
    }
    // TODO
    return node;
}
exports.visitEachChild = visitEachChild;
//# sourceMappingURL=visitor.js.map