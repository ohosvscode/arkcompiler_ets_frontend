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
exports.isTSInterfaceBody = exports.TSInterfaceBody = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class TSInterfaceBody extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 131);
        super(pointer);
        console.warn("Warning: stub node TSInterfaceBody");
    }
    static createTSInterfaceBody(body, bodyLen) {
        return new TSInterfaceBody(reexport_for_generated_1.global.generatedEs2panda._CreateTSInterfaceBody(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNodeArray)(body), bodyLen));
    }
    static updateTSInterfaceBody(original, body, bodyLen) {
        return new TSInterfaceBody(reexport_for_generated_1.global.generatedEs2panda._UpdateTSInterfaceBody(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNodeArray)(body), bodyLen));
    }
    get bodyPtr() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._TSInterfaceBodyBodyPtr(reexport_for_generated_1.global.context, this.peer));
    }
    get body() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._TSInterfaceBodyBody(reexport_for_generated_1.global.context, this.peer));
    }
    get bodyConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._TSInterfaceBodyBodyConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.TSInterfaceBody = TSInterfaceBody;
function isTSInterfaceBody(node) {
    return node instanceof TSInterfaceBody;
}
exports.isTSInterfaceBody = isTSInterfaceBody;
if (!reexport_for_generated_1.nodeByType.has(131)) {
    reexport_for_generated_1.nodeByType.set(131, TSInterfaceBody);
}
//# sourceMappingURL=TSInterfaceBody.js.map