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
exports.isAssignmentExpression = exports.AssignmentExpression = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
const Expression_1 = require("./Expression");
class AssignmentExpression extends Expression_1.Expression {
    constructor(pointer) {
        super(pointer);
        console.warn("Warning: stub node AssignmentExpression");
    }
    get leftConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._AssignmentExpressionLeftConst(reexport_for_generated_1.global.context, this.peer));
    }
    get left() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._AssignmentExpressionLeft(reexport_for_generated_1.global.context, this.peer));
    }
    get right() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._AssignmentExpressionRight(reexport_for_generated_1.global.context, this.peer));
    }
    get rightConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._AssignmentExpressionRightConst(reexport_for_generated_1.global.context, this.peer));
    }
    get resultConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._AssignmentExpressionResultConst(reexport_for_generated_1.global.context, this.peer));
    }
    get result() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._AssignmentExpressionResult(reexport_for_generated_1.global.context, this.peer));
    }
    get operatorTypeConst() {
        return reexport_for_generated_1.global.generatedEs2panda._AssignmentExpressionOperatorTypeConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isLogicalExtendedConst() {
        return reexport_for_generated_1.global.generatedEs2panda._AssignmentExpressionIsLogicalExtendedConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isIgnoreConstAssignConst() {
        return reexport_for_generated_1.global.generatedEs2panda._AssignmentExpressionIsIgnoreConstAssignConst(reexport_for_generated_1.global.context, this.peer);
    }
}
exports.AssignmentExpression = AssignmentExpression;
function isAssignmentExpression(node) {
    return node instanceof AssignmentExpression;
}
exports.isAssignmentExpression = isAssignmentExpression;
//# sourceMappingURL=AssignmentExpression.js.map