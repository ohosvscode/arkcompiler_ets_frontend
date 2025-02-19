#!/usr/bin/python3

import os

from .common                    import *
from .generate_from_c_api       import generateFromCApi
from .generate_from_idl_api     import generateFromIdlApi
from .inherit_map               import inheritMap
from .pre_generated             import *
from .type_decl                 import *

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

def generateEnums(outputFolder, typeDeclMap):
    output = OutputStream()
    output.append(copyRightText)

    for item in typeDeclMap.values():
        if not isinstance(item, EnumTypeDecl):
            continue

        output.append('\n')
        output.append('export enum %s {\n' % item.getName())

        for key, value in item.getEnumItems():
            output.append('    %s = %d,\n' % (key, value))

        output.append('}\n')

    os.makedirs(os.path.join(outputFolder, 'src', 'generated'), mode = 0O755, exist_ok = True)
    outputFile = os.path.join(outputFolder, 'src', 'generated', 'enums.ts')
    with open(outputFile, 'w') as f:
        f.write(output.getBuffer())

def generateFunction(output, typeDeclMap, decl, function, functions, onlyGenTsCode):
    if not function.getAlias() is None:
        return generateFromIdlApi(output, typeDeclMap, decl, function, onlyGenTsCode)
    else:
        return generateFromCApi(output, typeDeclMap, decl, function, functions, onlyGenTsCode)

def generateInterface(output, typeDeclMap, decl, name, base, functions, onlyGenTsCode):
    if name == 'Config':
        return generateInterfaceConfig(output, typeDeclMap, decl)

    if name == 'Context':
        return generateInterfaceContext(output, typeDeclMap, decl)

    entity = 'interface'
    if decl is None or decl.getExtraInfo().get('Entity') == 'Class':
        entity = 'class'

    output.tsStream().append('\n')
    output.tsStream().append('export %s %s ' % (entity, name))
    if base is None:
        output.tsStream().append('extends NativeObjectWrapper {')
    else:
        output.tsStream().append('extends %s {' % base)

    total = 0
    success = 0
    if not decl is None and len(decl.getFunctions()) > 0:
        for function in decl.getFunctions():
            total += 1
            if generateFunction(output, typeDeclMap, decl, function, functions, onlyGenTsCode):
                success += 1

    output.tsStream().append('}\n')

    return total, success

def generateImportEnums(output, typeDeclMap):
    output.append('import {\n')

    for key, item in typeDeclMap.items():
        if not isinstance(item, EnumTypeDecl):
            continue
        output.append('    %s,\n' % item.getName())

    output.append('} from \'./enums\'\n')
    output.append('\n')

def checkIfOnlyGenTsCode(name, generatedInterfaces):
    if name in generatedInterfaces:
        return True

    generatedInterfaces.append(name)
    return False

def generateInterfaces(outputFolder, typeDeclMap, functions):
    # prepare output streams
    output = SourceOutput()

    # write file head
    output.tsStream().append(copyRightText)
    output.tsStream().append(tsHeadText)
    generateImportEnums(output.tsStream(), typeDeclMap)

    output.bridgeStream().append(copyRightText)
    output.bridgeStream().append(bridgeHeadText)

    output.bridgeDeclStream().append(copyRightText)
    output.bridgeDeclStream().append(bridgeDeclHeadText)

    # start generate source code
    classes = []
    classes.extend(inheritMap.keys())

    total = 0
    success = 0
    generatedInterfaces = []

    for key, item in typeDeclMap.items():
        if not isinstance(item, InterfaceTypeDecl):
            continue
    
        if item.getName() in classes:
            continue

        found = False
        for key in classes:
            desc = TypeDesc.fromString(key)
            if item.getName() == desc.getName():
                found = True
                break

        if found:
            continue

        onlyGenTsCode = checkIfOnlyGenTsCode(item.getName(), generatedInterfaces)

        m, n = generateInterface(output, typeDeclMap, item, item.getName(), None, functions, onlyGenTsCode)
        total += m
        success += n

    for name, base in inheritMap.items():
        desc = TypeDesc.fromString(name)
        name = makeInterfaceName(desc)
        if not base is None:
            base = makeInterfaceName(TypeDesc.fromString(base))

        onlyGenTsCode = checkIfOnlyGenTsCode(desc.getName(), generatedInterfaces)

        decl = typeDeclMap.get(desc.getName())
        if decl is None:
            m, n = generateInterface(output, typeDeclMap, None, name, base, functions, onlyGenTsCode)
        else:
            m, n = generateInterface(output, typeDeclMap, decl, name, base, functions, onlyGenTsCode)

        total += m
        success += n

    # write file tail
    output.bridgeStream().append(bridgeTailText)

    output.bridgeDeclStream().append(bridgeDeclTailText)

    # output source code
    os.makedirs(os.path.join(outputFolder, 'src', 'generated'), mode = 0O755, exist_ok = True)
    outputFile = os.path.join(outputFolder, 'src', 'generated', 'ets2panda.ts')
    with open(outputFile, 'w') as f:
        f.write(output.tsStream().getBuffer())

    outputFile = os.path.join(outputFolder, 'src', 'generated', 'bridge.ts')
    with open(outputFile, 'w') as f:
        f.write(output.bridgeDeclStream().getBuffer())

    os.makedirs(os.path.join(outputFolder, 'native', 'src', 'generated'), mode = 0O755, exist_ok = True)
    outputFile = os.path.join(outputFolder, 'native', 'src', 'generated', 'bridge.cc')
    with open(outputFile, 'w') as f:
        f.write(output.bridgeStream().getBuffer())

    # print function generation rate
    print('total:', total, 'success:', success, '%02.2f' % (success * 100 / total))

def generate(outputFolder, typeDeclMap, functions):
    generateEnums(outputFolder, typeDeclMap)
    generateInterfaces(outputFolder, typeDeclMap, functions)