"use strict";
/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the 'License');
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an 'AS IS' BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
var __extends = (this && this.__extends) || (function () {
    var extendStatics = function (d, b) {
        extendStatics = Object.setPrototypeOf ||
            ({ __proto__: [] } instanceof Array && function (d, b) { d.__proto__ = b; }) ||
            function (d, b) { for (var p in b) if (Object.prototype.hasOwnProperty.call(b, p)) d[p] = b[p]; };
        return extendStatics(d, b);
    };
    return function (d, b) {
        if (typeof b !== "function" && b !== null)
            throw new TypeError("Class extends value " + String(b) + " is not a constructor or null");
        extendStatics(d, b);
        function __() { this.constructor = d; }
        d.prototype = b === null ? Object.create(b) : (__.prototype = b.prototype, new __());
    };
})();
Object.defineProperty(exports, "__esModule", { value: true });
exports.DriverError = exports.ErrorCode = void 0;
var ErrorCode;
(function (ErrorCode) {
    ErrorCode["BUILDSYSTEM_COMPILE_ABC_FAIL"] = "11410001";
    ErrorCode["BUILDSYSTEM_LINK_ABC_FAIL"] = "11410002";
    ErrorCode["BUILDSYSTEM_SOURCEROOTS_NOT_SET_FAIL"] = "11410003";
    ErrorCode["BUILDSYSTEM_UNRECOGNIZED_MODULEROOTPATH"] = "11410004";
    ErrorCode["BUILDSYSTEM_MODULE_INFO_NOT_CORRECT_FAIL"] = "11410005";
    ErrorCode["BUILDSYSTEM_DEPENDENT_MODULE_INFO_NOT_CORRECT_FAIL"] = "11410006";
    ErrorCode["BUILDSYSTEM_FILE_NOT_BELONG_TO_ANY_MODULE_FAIL"] = "11410007";
    ErrorCode["BUILDSYSTEM_LOAD_PLUGIN_FAIL"] = "11410008";
    ErrorCode["BUILDSYSTEM_ARK_LINK_NOT_FOUND_FAIL"] = "11410009";
    ErrorCode["BUILDSYSTEM_SDK_NOT_EXIST_FAIL"] = "11410010";
    ErrorCode["BUILDSYSTEM_DEPENDENT_MODULE_INFO_NOT_FOUND"] = "11410011";
    ErrorCode["BUILDSYSTEM_PLUGIN_CONTEXT_RESET_PROJECT_CONFIG"] = "11410012";
    ErrorCode["BUILDSYSTEM_DECLGEN_FAIL"] = "11410013";
    ErrorCode["BUILDSYSTEM_LOAD_HASH_CACHE_FAIL"] = "11410014";
    ErrorCode["BUILDSYSTEM_DEPENDENCY_ANALYZE_FAIL"] = "11410015";
    ErrorCode["BUILDSYSTEM_DEPENDENCY_ANALYZER_NOT_FOUND_FAIL"] = "11410016";
    ErrorCode["BUILDSYSTEM_ABC_FILE_MISSING_IN_BCHAR"] = "11410017";
    ErrorCode["BUILDSYSTEM_HANDLE_ENTRY_FILE"] = "11410018";
    ErrorCode["BUILDSYSTEM_PATH_RESOLVE_FAIL"] = "11410019";
    ErrorCode["BUILDSYSTEM_INTEROP_SDK_NOT_FIND"] = "11410020";
    ErrorCode["BUILDSYSTEM_INIT_ALIAS_CONFIG_FAILED"] = "11410021";
    ErrorCode["BUILDSYSTEM_PLUGIN_ALIAS_CONFIG_PARSING_FAIL"] = "11410022";
    ErrorCode["BUILDSYSTEM_ABC_FILE_NOT_EXIST_IN_BCHAR"] = "11410023";
    ErrorCode["BUILDSYSTEM_ALIAS_MODULE_PATH_NOT_EXIST"] = "11410024";
    ErrorCode["BUILDSYSTEM_ENTRY_FILE_NOT_EXIST"] = "11410025";
    ErrorCode["BUILDSYSTEM_COMPILE_FAILED_IN_WORKER"] = "11410026";
})(ErrorCode || (exports.ErrorCode = ErrorCode = {}));
var DriverError = /** @class */ (function (_super) {
    __extends(DriverError, _super);
    function DriverError(logData) {
        var _this = _super.call(this) || this;
        _this.logData = logData;
        return _this;
    }
    DriverError.prototype.toString = function () {
        return this.logData.toString();
    };
    return DriverError;
}(Error));
exports.DriverError = DriverError;
