/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

const assert      = require('assert');
const fs          = require('fs');
const path        = require('path');
const { nullptr } = require('@koalaui/interop');
const arkts       = require('../dist');

const outputPath = path.resolve(__dirname, '..', 'output');
const configPath = path.resolve(outputPath, 'arktsconfig.json');

describe('ArkTsWrapper', function () {
    beforeEach(function() {
        // Make output directory
        fs.mkdirSync(outputPath, {recursive: true});

        // Prepare ArkTs Configure file
        const es2pandaLibPath = path.resolve(__dirname, '..', 'node_modules', '@panda', 'sdk', 'ets');
        const arkTsConfig = {
            compilerOptions: {
                baseUrl: path.resolve(__dirname, 'example'),
                paths: {
                    'std': [path.resolve(es2pandaLibPath, 'stdlib', 'std')],
                    'escompat': [path.resolve(es2pandaLibPath, 'stdlib', 'escompat')],
                },
            },
        };

        fs.writeFileSync(configPath, JSON.stringify(arkTsConfig, null, 2), 'utf8');
    });

    afterEach(function() {
        // Clear up output directory
        fs.rmSync(outputPath, {recursive: true, force: true});
    });

    it('should create config instance', function () {
        const config = arkts.Config.create(['_', '--arktsconfig', configPath]);
        assert.notEqual(config.instance, nullptr);
        config.destroy();
    });

    it('should create context instance', function () {
        const sourceFile = path.resolve(__dirname, 'example', 'test_case_hello_world.sts');

        const config = arkts.Config.create(['_', '--arktsconfig', configPath]);
        assert.notEqual(config.instance, nullptr);

        const context = arkts.Context.createFromFile(config, sourceFile)
        assert.notEqual(context.instance, nullptr);

        assert.equal(context.state(), arkts.ContextState.ES2PANDA_STATE_NEW);

        context.destroy();
        config.destroy();
    });

    it('should process state to parsed', function () {
        const sourceFile = path.resolve(__dirname, 'example', 'test_case_hello_world.sts');

        const config = arkts.Config.create(['_', '--arktsconfig', configPath]);
        assert.notEqual(config.instance, nullptr);

        const context = arkts.Context.createFromFile(config, sourceFile);
        assert.notEqual(context.instance, nullptr);

        context.proceedToState(arkts.ContextState.ES2PANDA_STATE_PARSED);
        assert.equal(context.state(), arkts.ContextState.ES2PANDA_STATE_PARSED);

        const program = context.program();
        assert.notEqual(context.instance, nullptr);

        const astNode = program.astNode();
        assert.notEqual(astNode.instance, nullptr);

        context.destroy();
        config.destroy();
    });

    it('should process state to bin generated', function () {
        const sourceFile = path.resolve(__dirname, 'example', 'test_case_hello_world.sts');
        const outputFile = path.resolve(outputPath, 'test_case_01.abc');

        const config = arkts.Config.create(['_', '--arktsconfig', configPath, '--output', outputFile, sourceFile]);
        assert.notEqual(config.instance, nullptr);

        const context = arkts.Context.createFromFile(config, sourceFile);
        assert.notEqual(context.instance, nullptr);

        context.proceedToState(arkts.ContextState.ES2PANDA_STATE_BIN_GENERATED);
        assert.equal(context.state(), arkts.ContextState.ES2PANDA_STATE_BIN_GENERATED);

        fs.accessSync(outputFile, fs.constants.R_OK);

        context.destroy();
        config.destroy();
    });

    it('should process have external sources', function () {
        const sourceFile = path.resolve(__dirname, 'example', 'test_case_import.sts');

        const config = arkts.Config.create(['_', '--arktsconfig', configPath]);
        assert.notEqual(config.instance, nullptr);

        const context = arkts.Context.createFromFile(config, sourceFile);
        assert.notEqual(context.instance, nullptr);

        context.proceedToState(arkts.ContextState.ES2PANDA_STATE_PARSED);
        assert.equal(context.state(), arkts.ContextState.ES2PANDA_STATE_PARSED);

        const program = context.program();
        assert.notEqual(context.instance, nullptr);

        const astNode = program.astNode();
        assert.notEqual(astNode.instance, nullptr);

        const externalSources = program.externalSources();
        assert.equal(externalSources.length, 1);

        const externalPrograms = externalSources[0].programs();
        assert.equal(externalPrograms.length, 1);

        assert.notEqual(externalPrograms[0].instance, nullptr);
    
        const externalAstNode = externalPrograms[0].astNode();
        assert.notEqual(externalAstNode.instance, nullptr);

        context.destroy();
        config.destroy();
    });
});
