/*
 * Copyright (c) 2022-2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

import ts from 'typescript';
import { TypeScriptLinter } from '../../TypeScriptLinter';

export default class WorkerUtils {

  static getSymbolFromExpression(expr: ts.Expression,checker:ts.TypeChecker):  ts.Symbol | undefined {
    let topIdentifier: ts.Identifier | undefined;
    const resolveExpression = (expr: ts.Expression): void => {
      if (ts.isIdentifier(expr)) {
        topIdentifier = expr;    
      } else if (ts.isPropertyAccessExpression(expr)) {
        resolveExpression(expr.expression);
      } else if (ts.isCallExpression(expr)) {
        resolveExpression(expr.expression);
      } else if (ts.isElementAccessExpression(expr)) {
        resolveExpression(expr.expression);
      }
    };
    resolveExpression(expr);
    if (!topIdentifier) {
      return undefined;
    }
    return checker.getSymbolAtLocation(topIdentifier);
  }

  static getContainingImportDeclaration(node: ts.Node): ts.ImportDeclaration | undefined {
    while (node && !ts.isImportDeclaration(node)) {
      node = node.parent;
    }
    return ts.isImportDeclaration(node) ? node : undefined;
  }

  static checkImportDeclarationOrigin(declaration: ts.ImportSpecifier | ts.NamespaceImport | ts.ImportClause): boolean {
    const importDecl = this.getContainingImportDeclaration(declaration);

    if (!importDecl) {
      return false;
    }

    const typeQuerySdkInfos = [...TypeScriptLinter.typeQuerySet];
    const sdkImportPaths = this.getUniqueImportPaths(typeQuerySdkInfos);
    const pathName = ts.isStringLiteral(importDecl.moduleSpecifier) && importDecl.moduleSpecifier.text || '';

    return sdkImportPaths.includes(pathName);
  }
  
  static getUniqueImportPaths(apiList: Array<{ import_path: string[] }>): string[] {
    if (!apiList || !Array.isArray(apiList)) {
      return [];
    }

    const allImportPaths = apiList.flatMap((item) => {
      return item.import_path || [];
    });

    const uniqueImportPaths = [...new Set(allImportPaths)];

    return uniqueImportPaths;
  }

  static isSymbolFromThirdParty(symbol: ts.Symbol, checker:ts.TypeChecker): boolean {
    const declarations = symbol.getDeclarations();
    if (!declarations) {
      return false;
    }

    return declarations.some(declaration => {
      if (this.checkImportDeclaration(declaration)) {
        return true;
      }
  
      return this.checkVariableDeclaration(declaration, checker);
    });
  }

  static checkImportDeclaration(declaration: ts.Declaration): boolean {
    const isImport = ts.isImportSpecifier(declaration) || 
                     ts.isNamespaceImport(declaration) || 
                     ts.isImportClause(declaration);
    if (!isImport) {
      return false;
    }

    return this.checkImportDeclarationOrigin(declaration);
  }

  static checkVariableDeclaration(declaration: ts.Declaration, checker:ts.TypeChecker): boolean {
    if (!ts.isVariableDeclaration(declaration) || !declaration.initializer) {
      return false;
    }

    if (ts.isPropertyAccessExpression(declaration.initializer)) {
      const exprSymbol = this.getSymbolFromExpression(declaration.initializer.expression,checker);
      return !!exprSymbol && this.isSymbolFromThirdParty(exprSymbol, checker);
    }

    if (ts.isObjectLiteralExpression(declaration.initializer)) {
      return declaration.initializer.properties.some(property => {
        const isValidProperty = ts.isPropertyAssignment(property) && ts.isPropertyAccessExpression(property.initializer);
        if (!isValidProperty) {
          return false;
        }

        const propSymbol = this.getSymbolFromExpression(property.initializer.expression,checker);
        return !!propSymbol && this.isSymbolFromThirdParty(propSymbol, checker);
      });
    }

    return false;
  }
}
