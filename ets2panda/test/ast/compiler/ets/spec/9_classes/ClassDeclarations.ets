/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

/**
 * CHAPTER 9.1
 * classDeclaration:
 *     classModifier? 'class' identifier typeParameters?
 *        classExtendsClause? implementsClause? classBody
 *     ;
 * 
 * classModifier:
 *     'abstract'|'final'
 *     ;
 * 
 * CHAPTER 5.1
 * typeParameters:
 *     '<' typeParameterList '>'
 *     ;
 * 
 * CHAPTER 9.1.3
 * classExtendsClause:
 *     'extends' typeReference
 *     ;
 * 
 * CHAPTER 9.1.4
 * implementsClause:
 *     'implements' interfaceTypeList
 *     ;
 * 
 * CHAPTER 9.2
 * classBody:
 *     '{'
 *        classBodyDeclaration* classInitializer? classBodyDeclaration*
 *     '}'
 *     ;
 */

interface I1 {
    foo() {}
}

class EmptyClass {}

abstract class X1 {}

class X2<T> {}

class X3 extends X1 {}

class X4 implements I1 {
    foo() {}
}

abstract class B1<T> {}

abstract class B2 extends X1 {}

abstract class B3 implements I1 {
    foo() {}
}

class C1<T> extends X1 {}

class C2<T> implements I1 {
    foo() {}
}

class C3 extends X1 implements I1 {
    foo() {}
}

abstract class D1<T> extends X1 {}

abstract class D2<T> implements I1 {
    foo() {}
}

class D3<T> extends X1 implements I1 {
    foo() {}
}

abstract class D4 extends X1 implements I1 {
    foo() {}
}

abstract class E1<T> extends X1 implements I1 {
    foo() {}
}
