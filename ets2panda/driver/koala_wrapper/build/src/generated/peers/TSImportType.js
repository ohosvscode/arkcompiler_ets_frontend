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
exports.isTSImportType = exports.TSImportType = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypeNode_1 = require("./TypeNode");
class TSImportType extends TypeNode_1.TypeNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 111);
        super(pointer);
        console.warn("Warning: stub node TSImportType");
    }
    static createTSImportType(param, typeParams, qualifier, isTypeof) {
        return new TSImportType(reexport_for_generated_1.global.generatedEs2panda._CreateTSImportType(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(param), (0, reexport_for_generated_1.passNode)(typeParams), (0, reexport_for_generated_1.passNode)(qualifier), isTypeof));
    }
    static updateTSImportType(original, param, typeParams, qualifier, isTypeof) {
        return new TSImportType(reexport_for_generated_1.global.generatedEs2panda._UpdateTSImportType(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(param), (0, reexport_for_generated_1.passNode)(typeParams), (0, reexport_for_generated_1.passNode)(qualifier), isTypeof));
    }
    get paramConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSImportTypeParamConst(reexport_for_generated_1.global.context, this.peer));
    }
    get typeParamsConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSImportTypeTypeParamsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get qualifierConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSImportTypeQualifierConst(reexport_for_generated_1.global.context, this.peer));
    }
    get isTypeofConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSImportTypeIsTypeofConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.TSImportType = TSImportType;
function isTSImportType(node) {
    return node instanceof TSImportType;
}
exports.isTSImportType = isTSImportType;
if (!reexport_for_generated_1.nodeByType.has(111)) {
    reexport_for_generated_1.nodeByType.set(111, TSImportType);
}
//# sourceMappingURL=TSImportType.js.map