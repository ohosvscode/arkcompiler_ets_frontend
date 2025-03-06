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
exports.isScriptFunction = exports.ScriptFunction = void 0;
const reexport_for_generated_1 = require("../../reexport-for-generated");
class ScriptFunction extends reexport_for_generated_1.AstNode {
    constructor(pointer) {
        (0, reexport_for_generated_1.assertValidPeer)(pointer, 59);
        super(pointer);
        console.warn("Warning: stub node ScriptFunction");
    }
    get idConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionIdConst(reexport_for_generated_1.global.context, this.peer));
    }
    get id() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionId(reexport_for_generated_1.global.context, this.peer));
    }
    get paramsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionParamsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get params() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionParams(reexport_for_generated_1.global.context, this.peer));
    }
    get returnStatementsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionReturnStatementsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get returnStatements() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionReturnStatements(reexport_for_generated_1.global.context, this.peer));
    }
    get typeParamsConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionTypeParamsConst(reexport_for_generated_1.global.context, this.peer));
    }
    get typeParams() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionTypeParams(reexport_for_generated_1.global.context, this.peer));
    }
    get bodyConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionBodyConst(reexport_for_generated_1.global.context, this.peer));
    }
    get body() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionBody(reexport_for_generated_1.global.context, this.peer));
    }
    get returnTypeAnnotationConst() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionReturnTypeAnnotationConst(reexport_for_generated_1.global.context, this.peer));
    }
    get returnTypeAnnotation() {
        return (0, reexport_for_generated_1.unpackNode)(reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionReturnTypeAnnotation(reexport_for_generated_1.global.context, this.peer));
    }
    get isEntryPointConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionIsEntryPointConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isGeneratorConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionIsGeneratorConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isAsyncFuncConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionIsAsyncFuncConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isAsyncImplFuncConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionIsAsyncImplFuncConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isArrowConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionIsArrowConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isOverloadConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionIsOverloadConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isExternalOverloadConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionIsExternalOverloadConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isConstructorConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionIsConstructorConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isGetterConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionIsGetterConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isSetterConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionIsSetterConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isExtensionAccessorConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionIsExtensionAccessorConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isMethodConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionIsMethodConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isProxyConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionIsProxyConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isStaticBlockConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionIsStaticBlockConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isEnumConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionIsEnumConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isHiddenConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionIsHiddenConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isExternalConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionIsExternalConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isImplicitSuperCallNeededConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionIsImplicitSuperCallNeededConst(reexport_for_generated_1.global.context, this.peer);
    }
    get hasBodyConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionHasBodyConst(reexport_for_generated_1.global.context, this.peer);
    }
    get hasRestParameterConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionHasRestParameterConst(reexport_for_generated_1.global.context, this.peer);
    }
    get hasReturnStatementConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionHasReturnStatementConst(reexport_for_generated_1.global.context, this.peer);
    }
    get hasThrowStatementConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionHasThrowStatementConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isThrowingConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionIsThrowingConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isRethrowingConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionIsRethrowingConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isDynamicConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionIsDynamicConst(reexport_for_generated_1.global.context, this.peer);
    }
    get isExtensionMethodConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionIsExtensionMethodConst(reexport_for_generated_1.global.context, this.peer);
    }
    get flagsConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionFlagsConst(reexport_for_generated_1.global.context, this.peer);
    }
    get hasReceiverConst() {
        return reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionHasReceiverConst(reexport_for_generated_1.global.context, this.peer);
    }
    get annotations() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionAnnotations(reexport_for_generated_1.global.context, this.peer));
    }
    get annotationsConst() {
        return (0, reexport_for_generated_1.unpackNodeArray)(reexport_for_generated_1.global.generatedEs2panda._ScriptFunctionAnnotationsConst(reexport_for_generated_1.global.context, this.peer));
    }
}
exports.ScriptFunction = ScriptFunction;
function isScriptFunction(node) {
    return node instanceof ScriptFunction;
}
exports.isScriptFunction = isScriptFunction;
if (!reexport_for_generated_1.nodeByType.has(59)) {
    reexport_for_generated_1.nodeByType.set(59, ScriptFunction);
}
//# sourceMappingURL=ScriptFunction.js.map