"use strict";
/*
 * Copyright (c) 2022-2025 Huawei Device Co., Ltd.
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
exports.arktsGlobal = exports.arkts = exports.main = exports.setAllParents = void 0;
const fs = require("node:fs");
const path = require("node:path");
const global_1 = require("./arkts-api/static/global");
Object.defineProperty(exports, "arktsGlobal", { enumerable: true, get: function () { return global_1.global; } });
const commander_1 = require("commander");
const utils_1 = require("./utils");
const Es2pandaEnums_1 = require("./generated/Es2pandaEnums");
const arkts_api_1 = require("./arkts-api");
function parseCommandLineArgs() {
    var _a, _b;
    const commander = new commander_1.Command()
        .option('--file, <char>', 'Path to file to be compiled')
        .option('--arktsconfig, <char>', 'Path to arkts configuration file')
        .option('--ets-module', 'Do nothing, legacy compatibility')
        .option('--output, <char>', 'The name of result file')
        .option('--dump-plugin-ast', 'Dump ast before and after each plugin')
        .option('--restart-stages', 'Restart the compiler to proceed to next stage')
        .parse(process.argv)
        .opts();
    const restOptions = commander.args;
    const filePath = path.resolve(commander.file);
    const configPath = path.resolve(commander.arktsconfig);
    const outputPath = path.resolve(commander.output);
    if (!fs.existsSync(filePath)) {
        throw new Error(`File path doesn't exist: ${filePath}`);
    }
    if (!fs.existsSync(configPath)) {
        throw new Error(`Arktsconfig path doesn't exist: ${configPath}`);
    }
    const dumpAst = (_a = commander.dumpPluginAst) !== null && _a !== void 0 ? _a : false;
    const restartStages = (_b = commander.restartStages) !== null && _b !== void 0 ? _b : false;
    return { filePath, configPath, outputPath, dumpAst, restartStages };
}
function insertPlugin(pluginsByState, state, dumpAst) {
    (0, arkts_api_1.proceedToState)(state);
    const script = arkts_api_1.EtsScript.fromContext();
    if (script === undefined) {
        (0, utils_1.throwError)(`Failed to receive ast from es2panda`);
    }
    if (dumpAst) {
        console.log(`BEFORE ${stateName(state)}:`);
        console.log((0, utils_1.filterSource)(script.dumpSrc()));
    }
    const transform = pluginsByState.get(state);
    transform === null || transform === void 0 ? void 0 : transform(script);
    if (dumpAst) {
        console.log(`AFTER ${stateName(state)}:`);
        console.log((0, utils_1.filterSource)(script.dumpSrc()));
    }
    return script;
}
function restartCompilerUptoState(ast, state, restart) {
    if (restart) {
        const srcText = (0, utils_1.filterSource)(ast.dumpSrc());
        global_1.global.es2panda._DestroyContext(global_1.global.context);
        global_1.global.context = arkts_api_1.Context.createFromString(srcText).peer;
    }
    (0, arkts_api_1.proceedToState)(state);
}
const defaultPandaSdk = "../../../incremental/tools/panda/node_modules/@panda/sdk";
function invokeWithPlugins(configPath, filePath, outputPath, pluginsByState, dumpAst, restart) {
    var _a;
    const source = fs.readFileSync(filePath).toString();
    const sdk = (_a = process.env.PANDA_SDK_PATH) !== null && _a !== void 0 ? _a : (0, utils_1.withWarning)(defaultPandaSdk, `PANDA_SDK_PATH not set, assuming ${defaultPandaSdk}`);
    const stdlib = `${sdk}/ets/stdlib`;
    global_1.global.filePath = filePath;
    global_1.global.config = arkts_api_1.Config.create([
        '_',
        '--arktsconfig',
        configPath,
        filePath,
        '--extension',
        'sts',
        '--stdlib',
        stdlib,
        '--output',
        outputPath
    ]).peer;
    fs.mkdirSync(path.dirname(outputPath), { recursive: true });
    global_1.global.context = arkts_api_1.Context.createFromString(source).peer;
    console.log("PLUGINS: ", pluginsByState.size, pluginsByState);
    if (pluginsByState.size == 0) {
        (0, arkts_api_1.proceedToState)(Es2pandaEnums_1.Es2pandaContextState.ES2PANDA_STATE_BIN_GENERATED);
        return;
    }
    // ComponentTransformer
    const parsedTransform = insertPlugin(pluginsByState, Es2pandaEnums_1.Es2pandaContextState.ES2PANDA_STATE_PARSED, dumpAst);
    setAllParents(parsedTransform);
    // TODO: Normally we need just to proceed to a given state,
    //  but the compiler crashes now, so we restart
    restartCompilerUptoState(parsedTransform, Es2pandaEnums_1.Es2pandaContextState.ES2PANDA_STATE_CHECKED, restart);
    // BuilderLambdaTransformer
    const checkedTransform = insertPlugin(pluginsByState, Es2pandaEnums_1.Es2pandaContextState.ES2PANDA_STATE_CHECKED, dumpAst);
    setAllParents(checkedTransform);
    restartCompilerUptoState(checkedTransform, Es2pandaEnums_1.Es2pandaContextState.ES2PANDA_STATE_BIN_GENERATED, restart);
}
function setAllParents(ast) {
    global_1.global.es2panda._AstNodeUpdateAll(global_1.global.context, ast.peer);
}
exports.setAllParents = setAllParents;
function loadPlugin(configDir, jsonPlugin) {
    var _a;
    const pluginPath = (_a = jsonPlugin.transform) !== null && _a !== void 0 ? _a : (0, utils_1.throwError)(`arktsconfig plugins objects should specify transform`);
    /** TODO: read and pass plugin options */
    const plugin = (pluginPath.startsWith(".") || pluginPath.startsWith("/")) ?
        path.resolve(configDir, pluginPath) : pluginPath;
    const pluginFunction = require(plugin).default(jsonPlugin);
    return pluginFunction;
}
function selectPlugins(configDir, plugins, stage) {
    const selected = plugins
        .filter(it => (it.stage == stage))
        .map(it => loadPlugin(configDir, it));
    if (selected.length == 0) {
        return undefined;
    }
    return (ast) => selected.reduce((it, transform) => transform(it), ast);
}
function stateName(value) {
    return Es2pandaEnums_1.Es2pandaContextState[value].substring("ES2PANDA_STATE_".length);
}
function readAndSortPlugins(configDir, plugins) {
    const pluginsByState = new Map();
    Object.values(Es2pandaEnums_1.Es2pandaContextState)
        .filter(utils_1.isNumber)
        .forEach(it => {
        const selected = selectPlugins(configDir, plugins, stateName(it).toLowerCase());
        if (selected)
            pluginsByState.set(it, selected);
    });
    return pluginsByState;
}
function main() {
    var _a, _b;
    const { filePath, configPath, outputPath, dumpAst, restartStages } = parseCommandLineArgs();
    const arktsconfig = JSON.parse(fs.readFileSync(configPath).toString());
    const configDir = path.dirname(configPath);
    const compilerOptions = (_a = arktsconfig.compilerOptions) !== null && _a !== void 0 ? _a : (0, utils_1.throwError)(`arktsconfig should specify compilerOptions`);
    const plugins = (_b = compilerOptions.plugins) !== null && _b !== void 0 ? _b : [];
    const pluginsByState = readAndSortPlugins(configDir, plugins);
    invokeWithPlugins(configPath, filePath, outputPath, pluginsByState, dumpAst, restartStages);
}
exports.main = main;
const arkts = require("./arkts-api");
exports.arkts = arkts;
//# sourceMappingURL=es2panda.js.map