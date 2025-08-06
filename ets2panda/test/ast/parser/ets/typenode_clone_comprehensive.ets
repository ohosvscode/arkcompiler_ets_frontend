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

// Comprehensive test case for TypeNode::Clone() implementations
// This test covers all TypeNode subclasses that were missing Clone implementations
// and caused assertion failures in ValidateGenericTypeAliasForClonedNode

// Test 1: TSTypeLiteral Clone
type ObjectType = { n: number, s: string, b: boolean };

// Test 2: TSNumberKeyword, TSStringKeyword, TSBooleanKeyword Clone
type NumType = number;
type StrType = string;
type BoolType = boolean;

// Test 3: TSVoidKeyword Clone (in function types)
type VoidFunc = () => void;

// Test 4: TSTypeOperator Clone (keyof operations)
type KeyofType<T extends keyof ObjectType> = T;

// Test 5: TSIndexedAccessType Clone
type IndexedType<K extends keyof ObjectType> = ObjectType[K];

// Test 6: TSTupleType Clone
type TupleType = [a: number, b: string];

// Test 7: TSMappedType Clone
type MappedType = { [K in keyof ObjectType]: string };

// Test 8: TSFunctionType Clone
type FuncType<K extends keyof ObjectType> = (v: ObjectType[K]) => void;

// Test 9: TSLiteralType Clone (string literals)
type LiteralType<K extends 'n' | 's' | 'b'> = K;

// Test 10: TSUnionType Clone
type UnionType = string | number | boolean;

// Test 11: BrokenTypeNode Clone (created for invalid syntax)
// This will create BrokenTypeNode instances that need proper cloning
type InvalidType<K extends keyof InvalidMap> = K;

// Test 12: Complex nested type with multiple Clone implementations
type ComplexType<K extends keyof ObjectType = keyof ObjectType> = {
    kind: K,
    value: ObjectType[K],
    handler: (v: ObjectType[K]) => void,
    tuple: [K, ObjectType[K]],
    mapped: { [P in K]: ObjectType[P] }
};

// Test instantiation to trigger ValidateGenericTypeAliasForClonedNode
declare const test1: ComplexType<'n'>;
declare const test2: ComplexType<'s'>;
declare const test3: ComplexType<'b'>;

/* @@? 32:46 Error Semantic error ESE0000: This reference refers to a value, but is being used as a type here. Did you mean to use 'typeof'? */
