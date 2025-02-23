#!/usr/bin/python3

import os

from .common                    import *
from .generate_from_c_api       import generateFromCApi
from .generate_from_idl_api     import generateFromIdlApi
from .inherit_map               import inheritMap
from .pre_generated             import *
from .type_decl                 import *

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

    output.tsStream().append('\n')
    output.tsStream().append('export class %s ' % name)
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

    generatedInterfaces = []
    summary = []

    for name, item in typeDeclMap.items():
        if not isinstance(item, InterfaceTypeDecl):
            continue

        if name in classes:
            continue

        found = False
        for key in classes:
            desc = TypeDesc.fromString(key)
            if name == desc.getName():
                found = True
                break

        if found:
            continue

        summary.append(generateInterface(output, typeDeclMap, item, name, None, functions, False))

    for name, base in inheritMap.items():
        desc = TypeDesc.fromString(name)
        name = makeInterfaceName(desc)
        if not base is None:
            base = makeInterfaceName(TypeDesc.fromString(base))

        onlyGenTsCode = checkIfOnlyGenTsCode(desc.getName(), generatedInterfaces)

        decl = typeDeclMap.get(desc.getName())
        summary.append(generateInterface(output, typeDeclMap, decl, name, base, functions, onlyGenTsCode))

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
    total = 0
    success = 0
    for count, suc in summary:
        total += count
        success += suc

    print('total:', total, 'success:', success, '%02.2f' % (success * 100 / total))

def generate(outputFolder, typeDeclMap, functions):
    generateEnums(outputFolder, typeDeclMap)
    generateInterfaces(outputFolder, typeDeclMap, functions)