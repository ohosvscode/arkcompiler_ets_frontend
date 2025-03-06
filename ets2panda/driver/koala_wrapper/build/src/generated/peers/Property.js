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
exports.isProperty = exports.Property = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class Property extends Expression_1.Expression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 55);
        super(pointer);
        console.warn("Warning: stub node Property");
    }
    static createProperty(key, value) {
        return new Property(reexport_for_generated_1.global.generatedEs2panda._CreateProperty(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(key), (0, reexport_for_generated_1.passNode)(value)));
    }
    static updateProperty(original, key, value) {
        return new Property(reexport_for_generated_1.global.generatedEs2panda._UpdateProperty(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(key), (0, reexport_for_generated_1.passNode)(value)));
    }
    static create1Property(kind, key, value, isMethod, isComputed) {
        return new Property(reexport_for_generated_1.global.generatedEs2panda._CreateProperty1(reexport_for_generated_1.global.context, kind, (0, reexport_for_generated_1.passNode)(key), (0, reexport_for_generated_1.passNode)(value), isMethod, isComputed));
    }
    static update1Property(original, kind, key, value, isMethod, isComputed) {
        return new Property(reexport_for_generated_1.global.generatedEs2panda._UpdateProperty1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), kind, (0, reexport_for_generated_1.passNode)(key), (0, reexport_for_generated_1.passNode)(value), isMethod, isComputed));
    }
    get key() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._PropertyKey(reexport_for_generated_1.global.context, this.peer));
    }
    get keyConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._PropertyKeyConst(reexport_for_generated_1.global.context, this.peer));
    }
    get valueConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._PropertyValueConst(reexport_for_generated_1.global.context, this.peer));
    }
    get value() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._PropertyValue(reexport_for_generated_1.global.context, this.peer));
    }
    get kindConst() {
        return reexport_for_generated_1.global.generatedEs2panda._PropertyKindConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isMethodConst() {
        return reexport_for_generated_1.global.generatedEs2panda._PropertyIsMethodConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isShorthandConst() {
        return reexport_for_generated_1.global.generatedEs2panda._PropertyIsShorthandConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isComputedConst() {
        return reexport_for_generated_1.global.generatedEs2panda._PropertyIsComputedConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isAccessorConst() {
        return reexport_for_generated_1.global.generatedEs2panda._PropertyIsAccessorConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.Property = Property;
function isProperty(node) {
    return node instanceof Property;
}
exports.isProperty = isProperty;
if (!reexport_for_generated_1.nodeByType.has(55)) {
    reexport_for_generated_1.nodeByType.set(55, Property);
}
//# sourceMappingURL=Property.js.map