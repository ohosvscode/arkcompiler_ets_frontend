/**
 * Copyright (c) 2021-2025 Huawei Device Co., Ltd.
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

#include "classDefinition.h"

#include "checker/TSchecker.h"
#include "checker/ETSchecker.h"
#include "compiler/core/ETSGen.h"
#include "compiler/core/pandagen.h"
#include "ir/astDump.h"
#include "ir/srcDump.h"
#include "ir/base/classStaticBlock.h"
#include "ir/base/methodDefinition.h"
#include "ir/base/scriptFunction.h"
#include "ir/expressions/identifier.h"
#include "ir/ts/tsClassImplements.h"

#include <map>

namespace ark::es2panda::ir {
const FunctionExpression *ClassDefinition::Ctor() const
{
    return ctor_ != nullptr ? ctor_->Value()->AsFunctionExpression() : nullptr;
}

bool ClassDefinition::HasPrivateMethod() const
{
    return std::any_of(body_.cbegin(), body_.cend(), [](auto *element) {
        return element->IsMethodDefinition() && element->AsClassElement()->IsPrivateElement();
    });
}

bool ClassDefinition::HasNativeMethod() const
{
    return std::any_of(body_.cbegin(), body_.cend(), [](auto *element) {
        return element->IsMethodDefinition() && element->AsMethodDefinition()->IsNative();
    });
}

bool ClassDefinition::HasComputedInstanceField() const
{
    return std::any_of(body_.cbegin(), body_.cend(), [](auto *element) {
        return element->IsClassProperty() && element->AsClassElement()->IsComputed() &&
               !(element->AsClassElement()->Modifiers() & ir::ModifierFlags::STATIC);
    });
}

bool ClassDefinition::HasMatchingPrivateKey(const util::StringView &name) const
{
    return std::any_of(body_.cbegin(), body_.cend(), [&name](auto *element) {
        return element->AsClassElement()->IsPrivateElement() && element->AsClassElement()->Id()->Name() == name;
    });
}

void ClassDefinition::TransformChildren(const NodeTransformer &cb, std::string_view transformationName)
{
    if (ident_ != nullptr) {
        if (auto *transformedNode = cb(ident_); ident_ != transformedNode) {
            ident_->SetTransformedNode(transformationName, transformedNode);
            ident_ = transformedNode->AsIdentifier();
        }
    }

    if (typeParams_ != nullptr) {
        if (auto *transformedNode = cb(typeParams_); typeParams_ != transformedNode) {
            typeParams_->SetTransformedNode(transformationName, transformedNode);
            typeParams_ = transformedNode->AsTSTypeParameterDeclaration();
        }
    }

    if (superClass_ != nullptr) {
        if (auto *transformedNode = cb(superClass_); superClass_ != transformedNode) {
            superClass_->SetTransformedNode(transformationName, transformedNode);
            superClass_ = transformedNode->AsExpression();
        }
    }

    if (superTypeParams_ != nullptr) {
        if (auto *transformedNode = cb(superTypeParams_); superTypeParams_ != transformedNode) {
            superTypeParams_->SetTransformedNode(transformationName, transformedNode);
            superTypeParams_ = transformedNode->AsTSTypeParameterInstantiation();
        }
    }

    for (auto *&it : VectorIterationGuard(implements_)) {
        if (auto *transformedNode = cb(it); it != transformedNode) {
            it->SetTransformedNode(transformationName, transformedNode);
            it = transformedNode->AsTSClassImplements();
        }
    }

    for (auto *&it : VectorIterationGuard(Annotations())) {
        if (auto *transformedNode = cb(it); it != transformedNode) {
            it->SetTransformedNode(transformationName, transformedNode);
            it = transformedNode->AsAnnotationUsage();
        }
    }

    if (ctor_ != nullptr) {
        if (auto *transformedNode = cb(ctor_); ctor_ != transformedNode) {
            ctor_->SetTransformedNode(transformationName, transformedNode);
            ctor_ = transformedNode->AsMethodDefinition();
        }
    }

    // Survives adding new elements to the end
    // NOLINTNEXTLINE(modernize-loop-convert)
    for (size_t ix = 0; ix < body_.size(); ix++) {
        if (auto *transformedNode = cb(body_[ix]); body_[ix] != transformedNode) {
            body_[ix]->SetTransformedNode(transformationName, transformedNode);
            body_[ix] = transformedNode;
        }
    }
}

void ClassDefinition::Iterate(const NodeTraverser &cb) const
{
    if (ident_ != nullptr) {
        cb(ident_);
    }

    if (typeParams_ != nullptr) {
        cb(typeParams_);
    }

    if (superClass_ != nullptr) {
        cb(superClass_);
    }

    if (superTypeParams_ != nullptr) {
        cb(superTypeParams_);
    }

    // Survives adding new elements to the end
    // NOLINTNEXTLINE(modernize-loop-convert)
    for (size_t ix = 0; ix < implements_.size(); ix++) {
        cb(implements_[ix]);
    }

    for (auto *it : VectorIterationGuard(Annotations())) {
        cb(it);
    }

    if (ctor_ != nullptr) {
        cb(ctor_);
    }

    // NOLINTNEXTLINE(modernize-loop-convert)
    for (size_t ix = 0; ix < body_.size(); ix++) {
        cb(body_[ix]);
    }
}

void ClassDefinition::SetIdent(ir::Identifier *ident) noexcept
{
    ident_ = ident;
    if (ident_ != nullptr) {
        ident_->SetParent(this);
    }
}

void ClassDefinition::modifyForPlugin()
{
    std::cout << "ClassDefinition::modifyForPlugin called" << std::endl;
    // get class definition body
    if (body_.empty()) {
        return;
    }
    
    // 收集async函数和asyncimpl函数
    std::set<ir::MethodDefinition *> asyncMethodDefs; 
    std::map<util::StringView, std::pair<ir::AstNode*, ir::ScriptFunction*>> asyncNameBodies;
    
    // 第一步：识别所有的async函数和asyncimpl函数
    for (auto *element : body_) {
        if (element->IsMethodDefinition()) {
            auto *methodDefinition = element->AsMethodDefinition();
            auto *functionExpression = methodDefinition->Value()->AsFunctionExpression();
            auto *scriptFunction = functionExpression->Function();
            auto name = scriptFunction->Id()->Name();
            
            if (scriptFunction->IsAsyncFunc()) {
                std::cout << "Found async method: " << name.Utf8() << std::endl;
                asyncMethodDefs.insert(methodDefinition);
            } else if (name.EndsWith("$asyncimpl")) {
                // 确保获取正确的基础名称
                util::StringView nameWithoutAsyncimpl = name.Substr(0, name.Length() - 10); // "$asyncimpl"的长度是10
                std::cout << "Found asyncimpl method for: " << nameWithoutAsyncimpl.Utf8() << std::endl;
                asyncNameBodies[nameWithoutAsyncimpl] = {scriptFunction->GetBody(), scriptFunction};
            }
        }
    }
    
    // 第二步：处理每个async函数，将其对应的asyncimpl函数的body设置到async函数中
    for (auto *asyncMethodDef : asyncMethodDefs) {
        auto name = asyncMethodDef->Id()->Name();
        auto *expression = asyncMethodDef->Value()->AsFunctionExpression();
        auto *asyncFunction = expression->Function();
        
        // 查找对应的asyncimpl函数的body
        auto it = asyncNameBodies.find(name);
        if (it != asyncNameBodies.end()) {
            auto [implBody, implFunction] = it->second;
            
            // 基于CreateAsyncImplMethod方法的逆操作：
            
            // 1. 移除async函数的NATIVE标记（CreateAsyncImplMethod中添加了这个标记）
            asyncMethodDef->ClearModifier(ir::ModifierFlags::NATIVE);
            asyncFunction->ClearModifier(ir::ModifierFlags::NATIVE);
            
            // 2. 设置async函数的body为asyncimpl函数的body
            if (implBody != nullptr) {
                // 与CreateAsyncImplMethod的asyncFunc->SetBody(nullptr)相反
                asyncFunction->SetBody(implBody);
                
                // 如果body是BlockStatement，设置其scope为async函数的scope
                if (implBody->IsBlockStatement() && asyncFunction->Scope() != nullptr) {
                    implBody->AsBlockStatement()->SetScope(asyncFunction->Scope());
                }
                
                // 设置parent-child关系
                implBody->SetParent(asyncFunction);
                
                std::cout << "Restored body from asyncimpl method to async method: " << name.Utf8() << std::endl;
            } else {
                std::cout << "Warning: No body found for asyncimpl method for: " << name.Utf8() << std::endl;
            }
        } else {
            std::cout << "Warning: No matching asyncimpl method found for async method: " << name.Utf8() << std::endl;
        }
    }
    
    // 第三步：将async函数移动到模块级别
    auto classDecl = this->Parent()->AsClassDeclaration();
    auto module = classDecl->Parent()->AsETSModule();
    auto blockStmts = module->Statements();
    for (auto *asyncMethodDef : asyncMethodDefs) {
        // 设置parent关系
        asyncMethodDef->SetParent(module);
        
        // 确保async函数的body被正确设置且不再是NATIVE
        auto *expression = asyncMethodDef->Value()->AsFunctionExpression();
        auto *asyncFunction = expression->Function();
        
        // 明确清除NATIVE标记，确保函数体可以显示
        asyncFunction->ClearFlag(ir::ScriptFunctionFlags::HIDDEN);
        asyncFunction->ClearModifier(ir::ModifierFlags::NATIVE);
        
        // 添加到模块级别
        blockStmts.push_back(asyncMethodDef);
        std::cout << "Moved async method to module level: " << asyncMethodDef->Id()->Name().Utf8() << std::endl;
    }
    module->SetStatements(std::move(blockStmts));
    
    // 第四步：将原类中的async函数和asyncimpl函数标记为hidden
    for (auto *element : body_) {
        if (element->IsMethodDefinition()) {
            auto *methodDefinition = element->AsMethodDefinition();
            auto *functionExpression = methodDefinition->Value()->AsFunctionExpression();
            auto *scriptFunction = functionExpression->Function();
            auto name = scriptFunction->Id()->Name();
            
            if (scriptFunction->IsAsyncFunc() || name.EndsWith("$asyncimpl")) {
                // 使用ScriptFunctionFlags::HIDDEN标记函数
                scriptFunction->AddFlag(ir::ScriptFunctionFlags::HIDDEN);
                std::cout << "Marked method as hidden: " << name.Utf8() << std::endl;
            }
        }
    }
}

void ClassDefinition::Dump(ir::AstDumper *dumper) const
{
    auto propFilter = [](AstNode *prop) -> bool {
        return !prop->IsClassStaticBlock() || !prop->AsClassStaticBlock()->Function()->IsHidden();
    };
    dumper->Add({{"id", AstDumper::Nullish(ident_)},
                 {"typeParameters", AstDumper::Optional(typeParams_)},
                 {"superClass", AstDumper::Nullish(superClass_)},
                 {"superTypeParameters", AstDumper::Optional(superTypeParams_)},
                 {"implements", implements_},
                 {"annotations", AstDumper::Optional(Annotations())},
                 {"constructor", AstDumper::Optional(ctor_)},
                 {"body", body_, propFilter}});
}

// This method is needed by OHOS CI code checker
void ClassDefinition::DumpBody(ir::SrcDumper *dumper) const
{
    dumper->Add(" {");
    if (!body_.empty()) {
        dumper->IncrIndent();
        dumper->Endl();
        
        // 创建一个只包含非hidden方法的视图
        bool hasVisibleElements = false;
        
        for (auto elem : body_) {
            bool shouldDump = true;
            
            // 检查方法定义的函数是否被标记为hidden
            if (elem->IsMethodDefinition()) {
                auto *methodDef = elem->AsMethodDefinition();
                auto *funcExpr = methodDef->Value()->AsFunctionExpression();
                if (funcExpr->Function()->IsHidden()) {
                    shouldDump = false;
                }
            }
            
            if (shouldDump) {
                hasVisibleElements = true;
                elem->Dump(dumper);
                dumper->Endl();
            }
        }
        
        if (hasVisibleElements) {
            dumper->DecrIndent();
        }
    }
    dumper->Add("}");
}

void ClassDefinition::Dump(ir::SrcDumper *dumper) const
{
    // NOTE: plugin API fails
    if ((ident_->Name().StartsWith("$dynmodule")) || (ident_->Name().StartsWith("$jscall"))) {
        return;
    }
    for (auto *anno : Annotations()) {
        anno->Dump(dumper);
    }
    ES2PANDA_ASSERT(ident_ != nullptr);

    if (IsExtern()) {
        dumper->Add("extern ");
    }

    if (IsExported()) {
        dumper->Add("export ");
    }

    if (IsDeclare()) {
        dumper->Add("declare ");
    }

    if (IsFinal()) {
        dumper->Add("final ");
    }

    if (IsAbstract()) {
        dumper->Add("abstract ");
    }

    dumper->Add(parent_->IsETSStructDeclaration() ? "struct " : "class ");
    ident_->Dump(dumper);

    if (typeParams_ != nullptr) {
        dumper->Add("<");
        typeParams_->Dump(dumper);
        dumper->Add("> ");
    }

    if (superClass_ != nullptr) {
        dumper->Add(" extends ");
        superClass_->Dump(dumper);
    }

    DumpItems(dumper, " implements ", implements_);

    if (!IsDeclare() || !body_.empty()) {
        DumpBody(dumper);
    }
    if (IsLocal()) {
        dumper->Add(";");
    }
    dumper->Endl();
}

void ClassDefinition::Compile(compiler::PandaGen *pg) const
{
    pg->GetAstCompiler()->Compile(this);
}

void ClassDefinition::Compile(compiler::ETSGen *etsg) const
{
    etsg->GetAstCompiler()->Compile(this);
}

checker::Type *ClassDefinition::Check(checker::TSChecker *checker)
{
    return checker->GetAnalyzer()->Check(this);
}

checker::VerifiedType ClassDefinition::Check(checker::ETSChecker *checker)
{
    return {this, checker->GetAnalyzer()->Check(this)};
}

int ClassDefinition::classCounter_ = 0;

}  // namespace ark::es2panda::ir
