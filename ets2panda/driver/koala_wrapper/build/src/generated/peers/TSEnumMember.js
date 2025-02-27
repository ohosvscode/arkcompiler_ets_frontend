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
exports.isTSEnumMember = exports.TSEnumMember = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Statement_1 = require("./Statement");
class TSEnumMember extends Statement_1.Statement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 87);
        super(pointer);
        console.warn("Warning: stub node TSEnumMember");
    }
    static createTSEnumMember(key, init) {
        return new TSEnumMember(reexport_for_generated_1.global.generatedEs2panda._CreateTSEnumMember(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(key), (0, reexport_for_generated_1.passNode)(init)));
    }
    static updateTSEnumMember(original, key, init) {
        return new TSEnumMember(reexport_for_generated_1.global.generatedEs2panda._UpdateTSEnumMember(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(key), (0, reexport_for_generated_1.passNode)(init)));
    }
    static create1TSEnumMember(key, init, isGenerated) {
        return new TSEnumMember(reexport_for_generated_1.global.generatedEs2panda._CreateTSEnumMember1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(key), (0, reexport_for_generated_1.passNode)(init), isGenerated));
    }
    static update1TSEnumMember(original, key, init, isGenerated) {
        return new TSEnumMember(reexport_for_generated_1.global.generatedEs2panda._UpdateTSEnumMember1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(key), (0, reexport_for_generated_1.passNode)(init), isGenerated));
    }
    get keyConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSEnumMemberKeyConst(reexport_for_generated_1.global.context, this.peer));
    }
    get key() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSEnumMemberKey(reexport_for_generated_1.global.context, this.peer));
    }
    get initConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSEnumMemberInitConst(reexport_for_generated_1.global.context, this.peer));
    }
    get init() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSEnumMemberInit(reexport_for_generated_1.global.context, this.peer));
    }
    get isGeneratedConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSEnumMemberIsGeneratedConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.TSEnumMember = TSEnumMember;
function isTSEnumMember(node) {
    return node instanceof TSEnumMember;
}
exports.isTSEnumMember = isTSEnumMember;
if (!reexport_for_generated_1.nodeByType.has(87)) {
    reexport_for_generated_1.nodeByType.set(87, TSEnumMember);
}
//# sourceMappingURL=TSEnumMember.js.map