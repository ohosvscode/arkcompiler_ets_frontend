#!/usr/bin/python3

inheritMap = {
    # ASTVerifier
    'ASTVerifier'                                                    : None,

    # AstDumper
    'AstDumper'                                                      : None,

    # AstNode
    'AstNode'                                                        : None,
    'Annotated<AstNode>'                                             : 'AstNode',
    'AnnotationAllowed<AstNode>'                                     : 'AstNode',
    'Statement'                                                      : 'AstNode',
    'TSMethodSignature'                                              : 'AstNode',
    'Typed<AstNode>'                                                 : 'AstNode',
    'AnnotatedAstNode'                                               : 'Annotated<AstNode>',
    'ScriptFunction'                                                 : 'AnnotationAllowed<AstNode>',
    'Annotated<Statement>'                                           : 'Statement',
    'AnnotationAllowed<Statement>'                                   : 'Statement',
    'AnnotationDeclaration'                                          : 'Statement',
    'AnnotationUsageIr'                                              : 'Statement',
    'AssertStatement'                                                : 'Statement',
    'BlockStatement'                                                 : 'Statement',
    'BreakStatement'                                                 : 'Statement',
    'ClassDeclaration'                                               : 'Statement',
    'ContinueStatement'                                              : 'Statement',
    'DebuggerStatement'                                              : 'Statement',
    'Decorator'                                                      : 'Statement',
    'ETSPackageDeclaration'                                          : 'Statement',
    'ETSReExportDeclaration'                                         : 'Statement',
    'ETSStructDeclaration'                                           : 'Statement',
    'EmptyStatement'                                                 : 'Statement',
    'ExportAllDeclaration'                                           : 'Statement',
    'ExportDefaultDeclaration'                                       : 'Statement',
    'ExportNamedDeclaration'                                         : 'Statement',
    'ExportSpecifier'                                                : 'Statement',
    'ExpressionStatement'                                            : 'Statement',
    'IfStatement'                                                    : 'Statement',
    'ImportDeclaration'                                              : 'Statement',
    'ImportDefaultSpecifier'                                         : 'Statement',
    'ImportNamespaceSpecifier'                                       : 'Statement',
    'ImportSpecifier'                                                : 'Statement',
    'LabelledStatement'                                              : 'Statement',
    'LoopStatement'                                                  : 'Statement',
    'ReturnStatement'                                                : 'Statement',
    'SwitchCaseStatement'                                            : 'Statement',
    'SwitchStatement'                                                : 'Statement',
    'TSEnumMember'                                                   : 'Statement',
    'TSImportEqualsDeclaration'                                      : 'Statement',
    'TSModuleBlock'                                                  : 'Statement',
    'TSModuleDeclaration'                                            : 'Statement',
    'ThrowStatement'                                                 : 'Statement',
    'TryStatement'                                                   : 'Statement',
    'Typed<Statement>'                                               : 'Statement',
    'TypedAstNode'                                                   : 'Typed<AstNode>',
    'AnnotatedStatement'                                             : 'Annotated<Statement>',
    'TSPropertySignature'                                            : 'AnnotatedAstNode',
    'FunctionDeclaration'                                            : 'AnnotationAllowed<Statement>',
    'VariableDeclaration'                                            : 'AnnotationAllowed<Statement>',
    'AnnotationAllowed<BlockStatement>'                              : 'BlockStatement',
    'ETSImportDeclaration'                                           : 'ImportDeclaration',
    'DoWhileStatement'                                               : 'LoopStatement',
    'ForInStatement'                                                 : 'LoopStatement',
    'ForOfStatement'                                                 : 'LoopStatement',
    'ForUpdateStatement'                                             : 'LoopStatement',
    'WhileStatement'                                                 : 'LoopStatement',
    'TypedStatement'                                                 : 'Typed<Statement>',
    'AnnotationAllowed<TypedAstNode>'                                : 'TypedAstNode',
    'Expression'                                                     : 'TypedAstNode',
    'TSIndexSignature'                                               : 'TypedAstNode',
    'TSSignatureDeclaration'                                         : 'TypedAstNode',
    'TSTypeAliasDeclaration'                                         : 'AnnotatedStatement',
    'ETSModule'                                                      : 'AnnotationAllowed<BlockStatement>',
    'ClassDefinition'                                                : 'AnnotationAllowed<TypedAstNode>',
    'Annotated<Expression>'                                          : 'Expression',
    'AnnotationAllowed<Expression>'                                  : 'Expression',
    'AssignmentExpression'                                           : 'Expression',
    'AwaitExpression'                                                : 'Expression',
    'BinaryExpression'                                               : 'Expression',
    'BlockExpression'                                                : 'Expression',
    'ChainExpression'                                                : 'Expression',
    'ClassExpression'                                                : 'Expression',
    'ConditionalExpression'                                          : 'Expression',
    'ETSClassLiteral'                                                : 'Expression',
    'ETSLaunchExpression'                                            : 'Expression',
    'ETSNewArrayInstanceExpression'                                  : 'Expression',
    'ETSNewClassInstanceExpression'                                  : 'Expression',
    'ETSNewMultiDimArrayInstanceExpression'                          : 'Expression',
    'FunctionExpression'                                             : 'Expression',
    'ImportExpression'                                               : 'Expression',
    'Literal'                                                        : 'Expression',
    'MaybeOptionalExpression'                                        : 'Expression',
    'MetaProperty'                                                   : 'Expression',
    'NewExpression'                                                  : 'Expression',
    'OmittedExpression'                                              : 'Expression',
    'PrefixAssertionExpression'                                      : 'Expression',
    'Property'                                                       : 'Expression',
    'SequenceExpression'                                             : 'Expression',
    'SuperExpression'                                                : 'Expression',
    'TSClassImplements'                                              : 'Expression',
    'TSExternalModuleReference'                                      : 'Expression',
    'TSInterfaceBody'                                                : 'Expression',
    'TSInterfaceHeritage'                                            : 'Expression',
    'TSNonNullExpression'                                            : 'Expression',
    'TSParameterProperty'                                            : 'Expression',
    'TSQualifiedName'                                                : 'Expression',
    'TSTypeParameter'                                                : 'Expression',
    'TSTypeParameterDeclaration'                                     : 'Expression',
    'TSTypeParameterInstantiation'                                   : 'Expression',
    'TaggedTemplateExpression'                                       : 'Expression',
    'TemplateElement'                                                : 'Expression',
    'TemplateLiteral'                                                : 'Expression',
    'ThisExpression'                                                 : 'Expression',
    'TypeNode'                                                       : 'Expression',
    'TypeofExpression'                                               : 'Expression',
    'UnaryExpression'                                                : 'Expression',
    'UpdateExpression'                                               : 'Expression',
    'YieldExpression'                                                : 'Expression',
    'AnnotationAllowed<TypedStatement>'                              : 'TypedStatement',
    'CatchClause'                                                    : 'TypedStatement',
    'ClassElement'                                                   : 'TypedStatement',
    'TSEnumDeclaration'                                              : 'TypedStatement',
    'VariableDeclarator'                                             : 'TypedStatement',
    'AnnotatedExpression'                                            : 'Annotated<Expression>',
    'ArrowFunctionExpression'                                        : 'AnnotationAllowed<Expression>',
    'ETSParameterExpression'                                         : 'AnnotationAllowed<Expression>',
    'TSInterfaceDeclaration'                                         : 'AnnotationAllowed<TypedStatement>',
    'AnnotationAllowed<ClassElement>'                                : 'ClassElement',
    'ClassStaticBlock'                                               : 'ClassElement',
    'MethodDefinition'                                               : 'ClassElement',
    'BigIntLiteral'                                                  : 'Literal',
    'BooleanLiteral'                                                 : 'Literal',
    'CharLiteral'                                                    : 'Literal',
    'NullLiteral'                                                    : 'Literal',
    'NumberLiteral'                                                  : 'Literal',
    'RegExpLiteral'                                                  : 'Literal',
    'StringLiteral'                                                  : 'Literal',
    'UndefinedLiteral'                                               : 'Literal',
    'CallExpression'                                                 : 'MaybeOptionalExpression',
    'MemberExpression'                                               : 'MaybeOptionalExpression',
    'ETSFunctionTypeIr'                                              : 'TypeNode',
    'ETSNullTypeIr'                                                  : 'TypeNode',
    'ETSPrimitiveType'                                               : 'TypeNode',
    'ETSTuple'                                                       : 'TypeNode',
    'ETSTypeReference'                                               : 'TypeNode',
    'ETSTypeReferencePart'                                           : 'TypeNode',
    'ETSUndefinedTypeIr'                                             : 'TypeNode',
    'ETSUnionTypeIr'                                                 : 'TypeNode',
    'ETSWildcardType'                                                : 'TypeNode',
    'NamedType'                                                      : 'TypeNode',
    'OpaqueTypeNode'                                                 : 'TypeNode',
    'TSAnyKeyword'                                                   : 'TypeNode',
    'TSArrayType'                                                    : 'TypeNode',
    'TSBigintKeyword'                                                : 'TypeNode',
    'TSBooleanKeyword'                                               : 'TypeNode',
    'TSConditionalType'                                              : 'TypeNode',
    'TSConstructorType'                                              : 'TypeNode',
    'TSFunctionType'                                                 : 'TypeNode',
    'TSImportType'                                                   : 'TypeNode',
    'TSIndexedAccessType'                                            : 'TypeNode',
    'TSInferType'                                                    : 'TypeNode',
    'TSIntersectionType'                                             : 'TypeNode',
    'TSLiteralType'                                                  : 'TypeNode',
    'TSMappedType'                                                   : 'TypeNode',
    'TSNamedTupleMember'                                             : 'TypeNode',
    'TSNeverKeyword'                                                 : 'TypeNode',
    'TSNullKeyword'                                                  : 'TypeNode',
    'TSNumberKeyword'                                                : 'TypeNode',
    'TSObjectKeyword'                                                : 'TypeNode',
    'TSParenthesizedType'                                            : 'TypeNode',
    'TSStringKeyword'                                                : 'TypeNode',
    'TSThisType'                                                     : 'TypeNode',
    'TSTupleType'                                                    : 'TypeNode',
    'TSTypeLiteral'                                                  : 'TypeNode',
    'TSTypeOperator'                                                 : 'TypeNode',
    'TSTypePredicate'                                                : 'TypeNode',
    'TSTypeQuery'                                                    : 'TypeNode',
    'TSTypeReference'                                                : 'TypeNode',
    'TSUndefinedKeyword'                                             : 'TypeNode',
    'TSUnionType'                                                    : 'TypeNode',
    'TSUnknownKeyword'                                               : 'TypeNode',
    'TSVoidKeyword'                                                  : 'TypeNode',
    'ArrayExpression'                                                : 'AnnotatedExpression',
    'Identifier'                                                     : 'AnnotatedExpression',
    'ObjectExpression'                                               : 'AnnotatedExpression',
    'SpreadElement'                                                  : 'AnnotatedExpression',
    'TSAsExpression'                                                 : 'AnnotatedExpression',
    'TSTypeAssertion'                                                : 'AnnotatedExpression',
    'ClassProperty'                                                  : 'AnnotationAllowed<ClassElement>',
    'DirectEvalExpression'                                           : 'CallExpression',

    # BoundContext
    'BoundContext'                                                   : None,

    # CheckMessage
    'CheckMessage'                                                   : None,

    # CheckerContext
    'CheckerContext'                                                 : None,

    # CodeGen
    'CodeGen'                                                        : None,
    'ETSGen'                                                         : 'CodeGen',
    'PandaGen'                                                       : 'CodeGen',

    # Decl
    'Decl'                                                           : None,
    'AnnotationDecl'                                                 : 'Decl',
    'AnnotationUsageVarbinder'                                       : 'Decl',
    'ClassDecl'                                                      : 'Decl',
    'ConstDecl'                                                      : 'Decl',
    'EnumDecl'                                                       : 'Decl',
    'EnumLiteralDecl'                                                : 'Decl',
    'ExportDecl'                                                     : 'Decl',
    'ImportDecl'                                                     : 'Decl',
    'LabelDecl'                                                      : 'Decl',
    'LetDecl'                                                        : 'Decl',
    'MethodDecl'                                                     : 'Decl',
    'MultiDecl<ScriptFunction>'                                      : 'Decl',
    'MultiDecl<TSInterfaceDeclaration>'                              : 'Decl',
    'NameSpaceDecl'                                                  : 'Decl',
    'ParameterDecl'                                                  : 'Decl',
    'PropertyDecl'                                                   : 'Decl',
    'ReadonlyDecl'                                                   : 'Decl',
    'TypeAliasDecl'                                                  : 'Decl',
    'TypeParameterDecl'                                              : 'Decl',
    'VarDecl'                                                        : 'Decl',
    'FunctionDecl'                                                   : 'MultiDecl<ScriptFunction>',
    'InterfaceDecl'                                                  : 'MultiDecl<TSInterfaceDeclaration>',

    # ETSBinder
    'ETSBinder'                                                      : None,

    # ETSChecker
    'ETSChecker'                                                     : None,

    # ETSParser
    'ETSParser'                                                      : None,

    # FunctionSignature
    'FunctionSignature'                                              : None,

    # GlobalTypesHolder
    'GlobalTypesHolder'                                              : None,

    # ImportSource
    'ImportSource'                                                   : None,

    # RecordTable
    'RecordTable'                                                    : None,

    # ResolveResult
    'ResolveResult'                                                  : None,

    # Scope
    'Scope'                                                          : None,
    'LocalScope'                                                     : 'Scope',
    'ParamScope'                                                     : 'Scope',
    'VariableScope'                                                  : 'Scope',
    'LocalScopeWithTypeAlias'                                        : 'LocalScope',
    'AnnotationParamScope'                                           : 'ParamScope',
    'CatchParamScope'                                                : 'ParamScope',
    'FunctionParamScope'                                             : 'ParamScope',
    'LoopDeclarationScope'                                           : 'VariableScope',
    'LoopScope'                                                      : 'VariableScope',
    'ScopeWithParamScope<LocalScopeWithTypeAlias, CatchParamScope>'  : 'CatchParamScope',
    'ScopeWithParamScope<VariableScope, FunctionParamScope>'         : 'FunctionParamScope',
    'ClassScope'                                                     : 'LocalScopeWithTypeAlias',
    'AnnotationScope'                                                : 'ClassScope',
    'CatchScope'                                                     : 'ScopeWithParamScope<LocalScopeWithTypeAlias, CatchParamScope>',
    'FunctionScope'                                                  : 'ScopeWithParamScope<VariableScope, FunctionParamScope>',
    'GlobalScope'                                                    : 'FunctionScope',
    'ModuleScope'                                                    : 'GlobalScope',

    # Signature
    'Signature'                                                      : None,

    # SrcDumper
    'SrcDumper'                                                      : None,

    # Type
    'Type'                                                           : None,
    'AnyType'                                                        : 'Type',
    'ArrayType'                                                      : 'Type',
    'BigintLiteralType'                                              : 'Type',
    'BigintType'                                                     : 'Type',
    'BooleanLiteralType'                                             : 'Type',
    'BooleanType'                                                    : 'Type',
    'ByteType'                                                       : 'Type',
    'CharType'                                                       : 'Type',
    'DoubleType'                                                     : 'Type',
    'ETSArrayType'                                                   : 'Type',
    'ETSBooleanType'                                                 : 'Type',
    'ETSEnumType'                                                    : 'Type',
    'ETSExtensionFuncHelperType'                                     : 'Type',
    'ETSFunctionTypeChecker'                                         : 'Type',
    'ETSNonNullishType'                                              : 'Type',
    'ETSNullTypeChecker'                                             : 'Type',
    'ETSObjectType'                                                  : 'Type',
    'ETSTypeParameter'                                               : 'Type',
    'ETSUndefinedTypeChecker'                                        : 'Type',
    'ETSUnionTypeChecker'                                            : 'Type',
    'ETSVoidType'                                                    : 'Type',
    'EnumLiteralType'                                                : 'Type',
    'EnumType'                                                       : 'Type',
    'FloatType'                                                      : 'Type',
    'IntType'                                                        : 'Type',
    'LongType'                                                       : 'Type',
    'NeverType'                                                      : 'Type',
    'NonPrimitiveType'                                               : 'Type',
    'NullType'                                                       : 'Type',
    'NumberLiteralType'                                              : 'Type',
    'NumberType'                                                     : 'Type',
    'ObjectType'                                                     : 'Type',
    'ShortType'                                                      : 'Type',
    'StringLiteralType'                                              : 'Type',
    'StringType'                                                     : 'Type',
    'TypeParameter'                                                  : 'Type',
    'TypeReference'                                                  : 'Type',
    'UndefinedType'                                                  : 'Type',
    'UnionType'                                                      : 'Type',
    'UnknownType'                                                    : 'Type',
    'VoidType'                                                       : 'Type',
    'WildcardType'                                                   : 'Type',
    'ETSTupleType'                                                   : 'ETSArrayType',
    'ETSIntEnumType'                                                 : 'ETSEnumType',
    'ETSStringEnumType'                                              : 'ETSEnumType',
    'ETSDynamicFunctionType'                                         : 'ETSFunctionTypeChecker',
    'ETSAsyncFuncReturnType'                                         : 'ETSObjectType',
    'ETSBigIntType'                                                  : 'ETSObjectType',
    'ETSDynamicType'                                                 : 'ETSObjectType',
    'ETSStringType'                                                  : 'ETSObjectType',

    # Type **
    'TypeRef'                                                        : None,

    # TypeRelation
    'TypeRelation'                                                   : None,

    # ValidationInfo
    'ValidationInfo'                                                 : None,

    # Variable
    'Variable'                                                       : None,
    'EnumVariable'                                                   : 'Variable',
    'GlobalVariable'                                                 : 'Variable',
    'LocalVariable'                                                  : 'Variable',
    'ModuleVariable'                                                 : 'Variable',
}

def matchCApiType(name):
    if name == 'Typed':
        return 'AstNode'

    if name == 'AnnotationAllowed':
        return 'AstNode'

    if name == 'TypeRef':
        return 'Type*'

    if name == 'CheckMessage':
        return 'VerifierMessage'

    if name == 'ASTVerifier':
        return 'AstVerifier'

    key = name
    while key in inheritMap.keys():
        base = inheritMap[key]
        if base is None:
            return key

        key = base

    return name

def checkInheritMap(inheritMap):
    for key in inheritMap.keys():
        while True:
            if key in inheritMap.keys():
                key = inheritMap[key]
                if key is None:
                    break

            else:
                raise Exception('Can not find class in map: %s' % key)

checkInheritMap(inheritMap)

def splitInheritMap(inheritMap):
    result = {}
    for key, value in inheritMap.items():
        clazz = key
        count = 0
        while not value is None:
            clazz = value
            value = inheritMap[value]
            count = count + 1

        items = result.get(clazz)
        if items is None:
            result[clazz] = [(key, count)]
        else:
            items.append((key, count))

    for items in result.values():
        items.sort(key = lambda x : '%02s-%s-%s' % (x[1], inheritMap[x[0]], x[0]))

    return result

if __name__ == '__main__':
    def main():
        result = splitInheritMap(inheritMap)
        keys = []
        keys.extend(result.keys())
        keys.sort()

        print('inheritMap = {')

        for key in keys:
            subMap = result[key]
            print()
            print('    #', key)
            for item, count in subMap:
                baseClass = inheritMap[item]
                if baseClass is None:
                    print('    %-64s : None,' % ('\'%s\'' % item))
                else:
                    print('    %-64s : \'%s\',' % ('\'%s\'' % item, baseClass))

        print('}')

    main()