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
exports.isCallExpression = exports.CallExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const MaybeOptionalExpression_1 = require("./MaybeOptionalExpression");
class CallExpression extends MaybeOptionalExpression_1.MaybeOptionalExpression {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 10);
        super(pointer);
        console.warn("Warning: stub node CallExpression");
    }
    static createCallExpression(callee, _arguments, argumentsLen, typeParams, optional_arg, trailingComma) {
        return new CallExpression(reexport_for_generated_1.global.generatedEs2panda._CreateCallExpression(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(callee), (0, reexport_for_generated_1.passNodeArray)(_arguments), argumentsLen, (0, reexport_for_generated_1.passNode)(typeParams), optional_arg, trailingComma));
    }
    static create1CallExpression(other) {
        return new CallExpression(reexport_for_generated_1.global.generatedEs2panda._CreateCallExpression1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(other)));
    }
    static update1CallExpression(original, other) {
        return new CallExpression(reexport_for_generated_1.global.generatedEs2panda._UpdateCallExpression1(reexport_for_generated_1.global.context, (0, reexport_for_generated_1.passNode)(original), (0, reexport_for_generated_1.passNode)(other)));
    }
    get calleeConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._CallExpressionCalleeConst(reexport_for_generated_1.global.context, this.peer));
    }
    get callee() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._CallExpressionCallee(reexport_for_generated_1.global.context, this.peer));
    }
    get typeParamsConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._CallExpressionTypeParamsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get typeParams() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._CallExpressionTypeParams(reexport_for_generated_1.global.context, this.peer));
    }
    get argumentsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._CallExpressionArgumentsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get arguments() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._CallExpressionArguments(reexport_for_generated_1.global.context, this.peer));
    }
    get hasTrailingCommaConst() {
        return reexport_for_generated_1.global.generatedEs2panda._CallExpressionHasTrailingCommaConst(reexport_for_generated_1.global.context, this.peer);
    }
    get trailingBlockConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._CallExpressionTrailingBlockConst(reexport_for_generated_1.global.context, this.peer));
    }
    get isTrailingBlockInNewLineConst() {
        return reexport_for_generated_1.global.generatedEs2panda._CallExpressionIsTrailingBlockInNewLineConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.CallExpression = CallExpression;
function isCallExpression(node) {
    return node instanceof CallExpression;
}
exports.isCallExpression = isCallExpression;
if (!reexport_for_generated_1.nodeByType.has(10)) {
    reexport_for_generated_1.nodeByType.set(10, CallExpression);
}
//# sourceMappingURL=CallExpression.js.map