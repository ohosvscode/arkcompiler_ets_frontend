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
exports.isTSQualifiedName = exports.TSQualifiedName = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class TSQualifiedName extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 128);
        super(pointer);
        console.warn("Warning: stub node TSQualifiedName");
    }
    static createTSQualifiedName(left, right) {
        return new TSQualifiedName(reexport_for_generated_1.global.generatedEs2panda._CreateTSQualifiedName(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(left), (0, reexport_for_generated_1.passNode)(right)));
    }
    static updateTSQualifiedName(original, left, right) {
        return new TSQualifiedName(reexport_for_generated_1.global.generatedEs2panda._UpdateTSQualifiedName(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(left), (0, reexport_for_generated_1.passNode)(right)));
    }
    get leftConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSQualifiedNameLeftConst(reexport_for_generated_1.global.context, this.peer));
    }
    get left() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSQualifiedNameLeft(reexport_for_generated_1.global.context, this.peer));
    }
    get rightConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSQualifiedNameRightConst(reexport_for_generated_1.global.context, this.peer));
    }
    get right() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSQualifiedNameRight(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.TSQualifiedName = TSQualifiedName;
function isTSQualifiedName(node) {
    return node instanceof TSQualifiedName;
}
exports.isTSQualifiedName = isTSQualifiedName;
if (!reexport_for_generated_1.nodeByType.has(128)) {
    reexport_for_generated_1.nodeByType.set(128, TSQualifiedName);
}
//# sourceMappingURL=TSQualifiedName.js.map