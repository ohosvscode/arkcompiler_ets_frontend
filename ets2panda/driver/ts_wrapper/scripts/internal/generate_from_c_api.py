#!/usr/bin/python3

from .common          import *
from .generate_common import *
from .inherit_map     import inheritMap, findBaseClass
from .type_decl       import *

basicTypeMap = {
    'char *'            : ('string',    'KString' ),
    'const char *'      : ('string',    'KString' ),
    'std::string'       : ('string',    'KString' ),
    'std::string_view'  : ('string',    'KString' ),
    'util::StringView'  : ('string',    'KString' ),

    'string'            : ('string',    'KString' ),
    'string_view'       : ('string',    'KString' ),
    'StringView'        : ('string',    'KString' ),

    'char16_t'          : ('number',    'KInt'    ),
    'short'             : ('number',    'KInt'    ),
    'int'               : ('number',    'KInt'    ),
    'long'              : ('number',    'KInt'    ), # KLong
    'long long'         : ('number',    'KInt'    ), # KLong
    'float'             : ('number',    'KFloat'  ),
    'double'            : ('number',    'KFloat'  ), # KDouble

    'int8_t'            : ('number',    'KInt'    ),
    'int16_t'           : ('number',    'KInt'    ),
    'int32_t'           : ('number',    'KInt'    ),
    'int64_t'           : ('number',    'KInt'    ), # KLong

    'uint8_t'           : ('number',    'KUInt'   ),
    'uint16_t'          : ('number',    'KUInt'   ),
    'uint32_t'          : ('number',    'KUInt'   ),
    'uint64_t'          : ('number',    'KUInt'   ), # KULong

    'size_t'            : ('number',    'KUInt'   ), # KULong

    'bool'              : ('boolean',   'KBoolean'),

    # typedef
    # 'TypeFlag'                                      : 'number',
    # 'VariableFlags'                                 : 'number',

    # 'TupleSizeType'                                 : 'number',
}

ignoredType = [
    'ArenaAllocator *',
    'Checker *',
    'ETSChecker *',
    'checker::ETSChecker *',
    'parser::Program',
    'parser::Program *',
    'public_lib::Context',
    'public_lib::Context *',

    # 'Language',
    # 'ScriptExtension',
]

def makeParamConvertor(typeDeclMap, param):
    name = param.getName()
    typeDesc = param.getType()

    typeName = makeInterfaceName(typeDesc)

    if typeDesc.getName() == 'ArenaVector' or typeDesc.getName() == 'vector':
        templates = typeDesc.getTemplates()
        if len(templates) != 1:
            raise Exception('vector should only have one template: %s' % str(desc))

        template = templates[0]
        templateName = template.getName()
        decl = typeDeclMap.get(templateName)
        if isinstance(decl, InterfaceTypeDecl) and template.getPointerLevel() == 1:
            base = findBaseClass(templateName)
            if base is None:
                return NativeObjectArrayParamConvertor(name, templateName)
            else:
                return NativeObjectArrayParamConvertor(name, templateName, 'es2panda_%s' % base)
            return None

        namespace = template.getNamespace()
        if not namespace is None and len(namespace) > 0:
            alias = templateName + namespace[0].upper() + namespace[1 :]
            decl = typeDeclMap.get(alias)
            if isinstance(decl, InterfaceTypeDecl) and template.getPointerLevel() == 1:
                base = findBaseClass(alias)
                if base is None:
                    return NativeObjectArrayParamConvertor(name, alias)
                else:
                    return NativeObjectArrayParamConvertor(name, alias, 'es2panda_%s' % base)
                return None

        result = basicTypeMap.get(templateName)
        if not result is None and result[0] == 'string':
            return StringArrayParamConvertor(name)

        return None

    decl = typeDeclMap.get(typeDesc.getName())
    if isinstance(decl, InterfaceTypeDecl) and typeDesc.getPointerLevel() == 1:
        base = findBaseClass(typeName)
        if base is None:
            return NativeObjectParamConvertor(name, typeName)
        else:
            return NativeObjectParamConvertor(name, typeName, 'es2panda_%s' % base)
    elif isinstance(decl, EnumTypeDecl):
        return EnumParamConvertor(name, typeName)
    else:
        namespace = typeDesc.getNamespace()
        if not namespace is None and len(namespace) > 0:
            alias = typeDesc.getName() + namespace[0].upper() + namespace[1 :]
            decl = typeDeclMap.get(alias)
            if isinstance(decl, InterfaceTypeDecl) and typeDesc.getPointerLevel() == 1:
                base = findBaseClass(alias)
                if base is None:
                    return NativeObjectParamConvertor(name, alias)
                else:
                    return NativeObjectParamConvertor(name, alias, 'es2panda_%s' % base)

    result = basicTypeMap.get(typeName)
    if result is None:
        return None

    if result[0] == 'string':
        return StringParamConvertor(name, 'string', 'KString')

    return ParamConvertor(name, result[0], result[1])

def makeReturnTypeConvertor(typeDeclMap, desc):
    name = desc.getName()
    if name == 'void':
        return ReturnConvertor('void', 'void')

    if name == 'ArenaVector' or name == 'vector':
        templates = desc.getTemplates()
        if len(templates) != 1:
            raise Exception('vector should only have one template: %s' % str(desc))

        template = templates[0]
        name = template.getName()

        decl = typeDeclMap.get(name)
        if isinstance(decl, InterfaceTypeDecl):
            return NativeObjectArrayReturnConvertor(decl.getName())

        namespace = template.getNamespace()
        if not namespace is None and len(namespace) > 0:
            decl = typeDeclMap.get(name + namespace[0].upper() + namespace[1 :])
            if isinstance(decl, InterfaceTypeDecl):
                return NativeObjectArrayReturnConvertor(decl.getName())

        result = basicTypeMap.get(name)
        if result[0] == 'string':
            return StringArrayReturnConvertor()

        return None

    alias = makeInterfaceName(desc)

    decl = typeDeclMap.get(name)
    if isinstance(decl, InterfaceTypeDecl):
        return NativeObjectReturnConvertor(alias)
    elif isinstance(decl, EnumTypeDecl):
        return ReturnConvertor(alias, 'KInt')
    else:
        namespace = desc.getNamespace()
        if not namespace is None and len(namespace) > 0:
            alias = name + namespace[0].upper() + namespace[1 :]
            decl = typeDeclMap.get(alias)
            if isinstance(decl, InterfaceTypeDecl):
                return NativeObjectReturnConvertor(alias)

    result = basicTypeMap.get(name)
    if result is None:
        result = basicTypeMap.get(str(desc))
        if result is None:
            return None

    if result[0] == 'string':
        return StringReturnConvertor()

    return ReturnConvertor(result[0], result[1])

def generateFromCApi(output, typeDeclMap, decl, function, functions, onlyGenTsCode):
    isStatic = function.getIsStatic()
    name = function.getName()
    interfaceName = decl.getName()

    functionCApi = functions.get(name)
    if functionCApi is None:
        nameCApi = makeCApiName(interfaceName, function)
        functionCApi = functions.get(nameCApi)
        if functionCApi is None:
            raise Exception('Failed to find C API: %s' % nameCApi)
    else:
        nameCApi = name

    _, _, paramsCApi = functionCApi

    name = function.getName()
    params = []

    returnType = makeReturnTypeConvertor(typeDeclMap, function.getReturnType())
    if returnType is None:
        generateFaultTsApi(output.tsStream(), isStatic, name, function.getReturnType(), 'Return Type')
        return False

    for item in function.getParams():
        if str(item.getType()) in ignoredType:
            continue

        param = makeParamConvertor(typeDeclMap, item)
        if param is None:
            generateFaultTsApi(output.tsStream(), isStatic, name, item.getType(), 'Param Type')
            return False
        params.append(param)

        if isinstance(param, ArrayParamConvertor):
            params.append(param.createSizeConvertor())

    if isinstance(returnType, ArrayReturnConvertor):
        params.append(ReturnSizeParamConvertor())

    if not isStatic:
        params.insert(0, ThisParamConvertor(findBaseClass(interfaceName, interfaceName)))
        params.insert(0, ThisContextParamConvertor())
    else:
        params.insert(0, NativeObjectParamConvertor('context', 'Context'))

    staticWithInstance = False

    if len(params) != len(paramsCApi):
        if isStatic and len(paramsCApi) > 1 and paramsCApi[1][1] == 'classInstance' and len(params) + 1 == len(paramsCApi):
            staticWithInstance = True
        else:
            print(function)
            generateFaultTsApi(output.tsStream(), isStatic, name, function, 'ERROR: parameters not matched')
            return False

    generateTsApi(output.tsStream(), isStatic, name, nameCApi, returnType, params)
    if not onlyGenTsCode:
        generateBridgeCode(output.bridgeStream(), nameCApi, returnType, params, staticWithInstance)
        generateBridgeInterface(output.bridgeDeclStream(), nameCApi, returnType, params)
    return True
