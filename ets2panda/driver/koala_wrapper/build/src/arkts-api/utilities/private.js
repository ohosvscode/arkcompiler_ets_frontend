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
exports.nodeType = exports.updateNodeByNode = exports.updatePeerByNode = exports.scriptFunctionHasBody = exports.passNodeWithNewModifiers = exports.passStringArray = exports.passString = exports.unpackString = exports.unpackObject = exports.unpackNonNullableObject = exports.passNodeArray = exports.unpackNodeArray = exports.passNode = exports.unpackNode = exports.unpackNonNullableNode = exports.assertValidPeer = exports.allFlags = exports.arrayOfNullptr = void 0;
const global_1 = require("../static/global");
const utils_1 = require("../../utils");
const interop_1 = require("@koalaui/interop");
const nativePtrDecoder_1 = require("./nativePtrDecoder");
const Es2pandaEnums_1 = require("../../generated/Es2pandaEnums");
const class_by_peer_1 = require("../class-by-peer");
const Es2pandaEnums_2 = require("../../Es2pandaEnums");
exports.arrayOfNullptr = new BigUint64Array([interop_1.nullptr]);
exports.allFlags = Object.values(Es2pandaEnums_1.Es2pandaModifierFlags)
    .filter(utils_1.isNumber)
    .reduce((prev, next) => (prev | next), 0);
function assertValidPeer(peer, expectedKind) {
    if (peer === interop_1.nullptr) {
        (0, utils_1.throwError)(`invalid peer`);
    }
    const peerType = global_1.global.generatedEs2panda._AstNodeTypeConst(global_1.global.context, peer);
    if (peerType !== expectedKind) {
        (0, utils_1.throwError)(`expected: ${Es2pandaEnums_2.Es2pandaAstNodeType[expectedKind]}, got: ${Es2pandaEnums_2.Es2pandaAstNodeType[peerType]}`);
    }
}
exports.assertValidPeer = assertValidPeer;
function unpackNonNullableNode(peer) {
    if (peer === interop_1.nullptr) {
        (0, utils_1.throwError)('peer is NULLPTR (maybe you should use unpackNode)');
    }
    return (0, class_by_peer_1.classByPeer)(peer);
}
exports.unpackNonNullableNode = unpackNonNullableNode;
function unpackNode(peer) {
    if (peer === interop_1.nullptr) {
        return undefined;
    }
    return (0, class_by_peer_1.classByPeer)(peer);
}
exports.unpackNode = unpackNode;
function passNode(node) {
    var _a;
    return (_a = node === null || node === void 0 ? void 0 : node.peer) !== null && _a !== void 0 ? _a : interop_1.nullptr;
}
exports.passNode = passNode;
// meaning unpackNonNullableNodeArray
function unpackNodeArray(nodesPtr) {
    if (nodesPtr === interop_1.nullptr) {
        (0, utils_1.throwError)('nodesPtr is NULLPTR (maybe you should use unpackNodeArray)');
    }
    return (new nativePtrDecoder_1.NativePtrDecoder())
        .decode(nodesPtr)
        .map((peer) => unpackNonNullableNode(peer));
}
exports.unpackNodeArray = unpackNodeArray;
function passNodeArray(nodes) {
    var _a;
    return new BigUint64Array((_a = nodes === null || nodes === void 0 ? void 0 : nodes.map(node => BigInt(node.peer))) !== null && _a !== void 0 ? _a : []);
}
exports.passNodeArray = passNodeArray;
function unpackNonNullableObject(type, peer) {
    if (peer === interop_1.nullptr) {
        (0, utils_1.throwError)('peer is NULLPTR (maybe you should use unpackObject)');
    }
    return new type(peer);
}
exports.unpackNonNullableObject = unpackNonNullableObject;
function unpackObject(type, peer) {
    if (peer === interop_1.nullptr) {
        return undefined;
    }
    return new type(peer);
}
exports.unpackObject = unpackObject;
function unpackString(peer) {
    var _a;
    return (_a = (0, interop_1.withStringResult)(peer)) !== null && _a !== void 0 ? _a : (0, utils_1.throwError)(`failed to unpack (peer shouldn't be NULLPTR)`);
}
exports.unpackString = unpackString;
function passString(str) {
    if (str === undefined) {
        return "";
    }
    return (0, interop_1.withString)(str, (it) => it);
}
exports.passString = passString;
function passStringArray(strings) {
    return (0, interop_1.withStringArray)(strings, (it) => it);
}
exports.passStringArray = passStringArray;
function passNodeWithNewModifiers(node, modifiers) {
    return unpackNonNullableNode(node.peer).updateModifiers(modifiers);
}
exports.passNodeWithNewModifiers = passNodeWithNewModifiers;
function scriptFunctionHasBody(peer) {
    const flags = global_1.global.generatedEs2panda._ScriptFunctionFlagsConst(global_1.global.context, peer);
    return (flags & Es2pandaEnums_1.Es2pandaScriptFunctionFlags.SCRIPT_FUNCTION_FLAGS_EXTERNAL) === 0
        && (flags & Es2pandaEnums_1.Es2pandaScriptFunctionFlags.SCRIPT_FUNCTION_FLAGS_EXTERNAL_OVERLOAD) === 0;
}
exports.scriptFunctionHasBody = scriptFunctionHasBody;
// TODO: remove this
// TODO: update scopes and other data
function updatePeerByNode(peer, original) {
    if (peer === interop_1.nullptr) {
        (0, utils_1.throwError)('updatePeerByNode called on NULLPTR');
    }
    if (original === undefined) {
        return peer;
    }
    global_1.global.generatedEs2panda._AstNodeSetOriginalNode(global_1.global.context, peer, original.peer);
    global_1.global.generatedEs2panda._AstNodeSetParent(global_1.global.context, peer, global_1.global.generatedEs2panda._AstNodeParent(global_1.global.context, original.peer));
    global_1.global.es2panda._AstNodeUpdateChildren(global_1.global.context, peer);
    global_1.global.generatedEs2panda._AstNodeClearModifier(global_1.global.context, peer, exports.allFlags);
    global_1.global.generatedEs2panda._AstNodeAddModifier(global_1.global.context, peer, original.modifiers);
    global_1.global.es2panda._AstNodeUpdateChildren(global_1.global.context, peer);
    return peer;
}
exports.updatePeerByNode = updatePeerByNode;
// TODO: update scopes and other data
function updateNodeByNode(node, original) {
    if (original.peer === interop_1.nullptr) {
        (0, utils_1.throwError)('update called on NULLPTR');
    }
    global_1.global.generatedEs2panda._AstNodeSetOriginalNode(global_1.global.context, node.peer, original.peer);
    global_1.global.generatedEs2panda._AstNodeSetParent(global_1.global.context, node.peer, global_1.global.generatedEs2panda._AstNodeParent(global_1.global.context, original.peer));
    global_1.global.es2panda._AstNodeUpdateChildren(global_1.global.context, node.peer);
    global_1.global.generatedEs2panda._AstNodeClearModifier(global_1.global.context, node.peer, exports.allFlags);
    global_1.global.generatedEs2panda._AstNodeAddModifier(global_1.global.context, node.peer, original.modifiers);
    global_1.global.es2panda._AstNodeUpdateChildren(global_1.global.context, node.peer);
    return node;
}
exports.updateNodeByNode = updateNodeByNode;
function nodeType(node) {
    return global_1.global.generatedEs2panda._AstNodeTypeConst(global_1.global.context, passNode(node));
}
exports.nodeType = nodeType;
//# sourceMappingURL=private.js.map