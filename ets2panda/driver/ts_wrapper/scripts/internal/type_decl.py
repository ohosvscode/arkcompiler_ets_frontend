#!/usr/bin/python3

import re

def removePrefixOfTypeName(name):
    name = name.strip()
    if name.startswith('es2panda_'):
        name = name[len('es2panda_') :]
    elif name.startswith('Es2panda'):
        name = name[len('Es2panda') :]
    return name

class TypeDesc:
    typePattern = re.compile(r'^(const\s+)?((\w+)::)?(\w+)\s*(<(.*)>)?\s*((const)?\s*([\*\&]+)?\s*(const)?)?$')

    def fromString(typeString):
        result = TypeDesc.typePattern.findall(typeString.strip())
        if len(result) != 1:
            raise Exception('Failed to parse: %s' % typeString)

        _, _, namespace, name, _, templateString, _, _, refSign, _ = result[0]
        name = removePrefixOfTypeName(name)

        templates = []
        if len(templateString) > 0:
            for item in templateString.split(','):
                item = removePrefixOfTypeName(item)
                templates.append(TypeDesc.fromString(item))

        pointerLevel = refSign.count('*')
        return TypeDesc(namespace, name, templates, pointerLevel)

    def __init__(self, namespace, name, templates, pointerLevel):
        self.namespace = namespace
        self.name = name
        self.templates = templates
        self.pointerLevel = pointerLevel

    def __str__(self):
        typeString = self.name if len(self.namespace) == 0 else (self.namespace + '::' + self.name)
        if len(self.templates) > 0:
            templates = []
            for item in self.templates:
                templates.append(str(item))

            typeString += '<%s>' % ', '.join(templates)

        if self.pointerLevel > 0:
            typeString += ' '
            for item in range(self.pointerLevel):
                typeString += '*'

        return typeString

    def getName(self):
        return self.name

    def getNamespace(self):
        return self.namespace

    def getTemplates(self):
        return self.templates

    def getPointerLevel(self):
        return self.pointerLevel

class ParamDesc:
    tsKeyWords = ['function', 'super', 'var', 'interface', 'arguments', 'implements']

    def __init__(self, name, paramTypeDesc, defValue = None):
        if name in ParamDesc.tsKeyWords:
            self.name = '_%s_' % name
        else:
            self.name = name
        self.paramTypeDesc = paramTypeDesc
        self.defValue = defValue

    def __str__(self):
        return '%s: %s' % (self.name, str(self.paramTypeDesc))

    def getName(self):
        return self.name

    def getType(self):
        return self.paramTypeDesc

    def getDefaultValue(self):
        return self.defValue

class FunctionDesc:
    def __init__(self, name, isStatic, retTypeDesc, params, extraInfo = None):
        self.name = name
        self.isStatic = isStatic
        self.retTypeDesc = retTypeDesc
        self.params = params
        self.alias = None
        self.extraInfo = extraInfo
        self.delegate = None

    def __str__(self):
        params = []
        for param in self.params:
            params.append(str(param))

        if self.retTypeDesc is None:
            funcString = '%s(%s)' % (self.name, ', '.join(params))
        else:
            funcString = '%s(%s): %s' % (self.name, ', '.join(params), str(self.retTypeDesc))

        return funcString if not self.isStatic else 'static ' + funcString

    def setName(self, name):
        self.name = name

    def getName(self):
        return self.name

    def getReturnType(self):
        return self.retTypeDesc

    def getParams(self):
        return self.params

    def setAlias(self, alias):
        self.alias = alias

    def getAlias(self):
        return self.alias

    def getIsStatic(self):
        return self.isStatic

    def getExtraInfo(self):
        return self.extraInfo

    def setDelegate(self, delegate):
        if not isinstance(delegate, FunctionDesc):
            raise Exception('Function delegate MUST be a function')

        self.delegate = delegate

    def getDelegate(self):
        return self.delegate

class TypeDecl:
    def __init__(self, name):
        self.name = name

    def setName(self, name):
        self.name = name

    def getName(self):
        return self.name

class EnumTypeDecl(TypeDecl):
    def __init__(self, name):
        super().__init__(name)
        self.items = []

    def addEnumItem(self, item, value):
        self.items.append((item, value))

    def getEnumItems(self):
        return self.items

class InterfaceTypeDecl(TypeDecl):
    def __init__(self, name):
        super().__init__(name)
        self.extraInfo = {}
        self.functions = []
        self.attributes = []

    def setExtraInfo(self, extraInfo):
        self.extraInfo = extraInfo

    def getExtraInfo(self):
        return self.extraInfo

    def addFunction(self, function):
        self.functions.append(function)

    def getFunctions(self):
        return self.functions

    def addAttribute(self, attribute):
        self.attributes.append(attribute)

    def getAttributes(self):
        return self.attributes
