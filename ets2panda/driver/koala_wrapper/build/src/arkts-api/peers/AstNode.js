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
exports.UnsupportedNode = exports.AstNode = void 0;
const interop_1 = require("@koalaui/interop");
const global_1 = require("../static/global");
const private_1 = require("../utilities/private");
const utils_1 = require("../../utils");
const Es2pandaEnums_1 = require("../../generated/Es2pandaEnums");
const ArktsObject_1 = require("./ArktsObject");
const Es2pandaEnums_2 = require("../../Es2pandaEnums");
class AstNode extends ArktsObject_1.ArktsObject {
    constructor(peer) {
        if ((0, interop_1.isNullPtr)(peer)) {
            (0, utils_1.throwError)(`attempted to create AstNode from nullptr`);
        }
        super(peer);
        this.updateChildren();
    }
    get originalPeer() {
        return global_1.global.generatedEs2panda._AstNodeOriginalNodeConst(global_1.global.context, this.peer);
    }
    set originalPeer(peer) {
        global_1.global.generatedEs2panda._AstNodeSetOriginalNode(global_1.global.context, this.peer, peer);
    }
    getChildren() {
        return (0, private_1.unpackNodeArray)(global_1.global.es2panda._AstNodeChildren(global_1.global.context, this.peer));
    }
    getSubtree() {
        return this.getChildren().reduce((prev, curr) => {
            return prev.concat(curr.getSubtree());
        }, [this]);
    }
    updateChildren() {
        if (this.peer === interop_1.nullptr) {
            (0, utils_1.throwError)('updateChildren called on NULLPTR');
        }
        global_1.global.es2panda._AstNodeUpdateChildren(global_1.global.context, this.peer);
    }
    updateModifiers(modifierFlags) {
        global_1.global.generatedEs2panda._AstNodeClearModifier(global_1.global.context, this.peer, private_1.allFlags);
        global_1.global.generatedEs2panda._AstNodeAddModifier(global_1.global.context, this.peer, modifierFlags !== null && modifierFlags !== void 0 ? modifierFlags : Es2pandaEnums_1.Es2pandaModifierFlags.MODIFIER_FLAGS_NONE);
        return this;
    }
    dump(indentation = 0) {
        const children = this.getChildren()
            .map((it) => it.dump(indentation + 1));
        const msg = `${indentation}_`
            + ` <mods: ${this.modifiers}>`
            + this.dumpMessage();
        return "> " + " ".repeat(4 * indentation) + msg + "\n" + children.join("");
    }
    dumpMessage() {
        return ``;
    }
    dumpJson() {
        return (0, private_1.unpackString)(global_1.global.generatedEs2panda._AstNodeDumpJSONConst(global_1.global.context, this.peer));
    }
    dumpSrc() {
        return (0, private_1.unpackString)(global_1.global.generatedEs2panda._AstNodeDumpEtsSrcConst(global_1.global.context, this.peer));
    }
    dumpModifiers() {
        return (0, private_1.unpackString)(global_1.global.es2panda._AstNodeDumpModifiers(global_1.global.context, this.peer));
    }
    get parent() {
        const parent = global_1.global.generatedEs2panda._AstNodeParent(global_1.global.context, this.peer);
        if (parent === interop_1.nullptr) {
            (0, utils_1.throwError)(`no parent`);
        }
        return (0, private_1.unpackNonNullableNode)(parent);
    }
    set parent(node) {
        global_1.global.generatedEs2panda._AstNodeSetParent(global_1.global.context, this.peer, node.peer);
    }
    get modifiers() {
        return global_1.global.generatedEs2panda._AstNodeModifiers(global_1.global.context, this.peer);
    }
    set modifiers(flags) {
        global_1.global.generatedEs2panda._AstNodeClearModifier(global_1.global.context, this.peer, private_1.allFlags);
        global_1.global.generatedEs2panda._AstNodeAddModifier(global_1.global.context, this.peer, flags !== null && flags !== void 0 ? flags : Es2pandaEnums_1.Es2pandaModifierFlags.MODIFIER_FLAGS_NONE);
    }
}
exports.AstNode = AstNode;
class UnsupportedNode extends AstNode {
    constructor(peer) {
        super(peer);
        console.warn(`Warning: unsupported node ${Es2pandaEnums_2.Es2pandaAstNodeType[(0, private_1.nodeType)(this)]}`);
    }
}
exports.UnsupportedNode = UnsupportedNode;
//# sourceMappingURL=AstNode.js.map