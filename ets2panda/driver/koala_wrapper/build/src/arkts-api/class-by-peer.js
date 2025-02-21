"use strict";
/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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
exports.classByPeer = exports.nodeByType = void 0;
const utils_1 = require("../utils");
const global_1 = require("./static/global");
const interop_1 = require("@koalaui/interop");
const AstNode_1 = require("./peers/AstNode");
exports.nodeByType = new Map([]);
function classByPeer(peer) {
    var _a;
    if (peer === interop_1.nullptr) {
        (0, utils_1.throwError)('classByPeer: peer is NULLPTR');
    }
    const type = global_1.global.generatedEs2panda._AstNodeTypeConst(global_1.global.context, peer);
    const node = (_a = exports.nodeByType.get(type)) !== null && _a !== void 0 ? _a : AstNode_1.UnsupportedNode;
    return new node(peer);
}
exports.classByPeer = classByPeer;
//# sourceMappingURL=class-by-peer.js.map