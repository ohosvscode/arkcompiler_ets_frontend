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
exports.factory = void 0;
const private_1 = require("../utilities/private");
const types_1 = require("../types");
const MemberExpression_1 = require("../to-be-generated/MemberExpression");
const generated_1 = require("../../generated");
function compose(create, update = private_1.updateNodeByNode) {
    return (node, ...args) => update(create(...args), node);
}
exports.factory = {
    get createIdentifier() {
        return types_1.Identifier.create;
    },
    get updateIdentifier() {
        return compose(types_1.Identifier.create);
    },
    get createCallExpression() {
        return types_1.CallExpression.create;
    },
    get updateCallExpression() {
        return compose(types_1.CallExpression.create);
    },
    get createExpressionStatement() {
        return types_1.ExpressionStatement.create;
    },
    get updateExpressionStatement() {
        return compose(types_1.ExpressionStatement.create);
    },
    get createMemberExpression() {
        return MemberExpression_1.MemberExpression.create;
    },
    get updateMemberExpression() {
        return compose(MemberExpression_1.MemberExpression.create);
    },
    get createEtsScript() {
        return types_1.EtsScript.createFromSource;
    },
    get updateEtsScript() {
        return types_1.EtsScript.updateByStatements;
    },
    get createFunctionDeclaration() {
        return types_1.FunctionDeclaration.create;
    },
    get updateFunctionDeclaration() {
        return compose(types_1.FunctionDeclaration.create);
    },
    get createBlock() {
        return types_1.BlockStatement.create;
    },
    get updateBlock() {
        return compose(types_1.BlockStatement.create);
    },
    get createArrowFunction() {
        return types_1.ArrowFunctionExpression.create;
    },
    get updateArrowFunction() {
        return compose(types_1.ArrowFunctionExpression.create);
    },
    get createScriptFunction() {
        return types_1.ScriptFunction.create;
    },
    get updateScriptFunction() {
        return compose(types_1.ScriptFunction.create);
    },
    get createStringLiteral() {
        return types_1.StringLiteral.create;
    },
    get updateStringLiteral() {
        return compose(types_1.StringLiteral.create);
    },
    get createNumericLiteral() {
        return types_1.NumberLiteral.create;
    },
    get updateNumericLiteral() {
        return compose(types_1.NumberLiteral.create);
    },
    get createParameterDeclaration() {
        return types_1.ETSParameterExpression.create;
    },
    get updateParameterDeclaration() {
        return compose(types_1.ETSParameterExpression.create);
    },
    get createTypeParameter() {
        return types_1.TSTypeParameter.create;
    },
    get updateTypeParameter() {
        return compose(types_1.TSTypeParameter.create);
    },
    get createTypeParameterDeclaration() {
        return types_1.TSTypeParameterDeclaration.create;
    },
    get updateTypeParameterDeclaration() {
        return compose(types_1.TSTypeParameterDeclaration.create);
    },
    get createPrimitiveType() {
        return types_1.ETSPrimitiveType.create;
    },
    get updatePrimitiveType() {
        return compose(types_1.ETSPrimitiveType.create);
    },
    get createTypeReference() {
        return types_1.ETSTypeReference.create;
    },
    get updateTypeReference() {
        return compose(types_1.ETSTypeReference.create);
    },
    get createTypeReferenceFromId() {
        return types_1.ETSTypeReference.createFromId;
    },
    get updateTypeReferenceFromId() {
        return compose(types_1.ETSTypeReference.createFromId);
    },
    get createTypeReferencePart() {
        return types_1.ETSTypeReferencePart.create;
    },
    get updateTypeReferencePart() {
        return compose(types_1.ETSTypeReferencePart.create);
    },
    get createImportDeclaration() {
        return types_1.EtsImportDeclaration.create;
    },
    get updateImportDeclaration() {
        return compose(types_1.EtsImportDeclaration.create);
    },
    get createImportSpecifier() {
        return types_1.ImportSpecifier.create;
    },
    get updateImportSpecifier() {
        return compose(types_1.ImportSpecifier.create);
    },
    // create ImportSource: ImportSource.create,
    // update ImportSource: compose(ImportSource.create),
    get createVariableDeclaration() {
        return types_1.VariableDeclaration.create;
    },
    get updateVariableDeclaration() {
        return compose(types_1.VariableDeclaration.create);
    },
    get createVariableDeclarator() {
        return types_1.VariableDeclarator.create;
    },
    get updateVariableDeclarator() {
        return compose(types_1.VariableDeclarator.create);
    },
    get createUnionType() {
        return types_1.ETSUnionType.create;
    },
    get updateUnionType() {
        return compose(types_1.ETSUnionType.create);
    },
    get createReturnStatement() {
        return types_1.ReturnStatement.create;
    },
    get updateReturnStatement() {
        return compose(types_1.ReturnStatement.create);
    },
    get createIfStatement() {
        return types_1.IfStatement.create;
    },
    get updateIfStatement() {
        return compose(types_1.IfStatement.create);
    },
    get createBinaryExpression() {
        return types_1.BinaryExpression.create;
    },
    get updateBinaryExpression() {
        return compose(types_1.BinaryExpression.create);
    },
    get createClassDeclaration() {
        return types_1.ClassDeclaration.create;
    },
    get updateClassDeclaration() {
        return compose(types_1.ClassDeclaration.create);
    },
    get createStructDeclaration() {
        return types_1.StructDeclaration.create;
    },
    get updateStructDeclaration() {
        return compose(types_1.StructDeclaration.create);
    },
    get createClassDefinition() {
        return types_1.ClassDefinition.create;
    },
    get updateClassDefinition() {
        return compose(types_1.ClassDefinition.create);
    },
    get createClassProperty() {
        return types_1.ClassProperty.create;
    },
    get updateClassProperty() {
        return compose(types_1.ClassProperty.create);
    },
    get createFunctionType() {
        return types_1.ETSFunctionType.create;
    },
    get updateFunctionType() {
        return compose(types_1.ETSFunctionType.create);
    },
    get createFunctionExpression() {
        return types_1.FunctionExpression.create;
    },
    get updateFunctionExpression() {
        return compose(types_1.FunctionExpression.create);
    },
    get createMethodDefinition() {
        return types_1.MethodDefinition.create;
    },
    get updateMethodDefinition() {
        return compose(types_1.MethodDefinition.create);
    },
    get createSuperExpression() {
        return types_1.SuperExpression.create;
    },
    get updateSuperExpression() {
        return compose(types_1.SuperExpression.create);
    },
    get createTSTypeParameterInstantiation() {
        return types_1.TSTypeParameterInstantiation.create;
    },
    get updateTSTypeParameterInstantiation() {
        return compose(types_1.TSTypeParameterInstantiation.create);
    },
    get createInterfaceDeclaration() {
        return generated_1.TSInterfaceDeclaration.createTSInterfaceDeclaration;
    },
    get updateInterfaceDeclaration() {
        return compose(generated_1.TSInterfaceDeclaration.createTSInterfaceDeclaration);
    },
    get createInterfaceBody() {
        return generated_1.TSInterfaceBody.createTSInterfaceBody;
    },
    get updateInterfaceBody() {
        return compose(generated_1.TSInterfaceBody.createTSInterfaceBody);
    },
    get createUndefinedLiteral() {
        return types_1.UndefinedLiteral.create;
    },
    get updateUndefinedLiteral() {
        return compose(types_1.UndefinedLiteral.create);
    },
    get createAnnotationUsage() {
        return generated_1.AnnotationUsage.createAnnotationUsage;
    },
    get updateAnnotationUsageIr() {
        return compose(types_1.UndefinedLiteral.create);
    },
};
//# sourceMappingURL=nodeFactory.js.map