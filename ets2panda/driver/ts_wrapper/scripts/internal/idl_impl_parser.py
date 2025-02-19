#!/usr/bin/python3

import re

from .type_decl import *

functionMap = {
    # name,                                 is static,  interface,          alias
    'CreateConfig'                       : (True,       'Config',           'Create'                            ),
    'DestroyConfig'                      : (False,      'Config',           'Destroy'                           ),
    'CreateContextFromFile'              : (True,       'Context',          'CreateFromFile'                    ),
    'CreateContextFromString'            : (True,       'Context',          'CreateFromString'                  ),
    'ProceedToState'                     : (False,      'Context',          'ProceedToState'                    ),
    'DestroyContext'                     : (False,      'Context',          'Destroy'                           ),
    'ContextState'                       : (False,      'Context',          'State'                             ),
    'ContextErrorMessage'                : (False,      'Context',          'ErrorMessage'                      ),
    'ContextProgram'                     : (False,      'Context',          'Program'                           ),
    'ProgramAst'                         : (False,      'Program',          'AstNode'                           ),
    'ProgramExternalSources'             : (False,      'Program',          'ExternalSources'                   ),
    'ExternalSourceName'                 : (False,      'ExternalSource',   'Name'                              ),
    'ExternalSourcePrograms'             : (False,      'ExternalSource',   'Programs'                          ),
    'AstNodeForEach'                     : (False,      'AstNode',          'ForEach'                           ),
    'SetNumberLiteralInt'                : (False,      'NumberLiteral',    'SetInt'                            ),
    'SetNumberLiteralLong'               : (False,      'NumberLiteral',    'SetLong'                           ),
    'SetNumberLiteralDouble'             : (False,      'NumberLiteral',    'SetDouble'                         ),
    'SetNumberLiteralFloat'              : (False,      'NumberLiteral',    'SetFloat'                          ),
    'CreateNumberLiteral'                : (True,       'NumberLiteral',    'CreateByInt'                       ),
    'CreateNumberLiteral1'               : (True,       'NumberLiteral',    'CreateByLong'                      ),
    'CreateNumberLiteral2'               : (True,       'NumberLiteral',    'CreateByDouble'                    ),
    'CreateNumberLiteral3'               : (True,       'NumberLiteral',    'CreateByFloat'                     ),
    'UpdateNumberLiteral'                : (True,       'NumberLiteral',    'UpdateByInt'                       ),
    'UpdateNumberLiteral1'               : (True,       'NumberLiteral',    'UpdateByLong'                      ),
    'UpdateNumberLiteral2'               : (True,       'NumberLiteral',    'UpdateByDouble'                    ),
    'UpdateNumberLiteral3'               : (True,       'NumberLiteral',    'UpdateByFloat'                     ),
    'AllocMemory'                        : (True,       'Utils',            'AllocMemory'                       ),
    'CreateSourcePosition'               : (True,       'SourcePosition',   'Create'                            ),
    'CreateSourceRange'                  : (True,       'SourceRange',      'Create'                            ),
    'SourcePositionIndex'                : (False,      'SourcePosition',   'Index'                             ),
    'SourcePositionLine'                 : (False,      'SourcePosition',   'Line'                              ),
    'SourceRangeStart'                   : (False,      'SourceRange',      'Start'                             ),
    'SourceRangeEnd'                     : (False,      'SourceRange',      'End'                               ),
    'LogTypeError'                       : (True,       'Utils',            'LogTypeError'                      ),
    'LogWarning'                         : (True,       'Utils',            'LogWarning'                        ),
    'LogSyntaxError'                     : (True,       'Utils',            'LogSyntaxError'                    ),
    'AstNodeFindNearestScope'            : (False,      'AstNode',          'FindNearestScope'                  ),
    'AstNodeRebind'                      : (False,      'AstNode',          'Rebind'                            ),
    'AstNodeRecheck'                     : (False,      'AstNode',          'Recheck'                           ),
    'Es2pandaEnumFromString'             : (True,       'Utils',            'Es2pandaEnumFromString'            ),
    'Es2pandaEnumToString'               : (True,       'Utils',            'Es2pandaEnumToString'              ),
    'AstNodeName'                        : (False,      'AstNode',          'Name'                              ),
}

functionPattern = re.compile(r'^(.*)\s+(\w+)\s*\((.*)\);.*$')
paramPattern    = re.compile(r'^(.*)\s+(\w+)$')

def parseIdlApi(statement, interfaceName = None):
    result = functionPattern.findall(statement)
    if len(result) != 1:
        raise Exception('Failed to parse: %s' % statement)

    retType, name, paramString = result[0]
    params = []
    for item in paramString.split(','):
        item = item.strip()
        result = paramPattern.findall(item)
        if len(result) != 1:
            raise Exception('Failed to parse: %s' % item)

        paramType, paramName = result[0]
        paramType = removePrefixOfTypeName(paramType)
        params.append(ParamDesc(paramName, TypeDesc.fromString(paramType)))

    retType = removePrefixOfTypeName(retType)
    retType = TypeDesc.fromString(retType.strip())
    alias = name

    if interfaceName is None:
        if name in functionMap.keys():
            isStatic, interfaceName, name = functionMap[name]
        elif name.startswith('Is') and len(params) == 1 and params[0].getType().getName() == 'AstNode':
            isStatic = False
            interfaceName = 'AstNode'
        elif name.startswith('TypeIs') and len(params) == 1 and params[0].getType().getName() == 'Type':
            isStatic = False
            interfaceName = 'Type'
            name = name[len(interfaceName) :]
        elif name.startswith('ScopeIs') and len(params) == 1 and params[0].getType().getName() == 'Scope':
            isStatic = False
            interfaceName = 'Scope'
            name = name[len(interfaceName) :]
        elif name.startswith('VariableIs') and len(params) == 1 and params[0].getType().getName() == 'Variable':
            isStatic = False
            interfaceName = 'Variable'
            name = name[len(interfaceName) :]
        else:
            isStatic = True
            interfaceName = 'Utils'
    else:
        isStatic = False

    newFunction = FunctionDesc(name, isStatic, retType, params)
    newFunction.setAlias(alias)

    return interfaceName, newFunction

def parseInterfaceNamedImplStatement(declMap, statement, comments):
    interfaceName, newFunction = parseIdlApi(statement)

    interface = declMap.get(interfaceName)
    if interface is None:
        interface = InterfaceTypeDecl(interfaceName)
        interface.setExtraInfo({'Entity': 'Class'})
        declMap[interfaceName] = interface

    interface.addFunction(newFunction)
