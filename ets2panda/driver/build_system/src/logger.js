"use strict";
/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
Object.defineProperty(exports, "__esModule", { value: true });
exports.LogData = exports.LogDataFactory = exports.Logger = exports.SubsystemCode = void 0;
exports.getConsoleLogger = getConsoleLogger;
var SubsystemCode;
(function (SubsystemCode) {
    SubsystemCode["BUILDSYSTEM"] = "114";
    SubsystemCode["ES2PANDA"] = "115";
})(SubsystemCode || (exports.SubsystemCode = SubsystemCode = {}));
var Logger = /** @class */ (function () {
    function Logger(loggerGetter) {
        this.hasErrorOccurred = false;
        this.loggerMap = {};
        this.loggerMap[SubsystemCode.BUILDSYSTEM] = loggerGetter(SubsystemCode.BUILDSYSTEM);
        this.loggerMap[SubsystemCode.ES2PANDA] = loggerGetter(SubsystemCode.ES2PANDA);
    }
    Logger.getInstance = function (loggerGetter) {
        if (!Logger.instance) {
            if (!loggerGetter) {
                throw new Error('loggerGetter is required for the first instantiation.');
            }
            Logger.instance = new Logger(loggerGetter);
        }
        return Logger.instance;
    };
    Logger.destroyInstance = function () {
        Logger.instance = undefined;
    };
    Logger.prototype.printInfo = function (message, subsystemCode) {
        if (subsystemCode === void 0) { subsystemCode = SubsystemCode.BUILDSYSTEM; }
        var logger = this.getLoggerFromSubsystemCode(subsystemCode);
        logger.printInfo(message);
    };
    Logger.prototype.printWarn = function (message, subsystemCode) {
        if (subsystemCode === void 0) { subsystemCode = SubsystemCode.BUILDSYSTEM; }
        var logger = this.getLoggerFromSubsystemCode(subsystemCode);
        logger.printWarn(message);
    };
    Logger.prototype.printDebug = function (message, subsystemCode) {
        if (subsystemCode === void 0) { subsystemCode = SubsystemCode.BUILDSYSTEM; }
        var logger = this.getLoggerFromSubsystemCode(subsystemCode);
        logger.printDebug(message);
    };
    Logger.prototype.printError = function (error) {
        this.hasErrorOccurred = true;
        var logger = this.getLoggerFromErrorCode(error.code);
        logger.printError(error);
    };
    Logger.prototype.printErrorAndExit = function (error) {
        this.hasErrorOccurred = true;
        var logger = this.getLoggerFromErrorCode(error.code);
        logger.printErrorAndExit(error);
    };
    Logger.prototype.isValidErrorCode = function (errorCode) {
        return /^\d{8}$/.test(errorCode);
    };
    Logger.prototype.getLoggerFromErrorCode = function (errorCode) {
        if (!this.isValidErrorCode(errorCode)) {
            throw new Error('Invalid errorCode.');
        }
        var subsystemCode = errorCode.slice(0, 3);
        var logger = this.getLoggerFromSubsystemCode(subsystemCode);
        return logger;
    };
    Logger.prototype.getLoggerFromSubsystemCode = function (subsystemCode) {
        if (!this.loggerMap[subsystemCode]) {
            throw new Error('Invalid subsystemCode.');
        }
        return this.loggerMap[subsystemCode];
    };
    Logger.prototype.hasErrors = function () {
        return this.hasErrorOccurred;
    };
    Logger.prototype.resetErrorFlag = function () {
        this.hasErrorOccurred = false;
    };
    return Logger;
}());
exports.Logger = Logger;
var LogDataFactory = /** @class */ (function () {
    function LogDataFactory() {
    }
    LogDataFactory.newInstance = function (code, description, cause, position, solutions, moreInfo) {
        if (cause === void 0) { cause = ''; }
        if (position === void 0) { position = ''; }
        if (solutions === void 0) { solutions = []; }
        var data = new LogData(code, description, cause, position, solutions, moreInfo);
        return data;
    };
    return LogDataFactory;
}());
exports.LogDataFactory = LogDataFactory;
var LogData = /** @class */ (function () {
    function LogData(code, description, cause, position, solutions, moreInfo) {
        if (cause === void 0) { cause = ''; }
        if (position === void 0) { position = ''; }
        this.code = code;
        this.description = description;
        this.cause = cause;
        this.position = position;
        this.solutions = solutions;
        if (moreInfo) {
            this.moreInfo = moreInfo;
        }
    }
    LogData.prototype.toString = function () {
        var errorString = "ERROR Code: ".concat(this.code, " ").concat(this.description, "\n");
        if (this.cause || this.position) {
            errorString += "Error Message: ".concat(this.cause);
            if (this.position) {
                errorString += " ".concat(this.position);
            }
            errorString += '\n\n';
        }
        if (this.solutions.length > 0 && this.solutions[0] !== '') {
            errorString += "* Try the following: \n".concat(this.solutions.map(function (str) { return "  > ".concat(str); }).join('\n'), "\n");
        }
        if (this.moreInfo) {
            errorString += "\nMore Info:\n";
            for (var _i = 0, _a = Object.entries(this.moreInfo); _i < _a.length; _i++) {
                var _b = _a[_i], key = _b[0], value = _b[1];
                errorString += "  - ".concat(key.toUpperCase(), ": ").concat(value, "\n");
            }
        }
        return errorString;
    };
    return LogData;
}());
exports.LogData = LogData;
var ConsoleLogger = /** @class */ (function () {
    function ConsoleLogger() {
    }
    ConsoleLogger.prototype.printInfo = function (message) {
        console.info(message);
    };
    ConsoleLogger.prototype.printWarn = function (message) {
        console.warn(message);
    };
    ConsoleLogger.prototype.printDebug = function (message) {
        console.debug(message);
    };
    ConsoleLogger.prototype.printError = function (error) {
        console.error(error.toString());
    };
    ConsoleLogger.prototype.printErrorAndExit = function (error) {
        console.error(error.toString());
        process.exit(1);
    };
    ConsoleLogger.createLogger = function (subsystemCode) {
        if (!ConsoleLogger.instances[subsystemCode]) {
            ConsoleLogger.instances[subsystemCode] = new ConsoleLogger();
        }
        return ConsoleLogger.instances[subsystemCode];
    };
    ConsoleLogger.instances = {};
    return ConsoleLogger;
}());
function getConsoleLogger(subsystemCode) {
    return ConsoleLogger.createLogger(subsystemCode);
}
