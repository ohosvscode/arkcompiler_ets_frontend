/*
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

#include <mutex>
#include <public/public.h>
#include <utility>

#include "ETSchecker.h"

#include "es2panda.h"
#include "ir/base/classDefinition.h"
#include "ir/expression.h"
#include "ir/expressions/callExpression.h"
#include "ir/ts/tsInterfaceDeclaration.h"
#include "ir/statements/blockStatement.h"
#include "types/type.h"
#include "utils/arena_containers.h"
#include "varbinder/ETSBinder.h"
#include "parser/program/program.h"
#include "checker/ets/aliveAnalyzer.h"
#include "checker/ets/assignAnalyzer.h"
#include "checker/ets/etsWarningAnalyzer.h"
#include "checker/types/globalTypesHolder.h"
#include "ir/base/scriptFunction.h"
#include "util/helpers.h"
#include "evaluate/scopedDebugInfoPlugin.h"
#include "checker/types/ets/etsTupleType.h"

namespace ark::es2panda::checker {

void ETSChecker::ReputCheckerData()
{
    readdedChecker_.insert(this);
    for (auto &[_, extPrograms] : Program()->ExternalSources()) {
        (void)_;
        auto *extProg = extPrograms.front();
        if (!extProg->IsASTLowered()) {
            continue;
        }
        auto eChecker = extProg->Checker()->AsETSChecker();

        if (!HasStatus(CheckerStatus::BUILTINS_INITIALIZED)) {
            SetGlobalTypesHolder(eChecker->GetGlobalTypesHolder());
            AddStatus(CheckerStatus::BUILTINS_INITIALIZED);
        }

        if (auto it = readdedChecker_.find(eChecker); it != readdedChecker_.end()) {
            continue;
        }
        readdedChecker_.insert(eChecker->readdedChecker_.begin(), eChecker->readdedChecker_.end());
        auto computedAbstractMapToCopy = eChecker->GetCachedComputedAbstracts();
        for (auto &[key, value] : *computedAbstractMapToCopy) {
            if (GetCachedComputedAbstracts()->find(key) != GetCachedComputedAbstracts()->end()) {
                continue;
            }
            auto &[v1, v2] = value;
            ArenaVector<ETSFunctionType *> newV1(Allocator()->Adapter());
            ArenaUnorderedSet<ETSObjectType *> newV2(Allocator()->Adapter());
            newV1.assign(v1.cbegin(), v1.cend());
            newV2.insert(v2.cbegin(), v2.cend());
            GetCachedComputedAbstracts()->try_emplace(key, newV1, newV2);
        }

        auto &globalArraySigs = eChecker->globalArraySignatures_;
        globalArraySignatures_.insert(globalArraySigs.cbegin(), globalArraySigs.cend());

        auto &apparentTypes = eChecker->apparentTypes_;
        apparentTypes_.insert(apparentTypes.cbegin(), apparentTypes.cend());

        auto &objectInstantiationMap = eChecker->objectInstantiationMap_;
        for (auto &[key, value] : objectInstantiationMap) {
            if (objectInstantiationMap_.find(key) == objectInstantiationMap_.end()) {
                objectInstantiationMap_.insert(objectInstantiationMap.cbegin(), objectInstantiationMap.cend());
            }
        }

        auto &invokeToArrowSignatures = eChecker->invokeToArrowSignatures_;
        invokeToArrowSignatures_.insert(invokeToArrowSignatures.cbegin(), invokeToArrowSignatures.cend());
        auto &arrowToFuncInterfaces = eChecker->arrowToFuncInterfaces_;
        arrowToFuncInterfaces_.insert(arrowToFuncInterfaces.cbegin(), arrowToFuncInterfaces.cend());
    }
}

static util::StringView InitBuiltin(ETSChecker *checker, std::string_view signature)
{
    const auto varMap = checker->VarBinder()->TopScope()->Bindings();
    const auto iterator = varMap.find(signature);
    ES2PANDA_ASSERT(iterator != varMap.end());
    auto *var = iterator->second;
    Type *type {nullptr};
    if (var->HasFlag(varbinder::VariableFlags::BUILTIN_TYPE)) {
        if (var->Declaration()->Node()->IsClassDefinition()) {
            type = checker->BuildBasicClassProperties(var->Declaration()->Node()->AsClassDefinition());
        } else {
            ES2PANDA_ASSERT(var->Declaration()->Node()->IsTSInterfaceDeclaration());
            type = checker->BuildBasicInterfaceProperties(var->Declaration()->Node()->AsTSInterfaceDeclaration());
        }
        checker->GetGlobalTypesHolder()->InitializeBuiltin(iterator->first, type);
    }
    return iterator->first;
}

void ETSChecker::CheckObjectLiteralKeys(const ArenaVector<ir::Expression *> &properties)
{
    std::set<util::StringView> names;

    for (auto property : properties) {
        if (!property->IsProperty()) {
            continue;
        }
        auto propertyDecl = property->AsProperty();
        auto propKey = propertyDecl->Key();
        if (!propKey->IsIdentifier() && !propKey->IsStringLiteral()) {
            continue;
        }

        // number kind only used here
        auto propName = propKey->IsIdentifier() ? propKey->AsIdentifier()->Name() : propKey->AsStringLiteral()->Str();
        if (names.find(propName) != names.end()) {
            LogError(diagnostic::OBJ_LIT_PROPERTY_REDECLARATION, {}, property->Start());
        }
        names.insert(propName);
    }
}

static void SetupBuiltinMember(varbinder::Variable *var)
{
    auto *type = var->TsType();
    if (type == nullptr || !type->IsETSObjectType()) {
        return;
    }
}

// clang-format off
// NOLINTNEXTLINE(modernize-avoid-c-arrays)
static constexpr std::string_view BUILTINS_TO_INIT[] = {
    compiler::Signatures::BUILTIN_OBJECT_CLASS,
    compiler::Signatures::BUILTIN_STRING_CLASS,
    compiler::Signatures::BUILTIN_BIGINT_CLASS,
    compiler::Signatures::BUILTIN_EXCEPTION_CLASS,
    compiler::Signatures::BUILTIN_ERROR_CLASS,
    compiler::Signatures::BUILTIN_TYPE_CLASS,
    compiler::Signatures::BUILTIN_PROMISE_CLASS,
    compiler::Signatures::BUILTIN_BOOLEAN_CLASS,
    compiler::Signatures::BUILTIN_BYTE_CLASS,
    compiler::Signatures::BUILTIN_CHAR_CLASS,
    compiler::Signatures::BUILTIN_SHORT_CLASS,
    compiler::Signatures::BUILTIN_INT_CLASS,
    compiler::Signatures::BUILTIN_LONG_CLASS,
    compiler::Signatures::BUILTIN_FLOAT_CLASS,
    compiler::Signatures::BUILTIN_DOUBLE_CLASS,
    compiler::Signatures::BUILTIN_FUNCTION0_CLASS,
    compiler::Signatures::BUILTIN_FUNCTION1_CLASS,
    compiler::Signatures::BUILTIN_FUNCTION2_CLASS,
    compiler::Signatures::BUILTIN_FUNCTION3_CLASS,
    compiler::Signatures::BUILTIN_FUNCTION4_CLASS,
    compiler::Signatures::BUILTIN_FUNCTION5_CLASS,
    compiler::Signatures::BUILTIN_FUNCTION6_CLASS,
    compiler::Signatures::BUILTIN_FUNCTION7_CLASS,
    compiler::Signatures::BUILTIN_FUNCTION8_CLASS,
    compiler::Signatures::BUILTIN_FUNCTION9_CLASS,
    compiler::Signatures::BUILTIN_FUNCTION10_CLASS,
    compiler::Signatures::BUILTIN_FUNCTION11_CLASS,
    compiler::Signatures::BUILTIN_FUNCTION12_CLASS,
    compiler::Signatures::BUILTIN_FUNCTION13_CLASS,
    compiler::Signatures::BUILTIN_FUNCTION14_CLASS,
    compiler::Signatures::BUILTIN_FUNCTION15_CLASS,
    compiler::Signatures::BUILTIN_FUNCTION16_CLASS,
    compiler::Signatures::BUILTIN_LAMBDA0_CLASS,
    compiler::Signatures::BUILTIN_LAMBDA1_CLASS,
    compiler::Signatures::BUILTIN_LAMBDA2_CLASS,
    compiler::Signatures::BUILTIN_LAMBDA3_CLASS,
    compiler::Signatures::BUILTIN_LAMBDA4_CLASS,
    compiler::Signatures::BUILTIN_LAMBDA5_CLASS,
    compiler::Signatures::BUILTIN_LAMBDA6_CLASS,
    compiler::Signatures::BUILTIN_LAMBDA7_CLASS,
    compiler::Signatures::BUILTIN_LAMBDA8_CLASS,
    compiler::Signatures::BUILTIN_LAMBDA9_CLASS,
    compiler::Signatures::BUILTIN_LAMBDA10_CLASS,
    compiler::Signatures::BUILTIN_LAMBDA11_CLASS,
    compiler::Signatures::BUILTIN_LAMBDA12_CLASS,
    compiler::Signatures::BUILTIN_LAMBDA13_CLASS,
    compiler::Signatures::BUILTIN_LAMBDA14_CLASS,
    compiler::Signatures::BUILTIN_LAMBDA15_CLASS,
    compiler::Signatures::BUILTIN_LAMBDA16_CLASS,
    compiler::Signatures::BUILTIN_FUNCTIONR0_CLASS,
    compiler::Signatures::BUILTIN_FUNCTIONR1_CLASS,
    compiler::Signatures::BUILTIN_FUNCTIONR2_CLASS,
    compiler::Signatures::BUILTIN_FUNCTIONR3_CLASS,
    compiler::Signatures::BUILTIN_FUNCTIONR4_CLASS,
    compiler::Signatures::BUILTIN_FUNCTIONR5_CLASS,
    compiler::Signatures::BUILTIN_FUNCTIONR6_CLASS,
    compiler::Signatures::BUILTIN_FUNCTIONR7_CLASS,
    compiler::Signatures::BUILTIN_FUNCTIONR8_CLASS,
    compiler::Signatures::BUILTIN_FUNCTIONR9_CLASS,
    compiler::Signatures::BUILTIN_FUNCTIONR10_CLASS,
    compiler::Signatures::BUILTIN_FUNCTIONR11_CLASS,
    compiler::Signatures::BUILTIN_FUNCTIONR12_CLASS,
    compiler::Signatures::BUILTIN_FUNCTIONR13_CLASS,
    compiler::Signatures::BUILTIN_FUNCTIONR14_CLASS,
    compiler::Signatures::BUILTIN_FUNCTIONR15_CLASS,
    compiler::Signatures::BUILTIN_FUNCTIONR16_CLASS,
    compiler::Signatures::BUILTIN_FUNCTIONN_CLASS,
    compiler::Signatures::BUILTIN_LAMBDAR0_CLASS,
    compiler::Signatures::BUILTIN_LAMBDAR1_CLASS,
    compiler::Signatures::BUILTIN_LAMBDAR2_CLASS,
    compiler::Signatures::BUILTIN_LAMBDAR3_CLASS,
    compiler::Signatures::BUILTIN_LAMBDAR4_CLASS,
    compiler::Signatures::BUILTIN_LAMBDAR5_CLASS,
    compiler::Signatures::BUILTIN_LAMBDAR6_CLASS,
    compiler::Signatures::BUILTIN_LAMBDAR7_CLASS,
    compiler::Signatures::BUILTIN_LAMBDAR8_CLASS,
    compiler::Signatures::BUILTIN_LAMBDAR9_CLASS,
    compiler::Signatures::BUILTIN_LAMBDAR10_CLASS,
    compiler::Signatures::BUILTIN_LAMBDAR11_CLASS,
    compiler::Signatures::BUILTIN_LAMBDAR12_CLASS,
    compiler::Signatures::BUILTIN_LAMBDAR13_CLASS,
    compiler::Signatures::BUILTIN_LAMBDAR14_CLASS,
    compiler::Signatures::BUILTIN_LAMBDAR15_CLASS,
    compiler::Signatures::BUILTIN_LAMBDAR16_CLASS,
    compiler::Signatures::BUILTIN_LAMBDAN_CLASS,
    compiler::Signatures::BUILTIN_TUPLE0_CLASS,
    compiler::Signatures::BUILTIN_TUPLE1_CLASS,
    compiler::Signatures::BUILTIN_TUPLE2_CLASS,
    compiler::Signatures::BUILTIN_TUPLE3_CLASS,
    compiler::Signatures::BUILTIN_TUPLE4_CLASS,
    compiler::Signatures::BUILTIN_TUPLE5_CLASS,
    compiler::Signatures::BUILTIN_TUPLE6_CLASS,
    compiler::Signatures::BUILTIN_TUPLE7_CLASS,
    compiler::Signatures::BUILTIN_TUPLE8_CLASS,
    compiler::Signatures::BUILTIN_TUPLE9_CLASS,
    compiler::Signatures::BUILTIN_TUPLE10_CLASS,
    compiler::Signatures::BUILTIN_TUPLE11_CLASS,
    compiler::Signatures::BUILTIN_TUPLE12_CLASS,
    compiler::Signatures::BUILTIN_TUPLE13_CLASS,
    compiler::Signatures::BUILTIN_TUPLE14_CLASS,
    compiler::Signatures::BUILTIN_TUPLE15_CLASS,
    compiler::Signatures::BUILTIN_TUPLE16_CLASS,
    compiler::Signatures::BUILTIN_TUPLEN_CLASS,
};
// clang-format on

static void IntializeFunctionInterfaces(GlobalTypesHolder *typeHolder)
{
    auto const getItf = [typeHolder](size_t arity, bool hasRest) {
        return typeHolder->GlobalFunctionBuiltinType(arity, hasRest)->AsETSObjectType();
    };

    for (size_t arity = 0; arity <= typeHolder->VariadicFunctionTypeThreshold(); arity++) {
        getItf(arity, false)->AddObjectFlag(ETSObjectFlags::FUNCTIONAL);
        getItf(arity, true)->AddObjectFlag(ETSObjectFlags::FUNCTIONAL);
    }
}

void ETSChecker::InitializeBuiltins(varbinder::ETSBinder *varbinder)
{
    if (HasStatus(CheckerStatus::BUILTINS_INITIALIZED)) {
        return;
    }

    const auto varMap = varbinder->TopScope()->Bindings();

    auto const objectName = InitBuiltin(this, compiler::Signatures::BUILTIN_OBJECT_CLASS);

    for (auto sig : BUILTINS_TO_INIT) {
        InitBuiltin(this, sig);
    }

    IntializeFunctionInterfaces(GetGlobalTypesHolder());

    for (const auto &[name, var] : varMap) {
        (void)name;
        SetupBuiltinMember(var);
    }

    for (const auto &[name, var] : varMap) {
        if (name == objectName) {
            continue;
        }

        if (var->HasFlag(varbinder::VariableFlags::BUILTIN_TYPE)) {
            if (var->TsTypeChecker() == nullptr) {
                InitializeBuiltin(var, name);
            } else {
                GetGlobalTypesHolder()->InitializeBuiltin(name, var->TsTypeChecker());
            }
        }
    }

    AddStatus(CheckerStatus::BUILTINS_INITIALIZED);
}

void ETSChecker::InitializeBuiltin(varbinder::Variable *var, const util::StringView &name)
{
    Type *type {nullptr};
    if (var->Declaration()->Node()->IsClassDefinition()) {
        type = BuildBasicClassProperties(var->Declaration()->Node()->AsClassDefinition());
    } else {
        ES2PANDA_ASSERT(var->Declaration()->Node()->IsTSInterfaceDeclaration());
        type = BuildBasicInterfaceProperties(var->Declaration()->Node()->AsTSInterfaceDeclaration());
    }
    GetGlobalTypesHolder()->InitializeBuiltin(name, type);
}

bool ETSChecker::StartChecker(varbinder::VarBinder *varbinder, const util::Options &options)
{
    if (options.IsParseOnly()) {
        return false;
    }

        // 第一次调用CheckProgram时，设置当前program为主文件
    mainFileProgram_ = Program();
    auto *etsBinder = varbinder->AsETSBinder();
    InitializeBuiltins(etsBinder);

    bool isEvalMode = (debugInfoPlugin_ != nullptr);
    if (UNLIKELY(isEvalMode)) {
        // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
        debugInfoPlugin_->PreCheck();
    }

    CheckProgram(Program(), true);

    if (UNLIKELY(isEvalMode)) {
        // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
        debugInfoPlugin_->PostCheck();
    }

#ifndef NDEBUG
    for (auto *func : varbinder->Functions()) {
        ES2PANDA_ASSERT(!func->Node()->AsScriptFunction()->Scope()->Name().Empty());
    }
#endif

    if (options.IsDumpDynamicAst()) {
        std::cout << Program()->Dump() << std::endl;
    }

    CheckWarnings(Program(), options);

    // Lazy checker: 在checker阶段末尾处理所有搜集的classDef
    ProcessPendingClassDefs();
    ClearPendingClassDefs();

    return !IsAnyError();
}

evaluate::ScopedDebugInfoPlugin *ETSChecker::GetDebugInfoPlugin()
{
    return debugInfoPlugin_;
}

const evaluate::ScopedDebugInfoPlugin *ETSChecker::GetDebugInfoPlugin() const
{
    return debugInfoPlugin_;
}

void ETSChecker::SetDebugInfoPlugin(evaluate::ScopedDebugInfoPlugin *debugInfo)
{
    debugInfoPlugin_ = debugInfo;
}

void ETSChecker::CheckProgram(parser::Program *program, bool runAnalysis)
{
    auto *savedProgram = Program();
    SetProgram(program);

    ES2PANDA_ASSERT(Program()->Ast()->IsProgram());

    Program()->Ast()->Check(this);

    if (runAnalysis && !IsAnyError()) {
        AliveAnalyzer aliveAnalyzer(Program()->Ast(), this);
        AssignAnalyzer(this).Analyze(Program()->Ast());
    }

    ES2PANDA_ASSERT(VarBinder()->AsETSBinder()->GetExternalRecordTable().find(program)->second);

    SetProgram(savedProgram);
}

// Lazy checker: 管理搜集的classDef的方法实现
void ETSChecker::AddPendingClassDef(ir::ClassDefinition *classDef, CheckerStatus status)
{
    if (classDef != nullptr) {
        pendingClassDefs_.emplace_back(classDef, status);
    }
}

void ETSChecker::ProcessPendingClassDefs()
{
    for (auto &[classDef, savedStatus] : pendingClassDefs_) {
        if (classDef != nullptr && classDef->Parent() != nullptr && 
            classDef->Parent()->IsClassDeclaration()) {
            auto *classDecl = classDef->Parent()->AsClassDeclaration();
            
            // 检查是否已经被标记为CHECKED
            if (!classDecl->HasAstNodeFlags(ir::AstNodeFlags::CHECKED)) {
                // 直接使用搜集时保存的CheckerStatus
                checker::SavedCheckerContext savedContext(this, savedStatus);
                checker::ScopeContext scopeCtx(this, classDef->Scope());
                
                // 执行完整的类检查
                classDecl->Check(this);
                
                // 设置CHECKED标志并传播到所有子节点
                classDecl->AddAstNodeFlags(ir::AstNodeFlags::CHECKED);
                classDecl->IterateRecursively([](ir::AstNode *node) -> void {
                    node->AddAstNodeFlags(ir::AstNodeFlags::CHECKED);
                });
            }
        }
    }
}

void ETSChecker::ClearPendingClassDefs()
{
    pendingClassDefs_.clear();
}

// // Lazy checker: 按需检查外部符号
// void ETSChecker::CheckExternalSymbolOnDemand(ir::AstNode *symbolNode)
// {
//     if (symbolNode == nullptr) {
//         return;
//     }
    
//     parser::Program *declProgram = nullptr;
    
//     // 获取符号所在的程序并检查是否已被标记
//     if (symbolNode->IsClassDeclaration()) {
//         auto *classDecl = symbolNode->AsClassDeclaration();
//         if (classDecl->HasAstNodeFlags(ir::AstNodeFlags::CHECKED)) {
//             return; // 已被检查过
//         }
        
//         // 安全获取程序
//         auto *topStatement = classDecl->GetTopStatement();
//         if (topStatement == nullptr || !topStatement->IsETSModule()) {
//             return; // 无法获取程序
//         }
//         declProgram = topStatement->AsETSModule()->Program();
//     } else if (symbolNode->IsTSInterfaceDeclaration()) {
//         auto *interfaceDecl = symbolNode->AsTSInterfaceDeclaration();
//         if (interfaceDecl->HasAstNodeFlags(ir::AstNodeFlags::CHECKED)) {
//             return; // 已被检查过
//         }
        
//         // 安全获取程序
//         auto *topStatement = interfaceDecl->GetTopStatement();
//         if (topStatement == nullptr || !topStatement->IsETSModule()) {
//             return; // 无法获取程序
//         }
//         declProgram = topStatement->AsETSModule()->Program();
//     }

//     if (declProgram == nullptr) {
//         return; // 无法获取程序信息
//     }
    
//     auto *currentProgram = VarBinder()->Program();
//     if (currentProgram == declProgram) {
//         return; // 不是外部符号
//     }
    
//     // 检查外部符号时，设置适当的上下文并调用完整的Check方法
//     // Check方法内部会处理所有必要的步骤：
//     // 1. 基本属性构建 (BuildBasicClassProperties/BuildBasicInterfaceProperties)
//     // 2. 依赖关系建立 (GetInterfaces, GetSuperType)
//     // 3. 成员解析 (ResolveDeclaredMembersOfObject)
//     // 4. 方法签名构建 (BuildFunctionSignature)
//     // 5. 完整检查和验证
    
//     auto *savedProgram = Program();
//     SetProgram(declProgram);
    
//     // 设置外部检查上下文，避免无限递归
//     checker::SavedCheckerContext savedContext(this, Context().Status(), Context().ContainingClass());
//     AddStatus(checker::CheckerStatus::IN_EXTERNAL);
    
//     try {
//         // 调用完整的Check方法，让其内部处理所有依赖关系建立
//         symbolNode->Check(this);
//     } catch (...) {
//         // 如果检查失败，至少标记为已检查，避免重复尝试
//         symbolNode->AddAstNodeFlags(ir::AstNodeFlags::CHECKED);
//         SetProgram(savedProgram);
//         throw;
//     }
    
//     SetProgram(savedProgram);
// }

void ETSChecker::CheckWarnings(parser::Program *program, const util::Options &options)
{
    const auto &etsWarningCollection = options.GetEtsWarningCollection();
    for (const auto warning : etsWarningCollection) {
        ETSWarningAnalyzer(Program()->Ast(), program, warning, DiagnosticEngine());
    }
}

Type *ETSChecker::CheckTypeCached(ir::Expression *expr)
{
    if (expr->TsTypeChecker() == nullptr) {
        expr->SetTsType(expr->Check(this));
    }

    return expr->TsTypeChecker();
}

bool ETSChecker::IsClassStaticMethod(checker::ETSObjectType *objType, checker::Signature *signature)
{
    return objType->HasObjectFlag(checker::ETSObjectFlags::CLASS) &&
           signature->HasSignatureFlag(checker::SignatureFlags::STATIC);
}

[[nodiscard]] TypeFlag ETSChecker::TypeKind(const Type *const type) noexcept
{
    // These types were not present in the ETS_TYPE list. Some of them are omitted intentionally, other are just bugs
    static constexpr auto TO_CLEAR = TypeFlag::CONSTANT | TypeFlag::GENERIC | TypeFlag::ETS_INT_ENUM |
                                     TypeFlag::ETS_STRING_ENUM | TypeFlag::READONLY | TypeFlag::BIGINT_LITERAL |
                                     TypeFlag::ETS_TYPE_ALIAS | TypeFlag::TYPE_ERROR;

    CHECK_NOT_NULL(type);
    auto res = static_cast<checker::TypeFlag>(type->TypeFlags() & ~(TO_CLEAR));
    ES2PANDA_ASSERT_POS(res == TypeFlag::NONE || helpers::math::IsPowerOfTwo(res & ~(TypeFlag::NONE)),
                        ark::es2panda::GetPositionForDiagnostic());
    return res;
}

template <typename... Args>
ETSObjectType *ETSChecker::AsETSObjectType(Type *(GlobalTypesHolder::*typeFunctor)(Args...), Args... args) const
{
    auto *ret = (GetGlobalTypesHolder()->*typeFunctor)(args...);
    return ret != nullptr ? ret->AsETSObjectType() : nullptr;
}

Type *ETSChecker::GlobalByteType() const
{
    return GetGlobalTypesHolder()->GlobalByteType();
}

Type *ETSChecker::GlobalByteBuiltinType() const
{
    return GetGlobalTypesHolder()->GlobalByteBuiltinType();
}

Type *ETSChecker::GlobalShortType() const
{
    return GetGlobalTypesHolder()->GlobalShortType();
}

Type *ETSChecker::GlobalShortBuiltinType() const
{
    return GetGlobalTypesHolder()->GlobalShortBuiltinType();
}

Type *ETSChecker::GlobalIntType() const
{
    return GetGlobalTypesHolder()->GlobalIntType();
}

Type *ETSChecker::GlobalIntBuiltinType() const
{
    return GetGlobalTypesHolder()->GlobalIntegerBuiltinType();
}

Type *ETSChecker::GlobalLongType() const
{
    return GetGlobalTypesHolder()->GlobalLongType();
}

Type *ETSChecker::GlobalLongBuiltinType() const
{
    return GetGlobalTypesHolder()->GlobalLongBuiltinType();
}

Type *ETSChecker::GlobalFloatType() const
{
    return GetGlobalTypesHolder()->GlobalFloatType();
}

Type *ETSChecker::GlobalFloatBuiltinType() const
{
    return GetGlobalTypesHolder()->GlobalFloatBuiltinType();
}

Type *ETSChecker::GlobalDoubleType() const
{
    return GetGlobalTypesHolder()->GlobalDoubleType();
}

Type *ETSChecker::GlobalDoubleBuiltinType() const
{
    return GetGlobalTypesHolder()->GlobalDoubleBuiltinType();
}

Type *ETSChecker::GlobalCharType() const
{
    return GetGlobalTypesHolder()->GlobalCharType();
}
Type *ETSChecker::GlobalCharBuiltinType() const
{
    return GetGlobalTypesHolder()->GlobalCharBuiltinType();
}

Type *ETSChecker::GlobalETSBooleanType() const
{
    return GetGlobalTypesHolder()->GlobalETSBooleanType();
}

Type *ETSChecker::GlobalETSBooleanBuiltinType() const
{
    return GetGlobalTypesHolder()->GlobalETSBooleanBuiltinType();
}

Type *ETSChecker::GlobalVoidType() const
{
    return GetGlobalTypesHolder()->GlobalETSVoidType();
}

Type *ETSChecker::GlobalETSNullType() const
{
    return GetGlobalTypesHolder()->GlobalETSNullType();
}

Type *ETSChecker::GlobalETSUndefinedType() const
{
    return GetGlobalTypesHolder()->GlobalETSUndefinedType();
}

Type *ETSChecker::GlobalETSAnyType() const
{
    return GetGlobalTypesHolder()->GlobalETSAnyType();
}

Type *ETSChecker::GlobalETSRelaxedAnyType() const
{
    return GetGlobalTypesHolder()->GlobalETSRelaxedAnyType();
}

Type *ETSChecker::GlobalETSNeverType() const
{
    return GetGlobalTypesHolder()->GlobalETSNeverType();
}

Type *ETSChecker::GlobalETSStringLiteralType() const
{
    return GetGlobalTypesHolder()->GlobalETSStringLiteralType();
}

Type *ETSChecker::GlobalETSBigIntType() const
{
    return GetGlobalTypesHolder()->GlobalETSBigIntBuiltinType();
}

Type *ETSChecker::GlobalWildcardType() const
{
    return GetGlobalTypesHolder()->GlobalWildcardType();
}

ETSObjectType *ETSChecker::GlobalETSObjectType() const
{
    return AsETSObjectType(&GlobalTypesHolder::GlobalETSObjectType);
}

ETSUnionType *ETSChecker::GlobalETSUnionUndefinedNull() const
{
    auto *ret = (GetGlobalTypesHolder()->*&GlobalTypesHolder::GlobalETSUnionUndefinedNull)();
    return ret != nullptr ? ret->AsETSUnionType() : nullptr;
}

ETSUnionType *ETSChecker::GlobalETSUnionUndefinedNullObject() const
{
    auto *ret = (GetGlobalTypesHolder()->*&GlobalTypesHolder::GlobalETSUnionUndefinedNullObject)();
    return ret != nullptr ? ret->AsETSUnionType() : nullptr;
}

ETSObjectType *ETSChecker::GlobalBuiltinClassType() const
{
    return AsETSObjectType(&GlobalTypesHolder::GlobalClassBuiltinType);
}

ETSObjectType *ETSChecker::GlobalBuiltinETSResizableArrayType() const
{
    return AsETSObjectType(&GlobalTypesHolder::GlobalArrayBuiltinType);
}

ETSObjectType *ETSChecker::GlobalBuiltinETSStringType() const
{
    return AsETSObjectType(&GlobalTypesHolder::GlobalETSStringBuiltinType);
}

ETSObjectType *ETSChecker::GlobalBuiltinETSBigIntType() const
{
    return AsETSObjectType(&GlobalTypesHolder::GlobalETSBigIntBuiltinType);
}

ETSObjectType *ETSChecker::GlobalBuiltinTypeType() const
{
    return AsETSObjectType(&GlobalTypesHolder::GlobalTypeBuiltinType);
}

ETSObjectType *ETSChecker::GlobalBuiltinExceptionType() const
{
    return AsETSObjectType(&GlobalTypesHolder::GlobalExceptionBuiltinType);
}

ETSObjectType *ETSChecker::GlobalBuiltinErrorType() const
{
    return AsETSObjectType(&GlobalTypesHolder::GlobalErrorBuiltinType);
}

ETSObjectType *ETSChecker::GlobalStringBuilderBuiltinType() const
{
    return AsETSObjectType(&GlobalTypesHolder::GlobalStringBuilderBuiltinType);
}

ETSObjectType *ETSChecker::GlobalBuiltinPromiseType() const
{
    return AsETSObjectType(&GlobalTypesHolder::GlobalPromiseBuiltinType);
}

ETSObjectType *ETSChecker::GlobalBuiltinFunctionType() const
{
    return AsETSObjectType(&GlobalTypesHolder::GlobalFunctionBuiltinType);
}

ETSObjectType *ETSChecker::GlobalBuiltinJSRuntimeType() const
{
    return AsETSObjectType(&GlobalTypesHolder::GlobalJSRuntimeBuiltinType);
}

ETSObjectType *ETSChecker::GlobalBuiltinJSValueType() const
{
    return AsETSObjectType(&GlobalTypesHolder::GlobalJSValueBuiltinType);
}

ETSObjectType *ETSChecker::GlobalBuiltinFunctionType(size_t nargs, bool hasRest) const
{
    return AsETSObjectType(&GlobalTypesHolder::GlobalFunctionBuiltinType, nargs, hasRest);
}

ETSObjectType *ETSChecker::GlobalBuiltinLambdaType(size_t nargs, bool hasRest) const
{
    return AsETSObjectType(&GlobalTypesHolder::GlobalLambdaBuiltinType, nargs, hasRest);
}

ETSObjectType *ETSChecker::GlobalBuiltinTupleType(size_t nargs) const
{
    return AsETSObjectType(&GlobalTypesHolder::GlobalTupleBuiltinType, nargs);
}

size_t ETSChecker::GlobalBuiltinFunctionTypeVariadicThreshold() const
{
    return GetGlobalTypesHolder()->VariadicFunctionTypeThreshold();
}

ETSObjectType *ETSChecker::GlobalBuiltinDynamicType(Language lang) const
{
    if (lang.GetId() == Language::Id::JS) {
        return GlobalBuiltinJSValueType();
    }
    return nullptr;
}

ETSObjectType *ETSChecker::GlobalBuiltinBoxType(Type *contents)
{
    ES2PANDA_ASSERT(contents->IsETSReferenceType());
    if (!contents->IsETSUnboxableObject()) {
        auto *base = AsETSObjectType(&GlobalTypesHolder::GlobalBoxBuiltinType);
        auto substitution = Substitution {};
        ES2PANDA_ASSERT(base != nullptr);
        substitution.emplace(base->TypeArguments()[0]->AsETSTypeParameter(), contents);
        return base->Substitute(Relation(), &substitution);
    }

    switch (contents->AsETSObjectType()->UnboxableKind()) {
        case ETSObjectFlags::BUILTIN_BOOLEAN:
            return AsETSObjectType(&GlobalTypesHolder::GlobalBooleanBoxBuiltinType);
        case ETSObjectFlags::BUILTIN_BYTE:
            return AsETSObjectType(&GlobalTypesHolder::GlobalByteBoxBuiltinType);
        case ETSObjectFlags::BUILTIN_SHORT:
            return AsETSObjectType(&GlobalTypesHolder::GlobalShortBoxBuiltinType);
        case ETSObjectFlags::BUILTIN_CHAR:
            return AsETSObjectType(&GlobalTypesHolder::GlobalCharBoxBuiltinType);
        case ETSObjectFlags::BUILTIN_INT:
            return AsETSObjectType(&GlobalTypesHolder::GlobalIntBoxBuiltinType);
        case ETSObjectFlags::BUILTIN_LONG:
            return AsETSObjectType(&GlobalTypesHolder::GlobalLongBoxBuiltinType);
        case ETSObjectFlags::BUILTIN_FLOAT:
            return AsETSObjectType(&GlobalTypesHolder::GlobalFloatBoxBuiltinType);
        case ETSObjectFlags::BUILTIN_DOUBLE:
            return AsETSObjectType(&GlobalTypesHolder::GlobalDoubleBoxBuiltinType);
        default: {
            ES2PANDA_UNREACHABLE();
        }
    }
}

GlobalArraySignatureMap &ETSChecker::GlobalArrayTypes()
{
    return globalArraySignatures_;
}

const GlobalArraySignatureMap &ETSChecker::GlobalArrayTypes() const
{
    return globalArraySignatures_;
}

const ArenaSet<util::StringView> &ETSChecker::UnionAssemblerTypes() const
{
    return unionAssemblerTypes_;
}

ArenaSet<util::StringView> &ETSChecker::UnionAssemblerTypes()
{
    return unionAssemblerTypes_;
}

Type *ETSChecker::GlobalTypeError() const
{
    return GetGlobalTypesHolder()->GlobalTypeError();
}

Type *ETSChecker::InvalidateType(ir::Typed<ir::AstNode> *node)
{
    return node->SetTsType(GlobalTypeError());
}

Type *ETSChecker::TypeError(ir::Typed<ir::AstNode> *node, const diagnostic::DiagnosticKind &diagKind,
                            const lexer::SourcePosition &at)
{
    return TypeError(node, diagKind, util::DiagnosticMessageParams {}, at);
}

Type *ETSChecker::TypeError(ir::Typed<ir::AstNode> *node, const diagnostic::DiagnosticKind &diagKind,
                            const util::DiagnosticMessageParams &list, const lexer::SourcePosition &at)
{
    LogError(diagKind, list, at);
    return InvalidateType(node);
}

Type *ETSChecker::TypeError(varbinder::Variable *var, const diagnostic::DiagnosticKind &diagKind,
                            const lexer::SourcePosition &at)
{
    return TypeError(var, diagKind, {}, at);
}

Type *ETSChecker::TypeError(varbinder::Variable *var, const diagnostic::DiagnosticKind &diagKind,
                            const util::DiagnosticMessageParams &list, const lexer::SourcePosition &at)
{
    LogError(diagKind, list, at);
    var->SetTsType(GlobalTypeError());
    return var->TsType();
}

void ETSChecker::HandleUpdatedCallExpressionNode(ir::CallExpression *callExpr)
{
    // SUPPRESS_CSA_NEXTLINE(alpha.core.AllocatorETSCheckerHint)
    VarBinder()->AsETSBinder()->HandleCustomNodes(callExpr);
}

Type *ETSChecker::SelectGlobalIntegerTypeForNumeric(Type *type) const noexcept
{
    if (type->IsETSObjectType()) {
        auto const *objectType = type->AsETSObjectType();

        if (objectType->HasObjectFlag(ETSObjectFlags::BUILTIN_FLOAT)) {
            return GlobalIntBuiltinType();
        }

        if (objectType->HasObjectFlag(ETSObjectFlags::BUILTIN_DOUBLE)) {
            return GlobalLongBuiltinType();
        }
    }
    return type;
}

Signature *ETSChecker::FindExtensionSetterInMap(util::StringView name, ETSObjectType *type)
{
    return GetGlobalTypesHolder()->FindExtensionSetterInMap(name, type);
}

Signature *ETSChecker::FindExtensionGetterInMap(util::StringView name, ETSObjectType *type)
{
    return GetGlobalTypesHolder()->FindExtensionGetterInMap(name, type);
}

void ETSChecker::InsertExtensionSetterToMap(util::StringView name, ETSObjectType *type, Signature *sig)
{
    GetGlobalTypesHolder()->InsertExtensionSetterToMap(name, type, sig);
}

void ETSChecker::InsertExtensionGetterToMap(util::StringView name, ETSObjectType *type, Signature *sig)
{
    GetGlobalTypesHolder()->InsertExtensionGetterToMap(name, type, sig);
}

bool ETSChecker::TypeHasDefaultValue(Type *tp) const
{
    return tp->IsBuiltinNumeric() || tp->IsETSBooleanType() || tp->IsETSCharType() ||
           Relation()->IsSupertypeOf(GlobalETSUndefinedType(), tp);
}

/* Invoke method name in functional interfaces */
std::string ETSChecker::FunctionalInterfaceInvokeName(size_t arity, bool hasRest)
{
    if (arity < GlobalBuiltinFunctionTypeVariadicThreshold()) {
        return (hasRest ? "invokeR" : "invoke") + std::to_string(arity);
    }
    return "unsafeCall";
}

}  // namespace ark::es2panda::checker
