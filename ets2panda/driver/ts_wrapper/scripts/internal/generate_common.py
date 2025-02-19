#!/usr/bin/python3

class ParamConvertor:
    def __init__(self, name, tsTypeName, bridgeTypeName):
        self.name = name
        self.tsTypeName = tsTypeName
        self.bridgeTypeName = bridgeTypeName

    def toTsDecl(self):
        return '%s: %s' % (self.name, self.tsTypeName)

    def toTsBody(self):
        return 'let _%s_ = %s;' % (self.name, self.name)

    def toBridgeDecl(self):
        return '%s %s' % (self.bridgeTypeName, self.name)

    def toBridgeBody(self):
        return 'auto&& _%s_ = %s;' % (self.name, self.name)

    def toBridgeInterface(self):
        return '%s: %s' % (self.name, self.bridgeTypeName)

    def toTsParam(self):
        return '_%s_' % self.name

    def toBridgeParam(self):
        return '_%s_' % self.name

    def skipAtTsDecl(self):
        return False

    def skipAtTsBody(self):
        return False

class NativeObjectParamConvertor(ParamConvertor):
    def __init__(self, name, tsTypeName, cTypeName = None):
        super().__init__(name, tsTypeName, 'KNativePointer')
        if cTypeName is None:
            self.cTypeName = 'es2panda_%s' % tsTypeName
        else:
            self.cTypeName = cTypeName

    def toTsBody(self):
        return 'let _%s_ = %s.instance;' % (self.name, self.name)

    def toBridgeBody(self):
        return 'auto&& _%s_ = reinterpret_cast<%s*>(%s);' % (self.name, self.cTypeName, self.name)

class ContextParamConvertor(NativeObjectParamConvertor):
    def __init__(self):
        super().__init__('context', 'Context')

    def toTsBody(self):
        return 'let _%s_ = Context.current.instance;' % self.name

    def toBridgeBody(self):
        return 'auto&& _%s_ = reinterpret_cast<%s*>(%s);' % (self.name, self.cTypeName, self.name)

    def skipAtTsDecl(self):
        return True

class StringParamConvertor(ParamConvertor):
    def toTsBody(self):
        return 'let _%s_ = passString(%s);' % (self.name, self.name)

    def toBridgeDecl(self):
        return '%s& %s' % (self.bridgeTypeName, self.name)

    def toBridgeBody(self):
        return 'auto&& _%s_ = MakeStringObject(%s);' % (self.name, self.name)

    def toBridgeParam(self):
        return '_%s_.data()' % self.name

class ThisParamConvertor(NativeObjectParamConvertor):
    def __init__(self, tsTypeName):
        super().__init__('instance', tsTypeName)

    def toTsBody(self):
        return 'let _instance_ = this.instance;'

class ThisContextParamConvertor(NativeObjectParamConvertor):
    def __init__(self):
        super().__init__('context', 'Context')

    def toTsBody(self):
        return 'let _context_ = this.context;'

class EnumParamConvertor(ParamConvertor):
    def __init__(self, name, tsTypeName):
        super().__init__(name, tsTypeName, 'KInt')

    def toBridgeBody(self):
        return 'auto&& _%s_ = static_cast<Es2panda%s>(%s);' % (self.name, self.tsTypeName, self.name)

class ReturnSizeParamConvertor(ParamConvertor):
    def __init__(self):
        super().__init__('resultSize', 'number', 'KInt')
    
    def toBridgeBody(self):
        return 'size_t _resultSize_ = 0;'

    def toBridgeParam(self):
        return '&_resultSize_'

    def skipAtTsDecl(self):
        return True

    def skipAtTsBody(self):
        return True

class ArrayParamConvertor(ParamConvertor):
    pass

class StringArraySizeParamConvertor(ParamConvertor):
    def __init__(self, name):
        super().__init__(name, 'number', 'KInt')

    def toBridgeBody(self):
        return 'auto&& _%sSize_ = _%s_.size();' % (self.name, self.name)

    def toBridgeParam(self):
        return '_%sSize_' % self.name

    def skipAtTsDecl(self):
        return True

    def skipAtTsBody(self):
        return True

class StringArrayParamConvertor(ArrayParamConvertor):
    def __init__(self, name):
        super().__init__(name, 'string[]', 'KStringArray')

    def toTsBody(self):
        return 'let _%s_ = passStringArray(%s);' % (self.name, self.name)

    def toBridgeBody(self):
        return 'auto&& _%s_ = MakeArrayObject(%s);' % (self.name, self.name)

    def toBridgeInterface(self):
        return '%s: %s' % (self.name, self.bridgeTypeName)

    def toTsParam(self):
        return '_%s_' % self.name

    def toBridgeParam(self):
        return '_%s_.data()' % self.name

    def createSizeConvertor(self):
        return StringArraySizeParamConvertor(self.name)

class NativeObjectArraySizeParamConvertor(ParamConvertor):
    def __init__(self, name):
        super().__init__(name, 'number', 'KInt')

    def toTsBody(self):
        return 'let _%sSize_ = %s.length;' % (self.name, self.name)

    def toBridgeDecl(self):
        return '%s %sSize' % (self.bridgeTypeName, self.name)

    def toBridgeBody(self):
        return 'auto&& _%sSize_ = %sSize;' % (self.name, self.name)

    def toBridgeInterface(self):
        return '%sSize: %s' % (self.name, self.bridgeTypeName)

    def toTsParam(self):
        return '_%sSize_' % self.name

    def toBridgeParam(self):
        return '_%sSize_' % self.name

    def skipAtTsDecl(self):
        return True

class NativeObjectArrayParamConvertor(ArrayParamConvertor):
    def __init__(self, name, tsTypeName, cTypeName = None):
        super().__init__(name, tsTypeName, 'KNativePointerArray')
        if cTypeName is None:
            self.cTypeName = 'es2panda_%s' % tsTypeName
        else:
            self.cTypeName = cTypeName

    def toTsDecl(self):
        return '%s: %s[]' % (self.name, self.tsTypeName)

    def toTsBody(self):
        return 'let _%s_ = passNaiveObjectArray(%s);' % (self.name, self.name)

    def toBridgeBody(self):
        return 'auto&& _%s_ = reinterpret_cast<%s**>(%s);' % (self.name, self.cTypeName, self.name)

    def createSizeConvertor(self):
        return NativeObjectArraySizeParamConvertor(self.name)

class ReturnConvertor:
    def __init__(self, tsTypeName, bridgeTypeName):
        self.tsTypeName = tsTypeName
        self.bridgeTypeName = bridgeTypeName

    def toTsDecl(self):
        if self.tsTypeName == 'void':
            return ''
        return ': ' + self.tsTypeName

    def toTsBody(self):
        return 'return _result_;'

    def toBridgeDecl(self):
        return self.bridgeTypeName

    def toBridgeBody(self):
        return 'return _result_;'

    def toBridgeInterface(self):
        if self.bridgeTypeName == 'void':
            return ''
        return ': %s' % self.bridgeTypeName

class NativeObjectReturnConvertor(ReturnConvertor):
    def __init__(self, tsTypeName):
        super().__init__(tsTypeName, 'KNativePointer')

    def toTsBody(self):
        if hasattr(self, 'contextFromThis') and self.contextFromThis:
            return 'return new %s(this.context, _result_);' % self.tsTypeName
        else:
            return 'return new %s(_context_, _result_);' % self.tsTypeName

    def toBridgeBody(self):
        return 'return MakeResult(_result_);'

    def setContextFromThis(self):
        self.contextFromThis = True

class StringReturnConvertor(ReturnConvertor):
    def __init__(self):
        super().__init__('string', 'KNativePointer')

    def toTsBody(self):
        return 'return acceptStringResult(_result_);'

    def toBridgeBody(self):
        return 'return MakeResult(_result_);'

class ArrayReturnConvertor(NativeObjectReturnConvertor):
    def toTsDecl(self):
        return ': %s[]' % self.tsTypeName

    def toBridgeBody(self):
        return 'return MakeResult(_result_, _resultSize_);'

class StringArrayReturnConvertor(ArrayReturnConvertor):
    def __init__(self):
        super().__init__('string')

    def toTsDecl(self):
        return ': %s[]' % self.tsTypeName

    def toTsBody(self):
        if hasattr(self, 'contextFromThis') and self.contextFromThis:
            return 'return acceptStringArrayResult(_result_);'
        else:
            return 'return acceptStringArrayResult(_result_);'

class NativeObjectArrayReturnConvertor(ArrayReturnConvertor):
    def __init__(self, tsTypeName):
        super().__init__(tsTypeName)

    def toTsBody(self):
        if hasattr(self, 'contextFromThis') and self.contextFromThis:
            return 'return acceptNativeObjectArrayResult<%s>(_result_, (instance: KNativePointer) => new %s(this.context, instance));' % (self.tsTypeName, self.tsTypeName)
        else:
            return 'return acceptNativeObjectArrayResult<%s>(_result_, (instance: KNativePointer) => new %s(_context_, instance));' % (self.tsTypeName, self.tsTypeName)

def makeAndCheckFunctionName(name):
    newName = name[0].lower() + name[1 :]
    if newName == 'name':
        newName = 'getName'
    return newName

def generateFaultTsApi(output, isStatic, name, desc, prefix):
    output.append('\n')
    if isStatic:
        output.append('    static %s() {\n' % makeAndCheckFunctionName(name))
    else:
        output.append('    %s() {\n' % makeAndCheckFunctionName(name))
    output.append('        throw new Error("%s: %s");\n' % (prefix, str(desc)))
    output.append('    }\n')

def generateTsApi(output, isStatic, name, cApiName, retType, params):
    output.append('\n')

    # Declare function
    if isStatic:
        items = params
        output.append('    static %s(' % makeAndCheckFunctionName(name))
    else:
        if isinstance(params[0], ThisParamConvertor):
            items = params[1 :]
            if isinstance(retType, NativeObjectReturnConvertor):
                retType.setContextFromThis()

        elif isinstance(params[1], ThisParamConvertor):
            items = params[2 :]
        else:
            raise Exception('Unknown this param: %s' % cApiName)

        output.append('    %s('  % makeAndCheckFunctionName(name))

    array = []
    for item in items:
        if item.skipAtTsDecl():
            continue
        array.append(item.toTsDecl())

    output.append(', '.join(array))
    output.append(')%s {\n' % retType.toTsDecl())

    # Write function body
    array = []

    for item in params:
        if item.skipAtTsBody():
            continue
        output.append('        %s\n' % item.toTsBody())
        array.append(item.toTsParam())

    # Write return statement
    if retType.tsTypeName == 'void':
        output.append('        bridge.es2panda._%s(%s);\n' % (cApiName, ', '.join(array)))
    else:
        output.append('        let _result_ = bridge.es2panda._%s(%s);\n' % (cApiName, ', '.join(array)))
        output.append('        %s\n' % retType.toTsBody())

    output.append('    }\n')

def generateBridgeCode(output, name, retType, params, staticWithInstance = False):
    output.append('\n')

    # Declare function
    output.append('static %s impl_%s(' % (retType.toBridgeDecl(), name))

    array = []
    for item in params:
        if item.skipAtTsBody():
            continue
        array.append(item.toBridgeDecl())

    output.append(', '.join(array))
    output.append(')\n')
    output.append('{\n')

    # Write function body
    array = []
    for item in params:
        output.append('    %s\n' % item.toBridgeBody())
        array.append(item.toBridgeParam())

    if staticWithInstance:
        array.insert(1, 'nullptr')

    # Write return statement
    if retType.bridgeTypeName == 'void':
        output.append('    GetImpl()->%s(%s);\n' % (name, ', '.join(array)))
    else:
        output.append('    auto&& _result_ = GetImpl()->%s(%s);\n' % (name, ', '.join(array)))
        output.append('    %s\n' % retType.toBridgeBody())

    output.append('}\n')

    # Write macro function call statement
    if retType.tsTypeName == 'void':
        array = []
        output.append('KOALA_INTEROP_V')
    else:
        array = [retType.bridgeTypeName]
        output.append('KOALA_INTEROP_')

    count = 0
    for item in params:
        if item.skipAtTsBody():
            continue
        array.append(item.bridgeTypeName)
        count += 1

    output.append('%d(%s, %s);\n' % (count, name, ', '.join(array)))

def generateBridgeInterface(output, name, retType, params):
    output.append('\n')

    array = []
    for item in params:
        if item.skipAtTsBody():
            continue
        array.append(item.toBridgeInterface())

    output.append('    _%s(%s)%s {\n' % (name, ', '.join(array), retType.toBridgeInterface()))
    output.append('        throw new Error("Not implemented");\n')
    output.append('    }\n')