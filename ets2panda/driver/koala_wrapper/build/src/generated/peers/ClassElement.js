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
exports.isClassElement = exports.ClassElement = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypedStatement_1 = require("./TypedStatement");
class ClassElement extends TypedStatement_1.TypedStatement {
    constructor(pointer) {
        super(pointer);
        console.warn("Warning: stub node ClassElement");
    }
    get key() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ClassElementKey(reexport_for_generated_1.global.context, this.peer));
    }
    get keyConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ClassElementKeyConst(reexport_for_generated_1.global.context, this.peer));
    }
    get value() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ClassElementValue(reexport_for_generated_1.global.context, this.peer));
    }
    get valueConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ClassElementValueConst(reexport_for_generated_1.global.context, this.peer));
    }
    get decoratorsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ClassElementDecoratorsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get isComputedConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ClassElementIsComputedConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.ClassElement = ClassElement;
function isClassElement(node) {
    return node instanceof ClassElement;
}
exports.isClassElement = isClassElement;
//# sourceMappingURL=ClassElement.js.map