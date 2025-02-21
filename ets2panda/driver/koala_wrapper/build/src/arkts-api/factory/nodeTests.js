"use strict";
Object.defineProperty(exports, "__esModule", { value: true });
exports.isClassProperty = exports.isClassDefinition = exports.isStringLiteral = exports.isScriptFunction = exports.isVariableDeclaration = exports.isEtsParameterExpression = exports.isFunctionExpression = exports.isBlockStatement = exports.isStructDeclaration = exports.isClassDeclaration = exports.isArrowFunctionExpression = exports.isExpressionStatement = exports.isEtsScript = exports.isMethodDefinition = exports.isFunctionDeclaration = exports.isMemberExpression = exports.isCallExpression = exports.isIdentifier = exports.isAnnotationDeclaration = exports.isETSImportDeclaration = void 0;
const global_1 = require("../static/global");
const types_1 = require("../types");
var generated_1 = require("../../generated");
Object.defineProperty(exports, "isETSImportDeclaration", { enumerable: true, get: function () { return generated_1.isETSImportDeclaration; } });
const MemberExpression_1 = require("../to-be-generated/MemberExpression");
function isAnnotationDeclaration(node) {
    return global_1.global.es2panda._IsAnnotationDeclaration(node.peer);
}
exports.isAnnotationDeclaration = isAnnotationDeclaration;
function isIdentifier(node) {
    return node instanceof types_1.Identifier;
}
exports.isIdentifier = isIdentifier;
function isCallExpression(node) {
    return node instanceof types_1.CallExpression;
}
exports.isCallExpression = isCallExpression;
function isMemberExpression(node) {
    return node instanceof MemberExpression_1.MemberExpression;
}
exports.isMemberExpression = isMemberExpression;
function isFunctionDeclaration(node) {
    return node instanceof types_1.FunctionDeclaration;
}
exports.isFunctionDeclaration = isFunctionDeclaration;
function isMethodDefinition(node) {
    return node instanceof types_1.MethodDefinition;
}
exports.isMethodDefinition = isMethodDefinition;
function isEtsScript(node) {
    return node instanceof types_1.EtsScript;
}
exports.isEtsScript = isEtsScript;
function isExpressionStatement(node) {
    return node instanceof types_1.ExpressionStatement;
}
exports.isExpressionStatement = isExpressionStatement;
function isArrowFunctionExpression(node) {
    return node instanceof types_1.ArrowFunctionExpression;
}
exports.isArrowFunctionExpression = isArrowFunctionExpression;
function isClassDeclaration(node) {
    return node instanceof types_1.ClassDeclaration;
}
exports.isClassDeclaration = isClassDeclaration;
function isStructDeclaration(node) {
    return node instanceof types_1.StructDeclaration;
}
exports.isStructDeclaration = isStructDeclaration;
function isBlockStatement(node) {
    return node instanceof types_1.BlockStatement;
}
exports.isBlockStatement = isBlockStatement;
function isFunctionExpression(node) {
    return node instanceof types_1.FunctionExpression;
}
exports.isFunctionExpression = isFunctionExpression;
function isEtsParameterExpression(node) {
    return node instanceof types_1.ETSParameterExpression;
}
exports.isEtsParameterExpression = isEtsParameterExpression;
function isVariableDeclaration(node) {
    return node instanceof types_1.VariableDeclaration;
}
exports.isVariableDeclaration = isVariableDeclaration;
function isScriptFunction(node) {
    return node instanceof types_1.ScriptFunction;
}
exports.isScriptFunction = isScriptFunction;
function isStringLiteral(node) {
    return node instanceof types_1.StringLiteral;
}
exports.isStringLiteral = isStringLiteral;
function isClassDefinition(node) {
    return node instanceof types_1.ClassDefinition;
}
exports.isClassDefinition = isClassDefinition;
function isClassProperty(node) {
    return node instanceof types_1.ClassProperty;
}
exports.isClassProperty = isClassProperty;
//# sourceMappingURL=nodeTests.js.map