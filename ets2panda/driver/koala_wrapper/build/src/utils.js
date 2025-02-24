"use strict";
/*
 * Copyright (c) 2022-2023 Huawei Device Co., Ltd.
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
exports.filterSource = exports.isNumber = exports.withWarning = exports.throwError = void 0;
function throwError(error) {
    throw new Error(error);
}
exports.throwError = throwError;
function withWarning(value, message) {
    console.warn(message);
    return value;
}
exports.withWarning = withWarning;
function isNumber(value) {
    return typeof value === `number`;
}
exports.isNumber = isNumber;
/*
    TODO:
     The lowerings insert %% and other special symbols into names of temporary variables.
     Until we keep feeding ast dumps back to the parser this function is needed.
 */
function filterSource(text) {
    return text
        .replaceAll(/%/g, "_")
        .replaceAll(/#/g, "_")
        .replaceAll("<cctor>", "_cctor_");
}
exports.filterSource = filterSource;
//# sourceMappingURL=utils.js.map