#!/usr/bin/python3

from .common          import *
from .generate_common import *
from .inherit_map     import inheritMap
from .type_decl       import *

basicTypeMap = {
    'char *'            : ('string',    'KString' ),
    'const char *'      : ('string',    'KString' ),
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

    'void'              : ('void',      'void'    ),
}

arrayParamFactoryMap = {
    'basic'     : lambda types  : lambda name: None,
    'string'    : lambda        : lambda name: StringArrayParamConvertor(name),
    'native'    : lambda tsType : lambda name: NativeObjectArrayParamConvertor(name, tsType),
    'enum'      : lambda tsType : lambda name: None,
    'miss'      : lambda        : lambda name: None,
}

paramFactoryMap = {
    'basic'     : lambda types  : lambda name: ParamConvertor(name, types[0], types[1]),
    'string'    : lambda        : lambda name: StringParamConvertor(name),
    'native'    : lambda tsType : lambda name: NativeObjectParamConvertor(name, tsType),
    'enum'      : lambda tsType : lambda name: EnumParamConvertor(name, tsType),
    'miss'      : lambda        : lambda name: None,
    'array'     : arrayParamFactoryMap,
}

returnArrayParamFactoryMap = {
    'basic'     : lambda types  : lambda : None,
    'string'    : lambda        : lambda : StringArrayReturnConvertor(),
    'native'    : lambda tsType : lambda : NativeObjectArrayReturnConvertor(tsType),
    'enum'      : lambda tsType : lambda : None,
    'miss'      : lambda        : lambda : None,
}

returnSetParamFactoryMap = {
    'basic'     : lambda types  : lambda : None,
    'string'    : lambda        : lambda : None,
    'native'    : lambda tsType : lambda : NativeObjectSetReturnConvertor(tsType),
    'enum'      : lambda tsType : lambda : None,
    'miss'      : lambda        : lambda : None,
}

returnTypeFactoryMap = {
    'basic'     : lambda types  : lambda : ReturnConvertor(types[0], types[1]),
    'string'    : lambda        : lambda : StringReturnConvertor(),
    'native'    : lambda tsType : lambda : NativeObjectReturnConvertor(tsType),
    'enum'      : lambda tsType : lambda : ReturnConvertor(tsType, 'KInt'),
    'miss'      : lambda        : lambda : None,
    'array'     : returnArrayParamFactoryMap,
    'set'       : returnSetParamFactoryMap,
}

templateMap = {
    'ArenaVector'       : ('array',     1),
    'vector'            : ('array',     1),
    'ArenaSet'          : ('set',       1),
    'ArenaMap'          : ('map',       2),
    'ArenaUnorderedMap' : ('map',       2),
    'ArenaMultiMap'     : ('multi-map', 2),
    'pair'              : ('pair',      2),
    'variant'           : ('variant',  -1),
}

def makeNameWithNamespace(classDecl, desc):
    namespace = desc.getNamespace()
    if namespace is None or len(namespace) == 0:
        namespace = classDecl.getExtraInfo().get('cpp_namespace')

    if not namespace is None and len(namespace) > 0:
        return desc.getName() + namespace[0].upper() + namespace[1 :]

    return None

def typeConvertorFactory(desc, classDecl, typeDeclMap, factoryMap, cApiType = None):
    name = desc.getName()
    result = templateMap.get(name)
    if not result is None:
        collectionType, templateSize = result
        templates = desc.getTemplates()
        if templateSize >= 0 and len(templates) != templateSize:
            raise Exception('%s should only have %d templates: %s' % (collectionType, templateSize, str(desc)))

        subFactoryMap = factoryMap.get(collectionType)
        if subFactoryMap is None:
            return factoryMap.get('miss')()

        return typeConvertorFactory(templates[0], classDecl, typeDeclMap, subFactoryMap)

    if name == '_FollowCApi':
        return typeConvertorFactory(TypeDesc.fromString(cApiType), classDecl, typeDeclMap, factoryMap)

    typeName = makeInterfaceName(desc)
    decl = typeDeclMap.get(name)
    if isinstance(decl, InterfaceTypeDecl) and desc.getPointerLevel() <= 1:
        return factoryMap.get('native')(typeName)

    if isinstance(decl, EnumTypeDecl):
        return factoryMap.get('enum')(typeName)

    alias = makeNameWithNamespace(classDecl, desc)
    if not alias is None:
        decl = typeDeclMap.get(alias)
        if isinstance(decl, InterfaceTypeDecl) and desc.getPointerLevel() <= 1:
            return factoryMap.get('native')(alias)

    result = basicTypeMap.get(name)
    if result is None:
        result = basicTypeMap.get(str(desc))
        if result is None:
            return factoryMap.get('miss')()

    if result[0] == 'string':
        return factoryMap.get('string')()

    return factoryMap.get('basic')(result)

def makeParamConvertor(param, cApiType, classDecl, typeDeclMap):
    factory = typeConvertorFactory(param.getType(), classDecl, typeDeclMap, paramFactoryMap, cApiType)
    return factory(param.getName())

def makeReturnTypeConvertor(desc, cApiType, classDecl, typeDeclMap):
    factory = typeConvertorFactory(desc, classDecl, typeDeclMap, returnTypeFactoryMap, cApiType)
    return factory()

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

    retTypeCApi, _, paramsCApi = functionCApi
    params = []

    if isStatic:
        # Add context parameter at start of the parameter list
        params.append(ImplicitContextParamConvertor())

        if len(paramsCApi) > 1 and paramsCApi[1][1] == 'classInstance':
            params.append(NullNativeObjectParamConvertor())

    else:
        # Add context and this parameters at start of parameter list
        params.append(ThisContextParamConvertor())
        params.append(ThisParamConvertor(interfaceName))

    # Visit all parameters of this function
    for item in function.getParams():
        param = makeParamConvertor(item, paramsCApi[len(params)][0], decl, typeDeclMap)
        if param is None:
            generateFaultTsApi(output.tsStream(), isStatic, name, item.getType(), 'Param Type')
            return False

        param.addToParamsArray(params)

    # Visit return type of this function
    returnType = makeReturnTypeConvertor(function.getReturnType(), retTypeCApi, decl, typeDeclMap)
    if returnType is None:
        generateFaultTsApi(output.tsStream(), isStatic, name, function.getReturnType(), 'Return Type')
        return False

    # Add return size parameter at end of the parameter list
    if isinstance(returnType, ArrayReturnConvertor):
        ReturnSizeParamConvertor().addToParamsArray(params)

    if len(params) != len(paramsCApi):
        generateFaultTsApi(output.tsStream(), isStatic, name, function, 'ERROR: parameters not matched')
        return False

    generateTsApi(output.tsStream(), isStatic, name, nameCApi, returnType, params)
    if not onlyGenTsCode:
        generateBridgeCode(output.bridgeStream(), nameCApi, returnType, params)
        generateBridgeInterface(output.bridgeDeclStream(), nameCApi, returnType, params)
    return True
