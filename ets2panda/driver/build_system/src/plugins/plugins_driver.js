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
exports.PluginDriver = exports.PluginHook = void 0;
var PluginHook;
(function (PluginHook) {
    PluginHook["NEW"] = "afterNew";
    PluginHook["PARSED"] = "parsed";
    PluginHook["SCOPE_INITED"] = "scopeInited";
    PluginHook["CHECKED"] = "checked";
    PluginHook["LOWERED"] = "lowered";
    PluginHook["ASM_GENERATED"] = "asmGenerated";
    PluginHook["BIN_GENERATED"] = "binGenerated";
    PluginHook["CLEAN"] = "clean";
})(PluginHook || (exports.PluginHook = PluginHook = {}));
;
class PluginContext {
    constructor() {
        this.ast = undefined;
        this.program = undefined;
    }
    setArkTSAst(ast) {
        this.ast = ast;
    }
    getArkTSAst() {
        return this.ast;
    }
    setArkTSProgram(program) {
        this.program = program;
    }
    getArkTSProgram() {
        return this.program;
    }
}
class PluginDriver {
    constructor() {
        this.sortedPlugins = new Map();
        this.allPlugins = new Map();
        this.context = new PluginContext();
    }
    static getInstance() {
        if (!this.instance) {
            this.instance = new PluginDriver();
        }
        return this.instance;
    }
    initPlugins(pluginConfig) {
        if (!pluginConfig) {
            return;
        }
        const pluginResults = Object.entries(pluginConfig).map(([key, value]) => {
            try {
                let pluginObject = require(value);
                let initFunction = Object.values(pluginObject)[0];
                if (typeof initFunction !== 'function') {
                    throw ('Failed to load plugin: plugin in wrong format');
                }
                console.log('Loaded plugin: ', key, pluginObject, initFunction);
                return {
                    name: key,
                    init: initFunction
                };
            }
            catch (error) {
                console.log('Failed to load plugin: ', error);
                return {
                    name: key,
                    init: undefined
                };
            }
        });
        pluginResults.forEach((plugin) => {
            if (plugin.init !== undefined) {
                this.allPlugins.set(plugin.name, plugin.init());
            }
        });
    }
    getPlugins(hook) {
        if (!this.sortedPlugins.has(hook)) {
            const sortedPlugins = this.getSortedPlugins(hook);
            if (sortedPlugins.length === 0) {
                this.sortedPlugins.set(hook, undefined);
            }
            else {
                this.sortedPlugins.set(hook, sortedPlugins);
            }
        }
        return this.sortedPlugins.get(hook);
    }
    getSortedPlugins(hook) {
        let pre = [];
        let normal = [];
        let post = [];
        this.allPlugins.forEach((pluginObject, name) => {
            if (!(pluginObject[hook])) {
                return;
            }
            let pluginName = pluginObject.name;
            let handler = pluginObject[hook];
            let order = typeof handler === 'object' ? handler.order : undefined;
            let rawPluginHook = {
                name: pluginName,
                handler: typeof handler === 'object' ? handler.handler : handler
            };
            if (order === 'pre') {
                pre.push(rawPluginHook);
            }
            else if (order === 'post') {
                post.push(rawPluginHook);
            }
            else {
                normal.push(rawPluginHook);
            }
        });
        return [...pre, ...normal, ...post];
    }
    runPluginHook(hook) {
        let plugins = this.getPlugins(hook);
        if (!plugins) {
            return;
        }
        plugins.forEach((executor) => {
            console.log('executing plugin: ', executor.name);
            return executor.handler.apply(this.context);
        });
    }
    getPluginContext() {
        return this.context;
    }
}
exports.PluginDriver = PluginDriver;
