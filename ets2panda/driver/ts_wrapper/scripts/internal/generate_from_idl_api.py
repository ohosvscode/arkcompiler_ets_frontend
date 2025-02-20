#!/usr/bin/python3

from .common          import *
from .generate_common import *
from .inherit_map     import inheritMap
from .type_decl       import *

basicTypeMap = {
    'i32'       : ('number',  'KInt'    ),
    'u32'       : ('number',  'KUInt'   ),
    'i64'       : ('number',  'KLong'   ),
    'u64'       : ('number',  'KLong'   ), # KULong
    'f32'       : ('number',  'KFloat'  ),
    'f64'       : ('number',  'KFloat'  ), # KDouble
    'boolean'   : ('boolean', 'KBoolean'),
    'String'    : ('string',  'KString' ),
}

def makeParamConvertor(typeDeclMap, param):
    name = param.getName()
    typeDesc = param.getType()

    typeName = typeDesc.getName()

    decl = typeDeclMap.get(typeName)
    if isinstance(decl, InterfaceTypeDecl):
        return NativeObjectParamConvertor(name, typeName)

    elif isinstance(decl, EnumTypeDecl):
        return EnumParamConvertor(name, typeName)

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
    elif name == 'String':
        return StringReturnConvertor()
    elif name == 'sequence':
        templates = desc.getTemplates()
        if len(templates) != 1:
            raise Exception('sequence should only have one template: %s' % str(desc))

        template = templates[0]
        if template.getName() in basicTypeMap.keys() or template.getName() == 'void':
            raise Exception('just support native object array for return value: %s' % str(desc))

        return NativeObjectArrayReturnConvertor(template)

    decl = typeDeclMap.get(name)
    if isinstance(decl, InterfaceTypeDecl):
        return NativeObjectReturnConvertor(name)
    elif isinstance(decl, EnumTypeDecl):
        return ReturnConvertor(name, 'KInt')

    result = basicTypeMap.get(name)
    if result is None:
        return None

    return ReturnConvertor(result[0], result[1])

def generateFromIdlApi(output, typeDeclMap, decl, function, onlyGenTsCode):
    isStatic = function.getIsStatic()
    name = function.getName()
    alias = function.getAlias()

    returnType = makeReturnTypeConvertor(typeDeclMap, function.getReturnType())
    if returnType is None:
        generateFaultTsApi(output.tsStream(), isStatic, name, function.getReturnType(), 'Return Type')
        return False

    # Do not parse last parameter, while return value is an array
    originParams = function.getParams()
    if isinstance(returnType, ArrayReturnConvertor):
        if str(originParams[-1].getType()) == 'sequence<u32>':
            originParams = originParams[: -1]

    params = []
    for item in originParams:
        param = makeParamConvertor(typeDeclMap, item)
        if param is None:
            generateFaultTsApi(output.tsStream(), isStatic, name, item.getType(), 'Param Type')
            return False
        params.append(param)

    # Add return size parameter at end of the parameter list
    if isinstance(returnType, ArrayReturnConvertor):
        params.append(ReturnSizeParamConvertor())

    if len(originParams) > 0 and str(originParams[0].getType()) == 'Context':
        if isStatic:
            params[0] = ImplicitContextParamConvertor()
        else:
            params[0] = ThisContextParamConvertor()
            params[1] = ThisParamConvertor(decl.getName())

    else:
        if not isStatic:
            params[0] = ThisParamConvertor(decl.getName())

    generateTsApi(output.tsStream(), isStatic, name, alias, returnType, params)
    if not onlyGenTsCode:
        generateBridgeCode(output.bridgeStream(), alias, returnType, params)
        generateBridgeInterface(output.bridgeDeclStream(), alias, returnType, params)
    return True
