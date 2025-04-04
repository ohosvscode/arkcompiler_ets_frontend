#!/usr/bin/python3

import re

from .common            import *
from .idl_impl_parser   import parseInterfaceNamedImplStatement, parseIdlApi
from .inherit_map       import inheritMap
from .type_decl         import *

idlTypePattern      = re.compile(r'^(\[[^\]]+\])?\s?(dictionary|interface|typedef)')
interfacePattern    = re.compile(r'^(\[[^\]]+\]|)\s?interface\s+(\w+)')
dictionaryPattern   = re.compile(r'^dictionary\s+(Es2panda|es2panda_)(\w+)\s*\{')
typedefPattern      = re.compile(r'^typedef\s+(\(.*\)|\w+)\s+(\w+)\s*;$')
enumItemPattern     = re.compile(r'^\w+\s+(\w+)\s*=\s*(\d+);$')
functionPattern     = re.compile(r'^((((virtual|inline|explicit|static)\s+)*)(.*[^\w]+)?)?(\w+)\s*\((.*)\)\s*(const)?.*$')
paramPattern        = re.compile(r'^([^=]*[^\w])(\w+)\s*(=\s*(.*))?$')
statementPattern    = re.compile(r'^(\[(\w+)\]\s+)?((static)\s+)?([^\s]+)\s+(\w+)\s*\((.*)\);.*$')

ignoredTypes = [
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

typedefMap = {
    'TypeFlag'                  : 'uint64_t',
    'VariableFlags'             : 'uint64_t',
    'ImportDeclList'            : 'ArenaVector<ImportDecl *>',
    'ExportDeclList'            : 'ArenaVector<ExportDecl *>',
    'OverloadsT'                : 'ArenaVector<MethodDefinition *>',
    'VariableMap'               : 'ArenaUnorderedMap<util::StringView, Variable *>',
    'CapturedVarsMap'           : 'ArenaUnorderedMap<varbinder::Variable *, lexer::SourcePosition>',
    'InstantiationMap'          : 'ArenaUnorderedMap<util::StringView, ETSObjectType *>',
    'PropertyMap'               : 'ArenaUnorderedMap<util::StringView, varbinder::LocalVariable *>',
    'Substitution'              : 'ArenaMap<ETSTypeParameter *, Type *>',
    'LocalExportNameMap'        : 'ArenaMultiMap<varbinder::Variable *, util::StringView>',
    'EnumMemberResult'          : 'std::variant<double, util::StringView, bool>',
    'VariableMap::size_type'    : 'uint32_t',
    'VerifierInvariants'        : 'Enum',
    'ConstScopeFindResult'      : 'ScopeFindResult',
    'ASTVisitorT'               : 'AstVisitor',
    'VerifiedType'              : 'Type *',
    'Type **'                   : 'TypeRef *',
    'checker::Type **'          : 'TypeRef *',
    'TupleSizeType'             : '_FollowCApi',
    'UType'                     : '_FollowCApi',
}

def generateWithConstructor(decl, statement, params):
    name = 'Create'

    namespace = decl.getExtraInfo().get('cpp_namespace', '')
    declName = decl.getName()

    if statement.startswith('static %s Create' % declName):
        retType = TypeDesc(namespace, declName, [], 1)

    elif statement.startswith('static %s Update' % declName):
        name = 'Update'
        retType = TypeDesc(namespace, declName, [], 1)
        params.insert(0, ParamDesc('origin', retType))

    elif statement.startswith('static es2panda_%s Create' % declName):
        retType = TypeDesc(namespace, declName, [], 1)

    elif statement.startswith('static es2panda_AstVerifier Create'):
        retType = TypeDesc(namespace, 'ASTVerifier', [], 1)

    elif statement.startswith('static es2panda_VerifierMessage Create'):
        retType = TypeDesc(namespace, 'CheckMessage', [], 1)

    else:
        raise Exception('Failed to generate constructor: %s' % statement)

    return FunctionDesc(name, True, retType, params)

def makeTypeDesc(typeString):
    desc = TypeDesc.fromString(typeString.strip())
    realType = typedefMap.get(desc.getName())
    if not realType is None:
        typeString = typeString.replace(desc.getName(), realType)
        return TypeDesc.fromString(typeString.strip())

    realType = typedefMap.get(str(desc))
    if not realType is None:
        return TypeDesc.fromString(realType)

    return desc

def parseFunction(decl, isStatic, retType, name, params, statement, extraInfo = None):
    if len(params) == 0:
        params = []
    else:
        items = params.split(',')
        params = []
        for item in items:
            result = paramPattern.findall(item)
            if len(result) != 1:
                raise Exception('Failed to parse: %s' % item)

            paramType, paramName, _, defValue = result[0]
            if len(defValue) == 0:
                defValue = None

            paramType = makeTypeDesc(paramType)
            if str(paramType) in ignoredTypes:
                continue

            params.append(ParamDesc(paramName, paramType, defValue))

    if decl.getName() in ['ETSParser', 'ETSBinder', 'ETSChecker']:
        isStatic = True

    if len(retType) == 0:
        isStatic = True
        return generateWithConstructor(decl, statement, params)
    else:
        retType = makeTypeDesc(retType)
        return FunctionDesc(name, isStatic, retType, params, extraInfo)

def parseIdlFunction(decl, statement):
    result = statementPattern.findall(statement)
    if len(result) != 1:
        raise Exception('Failed to parse: %s' % statement)

    _, extraInfo, _, isStatic, retType, name, params = result[0]
    isStatic = isStatic == 'static'

    return parseFunction(decl, isStatic, retType.strip(), name, params.strip(), statement, extraInfo)

def parseCppApiInComments(decl, statement, comments):
    idlFunction = parseIdlFunction(decl, statement)

    comments = comments[2 : -2].strip()
    if comments.startswith('[[nodiscard]]'):
        comments = comments[len('[[nodiscard]]') :].strip()

    if comments.find('[[maybe_unused]]') > 0:
        comments = comments.replace('[[maybe_unused]]', '').strip()

    result = functionPattern.findall(comments)
    if len(result) != 1:
        raise Exception('Failed to parse: %s' % comments)

    _, keywords, _, _, retType, name, params, constWord = result[0]
    isStatic = keywords.find('static') >= 0
    if constWord == 'const':
        name += 'Const'

    retType = retType.strip()
    params = params.strip()

    newFunction = parseFunction(decl, isStatic, retType, name, params, statement)
    newFunction.setDelegate(idlFunction)

    count = 0
    functionName = newFunction.getName()
    for function in decl.getFunctions():
        # skip same function will leads wrong suffix
        # if str(function) == str(newFunction):
        #     return

        if function.getName() == newFunction.getName() and function.isStatic == newFunction.isStatic:
            count += 1
            newFunction.setName(functionName + str(count))

    decl.addFunction(newFunction)

def parseInterfaceAttribute(decl, statement):
    # do not parse attribute
    pass

def parseInterfaceBody(argument, f, handleStatement):
    comments = ''

    for l in f:
        l = l.strip()
        if l.endswith('};'):
            break

        if len(l) == 0:
            continue

        if l.startswith('/*'):
            comments = readComments(l, f)
            continue

        statement = readStatement(l, f)
        handleStatement(argument, statement, comments)

def parseInterfaceNamedImpl(typeDecls, l, f):
    declMap = {}

    if not l.endswith('};'):
        parseInterfaceBody(declMap, f, parseInterfaceNamedImplStatement)

    typeDecls.extend(declMap.values())

def parseInterface(typeDecls, f, l):
    result = interfacePattern.findall(l)
    if len(result) != 1:
        raise Exception('Failed to parse: %s' % l)

    extraInfo, name = result[0]
    if len(extraInfo) > 0:
        infos = extraInfo[1 : -1].split(',')
        extraInfo = {}
        for item in infos:
            item = item.strip().split('=')
            extraInfo[item[0]] = item[1]

    else:
        extraInfo = {}

    if name == 'es2panda_Impl':
        return parseInterfaceNamedImpl(typeDecls, l, f)

    if name.startswith('es2panda_'):
        name = name[len('es2panda_') :]

    decl = InterfaceTypeDecl(name)
    decl.setExtraInfo(extraInfo)

    def parseStatement(decl, statement, comments):
        if statement.startswith('attribute'):
            parseInterfaceAttribute(decl, statement)
            return

        if comments.startswith('/*') and comments.endswith('*/'):
            parseCppApiInComments(decl, statement, comments)
            return

        _, newFunction = parseIdlApi(statement, decl.getName())
        decl.addFunction(newFunction)

    if not l.endswith('};'):
        parseInterfaceBody(decl, f, parseStatement)

    if extraInfo.get('Entity') != 'Class':
        return

    typeDecls.append(decl)

def convertToPrefix(name):
    if name.startswith('TS'):
        result = ['TS']
        name = name[2 :]
        index = 0
    elif name.startswith('ETS'):
        result = ['ETS']
        name = name[3 :]
        index = 0
    else:
        result = []
        index = -1

    for ch in name:
        if ch.isupper():
            result.append(ch)
            index += 1
        else:
            result[index] += ch.upper()

    return '_'.join(result) + '_'

def parseDictionary(typeDecls, f, l):
    result = dictionaryPattern.findall(l)
    if len(result) != 1:
        raise Exception('Failed to parse: %s' % l)

    name = result[0][1]
    decl = EnumTypeDecl(name)

    prefix = convertToPrefix(name)
    prefixLen = len(prefix)

    def parseEnumItem(decl, statement, comments):
        result = enumItemPattern.findall(statement)
        if len(result) != 1:
            raise Exception('Failed to parse: %s' % statement)

        item, value = result[0]
        if item.startswith(prefix):
            item = item[prefixLen :]

        decl.addEnumItem(item, int(value))

    if not l.endswith('};'):
        parseInterfaceBody(decl, f, parseEnumItem)

    typeDecls.append(decl)


def parseTypedef(typeDecls, f, l):
    result = typedefPattern.findall(l)
    if len(result) != 1:
        raise Exception('Failed to parse: %s' % l)

    types, name = result[0]

def parseIdlFile(filename):
    parsers = {
        "dictionary"    : parseDictionary,
        "interface"     : parseInterface,
        "typedef"       : parseTypedef,
    }

    typeDecls = []

    with open(filename, 'r') as f:
        for l in f:
            l = l.strip()
            if len(l) == 0:
                continue

            if l.startswith('/*'):
                readComments(l, f)
                continue

            result = idlTypePattern.findall(l)
            if len(result) != 1:
                raise Exception('Failed to parse: %s' % l)

            extraInfo, keyword = result[0]
            if not keyword in parsers.keys():
                raise Exception('Unknown keyword: %s' % keyword)

            pos = l.find('//')
            if pos > 0:
                l = l[: pos].strip()

            parsers[keyword](typeDecls, f, l)

    # combine same interface definition and fix interface name with namespace
    typeDeclMap = {}
    removeKeys = []

    for item in typeDecls:
        decl = typeDeclMap.get(item.getName())
        if decl is None:
            typeDeclMap[item.getName()] = item
        else:
            if not (isinstance(decl, InterfaceTypeDecl) and isinstance(item, InterfaceTypeDecl)):
                raise Exception('MUST be interface: %s' % item.getName())

            if len(decl.getFunctions()) == 0:
                typeDeclMap[item.getName()] = item
            elif item.getExtraInfo().get('cpp_namespace') is None:
                for function in item.getFunctions():
                    decl.addFunction(function)
            elif decl.getExtraInfo().get('cpp_namespace') is None:
                typeDeclMap[item.getName()] = item
                for function in decl.getFunctions():
                    item.addFunction(function)
            else:
                if not item.getName in removeKeys:
                    removeKeys.append(item.getName())

                namespaceDecl = decl.getExtraInfo().get('cpp_namespace')
                namespaceItem = item.getExtraInfo().get('cpp_namespace')

                nameDecl = item.getName() + namespaceDecl[0].upper() + namespaceDecl[1 :]
                nameItem = item.getName() + namespaceItem[0].upper() + namespaceItem[1 :]

                decl.setName(nameDecl)
                item.setName(nameItem)

                typeDeclMap[nameDecl] = decl
                typeDeclMap[nameItem] = item

    for key in removeKeys:
        typeDeclMap.pop(key)

    # check same function name with different signature in ancestors
    for name, base in inheritMap.items():
        desc = TypeDesc.fromString(name)
        decl = typeDeclMap.get(desc.getName())
        if decl is None:
            typeDeclMap[desc.getName()] = InterfaceTypeDecl(desc.getName())
            continue

        ancestors = {}

        while not base is None:
            baseDesc = TypeDesc.fromString(base)
            baseDecl = typeDeclMap.get(baseDesc.getName())
            if baseDecl is None:
                break

            for function in baseDecl.getFunctions():
                ancestors[function.getName()] = (str(function), base)

            base = inheritMap.get(base)

        for function in decl.getFunctions():
            signature, base = ancestors.get(function.getName(), (None, None))
            if signature is None:
                continue

            if str(function) == signature:
                continue

            function.setName(makeCApiName(decl.getName(), function))

    return typeDeclMap