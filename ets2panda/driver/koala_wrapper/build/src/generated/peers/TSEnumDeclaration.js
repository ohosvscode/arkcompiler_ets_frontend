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
exports.isTSEnumDeclaration = exports.TSEnumDeclaration = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const TypedStatement_1 = require("./TypedStatement");
class TSEnumDeclaration extends TypedStatement_1.TypedStatement {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 86);
        super(pointer);
        console.warn("Warning: stub node TSEnumDeclaration");
    }
    static createTSEnumDeclaration(key, members, membersLen, isConst, isStatic, isDeclare) {
        return new TSEnumDeclaration(reexport_for_generated_1.global.generatedEs2panda._CreateTSEnumDeclaration(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(key), (0, reexport_for_generated_1.passNodeArray)(members), membersLen, isConst, isStatic, isDeclare));
    }
    static updateTSEnumDeclaration(original, key, members, membersLen, isConst, isStatic, isDeclare) {
        return new TSEnumDeclaration(reexport_for_generated_1.global.generatedEs2panda._UpdateTSEnumDeclaration(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(key), (0, reexport_for_generated_1.passNodeArray)(members), membersLen, isConst, isStatic, isDeclare));
    }
    get keyConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSEnumDeclarationKeyConst(reexport_for_generated_1.global.context, this.peer));
    }
    get key() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSEnumDeclarationKey(reexport_for_generated_1.global.context, this.peer));
    }
    get membersConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._TSEnumDeclarationMembersConst(reexport_for_generated_1.global.context, this.peer));
    }
    get internalNameConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSEnumDeclarationInternalNameConst(reexport_for_generated_1.global.context, this.peer);
    }
    get boxedClassConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._TSEnumDeclarationBoxedClassConst(reexport_for_generated_1.global.context, this.peer));
    }
    get isConstConst() {
        return reexport_for_generated_1.global.generatedEs2panda._TSEnumDeclarationIsConstConst(reexport_for_generated_1.global.context, this.peer);
    }
    get decoratorsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._TSEnumDeclarationDecoratorsConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.TSEnumDeclaration = TSEnumDeclaration;
function isTSEnumDeclaration(node) {
    return node instanceof TSEnumDeclaration;
}
exports.isTSEnumDeclaration = isTSEnumDeclaration;
if (!reexport_for_generated_1.nodeByType.has(86)) {
    reexport_for_generated_1.nodeByType.set(86, TSEnumDeclaration);
}
//# sourceMappingURL=TSEnumDeclaration.js.map