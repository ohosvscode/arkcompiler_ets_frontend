#!/usr/bin/python3

copyRightText = \
'''/*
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
'''

tsHeadText = \
'''
import {
    KNativePointer,
    Wrapper,
} from '@koalaui/interop';
import {
    acceptStringResult,
    acceptStringArrayResult,
    acceptNativeObjectArrayResult,
    acceptNativeObjectSetResult,

    passString,
    passStringArray,
    passNaiveObjectArray,
    NativeObjectWrapper,
} from '../utils'
import { Bridge as bridge } from '../bridge';

type KNativePointerArray = BigUint64Array;
'''

bridgeHeadText = \
'''
#include <string>
#include <vector>

#include "common-interop.h"
#include "es2panda_lib.h"

#include "bridge_common.h"

#ifdef KOALA_INTEROP_MODULE
#undef KOALA_INTEROP_MODULE
#endif

#define KOALA_INTEROP_MODULE Es2panda

namespace Es2panda::Bridge {
'''

bridgeTailText = \
'''
} // namespace Es2panda::Bridge
'''

bridgeDeclHeadText = \
'''
import {
    KInt,
    KUInt,
    KLong,
    KDouble,
    KFloat,
    KBoolean,
    KNativePointer,
    KStringPtr as KString,
    KStringArrayPtr as KStringArray,
} from '@koalaui/interop';

type KNativePointerArray = BigUint64Array;

export class Es2panda {
'''

bridgeDeclTailText = \
'''
}
'''

configClassText = \
'''
export class Config extends Wrapper {
    static create(argv: string[]): Config {
        let _argv_ = passStringArray(argv);
        let _result_ = bridge.es2panda._CreateConfig(_argv_);
        return new Config(_result_);
    }

    get instance(): KNativePointer {
        return this.ptr;
    }

    destroy() {
        let _this_ = this.instance;
        bridge.es2panda._DestroyConfig(_this_);
    }
}
'''

configBridgeText = \
'''
static KNativePointer impl_CreateConfig(KStringArray argv)
{
    auto&& _argv_ = MakeArrayObject(argv);
    auto&& _argv_size_ = static_cast<int32_t>(_argv_.size());
    auto&& _argv_data_ = _argv_.data();
    auto&& _result_ = GetImpl()->CreateConfig(_argv_size_, _argv_data_);
    return reinterpret_cast<KNativePointer>(_result_);
}
KOALA_INTEROP_1(CreateConfig, KNativePointer, KStringArray);

static void impl_DestroyConfig(KNativePointer config)
{
    auto&& _config_ = reinterpret_cast<es2panda_Config *>(config);
    GetImpl()->DestroyConfig(_config_);
}
KOALA_INTEROP_V1(DestroyConfig, KNativePointer);
'''

configBridgeDeclText = \
'''
    _CreateConfig(argv: KStringArray): KNativePointer {
        throw new Error("Not implemented");
    }

    _DestroyConfig(config: KNativePointer) {
        throw new Error("Not implemented");
    }
'''

contextClassText = \
'''
export class Context extends Wrapper {
    private static _context: Context | undefined;

    static get current(): Context {
        if (Context._context === undefined) {
            throw new Error("MUST create context first!!!");
        }
        return Context._context;
    }

    static set current(context: Context) {
        Context._context = context;
    }

    static createFromFile(config: Config, fileName: string): Context {
        let _config_ = config.instance;
        let _fileName_ = passString(fileName);
        let _result_ = bridge.es2panda._CreateContextFromFile(_config_, _fileName_);
        let context = new Context(_result_);
        Context.current = context;
        return context;
    }

    static createFromString(config: Config, source: string, fileName: string): Context {
        let _config_ = config.instance;
        let _source_ = passString(source);
        let _fileName_ = passString(fileName);
        let _result_ = bridge.es2panda._CreateContextFromString(_config_, _source_, _fileName_);
        let context = new Context(_result_);
        Context.current = context;
        return context;
    }

    get instance(): KNativePointer {
        return this.ptr;
    }

    proceedToState(state: ContextState): Context {
        let _this_ = this.instance;
        let _state_ = state;
        let _result_ = bridge.es2panda._ProceedToState(_this_, _state_);
        return new Context(_result_);
    }

    destroy() {
        if (Context.current === this) {
            Context._context = undefined;
        }

        let _this_ = this.instance;
        bridge.es2panda._DestroyContext(_this_);
    }

    state(): ContextState {
        let _this_ = this.instance;
        return bridge.es2panda._ContextState(_this_);
    }

    errorMessage(): string {
        let _this_ = this.instance;
        let _result_ = bridge.es2panda._ContextErrorMessage(_this_);
        return acceptStringResult(_result_);
    }

    program(): Program {
        let _this_ = this.instance;
        let _result_ = bridge.es2panda._ContextProgram(_this_);
        return new Program(this.instance, _result_);
    }
}
'''

contextBridgeText = \
'''
static KNativePointer impl_CreateContextFromFile(KNativePointer config, KString& fileName)
{
    auto&& _config_ = reinterpret_cast<es2panda_Config *>(config);
    auto&& _fileName_ = MakeStringObject(fileName);
    auto&& _result_ = GetImpl()->CreateContextFromFile(_config_, _fileName_.data());
    return reinterpret_cast<KNativePointer>(_result_);
}
KOALA_INTEROP_2(CreateContextFromFile, KNativePointer, KNativePointer, KString);

static KNativePointer impl_CreateContextFromString(KNativePointer config, KString& source, KString& fileName)
{
    auto&& _config_ = reinterpret_cast<es2panda_Config *>(config);
    auto&& _source_ = MakeStringObject(source);
    auto&& _fileName_ = MakeStringObject(fileName);
    auto&& _result_ = GetImpl()->CreateContextFromString(_config_, _source_.data(), _fileName_.data());
    return reinterpret_cast<KNativePointer>(_result_);
}
KOALA_INTEROP_3(CreateContextFromString, KNativePointer, KNativePointer, KString, KString);

static KNativePointer impl_ProceedToState(KNativePointer context, KInt state)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _state_ = static_cast<es2panda_ContextState>(state);
    auto&& _result_ = GetImpl()->ProceedToState(_context_, _state_);
    return reinterpret_cast<KNativePointer>(_result_);
}
KOALA_INTEROP_2(ProceedToState, KNativePointer, KNativePointer, KInt);

static void impl_DestroyContext(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    GetImpl()->DestroyContext(_context_);
}
KOALA_INTEROP_V1(DestroyContext, KNativePointer);

static KInt impl_ContextState(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->ContextState(_context_);
    return _result_;
}
KOALA_INTEROP_1(ContextState, KInt, KNativePointer);

static KNativePointer impl_ContextErrorMessage(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->ContextErrorMessage(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(ContextErrorMessage, KNativePointer, KNativePointer);

static KNativePointer impl_ContextProgram(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->ContextProgram(_context_);
    return reinterpret_cast<KNativePointer>(_result_);
}
KOALA_INTEROP_1(ContextProgram, KNativePointer, KNativePointer);
'''

contextBridgeDeclText = \
'''
    _CreateContextFromFile(config: KNativePointer, fileName: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _CreateContextFromString(config: KNativePointer, source: KString, fileName: KString): KNativePointer {
        throw new Error("Not implemented");
    }

    _ProceedToState(context: KNativePointer, state: KInt): KNativePointer {
        throw new Error("Not implemented");
    }

    _DestroyContext(context: KNativePointer) {
        throw new Error("Not implemented");
    }

    _ContextState(context: KNativePointer): KInt {
        throw new Error("Not implemented");
    }

    _ContextErrorMessage(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }

    _ContextProgram(context: KNativePointer): KNativePointer {
        throw new Error("Not implemented");
    }
'''

def generateInterfaceConfig(output, typeDeclMap, decl):
    output.tsStream().append(configClassText)
    output.bridgeStream().append(configBridgeText)
    output.bridgeDeclStream().append(configBridgeDeclText)
    return 2, 2

def generateInterfaceContext(output, typeDeclMap, decl):
    output.tsStream().append(contextClassText)
    output.bridgeStream().append(contextBridgeText)
    output.bridgeDeclStream().append(contextBridgeDeclText)
    return 7, 7