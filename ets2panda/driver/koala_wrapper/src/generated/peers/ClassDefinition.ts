/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

import {
    global,
    passNode,
    passNodeArray,
    unpackNonNullableNode,
    unpackNode,
    unpackNodeArray,
    assertValidPeer,
    AstNode,
    Es2pandaAstNodeType,
    KNativePointer,
    nodeByType
} from "../../reexport-for-generated"

import { TypedAstNode } from "./TypedAstNode"
import { Identifier } from "./Identifier"
import { TSTypeParameterDeclaration } from "./TSTypeParameterDeclaration"
import { TSTypeParameterInstantiation } from "./TSTypeParameterInstantiation"
import { TSClassImplements } from "./TSClassImplements"
import { MethodDefinition } from "./MethodDefinition"
import { Expression } from "./Expression"
import { Es2pandaClassDefinitionModifiers } from "./../Es2pandaEnums"
import { Es2pandaModifierFlags } from "./../Es2pandaEnums"
import { TSEnumDeclaration } from "./TSEnumDeclaration"
import { ClassDeclaration } from "./ClassDeclaration"
import { AnnotationUsage } from "./AnnotationUsage"
export class ClassDefinition extends TypedAstNode {
     constructor(pointer: KNativePointer) {
        assertValidPeer(pointer, 14)
        super(pointer)
        console.warn("Warning: stub node ClassDefinition")
    }
    static createClassDefinition(ident: Identifier | undefined, typeParams: TSTypeParameterDeclaration | undefined, superTypeParams: TSTypeParameterInstantiation | undefined, _implements: readonly TSClassImplements[], implementsLen: number, ctor: MethodDefinition | undefined, superClass: Expression | undefined, body: readonly AstNode[], bodyLen: number, modifiers: Es2pandaClassDefinitionModifiers, flags: Es2pandaModifierFlags): ClassDefinition {
        return new ClassDefinition(global.generatedEs2panda._CreateClassDefinition(global.context, passNode(ident), passNode(typeParams), passNode(superTypeParams), passNodeArray(_implements), implementsLen, passNode(ctor), passNode(superClass), passNodeArray(body), bodyLen, modifiers, flags))
    }
    static updateClassDefinition(original: ClassDefinition | undefined, ident: Identifier | undefined, typeParams: TSTypeParameterDeclaration | undefined, superTypeParams: TSTypeParameterInstantiation | undefined, _implements: readonly TSClassImplements[], implementsLen: number, ctor: MethodDefinition | undefined, superClass: Expression | undefined, body: readonly AstNode[], bodyLen: number, modifiers: Es2pandaClassDefinitionModifiers, flags: Es2pandaModifierFlags): ClassDefinition {
        return new ClassDefinition(global.generatedEs2panda._UpdateClassDefinition(global.context, passNode(original), passNode(ident), passNode(typeParams), passNode(superTypeParams), passNodeArray(_implements), implementsLen, passNode(ctor), passNode(superClass), passNodeArray(body), bodyLen, modifiers, flags))
    }
    static create1ClassDefinition(ident: Identifier | undefined, body: readonly AstNode[], bodyLen: number, modifiers: Es2pandaClassDefinitionModifiers, flags: Es2pandaModifierFlags): ClassDefinition {
        return new ClassDefinition(global.generatedEs2panda._CreateClassDefinition1(global.context, passNode(ident), passNodeArray(body), bodyLen, modifiers, flags))
    }
    static update1ClassDefinition(original: ClassDefinition | undefined, ident: Identifier | undefined, body: readonly AstNode[], bodyLen: number, modifiers: Es2pandaClassDefinitionModifiers, flags: Es2pandaModifierFlags): ClassDefinition {
        return new ClassDefinition(global.generatedEs2panda._UpdateClassDefinition1(global.context, passNode(original), passNode(ident), passNodeArray(body), bodyLen, modifiers, flags))
    }
    static create2ClassDefinition(ident: Identifier | undefined, modifiers: Es2pandaClassDefinitionModifiers, flags: Es2pandaModifierFlags): ClassDefinition {
        return new ClassDefinition(global.generatedEs2panda._CreateClassDefinition2(global.context, passNode(ident), modifiers, flags))
    }
    static update2ClassDefinition(original: ClassDefinition | undefined, ident: Identifier | undefined, modifiers: Es2pandaClassDefinitionModifiers, flags: Es2pandaModifierFlags): ClassDefinition {
        return new ClassDefinition(global.generatedEs2panda._UpdateClassDefinition2(global.context, passNode(original), passNode(ident), modifiers, flags))
    }
    get identConst(): Identifier | undefined {
        return unpackNode(global.generatedEs2panda._ClassDefinitionIdentConst(global.context, this.peer))
    }
    get ident(): Identifier | undefined {
        return unpackNode(global.generatedEs2panda._ClassDefinitionIdent(global.context, this.peer))
    }
    get internalNameConst(): string {
        return global.generatedEs2panda._ClassDefinitionInternalNameConst(global.context, this.peer)
    }
    get super(): Expression | undefined {
        return unpackNode(global.generatedEs2panda._ClassDefinitionSuper(global.context, this.peer))
    }
    get superConst(): Expression | undefined {
        return unpackNode(global.generatedEs2panda._ClassDefinitionSuperConst(global.context, this.peer))
    }
    get isGlobalConst(): boolean {
        return global.generatedEs2panda._ClassDefinitionIsGlobalConst(global.context, this.peer)
    }
    get isLocalConst(): boolean {
        return global.generatedEs2panda._ClassDefinitionIsLocalConst(global.context, this.peer)
    }
    get isExternConst(): boolean {
        return global.generatedEs2panda._ClassDefinitionIsExternConst(global.context, this.peer)
    }
    get isFromExternalConst(): boolean {
        return global.generatedEs2panda._ClassDefinitionIsFromExternalConst(global.context, this.peer)
    }
    get isInnerConst(): boolean {
        return global.generatedEs2panda._ClassDefinitionIsInnerConst(global.context, this.peer)
    }
    get isGlobalInitializedConst(): boolean {
        return global.generatedEs2panda._ClassDefinitionIsGlobalInitializedConst(global.context, this.peer)
    }
    get isClassDefinitionCheckedConst(): boolean {
        return global.generatedEs2panda._ClassDefinitionIsClassDefinitionCheckedConst(global.context, this.peer)
    }
    get isAnonymousConst(): boolean {
        return global.generatedEs2panda._ClassDefinitionIsAnonymousConst(global.context, this.peer)
    }
    get isNamespaceTransformedConst(): boolean {
        return global.generatedEs2panda._ClassDefinitionIsNamespaceTransformedConst(global.context, this.peer)
    }
    get isModuleConst(): boolean {
        return global.generatedEs2panda._ClassDefinitionIsModuleConst(global.context, this.peer)
    }
    get modifiersConst(): Es2pandaClassDefinitionModifiers {
        return global.generatedEs2panda._ClassDefinitionModifiersConst(global.context, this.peer)
    }
    get body(): readonly AstNode[] {
        return unpackNodeArray(global.generatedEs2panda._ClassDefinitionBody(global.context, this.peer))
    }
    get bodyConst(): readonly AstNode[] {
        return unpackNodeArray(global.generatedEs2panda._ClassDefinitionBodyConst(global.context, this.peer))
    }
    get ctor(): MethodDefinition | undefined {
        return unpackNode(global.generatedEs2panda._ClassDefinitionCtor(global.context, this.peer))
    }
    get implements(): readonly TSClassImplements[] {
        return unpackNodeArray(global.generatedEs2panda._ClassDefinitionImplements(global.context, this.peer))
    }
    get implementsConst(): readonly TSClassImplements[] {
        return unpackNodeArray(global.generatedEs2panda._ClassDefinitionImplementsConst(global.context, this.peer))
    }
    get typeParamsConst(): TSTypeParameterDeclaration | undefined {
        return unpackNode(global.generatedEs2panda._ClassDefinitionTypeParamsConst(global.context, this.peer))
    }
    get typeParams(): TSTypeParameterDeclaration | undefined {
        return unpackNode(global.generatedEs2panda._ClassDefinitionTypeParams(global.context, this.peer))
    }
    get superTypeParamsConst(): TSTypeParameterInstantiation | undefined {
        return unpackNode(global.generatedEs2panda._ClassDefinitionSuperTypeParamsConst(global.context, this.peer))
    }
    get superTypeParams(): TSTypeParameterInstantiation | undefined {
        return unpackNode(global.generatedEs2panda._ClassDefinitionSuperTypeParams(global.context, this.peer))
    }
    get localTypeCounter(): number {
        return global.generatedEs2panda._ClassDefinitionLocalTypeCounter(global.context, this.peer)
    }
    get localIndexConst(): number {
        return global.generatedEs2panda._ClassDefinitionLocalIndexConst(global.context, this.peer)
    }
    get localPrefixConst(): string {
        return global.generatedEs2panda._ClassDefinitionLocalPrefixConst(global.context, this.peer)
    }
    get origEnumDeclConst(): TSEnumDeclaration | undefined {
        return unpackNode(global.generatedEs2panda._ClassDefinitionOrigEnumDeclConst(global.context, this.peer))
    }
    get getAnonClass(): ClassDeclaration | undefined {
        return unpackNode(global.generatedEs2panda._ClassDefinitionGetAnonClass(global.context, this.peer))
    }
    get annotations(): readonly AnnotationUsage[] {
        return unpackNodeArray(global.generatedEs2panda._ClassDefinitionAnnotations(global.context, this.peer))
    }
    get annotationsConst(): readonly AnnotationUsage[] {
        return unpackNodeArray(global.generatedEs2panda._ClassDefinitionAnnotationsConst(global.context, this.peer))
    }
}
export function isClassDefinition(node: AstNode): node is ClassDefinition {
    return node instanceof ClassDefinition
}
if (!nodeByType.has(14)) {
    nodeByType.set(14, ClassDefinition)
}