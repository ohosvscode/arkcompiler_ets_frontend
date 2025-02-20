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
            return NativeObjectArrayParamConvertor(name, templateName)

        namespace = template.getNamespace()
        if not namespace is None and len(namespace) > 0:
            alias = templateName + namespace[0].upper() + namespace[1 :]
            decl = typeDeclMap.get(alias)
            if isinstance(decl, InterfaceTypeDecl) and template.getPointerLevel() == 1:
                return NativeObjectArrayParamConvertor(name, alias)

        result = basicTypeMap.get(templateName)
        if not result is None and result[0] == 'string':
            return StringArrayParamConvertor(name)

        return None

    decl = typeDeclMap.get(typeDesc.getName())
    if isinstance(decl, InterfaceTypeDecl) and typeDesc.getPointerLevel() == 1:
        return NativeObjectParamConvertor(name, typeName)

    elif isinstance(decl, EnumTypeDecl):
        return EnumParamConvertor(name, typeName)

    else:
        namespace = typeDesc.getNamespace()
        if not namespace is None and len(namespace) > 0:
            alias = typeDesc.getName() + namespace[0].upper() + namespace[1 :]
            decl = typeDeclMap.get(alias)
            if isinstance(decl, InterfaceTypeDecl) and typeDesc.getPointerLevel() == 1:
                return NativeObjectParamConvertor(name, alias)

    result = basicTypeMap.get(typeName)
    if result is None:
        return None

    if result[0] == 'string':
        return StringParamConvertor(name)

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

    returnType = makeReturnTypeConvertor(typeDeclMap, function.getReturnType())
    if returnType is None:
        generateFaultTsApi(output.tsStream(), isStatic, name, function.getReturnType(), 'Return Type')
        return False

    # Visit all parameters of this function
    params = []
    for item in function.getParams():
        if str(item.getType()) in ignoredType:
            continue

        param = makeParamConvertor(typeDeclMap, item)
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
    if len(params) != len(paramsCApi):
        if isStatic and len(paramsCApi) > 1 and paramsCApi[1][1] == 'classInstance' and len(params) + 1 == len(paramsCApi):
            params.insert(1, NullNativeObjectParamConvertor())
        else:
            generateFaultTsApi(output.tsStream(), isStatic, name, function, 'ERROR: parameters not matched')
            return False

    generateTsApi(output.tsStream(), isStatic, name, nameCApi, returnType, params)
    if not onlyGenTsCode:
        generateBridgeCode(output.bridgeStream(), nameCApi, returnType, params)
        generateBridgeInterface(output.bridgeDeclStream(), nameCApi, returnType, params)
    return True
