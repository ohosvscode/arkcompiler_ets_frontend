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
exports.proceedToState = proceedToState;
exports.startChecker = startChecker;
exports.recheckSubtree = recheckSubtree;
exports.rebindSubtree = rebindSubtree;
exports.getDecl = getDecl;
exports.getAnnotations = getAnnotations;
exports.getOriginalNode = getOriginalNode;
exports.getFileName = getFileName;
exports.destroyConfig = destroyConfig;
exports.setAllParents = setAllParents;
const global_1 = require("../static/global");
const utils_1 = require("../../utils");
const interop_1 = require("@koalaui/interop");
const private_1 = require("./private");
const nodeTests_1 = require("../factory/nodeTests");
const Es2pandaEnums_1 = require("../../generated/Es2pandaEnums");
function proceedToState(state) {
    if (state <= global_1.global.es2panda._ContextState(global_1.global.context)) {
        return;
    }
    try {
        global_1.global.es2panda._ProceedToState(global_1.global.context, state);
        if (global_1.global.es2panda._ContextState(global_1.global.context) === Es2pandaEnums_1.Es2pandaContextState.ES2PANDA_STATE_ERROR) {
            const errorMessage = (0, interop_1.withStringResult)(global_1.global.es2panda._ContextErrorMessage(global_1.global.context));
            if (errorMessage === undefined) {
                (0, utils_1.throwError)(`COULDN'T GET ContextErrorMessage`);
            }
            (0, utils_1.throwError)("FAILED PROCEED TO: " + Es2pandaEnums_1.Es2pandaContextState[state] + "\n" + errorMessage);
        }
    }
    catch (e) {
        global_1.global.es2panda._DestroyContext(global_1.global.context);
        throw e;
    }
}
function startChecker() {
    return global_1.global.es2panda._CheckerStartChecker(global_1.global.context);
}
function recheckSubtree(node) {
    global_1.global.es2panda._AstNodeRecheck(global_1.global.context, node.peer);
}
function rebindSubtree(node) {
    global_1.global.es2panda._AstNodeRebind(global_1.global.context, node.peer);
}
function getDecl(node) {
    const decl = global_1.global.es2panda._DeclarationFromIdentifier(global_1.global.context, (0, private_1.passNode)(node));
    if (decl === interop_1.nullptr) {
        return undefined;
    }
    return (0, private_1.unpackNonNullableNode)(decl);
}
function getAnnotations(node) {
    if (!(0, nodeTests_1.isFunctionDeclaration)(node) && !(0, nodeTests_1.isScriptFunction)(node) && !(0, nodeTests_1.isClassDefinition)(node)) {
        (0, utils_1.throwError)('for now annotations allowed only for: functionDeclaration, scriptFunction, classDefinition');
    }
    return (0, private_1.unpackNodeArray)(global_1.global.es2panda._AnnotationAllowedAnnotations(global_1.global.context, node.peer, interop_1.nullptr));
}
function getOriginalNode(node) {
    if (node === undefined) {
        // TODO: fix this
        (0, utils_1.throwError)('there is no arkts pair of ts node (unable to getOriginalNode)');
    }
    if (node.originalPeer === interop_1.nullptr) {
        return node;
    }
    return (0, private_1.unpackNonNullableNode)(node.originalPeer);
}
function getFileName() {
    return global_1.global.filePath;
}
function destroyConfig(config) {
    global_1.global.es2panda._DestroyConfig(config);
    global_1.global.resetConfig();
}
function setAllParents(ast) {
    global_1.global.es2panda._AstNodeUpdateAll(global_1.global.context, ast.peer);
}
