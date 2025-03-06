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
exports.isTSConstructorType = exports.TSConstructorType = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class TSConstructorType extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 125);
        super(pointer);
        console.warn("Warning: stub node TSConstructorType");
    }
    get typeParamsConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSConstructorTypeTypeParamsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get typeParams() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSConstructorTypeTypeParams(reexport_for_generated_1.global.context, this.peer));
    }
    get paramsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._TSConstructorTypeParamsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get returnTypeConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSConstructorTypeReturnTypeConst(reexport_for_generated_1.global.context, this.peer));
    }
    get returnType() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSConstructorTypeReturnType(reexport_for_generated_1.global.context, this.peer));
    }
    get abstractConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSConstructorTypeAbstractConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.TSConstructorType = TSConstructorType;
function isTSConstructorType(node) {
    return node instanceof TSConstructorType;
}
exports.isTSConstructorType = isTSConstructorType;
if (!reexport_for_generated_1.nodeByType.has(125)) {
    reexport_for_generated_1.nodeByType.set(125, TSConstructorType);
}
//# sourceMappingURL=TSConstructorType.js.map