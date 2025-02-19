#!/usr/bin/python3

from .common          import *
from .generate_common import *
from .inherit_map     import inheritMap, findBaseClass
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
        base = findBaseClass(typeName)
        if base is None:
            return NativeObjectParamConvertor(name, typeName)
        else:
            return NativeObjectParamConvertor(name, typeName, 'es2panda_%s' % base)
    elif isinstance(decl, EnumTypeDecl):
        return EnumParamConvertor(name, typeName)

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
    params = []

    returnType = makeReturnTypeConvertor(typeDeclMap, function.getReturnType())
    if returnType is None:
        generateFaultTsApi(output.tsStream(), isStatic, name, function.getReturnType(), 'Return Type')
        return False

    originParams = function.getParams()
    if isinstance(returnType, ArrayReturnConvertor):
        originParams = originParams[: -1]

    for item in originParams:
        param = makeParamConvertor(typeDeclMap, item)
        if param is None:
            generateFaultTsApi(output.tsStream(), isStatic, name, item.getType(), 'Param Type')
            return False
        params.append(param)

    if isinstance(returnType, ArrayReturnConvertor):
        params.append(ReturnSizeParamConvertor())

    if not isStatic and len(originParams) > 0 and originParams[0].getType().getName() == 'Context':
        params[0] = ThisContextParamConvertor()
    elif isStatic and len(originParams) > 0 and originParams[0].getType().getName() == 'Context':
        params[0] = NativeObjectParamConvertor('context', 'Context')

    if not isStatic:
        if decl.getName() == 'NumberLiteral':
            params[0] = ThisParamConvertor('AstNode')
        else:
            for i in range(len(params)):
                if params[i].tsTypeName == decl.getName():
                    params[i] = ThisParamConvertor(decl.getName())
                    break

    generateTsApi(output.tsStream(), isStatic, name, alias, returnType, params)
    if not onlyGenTsCode:
        generateBridgeCode(output.bridgeStream(), alias, returnType, params)
        generateBridgeInterface(output.bridgeDeclStream(), alias, returnType, params)
    return True
