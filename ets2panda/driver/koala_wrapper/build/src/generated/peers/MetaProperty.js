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
exports.isMetaProperty = exports.MetaProperty = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class MetaProperty extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 46);
        super(pointer);
        console.warn("Warning: stub node MetaProperty");
    }
    static createMetaProperty(kind) {
        return new MetaProperty(reexport_for_generated_1.global.generatedEs2panda._CreateMetaProperty(reexport_for_generated_1.global.context, kind));
    }
    static updateMetaProperty(original, kind) {
        return new MetaProperty(reexport_for_generated_1.global.generatedEs2panda._UpdateMetaProperty(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), kind));
    }
    get kindConst() {
        return reexport_for_generated_1.global.generatedEs2panda._MetaPropertyKindConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.MetaProperty = MetaProperty;
function isMetaProperty(node) {
    return node instanceof MetaProperty;
}
exports.isMetaProperty = isMetaProperty;
if (!reexport_for_generated_1.nodeByType.has(46)) {
    reexport_for_generated_1.nodeByType.set(46, MetaProperty);
}
//# sourceMappingURL=MetaProperty.js.map