#!/usr/bin/python3

from .common          import *
from .generate_common import *
from .inherit_map     import inheritMap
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

    'void'              : ('void',      'void'    ),

    # typedef
    'TypeFlag'          : ('number',    'KUInt'   ), # KULong
    'VariableFlags'     : ('number',    'KUInt'   ), # KULong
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
    'Language',
    'ScriptExtension',
]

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

returnTypeFactoryMap = {
    'basic'     : lambda types  : lambda : ReturnConvertor(types[0], types[1]),
    'string'    : lambda        : lambda : StringReturnConvertor(),
    'native'    : lambda tsType : lambda : NativeObjectReturnConvertor(tsType),
    'enum'      : lambda tsType : lambda : ReturnConvertor(tsType, 'KInt'),
    'miss'      : lambda        : lambda : None,
    'array'     : returnArrayParamFactoryMap,
    'set'       : returnArrayParamFactoryMap,
}

collectionMap = {
    'ArenaVector'   : ('array', 1),
    'vector'        : ('array', 1),
    'ArenaSet'      : ('set',   1),
    'ArenaMap'      : ('map',   2),
}

def makeNameWithNamespace(classDecl, desc):
    namespace = desc.getNamespace()
    if namespace is None or len(namespace) == 0:
        namespace = classDecl.getExtraInfo().get('cpp_namespace')

    if not namespace is None and len(namespace) > 0:
        return desc.getName() + namespace[0].upper() + namespace[1 :]

    return None

def typeConvertorFactory(desc, classDecl, typeDeclMap, factoryMap):
    name = desc.getName()
    result = collectionMap.get(name)
    if not result is None:
        collectionType, templateSize = result
        templates = desc.getTemplates()
        if len(templates) != templateSize:
            raise Exception('%s should only have %d templates: %s' % (collectionType, templateSize, str(desc)))

        subFactoryMap = factoryMap.get(collectionType)
        if subFactoryMap is None:
            return factoryMap.get('miss')()

        return typeConvertorFactory(templates[0], classDecl, typeDeclMap, subFactoryMap)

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

def makeParamConvertor(classDecl, typeDeclMap, param):
    factory = typeConvertorFactory(param.getType(), classDecl, typeDeclMap, paramFactoryMap)
    return factory(param.getName())

def makeReturnTypeConvertor(classDecl, typeDeclMap, desc):
    factory = typeConvertorFactory(desc, classDecl, typeDeclMap, returnTypeFactoryMap)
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

    returnType = makeReturnTypeConvertor(decl, typeDeclMap, function.getReturnType())
    if returnType is None:
        generateFaultTsApi(output.tsStream(), isStatic, name, function.getReturnType(), 'Return Type')
        return False

    # Visit all parameters of this function
    params = []
    for item in function.getParams():
        if str(item.getType()) in ignoredType:
            continue

        param = makeParamConvertor(decl, typeDeclMap, item)
        if param is None:
            generateFaultTsApi(output.tsStream(), isStatic, name, item.getType(), 'Param Type')
            return False

        params.append(param)

        # Add size parameter after array parameter
        if isinstance(param, ArrayParamConvertor):
            params.append(param.createSizeConvertor())

    # Add return size parameter at end of the parameter list
    if isinstance(returnType, ArrayReturnConvertor):
        params.append(ReturnSizeParamConvertor())

    if isStatic:
        # Add context parameter at start of the parameter list
        params.insert(0, ImplicitContextParamConvertor())
    else:
        # Add context and this parameters at start of parameter list
        params.insert(0, ThisParamConvertor(interfaceName))
        params.insert(0, ThisContextParamConvertor())

    _, _, paramsCApi = functionCApi
    if isStatic and len(paramsCApi) > 1 and paramsCApi[1][1] == 'classInstance':
        params.insert(1, NullNativeObjectParamConvertor())

    if len(params) != len(paramsCApi):
        generateFaultTsApi(output.tsStream(), isStatic, name, function, 'ERROR: parameters not matched')
        return False

    generateTsApi(output.tsStream(), isStatic, name, nameCApi, returnType, params)
    if not onlyGenTsCode:
        generateBridgeCode(output.bridgeStream(), nameCApi, returnType, params)
        generateBridgeInterface(output.bridgeDeclStream(), nameCApi, returnType, params)
    return True
