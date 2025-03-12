import * as ts from 'typescript';

export class CreateClass {
  static createDataProperty(parameterName: string, propertyName: string): ts.PropertyDeclaration {
    const dataProperty = ts.factory.createPropertyDeclaration(
      [ts.factory.createModifier(ts.SyntaxKind.PrivateKeyword)],
      propertyName,
      undefined,
      ts.factory.createTypeLiteralNode([
        ts.factory.createIndexSignature(
          undefined,
          [
            ts.factory.createParameterDeclaration(
              undefined,
              undefined,
              parameterName,
              undefined,
              ts.factory.createKeywordTypeNode(ts.SyntaxKind.StringKeyword)
            )
          ],
          ts.factory.createKeywordTypeNode(ts.SyntaxKind.ObjectKeyword)
        )
      ]),
      ts.factory.createObjectLiteralExpression()
    );
    return dataProperty;
  }

  static createConstructor(): ts.ConstructorDeclaration {
    return ts.factory.createConstructorDeclaration(undefined, [], ts.factory.createBlock([]));
  }

  static createGetMethod(parameterName: string, propertyName: string): ts.MethodDeclaration {
    const getMethod = ts.factory.createMethodDeclaration(
      [ts.factory.createModifier(ts.SyntaxKind.PublicKeyword)],
      undefined,
      'get',
      undefined,
      undefined,
      [
        ts.factory.createParameterDeclaration(
          undefined,
          undefined,
          parameterName,
          undefined,
          ts.factory.createKeywordTypeNode(ts.SyntaxKind.StringKeyword)
        )
      ],
      ts.factory.createKeywordTypeNode(ts.SyntaxKind.ObjectKeyword),
      ts.factory.createBlock([
        ts.factory.createReturnStatement(
          ts.factory.createElementAccessExpression(
            ts.factory.createPropertyAccessExpression(ts.factory.createThis(), propertyName),
            ts.factory.createIdentifier(parameterName)
          )
        )
      ])
    );

    return getMethod;
  }

  static createSetMethod(parameterName: string, propertyName: string, setParam: string): ts.MethodDeclaration {
    const setMethod = ts.factory.createMethodDeclaration(
      [ts.factory.createModifier(ts.SyntaxKind.PublicKeyword)],
      undefined,
      'set',
      undefined,
      undefined,
      [
        ts.factory.createParameterDeclaration(
          undefined,
          undefined,
          parameterName,
          undefined,
          ts.factory.createKeywordTypeNode(ts.SyntaxKind.StringKeyword)
        ),
        ts.factory.createParameterDeclaration(
          undefined,
          undefined,
          setParam,
          undefined,
          ts.factory.createKeywordTypeNode(ts.SyntaxKind.ObjectKeyword)
        )
      ],
      ts.factory.createKeywordTypeNode(ts.SyntaxKind.VoidKeyword),
      ts.factory.createBlock(
        [
          ts.factory.createExpressionStatement(
            ts.factory.createBinaryExpression(
              ts.factory.createElementAccessExpression(
                ts.factory.createPropertyAccessExpression(
                  ts.factory.createThis(),
                  ts.factory.createIdentifier(propertyName)
                ),
                ts.factory.createIdentifier(parameterName)
              ),
              ts.factory.createToken(ts.SyntaxKind.EqualsToken),
              ts.factory.createIdentifier(setParam)
            )
          )
        ],
        true
      )
    );
    return setMethod;
  }
}
