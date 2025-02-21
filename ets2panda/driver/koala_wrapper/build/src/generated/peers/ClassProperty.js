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
exports.isClassProperty = exports.ClassProperty = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const ClassElement_1 = require("./ClassElement");
class ClassProperty extends ClassElement_1.ClassElement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 17);
        super(pointer);
        console.warn("Warning: stub node ClassProperty");
    }
    static createClassProperty(key, value, typeAnnotation, modifiers, isComputed) {
        return new ClassProperty(reexport_for_generated_1.global.generatedEs2panda._CreateClassProperty(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(key), (0, reexport_for_generated_1.passNode)(value), (0, reexport_for_generated_1.passNode)(typeAnnotation), modifiers, isComputed));
    }
    static updateClassProperty(original, key, value, typeAnnotation, modifiers, isComputed) {
        return new ClassProperty(reexport_for_generated_1.global.generatedEs2panda._UpdateClassProperty(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(key), (0, reexport_for_generated_1.passNode)(value), (0, reexport_for_generated_1.passNode)(typeAnnotation), modifiers, isComputed));
    }
    get typeAnnotationConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ClassPropertyTypeAnnotationConst(reexport_for_generated_1.global.context, this.peer));
    }
    get annotations() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ClassPropertyAnnotations(reexport_for_generated_1.global.context, this.peer));
    }
    get annotationsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ClassPropertyAnnotationsConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ClassProperty = ClassProperty;
function isClassProperty(node) {
    return node instanceof ClassProperty;
}
exports.isClassProperty = isClassProperty;
if (!reexport_for_generated_1.nodeByType.has(17)) {
    reexport_for_generated_1.nodeByType.set(17, ClassProperty);
}
//# sourceMappingURL=ClassProperty.js.map