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
 
#include <string>
#include <vector>

#include "common-interop.h"
#include "es2panda_lib.h"

#include "bridge_common.h"

#ifdef KOALA_INTEROP_MODULE
#undef KOALA_INTEROP_MODULE
#endif

#define KOALA_INTEROP_MODULE Es2panda

namespace Es2panda::Bridge {

// static KNativePointer impl_CreateConfig(KStringArray argv)
// {
//     fprintf(stdout, "Kee bridge impl_CreateConfig start\n");
//     auto&& _argv_ = MakeArrayObject(argv);
//     auto&& _argv_size_ = static_cast<int32_t>(_argv_.size());
//     auto&& _argv_data_ = _argv_.data();
//     fprintf(stdout, "Kee bridge impl_CreateConfig 1\n");
//     auto imp = GetImpl();
//     fprintf(stdout, "Kee bridge impl_CreateConfig 2 %p\n", imp->CreateConfig);
//     fprintf(stdout, "Kee bridge impl_CreateConfig _argv_size_ %d\n", _argv_size_);
//     fprintf(stdout, "Kee bridge impl_CreateConfig _argv_data_ %p\n", _argv_data_);
//     auto&& _result_ = GetImpl()->CreateConfig(_argv_size_, _argv_data_);
//     fprintf(stdout, "Kee bridge impl_CreateConfig end: result = %p\n", _result_);
//     return reinterpret_cast<KNativePointer>(_result_);
// }
// KOALA_INTEROP_1(CreateConfig, KNativePointer, KStringArray);


inline KUInt unpackUInt(const KByte* bytes) {
    return (bytes[0] | (bytes[1] << 8) | (bytes[2] << 16) | (bytes[3] << 24));
}

KNativePointer impl_CreateConfig(KInt argc, KStringArray argvPtr) {
    // int argc = 7;
    fprintf(stdout, "Kee Koala impl_CreateConfig start 111\n");
    const std::size_t HEADER_LEN = 4;

    const char** argv = new const char*[argc];
    std::size_t position = HEADER_LEN;
    std::size_t str_len;
    for (std::size_t i = 0; i < static_cast<std::size_t>(argc); ++i) {
        fprintf(stdout, "Kee Koala impl_CreateConfig start index = %d\n", (int)i);
        str_len = unpackUInt(argvPtr + position);
        fprintf(stdout, "Kee Koala impl_CreateConfig start index = %d str_len =%d \n", (int)i, (int)str_len);
        position += HEADER_LEN;
        argv[i] = strdup(std::string(reinterpret_cast<const char*>(argvPtr + position), str_len).c_str());
        fprintf(stdout, "Kee Koala impl_CreateConfig argv  = %s \n", argv[i]);
        position += str_len;
        fprintf(stdout, "Kee Koala impl_CreateConfig end index = %d\n", (int)i);
    }
    fprintf(stdout, "Kee Koala impl_CreateConfig argc %d\n", (int)argc);
    fprintf(stdout, "Kee Koala impl_CreateConfig argv %p\n", argv);
    auto ret = GetImpl()->CreateConfig(argc, argv);
    fprintf(stdout, "Kee Koala impl_CreateConfig end: result = %p\n", ret);
    return ret;
}
KOALA_INTEROP_2(CreateConfig, KNativePointer, KInt, KStringArray)

static void impl_DestroyConfig(KNativePointer config)
{
    auto&& _config_ = reinterpret_cast<es2panda_Config *>(config);
    GetImpl()->DestroyConfig(_config_);
}
KOALA_INTEROP_V1(DestroyConfig, KNativePointer);

static KNativePointer impl_CreateContextFromFile(KNativePointer config, KString& fileName)
{
    auto&& _config_ = reinterpret_cast<es2panda_Config *>(config);
    auto&& _fileName_ = MakeStringObject(fileName);
    auto&& _result_ = GetImpl()->CreateContextFromFile(_config_, _fileName_.data());
    return reinterpret_cast<KNativePointer>(_result_);
}
KOALA_INTEROP_2(CreateContextFromFile, KNativePointer, KNativePointer, KString);

static KNativePointer impl_CreateContextFromString(KNativePointer config, KString& source, KString& fileName)
{
    auto&& _config_ = reinterpret_cast<es2panda_Config *>(config);
    auto&& _source_ = MakeStringObject(source);
    auto&& _fileName_ = MakeStringObject(fileName);
    auto&& _result_ = GetImpl()->CreateContextFromString(_config_, _source_.data(), _fileName_.data());
    return reinterpret_cast<KNativePointer>(_result_);
}
KOALA_INTEROP_3(CreateContextFromString, KNativePointer, KNativePointer, KString, KString);

static KNativePointer impl_ProceedToState(KNativePointer context, KInt state)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _state_ = static_cast<es2panda_ContextState>(state);
    auto&& _result_ = GetImpl()->ProceedToState(_context_, _state_);
    return reinterpret_cast<KNativePointer>(_result_);
}
KOALA_INTEROP_2(ProceedToState, KNativePointer, KNativePointer, KInt);

static void impl_DestroyContext(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    GetImpl()->DestroyContext(_context_);
}
KOALA_INTEROP_V1(DestroyContext, KNativePointer);

static KInt impl_ContextState(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->ContextState(_context_);
    return _result_;
}
KOALA_INTEROP_1(ContextState, KInt, KNativePointer);

static KNativePointer impl_ContextErrorMessage(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->ContextErrorMessage(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(ContextErrorMessage, KNativePointer, KNativePointer);

static KNativePointer impl_ContextProgram(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->ContextProgram(_context_);
    return reinterpret_cast<KNativePointer>(_result_);
}
KOALA_INTEROP_1(ContextProgram, KNativePointer, KNativePointer);

static KNativePointer impl_ProgramAst(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Program *>(instance);
    auto&& _result_ = GetImpl()->ProgramAst(_instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(ProgramAst, KNativePointer, KNativePointer);

static KNativePointer impl_ProgramExternalSources(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Program *>(instance);
    size_t _resultSize_ = 0;
    auto&& _result_ = GetImpl()->ProgramExternalSources(_instance_, &_resultSize_);
    return MakeResult(_result_, _resultSize_);
}
KOALA_INTEROP_1(ProgramExternalSources, KNativePointer, KNativePointer);

static KNativePointer impl_ExternalSourceName(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_ExternalSource *>(instance);
    auto&& _result_ = GetImpl()->ExternalSourceName(_instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(ExternalSourceName, KNativePointer, KNativePointer);

static KNativePointer impl_ExternalSourcePrograms(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_ExternalSource *>(instance);
    size_t _resultSize_ = 0;
    auto&& _result_ = GetImpl()->ExternalSourcePrograms(_instance_, &_resultSize_);
    return MakeResult(_result_, _resultSize_);
}
KOALA_INTEROP_1(ExternalSourcePrograms, KNativePointer, KNativePointer);

static KNativePointer impl_CreateSourcePosition(KNativePointer context, KUInt index, KUInt line)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _index_ = index;
    auto&& _line_ = line;
    auto&& _result_ = GetImpl()->CreateSourcePosition(_context_, _index_, _line_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateSourcePosition, KNativePointer, KNativePointer, KUInt, KUInt);

static KUInt impl_SourcePositionIndex(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_SourcePosition *>(instance);
    auto&& _result_ = GetImpl()->SourcePositionIndex(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(SourcePositionIndex, KUInt, KNativePointer, KNativePointer);

static KUInt impl_SourcePositionLine(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_SourcePosition *>(instance);
    auto&& _result_ = GetImpl()->SourcePositionLine(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(SourcePositionLine, KUInt, KNativePointer, KNativePointer);

static KNativePointer impl_CreateSourceRange(KNativePointer context, KNativePointer start, KNativePointer end)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _start_ = reinterpret_cast<es2panda_SourcePosition *>(start);
    auto&& _end_ = reinterpret_cast<es2panda_SourcePosition *>(end);
    auto&& _result_ = GetImpl()->CreateSourceRange(_context_, _start_, _end_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateSourceRange, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_SourceRangeStart(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_SourceRange *>(instance);
    auto&& _result_ = GetImpl()->SourceRangeStart(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(SourceRangeStart, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_SourceRangeEnd(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_SourceRange *>(instance);
    auto&& _result_ = GetImpl()->SourceRangeEnd(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(SourceRangeEnd, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AllocMemory(KNativePointer context, KUInt numberOfElements, KUInt sizeOfElement)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _numberOfElements_ = numberOfElements;
    auto&& _sizeOfElement_ = sizeOfElement;
    auto&& _result_ = GetImpl()->AllocMemory(_context_, _numberOfElements_, _sizeOfElement_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(AllocMemory, KNativePointer, KNativePointer, KUInt, KUInt);

static void impl_LogTypeError(KNativePointer context, KString& errorMsg, KNativePointer pos)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _errorMsg_ = MakeStringObject(errorMsg);
    auto&& _pos_ = reinterpret_cast<es2panda_SourcePosition *>(pos);
    GetImpl()->LogTypeError(_context_, _errorMsg_.data(), _pos_);
}
KOALA_INTEROP_V3(LogTypeError, KNativePointer, KString, KNativePointer);

static void impl_LogWarning(KNativePointer context, KString& warnMsg, KNativePointer pos)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _warnMsg_ = MakeStringObject(warnMsg);
    auto&& _pos_ = reinterpret_cast<es2panda_SourcePosition *>(pos);
    GetImpl()->LogWarning(_context_, _warnMsg_.data(), _pos_);
}
KOALA_INTEROP_V3(LogWarning, KNativePointer, KString, KNativePointer);

static void impl_LogSyntaxError(KNativePointer context, KString& errorMsg, KNativePointer pos)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _errorMsg_ = MakeStringObject(errorMsg);
    auto&& _pos_ = reinterpret_cast<es2panda_SourcePosition *>(pos);
    GetImpl()->LogSyntaxError(_context_, _errorMsg_.data(), _pos_);
}
KOALA_INTEROP_V3(LogSyntaxError, KNativePointer, KString, KNativePointer);

static KInt impl_Es2pandaEnumFromString(KNativePointer context, KString& str)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _str_ = MakeStringObject(str);
    auto&& _result_ = GetImpl()->Es2pandaEnumFromString(_context_, _str_.data());
    return _result_;
}
KOALA_INTEROP_2(Es2pandaEnumFromString, KInt, KNativePointer, KString);

static KNativePointer impl_Es2pandaEnumToString(KNativePointer context, KInt id)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _id_ = static_cast<Es2pandaEnum>(id);
    auto&& _result_ = GetImpl()->Es2pandaEnumToString(_context_, _id_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(Es2pandaEnumToString, KNativePointer, KNativePointer, KInt);

static KNativePointer impl_DeclarationFromIdentifier(KNativePointer context, KNativePointer node)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _node_ = reinterpret_cast<es2panda_AstNode *>(node);
    auto&& _result_ = GetImpl()->DeclarationFromIdentifier(_context_, _node_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(DeclarationFromIdentifier, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateASTVerifier(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateASTVerifier(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateASTVerifier, KNativePointer, KNativePointer);

static void impl_ASTVerifierVerify(KNativePointer context, KNativePointer instance, KString& phaseName)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstVerifier *>(instance);
    auto&& _phaseName_ = MakeStringObject(phaseName);
    GetImpl()->ASTVerifierVerify(_context_, _instance_, _phaseName_.data());
}
KOALA_INTEROP_V3(ASTVerifierVerify, KNativePointer, KNativePointer, KString);

static void impl_ASTVerifierIntroduceNewInvariants(KNativePointer context, KNativePointer instance, KString& occurredPhaseName)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstVerifier *>(instance);
    auto&& _occurredPhaseName_ = MakeStringObject(occurredPhaseName);
    GetImpl()->ASTVerifierIntroduceNewInvariants(_context_, _instance_, _occurredPhaseName_.data());
}
KOALA_INTEROP_V3(ASTVerifierIntroduceNewInvariants, KNativePointer, KNativePointer, KString);

static void impl_ASTVerifierSuppress(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstVerifier *>(instance);
    GetImpl()->ASTVerifierSuppress(_context_, _instance_);
}
KOALA_INTEROP_V2(ASTVerifierSuppress, KNativePointer, KNativePointer);

static void impl_ASTVerifierDumpMessagesConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstVerifier *>(instance);
    GetImpl()->ASTVerifierDumpMessagesConst(_context_, _instance_);
}
KOALA_INTEROP_V2(ASTVerifierDumpMessagesConst, KNativePointer, KNativePointer);

static KBoolean impl_ASTVerifierHasErrorsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstVerifier *>(instance);
    auto&& _result_ = GetImpl()->ASTVerifierHasErrorsConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ASTVerifierHasErrorsConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ASTVerifierHasWarningsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstVerifier *>(instance);
    auto&& _result_ = GetImpl()->ASTVerifierHasWarningsConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ASTVerifierHasWarningsConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_CreateAstDumper(KNativePointer context, KNativePointer node, KString& sourceCode)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _node_ = reinterpret_cast<es2panda_AstNode *>(node);
    auto&& _sourceCode_ = MakeStringObject(sourceCode);
    auto&& _result_ = GetImpl()->CreateAstDumper(_context_, _node_, _sourceCode_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateAstDumper, KNativePointer, KNativePointer, KNativePointer, KString);

static KNativePointer impl_AstDumperStrConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstDumper *>(instance);
    auto&& _result_ = GetImpl()->AstDumperStrConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AstDumperStrConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsProgramConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsProgramConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsProgramConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsStatementConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsStatementConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsStatementConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsExpressionConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsExpressionConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsExpressionConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsTypedConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsTypedConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsTypedConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_AstNodeAsTyped(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeAsTyped(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AstNodeAsTyped, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AstNodeAsTypedConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeAsTypedConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AstNodeAsTypedConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsBrokenStatementConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsBrokenStatementConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsBrokenStatementConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_AstNodeAsExpression(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeAsExpression(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AstNodeAsExpression, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AstNodeAsExpressionConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeAsExpressionConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AstNodeAsExpressionConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AstNodeAsStatement(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeAsStatement(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AstNodeAsStatement, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AstNodeAsStatementConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeAsStatementConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AstNodeAsStatementConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AstNodeStartConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeStartConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AstNodeStartConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AstNodeEndConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeEndConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AstNodeEndConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AstNodeRangeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeRangeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AstNodeRangeConst, KNativePointer, KNativePointer, KNativePointer);

static KInt impl_AstNodeTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeTypeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeTypeConst, KInt, KNativePointer, KNativePointer);

static KNativePointer impl_AstNodeParent(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeParent(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AstNodeParent, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AstNodeParentConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeParentConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AstNodeParentConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_AstNodeSetParent(KNativePointer context, KNativePointer instance, KNativePointer parent)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _parent_ = reinterpret_cast<es2panda_AstNode *>(parent);
    GetImpl()->AstNodeSetParent(_context_, _instance_, _parent_);
}
KOALA_INTEROP_V3(AstNodeSetParent, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AstNodeVariableConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeVariableConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AstNodeVariableConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_AstNodeSetVariable(KNativePointer context, KNativePointer instance, KNativePointer variable)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _variable_ = reinterpret_cast<es2panda_Variable *>(variable);
    GetImpl()->AstNodeSetVariable(_context_, _instance_, _variable_);
}
KOALA_INTEROP_V3(AstNodeSetVariable, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeCanHaveDecoratorConst(KNativePointer context, KNativePointer instance, KBoolean inTs)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _inTs_ = inTs;
    auto&& _result_ = GetImpl()->AstNodeCanHaveDecoratorConst(_context_, _instance_, _inTs_);
    return _result_;
}
KOALA_INTEROP_3(AstNodeCanHaveDecoratorConst, KBoolean, KNativePointer, KNativePointer, KBoolean);

static KBoolean impl_AstNodeIsReadonlyConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsReadonlyConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsReadonlyConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsReadonlyTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsReadonlyTypeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsReadonlyTypeConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsOptionalDeclarationConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsOptionalDeclarationConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsOptionalDeclarationConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsDefiniteConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsDefiniteConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsDefiniteConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsConstructorConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsConstructorConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsConstructorConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsOverrideConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsOverrideConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsOverrideConst, KBoolean, KNativePointer, KNativePointer);

static void impl_AstNodeSetOverride(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    GetImpl()->AstNodeSetOverride(_context_, _instance_);
}
KOALA_INTEROP_V2(AstNodeSetOverride, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsAsyncConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsAsyncConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsAsyncConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsSynchronizedConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsSynchronizedConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsSynchronizedConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsNativeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsNativeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsNativeConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsConstConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsConstConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsConstConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsStaticConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsStaticConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsStaticConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsFinalConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsFinalConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsFinalConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsAbstractConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsAbstractConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsAbstractConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsPublicConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsPublicConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsPublicConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsProtectedConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsProtectedConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsProtectedConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsPrivateConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsPrivateConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsPrivateConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsInternalConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsInternalConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsInternalConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsExportedConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsExportedConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsExportedConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsDefaultExportedConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsDefaultExportedConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsDefaultExportedConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsExportedTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsExportedTypeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsExportedTypeConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsDeclareConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsDeclareConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsDeclareConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsInConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsInConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsInConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsOutConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsOutConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsOutConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsSetterConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsSetterConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsSetterConst, KBoolean, KNativePointer, KNativePointer);

static void impl_AstNodeAddModifier(KNativePointer context, KNativePointer instance, KInt flags)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _flags_ = static_cast<Es2pandaModifierFlags>(flags);
    GetImpl()->AstNodeAddModifier(_context_, _instance_, _flags_);
}
KOALA_INTEROP_V3(AstNodeAddModifier, KNativePointer, KNativePointer, KInt);

static void impl_AstNodeClearModifier(KNativePointer context, KNativePointer instance, KInt flags)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _flags_ = static_cast<Es2pandaModifierFlags>(flags);
    GetImpl()->AstNodeClearModifier(_context_, _instance_, _flags_);
}
KOALA_INTEROP_V3(AstNodeClearModifier, KNativePointer, KNativePointer, KInt);

static KInt impl_AstNodeModifiers(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeModifiers(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeModifiers, KInt, KNativePointer, KNativePointer);

static KInt impl_AstNodeModifiersConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeModifiersConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeModifiersConst, KInt, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeHasExportAliasConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeHasExportAliasConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeHasExportAliasConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_AstNodeAsClassElement(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeAsClassElement(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AstNodeAsClassElement, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AstNodeAsClassElementConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeAsClassElementConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AstNodeAsClassElementConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AstNodeEnclosingScope(KNativePointer context, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    auto&& _result_ = GetImpl()->AstNodeEnclosingScope(_context_, nullptr, _expr_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AstNodeEnclosingScope, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_AstNodeIsScopeBearerConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeIsScopeBearerConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AstNodeIsScopeBearerConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_AstNodeScopeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeScopeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AstNodeScopeConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_AstNodeClearScope(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    GetImpl()->AstNodeClearScope(_context_, _instance_);
}
KOALA_INTEROP_V2(AstNodeClearScope, KNativePointer, KNativePointer);

static KNativePointer impl_AstNodeGetTopStatement(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeGetTopStatement(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AstNodeGetTopStatement, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AstNodeGetTopStatementConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeGetTopStatementConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AstNodeGetTopStatementConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AstNodeClone(KNativePointer context, KNativePointer instance, KNativePointer parent)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _parent_ = reinterpret_cast<es2panda_AstNode *>(parent);
    auto&& _result_ = GetImpl()->AstNodeClone(_context_, _instance_, _parent_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(AstNodeClone, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AstNodeDumpJSONConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeDumpJSONConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AstNodeDumpJSONConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AstNodeDumpEtsSrcConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeDumpEtsSrcConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AstNodeDumpEtsSrcConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_AstNodeDumpConst(KNativePointer context, KNativePointer instance, KNativePointer dumper)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _dumper_ = reinterpret_cast<es2panda_AstDumper *>(dumper);
    GetImpl()->AstNodeDumpConst(_context_, _instance_, _dumper_);
}
KOALA_INTEROP_V3(AstNodeDumpConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_AstNodeDumpConst1(KNativePointer context, KNativePointer instance, KNativePointer dumper)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _dumper_ = reinterpret_cast<es2panda_SrcDumper *>(dumper);
    GetImpl()->AstNodeDumpConst1(_context_, _instance_, _dumper_);
}
KOALA_INTEROP_V3(AstNodeDumpConst1, KNativePointer, KNativePointer, KNativePointer);

static void impl_AstNodeSetTransformedNode(KNativePointer context, KNativePointer instance, KString& transformationName, KNativePointer transformedNode)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _transformationName_ = MakeStringObject(transformationName);
    auto&& _transformedNode_ = reinterpret_cast<es2panda_AstNode *>(transformedNode);
    GetImpl()->AstNodeSetTransformedNode(_context_, _instance_, _transformationName_.data(), _transformedNode_);
}
KOALA_INTEROP_V4(AstNodeSetTransformedNode, KNativePointer, KNativePointer, KString, KNativePointer);

static void impl_AstNodeSetOriginalNode(KNativePointer context, KNativePointer instance, KNativePointer originalNode)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _originalNode_ = reinterpret_cast<es2panda_AstNode *>(originalNode);
    GetImpl()->AstNodeSetOriginalNode(_context_, _instance_, _originalNode_);
}
KOALA_INTEROP_V3(AstNodeSetOriginalNode, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AstNodeOriginalNodeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeOriginalNodeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AstNodeOriginalNodeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AstNodeFindNearestScope(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeFindNearestScope(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AstNodeFindNearestScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AstNodeRebind(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeRebind(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AstNodeRebind, KNativePointer, KNativePointer, KNativePointer);

static void impl_AstNodeRecheck(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    GetImpl()->AstNodeRecheck(_context_, _instance_);
}
KOALA_INTEROP_V2(AstNodeRecheck, KNativePointer, KNativePointer);

static KBoolean impl_IsExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsExpression, KBoolean, KNativePointer);

static KBoolean impl_IsStatement(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsStatement(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsStatement, KBoolean, KNativePointer);

static KBoolean impl_IsArrowFunctionExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsArrowFunctionExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsArrowFunctionExpression, KBoolean, KNativePointer);

static KBoolean impl_IsAnnotationDeclaration(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsAnnotationDeclaration(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsAnnotationDeclaration, KBoolean, KNativePointer);

static KBoolean impl_IsAnnotationUsage(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsAnnotationUsage(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsAnnotationUsage, KBoolean, KNativePointer);

static KBoolean impl_IsAssertStatement(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsAssertStatement(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsAssertStatement, KBoolean, KNativePointer);

static KBoolean impl_IsAwaitExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsAwaitExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsAwaitExpression, KBoolean, KNativePointer);

static KBoolean impl_IsBigIntLiteral(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsBigIntLiteral(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsBigIntLiteral, KBoolean, KNativePointer);

static KBoolean impl_IsBinaryExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsBinaryExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsBinaryExpression, KBoolean, KNativePointer);

static KBoolean impl_IsBlockStatement(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsBlockStatement(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsBlockStatement, KBoolean, KNativePointer);

static KBoolean impl_IsBooleanLiteral(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsBooleanLiteral(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsBooleanLiteral, KBoolean, KNativePointer);

static KBoolean impl_IsBreakStatement(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsBreakStatement(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsBreakStatement, KBoolean, KNativePointer);

static KBoolean impl_IsCallExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsCallExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsCallExpression, KBoolean, KNativePointer);

static KBoolean impl_IsCatchClause(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsCatchClause(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsCatchClause, KBoolean, KNativePointer);

static KBoolean impl_IsChainExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsChainExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsChainExpression, KBoolean, KNativePointer);

static KBoolean impl_IsCharLiteral(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsCharLiteral(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsCharLiteral, KBoolean, KNativePointer);

static KBoolean impl_IsClassDefinition(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsClassDefinition(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsClassDefinition, KBoolean, KNativePointer);

static KBoolean impl_IsClassDeclaration(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsClassDeclaration(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsClassDeclaration, KBoolean, KNativePointer);

static KBoolean impl_IsClassExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsClassExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsClassExpression, KBoolean, KNativePointer);

static KBoolean impl_IsClassProperty(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsClassProperty(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsClassProperty, KBoolean, KNativePointer);

static KBoolean impl_IsClassStaticBlock(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsClassStaticBlock(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsClassStaticBlock, KBoolean, KNativePointer);

static KBoolean impl_IsConditionalExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsConditionalExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsConditionalExpression, KBoolean, KNativePointer);

static KBoolean impl_IsContinueStatement(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsContinueStatement(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsContinueStatement, KBoolean, KNativePointer);

static KBoolean impl_IsDebuggerStatement(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsDebuggerStatement(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsDebuggerStatement, KBoolean, KNativePointer);

static KBoolean impl_IsDecorator(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsDecorator(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsDecorator, KBoolean, KNativePointer);

static KBoolean impl_IsDirectEvalExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsDirectEvalExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsDirectEvalExpression, KBoolean, KNativePointer);

static KBoolean impl_IsDoWhileStatement(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsDoWhileStatement(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsDoWhileStatement, KBoolean, KNativePointer);

static KBoolean impl_IsEmptyStatement(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsEmptyStatement(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsEmptyStatement, KBoolean, KNativePointer);

static KBoolean impl_IsExportAllDeclaration(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsExportAllDeclaration(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsExportAllDeclaration, KBoolean, KNativePointer);

static KBoolean impl_IsExportDefaultDeclaration(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsExportDefaultDeclaration(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsExportDefaultDeclaration, KBoolean, KNativePointer);

static KBoolean impl_IsExportNamedDeclaration(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsExportNamedDeclaration(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsExportNamedDeclaration, KBoolean, KNativePointer);

static KBoolean impl_IsExportSpecifier(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsExportSpecifier(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsExportSpecifier, KBoolean, KNativePointer);

static KBoolean impl_IsExpressionStatement(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsExpressionStatement(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsExpressionStatement, KBoolean, KNativePointer);

static KBoolean impl_IsForInStatement(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsForInStatement(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsForInStatement, KBoolean, KNativePointer);

static KBoolean impl_IsForOfStatement(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsForOfStatement(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsForOfStatement, KBoolean, KNativePointer);

static KBoolean impl_IsForUpdateStatement(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsForUpdateStatement(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsForUpdateStatement, KBoolean, KNativePointer);

static KBoolean impl_IsFunctionDeclaration(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsFunctionDeclaration(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsFunctionDeclaration, KBoolean, KNativePointer);

static KBoolean impl_IsFunctionExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsFunctionExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsFunctionExpression, KBoolean, KNativePointer);

static KBoolean impl_IsIdentifier(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsIdentifier(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsIdentifier, KBoolean, KNativePointer);

static KBoolean impl_IsDummyNode(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsDummyNode(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsDummyNode, KBoolean, KNativePointer);

static KBoolean impl_IsIfStatement(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsIfStatement(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsIfStatement, KBoolean, KNativePointer);

static KBoolean impl_IsImportDeclaration(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsImportDeclaration(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsImportDeclaration, KBoolean, KNativePointer);

static KBoolean impl_IsImportExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsImportExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsImportExpression, KBoolean, KNativePointer);

static KBoolean impl_IsImportDefaultSpecifier(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsImportDefaultSpecifier(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsImportDefaultSpecifier, KBoolean, KNativePointer);

static KBoolean impl_IsImportNamespaceSpecifier(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsImportNamespaceSpecifier(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsImportNamespaceSpecifier, KBoolean, KNativePointer);

static KBoolean impl_IsImportSpecifier(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsImportSpecifier(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsImportSpecifier, KBoolean, KNativePointer);

static KBoolean impl_IsLabelledStatement(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsLabelledStatement(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsLabelledStatement, KBoolean, KNativePointer);

static KBoolean impl_IsMemberExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsMemberExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsMemberExpression, KBoolean, KNativePointer);

static KBoolean impl_IsMetaProperty(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsMetaProperty(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsMetaProperty, KBoolean, KNativePointer);

static KBoolean impl_IsMethodDefinition(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsMethodDefinition(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsMethodDefinition, KBoolean, KNativePointer);

static KBoolean impl_IsNamedType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsNamedType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsNamedType, KBoolean, KNativePointer);

static KBoolean impl_IsNewExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsNewExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsNewExpression, KBoolean, KNativePointer);

static KBoolean impl_IsNullLiteral(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsNullLiteral(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsNullLiteral, KBoolean, KNativePointer);

static KBoolean impl_IsUndefinedLiteral(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsUndefinedLiteral(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsUndefinedLiteral, KBoolean, KNativePointer);

static KBoolean impl_IsNumberLiteral(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsNumberLiteral(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsNumberLiteral, KBoolean, KNativePointer);

static KBoolean impl_IsOmittedExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsOmittedExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsOmittedExpression, KBoolean, KNativePointer);

static KBoolean impl_IsPrefixAssertionExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsPrefixAssertionExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsPrefixAssertionExpression, KBoolean, KNativePointer);

static KBoolean impl_IsProperty(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsProperty(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsProperty, KBoolean, KNativePointer);

static KBoolean impl_IsRegExpLiteral(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsRegExpLiteral(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsRegExpLiteral, KBoolean, KNativePointer);

static KBoolean impl_IsETSReExportDeclaration(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsETSReExportDeclaration(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsETSReExportDeclaration, KBoolean, KNativePointer);

static KBoolean impl_IsReturnStatement(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsReturnStatement(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsReturnStatement, KBoolean, KNativePointer);

static KBoolean impl_IsScriptFunction(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsScriptFunction(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsScriptFunction, KBoolean, KNativePointer);

static KBoolean impl_IsSequenceExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsSequenceExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsSequenceExpression, KBoolean, KNativePointer);

static KBoolean impl_IsStringLiteral(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsStringLiteral(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsStringLiteral, KBoolean, KNativePointer);

static KBoolean impl_IsETSNullType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsETSNullType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsETSNullType, KBoolean, KNativePointer);

static KBoolean impl_IsETSUndefinedType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsETSUndefinedType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsETSUndefinedType, KBoolean, KNativePointer);

static KBoolean impl_IsETSNeverType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsETSNeverType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsETSNeverType, KBoolean, KNativePointer);

static KBoolean impl_IsETSStringLiteralType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsETSStringLiteralType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsETSStringLiteralType, KBoolean, KNativePointer);

static KBoolean impl_IsETSFunctionType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsETSFunctionType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsETSFunctionType, KBoolean, KNativePointer);

static KBoolean impl_IsETSWildcardType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsETSWildcardType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsETSWildcardType, KBoolean, KNativePointer);

static KBoolean impl_IsETSPrimitiveType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsETSPrimitiveType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsETSPrimitiveType, KBoolean, KNativePointer);

static KBoolean impl_IsETSPackageDeclaration(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsETSPackageDeclaration(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsETSPackageDeclaration, KBoolean, KNativePointer);

static KBoolean impl_IsETSClassLiteral(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsETSClassLiteral(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsETSClassLiteral, KBoolean, KNativePointer);

static KBoolean impl_IsETSTypeReference(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsETSTypeReference(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsETSTypeReference, KBoolean, KNativePointer);

static KBoolean impl_IsETSTypeReferencePart(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsETSTypeReferencePart(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsETSTypeReferencePart, KBoolean, KNativePointer);

static KBoolean impl_IsETSUnionType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsETSUnionType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsETSUnionType, KBoolean, KNativePointer);

static KBoolean impl_IsETSLaunchExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsETSLaunchExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsETSLaunchExpression, KBoolean, KNativePointer);

static KBoolean impl_IsETSNewArrayInstanceExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsETSNewArrayInstanceExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsETSNewArrayInstanceExpression, KBoolean, KNativePointer);

static KBoolean impl_IsETSNewMultiDimArrayInstanceExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsETSNewMultiDimArrayInstanceExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsETSNewMultiDimArrayInstanceExpression, KBoolean, KNativePointer);

static KBoolean impl_IsETSNewClassInstanceExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsETSNewClassInstanceExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsETSNewClassInstanceExpression, KBoolean, KNativePointer);

static KBoolean impl_IsETSImportDeclaration(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsETSImportDeclaration(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsETSImportDeclaration, KBoolean, KNativePointer);

static KBoolean impl_IsETSParameterExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsETSParameterExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsETSParameterExpression, KBoolean, KNativePointer);

static KBoolean impl_IsETSTuple(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsETSTuple(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsETSTuple, KBoolean, KNativePointer);

static KBoolean impl_IsETSModule(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsETSModule(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsETSModule, KBoolean, KNativePointer);

static KBoolean impl_IsSuperExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsSuperExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsSuperExpression, KBoolean, KNativePointer);

static KBoolean impl_IsETSStructDeclaration(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsETSStructDeclaration(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsETSStructDeclaration, KBoolean, KNativePointer);

static KBoolean impl_IsSwitchCaseStatement(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsSwitchCaseStatement(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsSwitchCaseStatement, KBoolean, KNativePointer);

static KBoolean impl_IsSwitchStatement(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsSwitchStatement(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsSwitchStatement, KBoolean, KNativePointer);

static KBoolean impl_IsTSEnumDeclaration(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSEnumDeclaration(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSEnumDeclaration, KBoolean, KNativePointer);

static KBoolean impl_IsTSEnumMember(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSEnumMember(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSEnumMember, KBoolean, KNativePointer);

static KBoolean impl_IsTSExternalModuleReference(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSExternalModuleReference(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSExternalModuleReference, KBoolean, KNativePointer);

static KBoolean impl_IsTSNumberKeyword(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSNumberKeyword(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSNumberKeyword, KBoolean, KNativePointer);

static KBoolean impl_IsTSAnyKeyword(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSAnyKeyword(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSAnyKeyword, KBoolean, KNativePointer);

static KBoolean impl_IsTSStringKeyword(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSStringKeyword(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSStringKeyword, KBoolean, KNativePointer);

static KBoolean impl_IsTSBooleanKeyword(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSBooleanKeyword(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSBooleanKeyword, KBoolean, KNativePointer);

static KBoolean impl_IsTSVoidKeyword(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSVoidKeyword(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSVoidKeyword, KBoolean, KNativePointer);

static KBoolean impl_IsTSUndefinedKeyword(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSUndefinedKeyword(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSUndefinedKeyword, KBoolean, KNativePointer);

static KBoolean impl_IsTSUnknownKeyword(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSUnknownKeyword(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSUnknownKeyword, KBoolean, KNativePointer);

static KBoolean impl_IsTSObjectKeyword(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSObjectKeyword(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSObjectKeyword, KBoolean, KNativePointer);

static KBoolean impl_IsTSBigintKeyword(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSBigintKeyword(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSBigintKeyword, KBoolean, KNativePointer);

static KBoolean impl_IsTSNeverKeyword(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSNeverKeyword(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSNeverKeyword, KBoolean, KNativePointer);

static KBoolean impl_IsTSNonNullExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSNonNullExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSNonNullExpression, KBoolean, KNativePointer);

static KBoolean impl_IsTSNullKeyword(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSNullKeyword(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSNullKeyword, KBoolean, KNativePointer);

static KBoolean impl_IsTSArrayType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSArrayType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSArrayType, KBoolean, KNativePointer);

static KBoolean impl_IsTSUnionType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSUnionType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSUnionType, KBoolean, KNativePointer);

static KBoolean impl_IsTSTypeLiteral(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSTypeLiteral(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSTypeLiteral, KBoolean, KNativePointer);

static KBoolean impl_IsTSPropertySignature(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSPropertySignature(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSPropertySignature, KBoolean, KNativePointer);

static KBoolean impl_IsTSMethodSignature(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSMethodSignature(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSMethodSignature, KBoolean, KNativePointer);

static KBoolean impl_IsTSSignatureDeclaration(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSSignatureDeclaration(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSSignatureDeclaration, KBoolean, KNativePointer);

static KBoolean impl_IsTSParenthesizedType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSParenthesizedType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSParenthesizedType, KBoolean, KNativePointer);

static KBoolean impl_IsTSLiteralType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSLiteralType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSLiteralType, KBoolean, KNativePointer);

static KBoolean impl_IsTSInferType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSInferType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSInferType, KBoolean, KNativePointer);

static KBoolean impl_IsTSConditionalType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSConditionalType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSConditionalType, KBoolean, KNativePointer);

static KBoolean impl_IsTSImportType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSImportType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSImportType, KBoolean, KNativePointer);

static KBoolean impl_IsTSIntersectionType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSIntersectionType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSIntersectionType, KBoolean, KNativePointer);

static KBoolean impl_IsTSMappedType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSMappedType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSMappedType, KBoolean, KNativePointer);

static KBoolean impl_IsTSModuleBlock(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSModuleBlock(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSModuleBlock, KBoolean, KNativePointer);

static KBoolean impl_IsTSThisType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSThisType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSThisType, KBoolean, KNativePointer);

static KBoolean impl_IsTSTypeOperator(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSTypeOperator(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSTypeOperator, KBoolean, KNativePointer);

static KBoolean impl_IsTSTypeParameter(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSTypeParameter(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSTypeParameter, KBoolean, KNativePointer);

static KBoolean impl_IsTSTypeParameterDeclaration(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSTypeParameterDeclaration(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSTypeParameterDeclaration, KBoolean, KNativePointer);

static KBoolean impl_IsTSTypeParameterInstantiation(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSTypeParameterInstantiation(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSTypeParameterInstantiation, KBoolean, KNativePointer);

static KBoolean impl_IsTSTypePredicate(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSTypePredicate(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSTypePredicate, KBoolean, KNativePointer);

static KBoolean impl_IsTSParameterProperty(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSParameterProperty(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSParameterProperty, KBoolean, KNativePointer);

static KBoolean impl_IsTSModuleDeclaration(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSModuleDeclaration(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSModuleDeclaration, KBoolean, KNativePointer);

static KBoolean impl_IsTSImportEqualsDeclaration(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSImportEqualsDeclaration(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSImportEqualsDeclaration, KBoolean, KNativePointer);

static KBoolean impl_IsTSFunctionType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSFunctionType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSFunctionType, KBoolean, KNativePointer);

static KBoolean impl_IsTSConstructorType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSConstructorType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSConstructorType, KBoolean, KNativePointer);

static KBoolean impl_IsTSTypeAliasDeclaration(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSTypeAliasDeclaration(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSTypeAliasDeclaration, KBoolean, KNativePointer);

static KBoolean impl_IsTSTypeReference(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSTypeReference(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSTypeReference, KBoolean, KNativePointer);

static KBoolean impl_IsTSQualifiedName(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSQualifiedName(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSQualifiedName, KBoolean, KNativePointer);

static KBoolean impl_IsTSIndexedAccessType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSIndexedAccessType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSIndexedAccessType, KBoolean, KNativePointer);

static KBoolean impl_IsTSInterfaceDeclaration(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSInterfaceDeclaration(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSInterfaceDeclaration, KBoolean, KNativePointer);

static KBoolean impl_IsTSInterfaceBody(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSInterfaceBody(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSInterfaceBody, KBoolean, KNativePointer);

static KBoolean impl_IsTSInterfaceHeritage(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSInterfaceHeritage(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSInterfaceHeritage, KBoolean, KNativePointer);

static KBoolean impl_IsTSTupleType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSTupleType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSTupleType, KBoolean, KNativePointer);

static KBoolean impl_IsTSNamedTupleMember(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSNamedTupleMember(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSNamedTupleMember, KBoolean, KNativePointer);

static KBoolean impl_IsTSIndexSignature(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSIndexSignature(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSIndexSignature, KBoolean, KNativePointer);

static KBoolean impl_IsTSTypeQuery(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSTypeQuery(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSTypeQuery, KBoolean, KNativePointer);

static KBoolean impl_IsTSAsExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSAsExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSAsExpression, KBoolean, KNativePointer);

static KBoolean impl_IsTSClassImplements(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSClassImplements(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSClassImplements, KBoolean, KNativePointer);

static KBoolean impl_IsTSTypeAssertion(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTSTypeAssertion(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTSTypeAssertion, KBoolean, KNativePointer);

static KBoolean impl_IsTaggedTemplateExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTaggedTemplateExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTaggedTemplateExpression, KBoolean, KNativePointer);

static KBoolean impl_IsTemplateElement(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTemplateElement(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTemplateElement, KBoolean, KNativePointer);

static KBoolean impl_IsTemplateLiteral(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTemplateLiteral(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTemplateLiteral, KBoolean, KNativePointer);

static KBoolean impl_IsThisExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsThisExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsThisExpression, KBoolean, KNativePointer);

static KBoolean impl_IsTypeofExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTypeofExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTypeofExpression, KBoolean, KNativePointer);

static KBoolean impl_IsThrowStatement(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsThrowStatement(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsThrowStatement, KBoolean, KNativePointer);

static KBoolean impl_IsTryStatement(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsTryStatement(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsTryStatement, KBoolean, KNativePointer);

static KBoolean impl_IsUnaryExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsUnaryExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsUnaryExpression, KBoolean, KNativePointer);

static KBoolean impl_IsUpdateExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsUpdateExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsUpdateExpression, KBoolean, KNativePointer);

static KBoolean impl_IsVariableDeclaration(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsVariableDeclaration(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsVariableDeclaration, KBoolean, KNativePointer);

static KBoolean impl_IsVariableDeclarator(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsVariableDeclarator(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsVariableDeclarator, KBoolean, KNativePointer);

static KBoolean impl_IsWhileStatement(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsWhileStatement(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsWhileStatement, KBoolean, KNativePointer);

static KBoolean impl_IsYieldExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsYieldExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsYieldExpression, KBoolean, KNativePointer);

static KBoolean impl_IsOpaqueTypeNode(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsOpaqueTypeNode(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsOpaqueTypeNode, KBoolean, KNativePointer);

static KBoolean impl_IsBlockExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsBlockExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsBlockExpression, KBoolean, KNativePointer);

static KBoolean impl_IsBrokenTypeNode(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsBrokenTypeNode(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsBrokenTypeNode, KBoolean, KNativePointer);

static KBoolean impl_IsArrayExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsArrayExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsArrayExpression, KBoolean, KNativePointer);

static KBoolean impl_IsArrayPattern(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsArrayPattern(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsArrayPattern, KBoolean, KNativePointer);

static KBoolean impl_IsAssignmentExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsAssignmentExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsAssignmentExpression, KBoolean, KNativePointer);

static KBoolean impl_IsAssignmentPattern(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsAssignmentPattern(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsAssignmentPattern, KBoolean, KNativePointer);

static KBoolean impl_IsObjectExpression(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsObjectExpression(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsObjectExpression, KBoolean, KNativePointer);

static KBoolean impl_IsObjectPattern(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsObjectPattern(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsObjectPattern, KBoolean, KNativePointer);

static KBoolean impl_IsSpreadElement(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsSpreadElement(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsSpreadElement, KBoolean, KNativePointer);

static KBoolean impl_IsRestElement(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IsRestElement(_instance_);
    return _result_;
}
KOALA_INTEROP_1(IsRestElement, KBoolean, KNativePointer);

static KNativePointer impl_AstNodeName(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AstNodeName(_instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(AstNodeName, KNativePointer, KNativePointer);

static void impl_StatementSetReturnType(KNativePointer context, KNativePointer instance, KNativePointer type)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _type_ = reinterpret_cast<es2panda_Type *>(type);
    GetImpl()->StatementSetReturnType(_context_, _instance_, _type_);
}
KOALA_INTEROP_V3(StatementSetReturnType, KNativePointer, KNativePointer, KNativePointer);

static void impl_TSMethodSignatureSetScope(KNativePointer context, KNativePointer instance, KNativePointer scope)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _scope_ = reinterpret_cast<es2panda_Scope *>(scope);
    GetImpl()->TSMethodSignatureSetScope(_context_, _instance_, _scope_);
}
KOALA_INTEROP_V3(TSMethodSignatureSetScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSMethodSignatureKeyConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSMethodSignatureKeyConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSMethodSignatureKeyConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSMethodSignatureKey(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSMethodSignatureKey(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSMethodSignatureKey, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSMethodSignatureTypeParamsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSMethodSignatureTypeParamsConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSMethodSignatureTypeParamsConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSMethodSignatureTypeParams(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSMethodSignatureTypeParams(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSMethodSignatureTypeParams, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSMethodSignatureReturnTypeAnnotationConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSMethodSignatureReturnTypeAnnotationConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSMethodSignatureReturnTypeAnnotationConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSMethodSignatureReturnTypeAnnotation(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSMethodSignatureReturnTypeAnnotation(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSMethodSignatureReturnTypeAnnotation, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TSMethodSignatureComputedConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSMethodSignatureComputedConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSMethodSignatureComputedConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TSMethodSignatureOptionalConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSMethodSignatureOptionalConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSMethodSignatureOptionalConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_TypedTsTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TypedTsTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TypedTsTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TypedTsType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TypedTsType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TypedTsType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TypedSetTsType(KNativePointer context, KNativePointer instance, KNativePointer tsType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _tsType_ = reinterpret_cast<es2panda_Type *>(tsType);
    auto&& _result_ = GetImpl()->TypedSetTsType(_context_, _instance_, _tsType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(TypedSetTsType, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ScriptFunctionIdConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionIdConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ScriptFunctionIdConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ScriptFunctionId(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionId(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ScriptFunctionId, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ScriptFunctionSignatureConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionSignatureConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ScriptFunctionSignatureConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ScriptFunctionSignature(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionSignature(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ScriptFunctionSignature, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ScriptFunctionTypeParamsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionTypeParamsConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ScriptFunctionTypeParamsConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ScriptFunctionTypeParams(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionTypeParams(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ScriptFunctionTypeParams, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ScriptFunctionBodyConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionBodyConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ScriptFunctionBodyConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ScriptFunctionBody(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionBody(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ScriptFunctionBody, KNativePointer, KNativePointer, KNativePointer);

static void impl_ScriptFunctionAddReturnStatement(KNativePointer context, KNativePointer instance, KNativePointer returnStatement)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _returnStatement_ = reinterpret_cast<es2panda_AstNode *>(returnStatement);
    GetImpl()->ScriptFunctionAddReturnStatement(_context_, _instance_, _returnStatement_);
}
KOALA_INTEROP_V3(ScriptFunctionAddReturnStatement, KNativePointer, KNativePointer, KNativePointer);

static void impl_ScriptFunctionSetBody(KNativePointer context, KNativePointer instance, KNativePointer body)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _body_ = reinterpret_cast<es2panda_AstNode *>(body);
    GetImpl()->ScriptFunctionSetBody(_context_, _instance_, _body_);
}
KOALA_INTEROP_V3(ScriptFunctionSetBody, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ScriptFunctionReturnTypeAnnotationConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionReturnTypeAnnotationConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ScriptFunctionReturnTypeAnnotationConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ScriptFunctionReturnTypeAnnotation(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionReturnTypeAnnotation(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ScriptFunctionReturnTypeAnnotation, KNativePointer, KNativePointer, KNativePointer);

static void impl_ScriptFunctionSetReturnTypeAnnotation(KNativePointer context, KNativePointer instance, KNativePointer node)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _node_ = reinterpret_cast<es2panda_AstNode *>(node);
    GetImpl()->ScriptFunctionSetReturnTypeAnnotation(_context_, _instance_, _node_);
}
KOALA_INTEROP_V3(ScriptFunctionSetReturnTypeAnnotation, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ScriptFunctionIsEntryPointConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionIsEntryPointConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionIsEntryPointConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ScriptFunctionIsGeneratorConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionIsGeneratorConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionIsGeneratorConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ScriptFunctionIsAsyncFuncConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionIsAsyncFuncConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionIsAsyncFuncConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ScriptFunctionIsAsyncImplFuncConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionIsAsyncImplFuncConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionIsAsyncImplFuncConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ScriptFunctionIsArrowConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionIsArrowConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionIsArrowConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ScriptFunctionIsOverloadConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionIsOverloadConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionIsOverloadConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ScriptFunctionIsExternalOverloadConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionIsExternalOverloadConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionIsExternalOverloadConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ScriptFunctionIsConstructorConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionIsConstructorConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionIsConstructorConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ScriptFunctionIsGetterConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionIsGetterConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionIsGetterConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ScriptFunctionIsSetterConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionIsSetterConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionIsSetterConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ScriptFunctionIsExtensionAccessorConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionIsExtensionAccessorConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionIsExtensionAccessorConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ScriptFunctionIsMethodConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionIsMethodConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionIsMethodConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ScriptFunctionIsProxyConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionIsProxyConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionIsProxyConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ScriptFunctionIsStaticBlockConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionIsStaticBlockConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionIsStaticBlockConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ScriptFunctionIsEnumConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionIsEnumConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionIsEnumConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ScriptFunctionIsHiddenConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionIsHiddenConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionIsHiddenConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ScriptFunctionIsExternalConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionIsExternalConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionIsExternalConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ScriptFunctionIsImplicitSuperCallNeededConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionIsImplicitSuperCallNeededConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionIsImplicitSuperCallNeededConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ScriptFunctionHasBodyConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionHasBodyConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionHasBodyConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ScriptFunctionHasRestParameterConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionHasRestParameterConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionHasRestParameterConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ScriptFunctionHasReturnStatementConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionHasReturnStatementConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionHasReturnStatementConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ScriptFunctionHasThrowStatementConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionHasThrowStatementConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionHasThrowStatementConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ScriptFunctionIsThrowingConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionIsThrowingConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionIsThrowingConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ScriptFunctionIsRethrowingConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionIsRethrowingConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionIsRethrowingConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ScriptFunctionIsDynamicConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionIsDynamicConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionIsDynamicConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ScriptFunctionIsExtensionMethodConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionIsExtensionMethodConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionIsExtensionMethodConst, KBoolean, KNativePointer, KNativePointer);

static KInt impl_ScriptFunctionFlagsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionFlagsConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionFlagsConst, KInt, KNativePointer, KNativePointer);

static KBoolean impl_ScriptFunctionHasReceiverConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionHasReceiverConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionHasReceiverConst, KBoolean, KNativePointer, KNativePointer);

static void impl_ScriptFunctionSetIdent(KNativePointer context, KNativePointer instance, KNativePointer id)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _id_ = reinterpret_cast<es2panda_AstNode *>(id);
    GetImpl()->ScriptFunctionSetIdent(_context_, _instance_, _id_);
}
KOALA_INTEROP_V3(ScriptFunctionSetIdent, KNativePointer, KNativePointer, KNativePointer);

static void impl_ScriptFunctionSetSignature(KNativePointer context, KNativePointer instance, KNativePointer signature)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _signature_ = reinterpret_cast<es2panda_Signature *>(signature);
    GetImpl()->ScriptFunctionSetSignature(_context_, _instance_, _signature_);
}
KOALA_INTEROP_V3(ScriptFunctionSetSignature, KNativePointer, KNativePointer, KNativePointer);

static void impl_ScriptFunctionAddFlag(KNativePointer context, KNativePointer instance, KInt flags)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _flags_ = static_cast<Es2pandaScriptFunctionFlags>(flags);
    GetImpl()->ScriptFunctionAddFlag(_context_, _instance_, _flags_);
}
KOALA_INTEROP_V3(ScriptFunctionAddFlag, KNativePointer, KNativePointer, KInt);

static void impl_ScriptFunctionAddModifier(KNativePointer context, KNativePointer instance, KInt flags)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _flags_ = static_cast<Es2pandaModifierFlags>(flags);
    GetImpl()->ScriptFunctionAddModifier(_context_, _instance_, _flags_);
}
KOALA_INTEROP_V3(ScriptFunctionAddModifier, KNativePointer, KNativePointer, KInt);

static KUInt impl_ScriptFunctionFormalParamsLengthConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ScriptFunctionFormalParamsLengthConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScriptFunctionFormalParamsLengthConst, KUInt, KNativePointer, KNativePointer);

static void impl_ScriptFunctionSetScope(KNativePointer context, KNativePointer instance, KNativePointer scope)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _scope_ = reinterpret_cast<es2panda_Scope *>(scope);
    GetImpl()->ScriptFunctionSetScope(_context_, _instance_, _scope_);
}
KOALA_INTEROP_V3(ScriptFunctionSetScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateAnnotationDeclaration(KNativePointer context, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    auto&& _result_ = GetImpl()->CreateAnnotationDeclaration(_context_, _expr_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateAnnotationDeclaration, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateAnnotationDeclaration(KNativePointer context, KNativePointer origin, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    auto&& _result_ = GetImpl()->UpdateAnnotationDeclaration(_context_, _origin_, _expr_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateAnnotationDeclaration, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AnnotationDeclarationInternalNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AnnotationDeclarationInternalNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AnnotationDeclarationInternalNameConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_AnnotationDeclarationSetInternalName(KNativePointer context, KNativePointer instance, KString& internalName)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _internalName_ = MakeStringObject(internalName);
    GetImpl()->AnnotationDeclarationSetInternalName(_context_, _instance_, _internalName_.data());
}
KOALA_INTEROP_V3(AnnotationDeclarationSetInternalName, KNativePointer, KNativePointer, KString);

static KNativePointer impl_AnnotationDeclarationExprConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AnnotationDeclarationExprConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AnnotationDeclarationExprConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AnnotationDeclarationExpr(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AnnotationDeclarationExpr(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AnnotationDeclarationExpr, KNativePointer, KNativePointer, KNativePointer);

static void impl_AnnotationDeclarationSetScope(KNativePointer context, KNativePointer instance, KNativePointer scope)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _scope_ = reinterpret_cast<es2panda_Scope *>(scope);
    GetImpl()->AnnotationDeclarationSetScope(_context_, _instance_, _scope_);
}
KOALA_INTEROP_V3(AnnotationDeclarationSetScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AnnotationDeclarationGetBaseNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AnnotationDeclarationGetBaseNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AnnotationDeclarationGetBaseNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AnnotationUsageIrExpr(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AnnotationUsageIrExpr(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AnnotationUsageIrExpr, KNativePointer, KNativePointer, KNativePointer);

static void impl_AnnotationUsageIrAddProperty(KNativePointer context, KNativePointer instance, KNativePointer property)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _property_ = reinterpret_cast<es2panda_AstNode *>(property);
    GetImpl()->AnnotationUsageIrAddProperty(_context_, _instance_, _property_);
}
KOALA_INTEROP_V3(AnnotationUsageIrAddProperty, KNativePointer, KNativePointer, KNativePointer);

static void impl_AnnotationUsageIrSetScope(KNativePointer context, KNativePointer instance, KNativePointer scope)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _scope_ = reinterpret_cast<es2panda_Scope *>(scope);
    GetImpl()->AnnotationUsageIrSetScope(_context_, _instance_, _scope_);
}
KOALA_INTEROP_V3(AnnotationUsageIrSetScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AnnotationUsageIrGetBaseNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AnnotationUsageIrGetBaseNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AnnotationUsageIrGetBaseNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateAssertStatement(KNativePointer context, KNativePointer test, KNativePointer second)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _test_ = reinterpret_cast<es2panda_AstNode *>(test);
    auto&& _second_ = reinterpret_cast<es2panda_AstNode *>(second);
    auto&& _result_ = GetImpl()->CreateAssertStatement(_context_, _test_, _second_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateAssertStatement, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateAssertStatement(KNativePointer context, KNativePointer origin, KNativePointer test, KNativePointer second)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _test_ = reinterpret_cast<es2panda_AstNode *>(test);
    auto&& _second_ = reinterpret_cast<es2panda_AstNode *>(second);
    auto&& _result_ = GetImpl()->UpdateAssertStatement(_context_, _origin_, _test_, _second_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdateAssertStatement, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AssertStatementTestConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AssertStatementTestConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AssertStatementTestConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AssertStatementTest(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AssertStatementTest(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AssertStatementTest, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AssertStatementSecondConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AssertStatementSecondConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AssertStatementSecondConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_BlockStatementSetScope(KNativePointer context, KNativePointer instance, KNativePointer scope)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _scope_ = reinterpret_cast<es2panda_Scope *>(scope);
    GetImpl()->BlockStatementSetScope(_context_, _instance_, _scope_);
}
KOALA_INTEROP_V3(BlockStatementSetScope, KNativePointer, KNativePointer, KNativePointer);

static void impl_BlockStatementAddTrailingBlock(KNativePointer context, KNativePointer instance, KNativePointer stmt, KNativePointer trailingBlock)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _stmt_ = reinterpret_cast<es2panda_AstNode *>(stmt);
    auto&& _trailingBlock_ = reinterpret_cast<es2panda_AstNode *>(trailingBlock);
    GetImpl()->BlockStatementAddTrailingBlock(_context_, _instance_, _stmt_, _trailingBlock_);
}
KOALA_INTEROP_V4(BlockStatementAddTrailingBlock, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateBreakStatement(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateBreakStatement(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateBreakStatement, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateBreakStatement(KNativePointer context, KNativePointer origin)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _result_ = GetImpl()->UpdateBreakStatement(_context_, _origin_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateBreakStatement, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateBreakStatement1(KNativePointer context, KNativePointer ident)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _ident_ = reinterpret_cast<es2panda_AstNode *>(ident);
    auto&& _result_ = GetImpl()->CreateBreakStatement1(_context_, _ident_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateBreakStatement1, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateBreakStatement1(KNativePointer context, KNativePointer origin, KNativePointer ident)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _ident_ = reinterpret_cast<es2panda_AstNode *>(ident);
    auto&& _result_ = GetImpl()->UpdateBreakStatement1(_context_, _origin_, _ident_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateBreakStatement1, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_BreakStatementIdentConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->BreakStatementIdentConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(BreakStatementIdentConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_BreakStatementIdent(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->BreakStatementIdent(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(BreakStatementIdent, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_BreakStatementTargetConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->BreakStatementTargetConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(BreakStatementTargetConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_BreakStatementSetTarget(KNativePointer context, KNativePointer instance, KNativePointer target)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _target_ = reinterpret_cast<es2panda_AstNode *>(target);
    GetImpl()->BreakStatementSetTarget(_context_, _instance_, _target_);
}
KOALA_INTEROP_V3(BreakStatementSetTarget, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateClassDeclaration(KNativePointer context, KNativePointer def)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _def_ = reinterpret_cast<es2panda_AstNode *>(def);
    auto&& _result_ = GetImpl()->CreateClassDeclaration(_context_, _def_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateClassDeclaration, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateClassDeclaration(KNativePointer context, KNativePointer origin, KNativePointer def)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _def_ = reinterpret_cast<es2panda_AstNode *>(def);
    auto&& _result_ = GetImpl()->UpdateClassDeclaration(_context_, _origin_, _def_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateClassDeclaration, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassDeclarationDefinition(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDeclarationDefinition(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassDeclarationDefinition, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassDeclarationDefinitionConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDeclarationDefinitionConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassDeclarationDefinitionConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateContinueStatement(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateContinueStatement(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateContinueStatement, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateContinueStatement(KNativePointer context, KNativePointer origin)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _result_ = GetImpl()->UpdateContinueStatement(_context_, _origin_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateContinueStatement, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateContinueStatement1(KNativePointer context, KNativePointer ident)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _ident_ = reinterpret_cast<es2panda_AstNode *>(ident);
    auto&& _result_ = GetImpl()->CreateContinueStatement1(_context_, _ident_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateContinueStatement1, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateContinueStatement1(KNativePointer context, KNativePointer origin, KNativePointer ident)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _ident_ = reinterpret_cast<es2panda_AstNode *>(ident);
    auto&& _result_ = GetImpl()->UpdateContinueStatement1(_context_, _origin_, _ident_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateContinueStatement1, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ContinueStatementIdentConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ContinueStatementIdentConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ContinueStatementIdentConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ContinueStatementIdent(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ContinueStatementIdent(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ContinueStatementIdent, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ContinueStatementTargetConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ContinueStatementTargetConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ContinueStatementTargetConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_ContinueStatementSetTarget(KNativePointer context, KNativePointer instance, KNativePointer target)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _target_ = reinterpret_cast<es2panda_AstNode *>(target);
    GetImpl()->ContinueStatementSetTarget(_context_, _instance_, _target_);
}
KOALA_INTEROP_V3(ContinueStatementSetTarget, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateDebuggerStatement(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateDebuggerStatement(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateDebuggerStatement, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateDebuggerStatement(KNativePointer context, KNativePointer origin)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _result_ = GetImpl()->UpdateDebuggerStatement(_context_, _origin_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateDebuggerStatement, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateDecorator(KNativePointer context, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    auto&& _result_ = GetImpl()->CreateDecorator(_context_, _expr_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateDecorator, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateDecorator(KNativePointer context, KNativePointer origin, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    auto&& _result_ = GetImpl()->UpdateDecorator(_context_, _origin_, _expr_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateDecorator, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_DecoratorExprConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->DecoratorExprConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(DecoratorExprConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateETSPackageDeclaration(KNativePointer context, KNativePointer name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = reinterpret_cast<es2panda_AstNode *>(name);
    auto&& _result_ = GetImpl()->CreateETSPackageDeclaration(_context_, _name_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateETSPackageDeclaration, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateETSPackageDeclaration(KNativePointer context, KNativePointer origin, KNativePointer name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _name_ = reinterpret_cast<es2panda_AstNode *>(name);
    auto&& _result_ = GetImpl()->UpdateETSPackageDeclaration(_context_, _origin_, _name_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateETSPackageDeclaration, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSReExportDeclarationGetETSImportDeclarationsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSReExportDeclarationGetETSImportDeclarationsConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSReExportDeclarationGetETSImportDeclarationsConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSReExportDeclarationGetETSImportDeclarations(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSReExportDeclarationGetETSImportDeclarations(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSReExportDeclarationGetETSImportDeclarations, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSReExportDeclarationGetProgramPathConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSReExportDeclarationGetProgramPathConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSReExportDeclarationGetProgramPathConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateETSStructDeclaration(KNativePointer context, KNativePointer def)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _def_ = reinterpret_cast<es2panda_AstNode *>(def);
    auto&& _result_ = GetImpl()->CreateETSStructDeclaration(_context_, _def_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateETSStructDeclaration, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateETSStructDeclaration(KNativePointer context, KNativePointer origin, KNativePointer def)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _def_ = reinterpret_cast<es2panda_AstNode *>(def);
    auto&& _result_ = GetImpl()->UpdateETSStructDeclaration(_context_, _origin_, _def_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateETSStructDeclaration, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateEmptyStatement(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateEmptyStatement(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateEmptyStatement, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateEmptyStatement(KNativePointer context, KNativePointer origin)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _result_ = GetImpl()->UpdateEmptyStatement(_context_, _origin_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateEmptyStatement, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateExportAllDeclaration(KNativePointer context, KNativePointer source, KNativePointer exported)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _source_ = reinterpret_cast<es2panda_AstNode *>(source);
    auto&& _exported_ = reinterpret_cast<es2panda_AstNode *>(exported);
    auto&& _result_ = GetImpl()->CreateExportAllDeclaration(_context_, _source_, _exported_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateExportAllDeclaration, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateExportAllDeclaration(KNativePointer context, KNativePointer origin, KNativePointer source, KNativePointer exported)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _source_ = reinterpret_cast<es2panda_AstNode *>(source);
    auto&& _exported_ = reinterpret_cast<es2panda_AstNode *>(exported);
    auto&& _result_ = GetImpl()->UpdateExportAllDeclaration(_context_, _origin_, _source_, _exported_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdateExportAllDeclaration, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ExportAllDeclarationSourceConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ExportAllDeclarationSourceConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ExportAllDeclarationSourceConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ExportAllDeclarationExportedConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ExportAllDeclarationExportedConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ExportAllDeclarationExportedConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateExportDefaultDeclaration(KNativePointer context, KNativePointer decl, KBoolean exportEquals)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _decl_ = reinterpret_cast<es2panda_AstNode *>(decl);
    auto&& _exportEquals_ = exportEquals;
    auto&& _result_ = GetImpl()->CreateExportDefaultDeclaration(_context_, _decl_, _exportEquals_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateExportDefaultDeclaration, KNativePointer, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_UpdateExportDefaultDeclaration(KNativePointer context, KNativePointer origin, KNativePointer decl, KBoolean exportEquals)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _decl_ = reinterpret_cast<es2panda_AstNode *>(decl);
    auto&& _exportEquals_ = exportEquals;
    auto&& _result_ = GetImpl()->UpdateExportDefaultDeclaration(_context_, _origin_, _decl_, _exportEquals_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdateExportDefaultDeclaration, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_ExportDefaultDeclarationDecl(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ExportDefaultDeclarationDecl(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ExportDefaultDeclarationDecl, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ExportDefaultDeclarationDeclConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ExportDefaultDeclarationDeclConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ExportDefaultDeclarationDeclConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ExportDefaultDeclarationIsExportEqualsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ExportDefaultDeclarationIsExportEqualsConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ExportDefaultDeclarationIsExportEqualsConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_CreateExportNamedDeclaration2(KNativePointer context, KNativePointer decl)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _decl_ = reinterpret_cast<es2panda_AstNode *>(decl);
    auto&& _result_ = GetImpl()->CreateExportNamedDeclaration2(_context_, _decl_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateExportNamedDeclaration2, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateExportNamedDeclaration2(KNativePointer context, KNativePointer origin, KNativePointer decl)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _decl_ = reinterpret_cast<es2panda_AstNode *>(decl);
    auto&& _result_ = GetImpl()->UpdateExportNamedDeclaration2(_context_, _origin_, _decl_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateExportNamedDeclaration2, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ExportNamedDeclarationDeclConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ExportNamedDeclarationDeclConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ExportNamedDeclarationDeclConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ExportNamedDeclarationSourceConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ExportNamedDeclarationSourceConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ExportNamedDeclarationSourceConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateExportSpecifier(KNativePointer context, KNativePointer local, KNativePointer exported)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _local_ = reinterpret_cast<es2panda_AstNode *>(local);
    auto&& _exported_ = reinterpret_cast<es2panda_AstNode *>(exported);
    auto&& _result_ = GetImpl()->CreateExportSpecifier(_context_, _local_, _exported_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateExportSpecifier, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateExportSpecifier(KNativePointer context, KNativePointer origin, KNativePointer local, KNativePointer exported)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _local_ = reinterpret_cast<es2panda_AstNode *>(local);
    auto&& _exported_ = reinterpret_cast<es2panda_AstNode *>(exported);
    auto&& _result_ = GetImpl()->UpdateExportSpecifier(_context_, _origin_, _local_, _exported_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdateExportSpecifier, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ExportSpecifierLocalConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ExportSpecifierLocalConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ExportSpecifierLocalConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ExportSpecifierExportedConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ExportSpecifierExportedConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ExportSpecifierExportedConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateExpressionStatement(KNativePointer context, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    auto&& _result_ = GetImpl()->CreateExpressionStatement(_context_, _expr_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateExpressionStatement, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateExpressionStatement(KNativePointer context, KNativePointer origin, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    auto&& _result_ = GetImpl()->UpdateExpressionStatement(_context_, _origin_, _expr_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateExpressionStatement, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ExpressionStatementGetExpressionConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ExpressionStatementGetExpressionConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ExpressionStatementGetExpressionConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ExpressionStatementGetExpression(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ExpressionStatementGetExpression(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ExpressionStatementGetExpression, KNativePointer, KNativePointer, KNativePointer);

static void impl_ExpressionStatementSetExpression(KNativePointer context, KNativePointer instance, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    GetImpl()->ExpressionStatementSetExpression(_context_, _instance_, _expr_);
}
KOALA_INTEROP_V3(ExpressionStatementSetExpression, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateIfStatement(KNativePointer context, KNativePointer test, KNativePointer consequent, KNativePointer alternate)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _test_ = reinterpret_cast<es2panda_AstNode *>(test);
    auto&& _consequent_ = reinterpret_cast<es2panda_AstNode *>(consequent);
    auto&& _alternate_ = reinterpret_cast<es2panda_AstNode *>(alternate);
    auto&& _result_ = GetImpl()->CreateIfStatement(_context_, _test_, _consequent_, _alternate_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(CreateIfStatement, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateIfStatement(KNativePointer context, KNativePointer origin, KNativePointer test, KNativePointer consequent, KNativePointer alternate)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _test_ = reinterpret_cast<es2panda_AstNode *>(test);
    auto&& _consequent_ = reinterpret_cast<es2panda_AstNode *>(consequent);
    auto&& _alternate_ = reinterpret_cast<es2panda_AstNode *>(alternate);
    auto&& _result_ = GetImpl()->UpdateIfStatement(_context_, _origin_, _test_, _consequent_, _alternate_);
    return MakeResult(_result_);
}
KOALA_INTEROP_5(UpdateIfStatement, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_IfStatementTestConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IfStatementTestConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(IfStatementTestConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_IfStatementTest(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IfStatementTest(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(IfStatementTest, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_IfStatementConsequentConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IfStatementConsequentConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(IfStatementConsequentConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_IfStatementConsequent(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IfStatementConsequent(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(IfStatementConsequent, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_IfStatementAlternate(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IfStatementAlternate(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(IfStatementAlternate, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_IfStatementAlternateConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IfStatementAlternateConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(IfStatementAlternateConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ImportDeclarationSourceConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ImportDeclarationSourceConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ImportDeclarationSourceConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ImportDeclarationSource(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ImportDeclarationSource(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ImportDeclarationSource, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ImportDeclarationIsTypeKindConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ImportDeclarationIsTypeKindConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ImportDeclarationIsTypeKindConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_CreateImportDefaultSpecifier(KNativePointer context, KNativePointer local)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _local_ = reinterpret_cast<es2panda_AstNode *>(local);
    auto&& _result_ = GetImpl()->CreateImportDefaultSpecifier(_context_, _local_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateImportDefaultSpecifier, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateImportDefaultSpecifier(KNativePointer context, KNativePointer origin, KNativePointer local)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _local_ = reinterpret_cast<es2panda_AstNode *>(local);
    auto&& _result_ = GetImpl()->UpdateImportDefaultSpecifier(_context_, _origin_, _local_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateImportDefaultSpecifier, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ImportDefaultSpecifierLocalConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ImportDefaultSpecifierLocalConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ImportDefaultSpecifierLocalConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ImportDefaultSpecifierLocal(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ImportDefaultSpecifierLocal(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ImportDefaultSpecifierLocal, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateImportNamespaceSpecifier(KNativePointer context, KNativePointer local)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _local_ = reinterpret_cast<es2panda_AstNode *>(local);
    auto&& _result_ = GetImpl()->CreateImportNamespaceSpecifier(_context_, _local_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateImportNamespaceSpecifier, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateImportNamespaceSpecifier(KNativePointer context, KNativePointer origin, KNativePointer local)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _local_ = reinterpret_cast<es2panda_AstNode *>(local);
    auto&& _result_ = GetImpl()->UpdateImportNamespaceSpecifier(_context_, _origin_, _local_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateImportNamespaceSpecifier, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ImportNamespaceSpecifierLocal(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ImportNamespaceSpecifierLocal(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ImportNamespaceSpecifierLocal, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ImportNamespaceSpecifierLocalConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ImportNamespaceSpecifierLocalConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ImportNamespaceSpecifierLocalConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateImportSpecifier(KNativePointer context, KNativePointer imported, KNativePointer local)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _imported_ = reinterpret_cast<es2panda_AstNode *>(imported);
    auto&& _local_ = reinterpret_cast<es2panda_AstNode *>(local);
    auto&& _result_ = GetImpl()->CreateImportSpecifier(_context_, _imported_, _local_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateImportSpecifier, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateImportSpecifier(KNativePointer context, KNativePointer origin, KNativePointer imported, KNativePointer local)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _imported_ = reinterpret_cast<es2panda_AstNode *>(imported);
    auto&& _local_ = reinterpret_cast<es2panda_AstNode *>(local);
    auto&& _result_ = GetImpl()->UpdateImportSpecifier(_context_, _origin_, _imported_, _local_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdateImportSpecifier, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ImportSpecifierImported(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ImportSpecifierImported(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ImportSpecifierImported, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ImportSpecifierImportedConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ImportSpecifierImportedConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ImportSpecifierImportedConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ImportSpecifierLocal(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ImportSpecifierLocal(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ImportSpecifierLocal, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ImportSpecifierLocalConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ImportSpecifierLocalConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ImportSpecifierLocalConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateLabelledStatement(KNativePointer context, KNativePointer ident, KNativePointer body)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _ident_ = reinterpret_cast<es2panda_AstNode *>(ident);
    auto&& _body_ = reinterpret_cast<es2panda_AstNode *>(body);
    auto&& _result_ = GetImpl()->CreateLabelledStatement(_context_, _ident_, _body_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateLabelledStatement, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateLabelledStatement(KNativePointer context, KNativePointer origin, KNativePointer ident, KNativePointer body)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _ident_ = reinterpret_cast<es2panda_AstNode *>(ident);
    auto&& _body_ = reinterpret_cast<es2panda_AstNode *>(body);
    auto&& _result_ = GetImpl()->UpdateLabelledStatement(_context_, _origin_, _ident_, _body_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdateLabelledStatement, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_LabelledStatementBodyConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->LabelledStatementBodyConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(LabelledStatementBodyConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_LabelledStatementIdentConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->LabelledStatementIdentConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(LabelledStatementIdentConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_LabelledStatementIdent(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->LabelledStatementIdent(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(LabelledStatementIdent, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_LabelledStatementGetReferencedStatementConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->LabelledStatementGetReferencedStatementConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(LabelledStatementGetReferencedStatementConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_LoopStatementScopeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->LoopStatementScopeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(LoopStatementScopeConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_LoopStatementSetScope(KNativePointer context, KNativePointer instance, KNativePointer scope)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _scope_ = reinterpret_cast<es2panda_Scope *>(scope);
    GetImpl()->LoopStatementSetScope(_context_, _instance_, _scope_);
}
KOALA_INTEROP_V3(LoopStatementSetScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateReturnStatement(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateReturnStatement(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateReturnStatement, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateReturnStatement(KNativePointer context, KNativePointer origin)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _result_ = GetImpl()->UpdateReturnStatement(_context_, _origin_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateReturnStatement, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateReturnStatement1(KNativePointer context, KNativePointer argument)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _argument_ = reinterpret_cast<es2panda_AstNode *>(argument);
    auto&& _result_ = GetImpl()->CreateReturnStatement1(_context_, _argument_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateReturnStatement1, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateReturnStatement1(KNativePointer context, KNativePointer origin, KNativePointer argument)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _argument_ = reinterpret_cast<es2panda_AstNode *>(argument);
    auto&& _result_ = GetImpl()->UpdateReturnStatement1(_context_, _origin_, _argument_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateReturnStatement1, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ReturnStatementArgument(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ReturnStatementArgument(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ReturnStatementArgument, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ReturnStatementArgumentConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ReturnStatementArgumentConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ReturnStatementArgumentConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ReturnStatementReturnType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ReturnStatementReturnType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ReturnStatementReturnType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ReturnStatementReturnTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ReturnStatementReturnTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ReturnStatementReturnTypeConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_ReturnStatementSetArgument(KNativePointer context, KNativePointer instance, KNativePointer arg)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _arg_ = reinterpret_cast<es2panda_AstNode *>(arg);
    GetImpl()->ReturnStatementSetArgument(_context_, _instance_, _arg_);
}
KOALA_INTEROP_V3(ReturnStatementSetArgument, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_SwitchCaseStatementTest(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->SwitchCaseStatementTest(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(SwitchCaseStatementTest, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_SwitchCaseStatementTestConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->SwitchCaseStatementTestConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(SwitchCaseStatementTestConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_SwitchCaseStatementCheckAndTestCase(KNativePointer context, KNativePointer instance, KNativePointer comparedExprType, KNativePointer unboxedDiscType, KNativePointer node, KBoolean isDefaultCase)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _comparedExprType_ = reinterpret_cast<es2panda_Type *>(comparedExprType);
    auto&& _unboxedDiscType_ = reinterpret_cast<es2panda_Type *>(unboxedDiscType);
    auto&& _node_ = reinterpret_cast<es2panda_AstNode *>(node);
    auto&& _isDefaultCase_ = isDefaultCase;
    GetImpl()->SwitchCaseStatementCheckAndTestCase(_context_, _instance_, _comparedExprType_, _unboxedDiscType_, _node_, _isDefaultCase_);
}
KOALA_INTEROP_V6(SwitchCaseStatementCheckAndTestCase, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_SwitchStatementDiscriminantConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->SwitchStatementDiscriminantConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(SwitchStatementDiscriminantConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_SwitchStatementDiscriminant(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->SwitchStatementDiscriminant(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(SwitchStatementDiscriminant, KNativePointer, KNativePointer, KNativePointer);

static void impl_SwitchStatementSetScope(KNativePointer context, KNativePointer instance, KNativePointer scope)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _scope_ = reinterpret_cast<es2panda_Scope *>(scope);
    GetImpl()->SwitchStatementSetScope(_context_, _instance_, _scope_);
}
KOALA_INTEROP_V3(SwitchStatementSetScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSEnumMember(KNativePointer context, KNativePointer key, KNativePointer init)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _key_ = reinterpret_cast<es2panda_AstNode *>(key);
    auto&& _init_ = reinterpret_cast<es2panda_AstNode *>(init);
    auto&& _result_ = GetImpl()->CreateTSEnumMember(_context_, _key_, _init_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateTSEnumMember, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSEnumMember(KNativePointer context, KNativePointer origin, KNativePointer key, KNativePointer init)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _key_ = reinterpret_cast<es2panda_AstNode *>(key);
    auto&& _init_ = reinterpret_cast<es2panda_AstNode *>(init);
    auto&& _result_ = GetImpl()->UpdateTSEnumMember(_context_, _origin_, _key_, _init_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdateTSEnumMember, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSEnumMember1(KNativePointer context, KNativePointer key, KNativePointer init, KBoolean isGenerated)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _key_ = reinterpret_cast<es2panda_AstNode *>(key);
    auto&& _init_ = reinterpret_cast<es2panda_AstNode *>(init);
    auto&& _isGenerated_ = isGenerated;
    auto&& _result_ = GetImpl()->CreateTSEnumMember1(_context_, _key_, _init_, _isGenerated_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(CreateTSEnumMember1, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_UpdateTSEnumMember1(KNativePointer context, KNativePointer origin, KNativePointer key, KNativePointer init, KBoolean isGenerated)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _key_ = reinterpret_cast<es2panda_AstNode *>(key);
    auto&& _init_ = reinterpret_cast<es2panda_AstNode *>(init);
    auto&& _isGenerated_ = isGenerated;
    auto&& _result_ = GetImpl()->UpdateTSEnumMember1(_context_, _origin_, _key_, _init_, _isGenerated_);
    return MakeResult(_result_);
}
KOALA_INTEROP_5(UpdateTSEnumMember1, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_TSEnumMemberKeyConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSEnumMemberKeyConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSEnumMemberKeyConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSEnumMemberKey(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSEnumMemberKey(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSEnumMemberKey, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSEnumMemberInitConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSEnumMemberInitConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSEnumMemberInitConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSEnumMemberInit(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSEnumMemberInit(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSEnumMemberInit, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TSEnumMemberIsGeneratedConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSEnumMemberIsGeneratedConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSEnumMemberIsGeneratedConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_TSEnumMemberNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSEnumMemberNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSEnumMemberNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSImportEqualsDeclaration(KNativePointer context, KNativePointer id, KNativePointer moduleReference, KBoolean isExport)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _id_ = reinterpret_cast<es2panda_AstNode *>(id);
    auto&& _moduleReference_ = reinterpret_cast<es2panda_AstNode *>(moduleReference);
    auto&& _isExport_ = isExport;
    auto&& _result_ = GetImpl()->CreateTSImportEqualsDeclaration(_context_, _id_, _moduleReference_, _isExport_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(CreateTSImportEqualsDeclaration, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_UpdateTSImportEqualsDeclaration(KNativePointer context, KNativePointer origin, KNativePointer id, KNativePointer moduleReference, KBoolean isExport)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _id_ = reinterpret_cast<es2panda_AstNode *>(id);
    auto&& _moduleReference_ = reinterpret_cast<es2panda_AstNode *>(moduleReference);
    auto&& _isExport_ = isExport;
    auto&& _result_ = GetImpl()->UpdateTSImportEqualsDeclaration(_context_, _origin_, _id_, _moduleReference_, _isExport_);
    return MakeResult(_result_);
}
KOALA_INTEROP_5(UpdateTSImportEqualsDeclaration, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_TSImportEqualsDeclarationIdConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSImportEqualsDeclarationIdConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSImportEqualsDeclarationIdConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSImportEqualsDeclarationModuleReferenceConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSImportEqualsDeclarationModuleReferenceConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSImportEqualsDeclarationModuleReferenceConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TSImportEqualsDeclarationIsExportConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSImportEqualsDeclarationIsExportConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSImportEqualsDeclarationIsExportConst, KBoolean, KNativePointer, KNativePointer);

static void impl_TSModuleBlockSetScope(KNativePointer context, KNativePointer instance, KNativePointer scope)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _scope_ = reinterpret_cast<es2panda_Scope *>(scope);
    GetImpl()->TSModuleBlockSetScope(_context_, _instance_, _scope_);
}
KOALA_INTEROP_V3(TSModuleBlockSetScope, KNativePointer, KNativePointer, KNativePointer);

static void impl_TSModuleDeclarationSetScope(KNativePointer context, KNativePointer instance, KNativePointer scope)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _scope_ = reinterpret_cast<es2panda_Scope *>(scope);
    GetImpl()->TSModuleDeclarationSetScope(_context_, _instance_, _scope_);
}
KOALA_INTEROP_V3(TSModuleDeclarationSetScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSModuleDeclarationNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSModuleDeclarationNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSModuleDeclarationNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSModuleDeclarationBodyConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSModuleDeclarationBodyConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSModuleDeclarationBodyConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TSModuleDeclarationGlobalConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSModuleDeclarationGlobalConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSModuleDeclarationGlobalConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TSModuleDeclarationIsExternalOrAmbientConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSModuleDeclarationIsExternalOrAmbientConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSModuleDeclarationIsExternalOrAmbientConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_CreateThrowStatement(KNativePointer context, KNativePointer argument)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _argument_ = reinterpret_cast<es2panda_AstNode *>(argument);
    auto&& _result_ = GetImpl()->CreateThrowStatement(_context_, _argument_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateThrowStatement, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateThrowStatement(KNativePointer context, KNativePointer origin, KNativePointer argument)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _argument_ = reinterpret_cast<es2panda_AstNode *>(argument);
    auto&& _result_ = GetImpl()->UpdateThrowStatement(_context_, _origin_, _argument_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateThrowStatement, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ThrowStatementArgumentConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ThrowStatementArgumentConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ThrowStatementArgumentConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TryStatementFinallyBlockConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TryStatementFinallyBlockConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TryStatementFinallyBlockConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TryStatementBlockConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TryStatementBlockConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TryStatementBlockConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TryStatementHasFinalizerConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TryStatementHasFinalizerConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TryStatementHasFinalizerConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TryStatementHasDefaultCatchClauseConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TryStatementHasDefaultCatchClauseConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TryStatementHasDefaultCatchClauseConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TryStatementFinallyCanCompleteNormallyConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TryStatementFinallyCanCompleteNormallyConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TryStatementFinallyCanCompleteNormallyConst, KBoolean, KNativePointer, KNativePointer);

static void impl_TryStatementSetFinallyCanCompleteNormally(KNativePointer context, KNativePointer instance, KBoolean finallyCanCompleteNormally)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _finallyCanCompleteNormally_ = finallyCanCompleteNormally;
    GetImpl()->TryStatementSetFinallyCanCompleteNormally(_context_, _instance_, _finallyCanCompleteNormally_);
}
KOALA_INTEROP_V3(TryStatementSetFinallyCanCompleteNormally, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_CreateTSPropertySignature(KNativePointer context, KNativePointer key, KNativePointer typeAnnotation, KBoolean computed, KBoolean optional, KBoolean readonly)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _key_ = reinterpret_cast<es2panda_AstNode *>(key);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    auto&& _computed_ = computed;
    auto&& _optional_ = optional;
    auto&& _readonly_ = readonly;
    auto&& _result_ = GetImpl()->CreateTSPropertySignature(_context_, _key_, _typeAnnotation_, _computed_, _optional_, _readonly_);
    return MakeResult(_result_);
}
KOALA_INTEROP_6(CreateTSPropertySignature, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KBoolean, KBoolean, KBoolean);

static KNativePointer impl_UpdateTSPropertySignature(KNativePointer context, KNativePointer origin, KNativePointer key, KNativePointer typeAnnotation, KBoolean computed, KBoolean optional, KBoolean readonly)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _key_ = reinterpret_cast<es2panda_AstNode *>(key);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    auto&& _computed_ = computed;
    auto&& _optional_ = optional;
    auto&& _readonly_ = readonly;
    auto&& _result_ = GetImpl()->UpdateTSPropertySignature(_context_, _origin_, _key_, _typeAnnotation_, _computed_, _optional_, _readonly_);
    return MakeResult(_result_);
}
KOALA_INTEROP_7(UpdateTSPropertySignature, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KBoolean, KBoolean, KBoolean);

static KNativePointer impl_TSPropertySignatureKeyConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSPropertySignatureKeyConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSPropertySignatureKeyConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSPropertySignatureKey(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSPropertySignatureKey(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSPropertySignatureKey, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TSPropertySignatureComputedConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSPropertySignatureComputedConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSPropertySignatureComputedConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TSPropertySignatureOptionalConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSPropertySignatureOptionalConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSPropertySignatureOptionalConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TSPropertySignatureReadonlyConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSPropertySignatureReadonlyConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSPropertySignatureReadonlyConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_TSPropertySignatureTypeAnnotationConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSPropertySignatureTypeAnnotationConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSPropertySignatureTypeAnnotationConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_TSPropertySignatureSetTsTypeAnnotation(KNativePointer context, KNativePointer instance, KNativePointer typeAnnotation)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    GetImpl()->TSPropertySignatureSetTsTypeAnnotation(_context_, _instance_, _typeAnnotation_);
}
KOALA_INTEROP_V3(TSPropertySignatureSetTsTypeAnnotation, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateFunctionDeclaration1(KNativePointer context, KNativePointer func, KBoolean isAnonymous)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _func_ = reinterpret_cast<es2panda_AstNode *>(func);
    auto&& _isAnonymous_ = isAnonymous;
    auto&& _result_ = GetImpl()->CreateFunctionDeclaration1(_context_, _func_, _isAnonymous_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateFunctionDeclaration1, KNativePointer, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_UpdateFunctionDeclaration1(KNativePointer context, KNativePointer origin, KNativePointer func, KBoolean isAnonymous)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _func_ = reinterpret_cast<es2panda_AstNode *>(func);
    auto&& _isAnonymous_ = isAnonymous;
    auto&& _result_ = GetImpl()->UpdateFunctionDeclaration1(_context_, _origin_, _func_, _isAnonymous_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdateFunctionDeclaration1, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_FunctionDeclarationFunction(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->FunctionDeclarationFunction(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(FunctionDeclarationFunction, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_FunctionDeclarationIsAnonymousConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->FunctionDeclarationIsAnonymousConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(FunctionDeclarationIsAnonymousConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_FunctionDeclarationFunctionConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->FunctionDeclarationFunctionConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(FunctionDeclarationFunctionConst, KNativePointer, KNativePointer, KNativePointer);

static KInt impl_VariableDeclarationKindConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->VariableDeclarationKindConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(VariableDeclarationKindConst, KInt, KNativePointer, KNativePointer);

static KBoolean impl_ETSImportDeclarationHasDeclConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSImportDeclarationHasDeclConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ETSImportDeclarationHasDeclConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ETSImportDeclarationIsPureDynamicConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSImportDeclarationIsPureDynamicConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ETSImportDeclarationIsPureDynamicConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_ETSImportDeclarationAssemblerName(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSImportDeclarationAssemblerName(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSImportDeclarationAssemblerName, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSImportDeclarationAssemblerNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSImportDeclarationAssemblerNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSImportDeclarationAssemblerNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSImportDeclarationSourceConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSImportDeclarationSourceConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSImportDeclarationSourceConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSImportDeclarationResolvedSource(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSImportDeclarationResolvedSource(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSImportDeclarationResolvedSource, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSImportDeclarationResolvedSourceConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSImportDeclarationResolvedSourceConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSImportDeclarationResolvedSourceConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateDoWhileStatement(KNativePointer context, KNativePointer body, KNativePointer test)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _body_ = reinterpret_cast<es2panda_AstNode *>(body);
    auto&& _test_ = reinterpret_cast<es2panda_AstNode *>(test);
    auto&& _result_ = GetImpl()->CreateDoWhileStatement(_context_, _body_, _test_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateDoWhileStatement, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateDoWhileStatement(KNativePointer context, KNativePointer origin, KNativePointer body, KNativePointer test)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _body_ = reinterpret_cast<es2panda_AstNode *>(body);
    auto&& _test_ = reinterpret_cast<es2panda_AstNode *>(test);
    auto&& _result_ = GetImpl()->UpdateDoWhileStatement(_context_, _origin_, _body_, _test_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdateDoWhileStatement, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_DoWhileStatementBodyConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->DoWhileStatementBodyConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(DoWhileStatementBodyConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_DoWhileStatementBody(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->DoWhileStatementBody(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(DoWhileStatementBody, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_DoWhileStatementTestConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->DoWhileStatementTestConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(DoWhileStatementTestConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_DoWhileStatementTest(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->DoWhileStatementTest(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(DoWhileStatementTest, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateForInStatement(KNativePointer context, KNativePointer left, KNativePointer right, KNativePointer body)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _left_ = reinterpret_cast<es2panda_AstNode *>(left);
    auto&& _right_ = reinterpret_cast<es2panda_AstNode *>(right);
    auto&& _body_ = reinterpret_cast<es2panda_AstNode *>(body);
    auto&& _result_ = GetImpl()->CreateForInStatement(_context_, _left_, _right_, _body_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(CreateForInStatement, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateForInStatement(KNativePointer context, KNativePointer origin, KNativePointer left, KNativePointer right, KNativePointer body)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _left_ = reinterpret_cast<es2panda_AstNode *>(left);
    auto&& _right_ = reinterpret_cast<es2panda_AstNode *>(right);
    auto&& _body_ = reinterpret_cast<es2panda_AstNode *>(body);
    auto&& _result_ = GetImpl()->UpdateForInStatement(_context_, _origin_, _left_, _right_, _body_);
    return MakeResult(_result_);
}
KOALA_INTEROP_5(UpdateForInStatement, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ForInStatementLeft(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ForInStatementLeft(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ForInStatementLeft, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ForInStatementLeftConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ForInStatementLeftConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ForInStatementLeftConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ForInStatementRight(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ForInStatementRight(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ForInStatementRight, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ForInStatementRightConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ForInStatementRightConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ForInStatementRightConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ForInStatementBody(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ForInStatementBody(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ForInStatementBody, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ForInStatementBodyConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ForInStatementBodyConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ForInStatementBodyConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateForOfStatement(KNativePointer context, KNativePointer left, KNativePointer right, KNativePointer body, KBoolean isAwait)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _left_ = reinterpret_cast<es2panda_AstNode *>(left);
    auto&& _right_ = reinterpret_cast<es2panda_AstNode *>(right);
    auto&& _body_ = reinterpret_cast<es2panda_AstNode *>(body);
    auto&& _isAwait_ = isAwait;
    auto&& _result_ = GetImpl()->CreateForOfStatement(_context_, _left_, _right_, _body_, _isAwait_);
    return MakeResult(_result_);
}
KOALA_INTEROP_5(CreateForOfStatement, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_UpdateForOfStatement(KNativePointer context, KNativePointer origin, KNativePointer left, KNativePointer right, KNativePointer body, KBoolean isAwait)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _left_ = reinterpret_cast<es2panda_AstNode *>(left);
    auto&& _right_ = reinterpret_cast<es2panda_AstNode *>(right);
    auto&& _body_ = reinterpret_cast<es2panda_AstNode *>(body);
    auto&& _isAwait_ = isAwait;
    auto&& _result_ = GetImpl()->UpdateForOfStatement(_context_, _origin_, _left_, _right_, _body_, _isAwait_);
    return MakeResult(_result_);
}
KOALA_INTEROP_6(UpdateForOfStatement, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_ForOfStatementLeft(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ForOfStatementLeft(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ForOfStatementLeft, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ForOfStatementLeftConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ForOfStatementLeftConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ForOfStatementLeftConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ForOfStatementRight(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ForOfStatementRight(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ForOfStatementRight, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ForOfStatementRightConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ForOfStatementRightConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ForOfStatementRightConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ForOfStatementBody(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ForOfStatementBody(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ForOfStatementBody, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ForOfStatementBodyConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ForOfStatementBodyConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ForOfStatementBodyConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ForOfStatementIsAwaitConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ForOfStatementIsAwaitConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ForOfStatementIsAwaitConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_CreateForUpdateStatement(KNativePointer context, KNativePointer init, KNativePointer test, KNativePointer update, KNativePointer body)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _init_ = reinterpret_cast<es2panda_AstNode *>(init);
    auto&& _test_ = reinterpret_cast<es2panda_AstNode *>(test);
    auto&& _update_ = reinterpret_cast<es2panda_AstNode *>(update);
    auto&& _body_ = reinterpret_cast<es2panda_AstNode *>(body);
    auto&& _result_ = GetImpl()->CreateForUpdateStatement(_context_, _init_, _test_, _update_, _body_);
    return MakeResult(_result_);
}
KOALA_INTEROP_5(CreateForUpdateStatement, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateForUpdateStatement(KNativePointer context, KNativePointer origin, KNativePointer init, KNativePointer test, KNativePointer update, KNativePointer body)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _init_ = reinterpret_cast<es2panda_AstNode *>(init);
    auto&& _test_ = reinterpret_cast<es2panda_AstNode *>(test);
    auto&& _update_ = reinterpret_cast<es2panda_AstNode *>(update);
    auto&& _body_ = reinterpret_cast<es2panda_AstNode *>(body);
    auto&& _result_ = GetImpl()->UpdateForUpdateStatement(_context_, _origin_, _init_, _test_, _update_, _body_);
    return MakeResult(_result_);
}
KOALA_INTEROP_6(UpdateForUpdateStatement, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ForUpdateStatementInit(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ForUpdateStatementInit(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ForUpdateStatementInit, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ForUpdateStatementInitConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ForUpdateStatementInitConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ForUpdateStatementInitConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ForUpdateStatementTest(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ForUpdateStatementTest(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ForUpdateStatementTest, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ForUpdateStatementTestConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ForUpdateStatementTestConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ForUpdateStatementTestConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ForUpdateStatementUpdate(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ForUpdateStatementUpdate(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ForUpdateStatementUpdate, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ForUpdateStatementUpdateConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ForUpdateStatementUpdateConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ForUpdateStatementUpdateConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ForUpdateStatementBody(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ForUpdateStatementBody(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ForUpdateStatementBody, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ForUpdateStatementBodyConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ForUpdateStatementBodyConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ForUpdateStatementBodyConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateWhileStatement(KNativePointer context, KNativePointer test, KNativePointer body)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _test_ = reinterpret_cast<es2panda_AstNode *>(test);
    auto&& _body_ = reinterpret_cast<es2panda_AstNode *>(body);
    auto&& _result_ = GetImpl()->CreateWhileStatement(_context_, _test_, _body_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateWhileStatement, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateWhileStatement(KNativePointer context, KNativePointer origin, KNativePointer test, KNativePointer body)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _test_ = reinterpret_cast<es2panda_AstNode *>(test);
    auto&& _body_ = reinterpret_cast<es2panda_AstNode *>(body);
    auto&& _result_ = GetImpl()->UpdateWhileStatement(_context_, _origin_, _test_, _body_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdateWhileStatement, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_WhileStatementTestConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->WhileStatementTestConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(WhileStatementTestConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_WhileStatementTest(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->WhileStatementTest(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(WhileStatementTest, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_WhileStatementBodyConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->WhileStatementBodyConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(WhileStatementBodyConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_WhileStatementBody(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->WhileStatementBody(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(WhileStatementBody, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ExpressionIsGroupedConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ExpressionIsGroupedConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ExpressionIsGroupedConst, KBoolean, KNativePointer, KNativePointer);

static void impl_ExpressionSetGrouped(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    GetImpl()->ExpressionSetGrouped(_context_, _instance_);
}
KOALA_INTEROP_V2(ExpressionSetGrouped, KNativePointer, KNativePointer);

static KNativePointer impl_ExpressionAsLiteralConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ExpressionAsLiteralConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ExpressionAsLiteralConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ExpressionAsLiteral(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ExpressionAsLiteral(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ExpressionAsLiteral, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ExpressionIsLiteralConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ExpressionIsLiteralConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ExpressionIsLiteralConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ExpressionIsTypeNodeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ExpressionIsTypeNodeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ExpressionIsTypeNodeConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ExpressionIsAnnotatedExpressionConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ExpressionIsAnnotatedExpressionConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ExpressionIsAnnotatedExpressionConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_ExpressionAsTypeNode(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ExpressionAsTypeNode(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ExpressionAsTypeNode, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ExpressionAsTypeNodeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ExpressionAsTypeNodeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ExpressionAsTypeNodeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ExpressionAsAnnotatedExpression(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ExpressionAsAnnotatedExpression(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ExpressionAsAnnotatedExpression, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ExpressionAsAnnotatedExpressionConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ExpressionAsAnnotatedExpressionConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ExpressionAsAnnotatedExpressionConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ExpressionIsBrokenExpressionConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ExpressionIsBrokenExpressionConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ExpressionIsBrokenExpressionConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_ExpressionToStringConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ExpressionToStringConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ExpressionToStringConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ExpressionTsTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ExpressionTsTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ExpressionTsTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ExpressionTsType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ExpressionTsType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ExpressionTsType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ExpressionSetTsType(KNativePointer context, KNativePointer instance, KNativePointer tsType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _tsType_ = reinterpret_cast<es2panda_Type *>(tsType);
    auto&& _result_ = GetImpl()->ExpressionSetTsType(_context_, _instance_, _tsType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(ExpressionSetTsType, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSIndexSignature(KNativePointer context, KNativePointer param, KNativePointer typeAnnotation, KBoolean readonly)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _param_ = reinterpret_cast<es2panda_AstNode *>(param);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    auto&& _readonly_ = readonly;
    auto&& _result_ = GetImpl()->CreateTSIndexSignature(_context_, _param_, _typeAnnotation_, _readonly_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(CreateTSIndexSignature, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_UpdateTSIndexSignature(KNativePointer context, KNativePointer origin, KNativePointer param, KNativePointer typeAnnotation, KBoolean readonly)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _param_ = reinterpret_cast<es2panda_AstNode *>(param);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    auto&& _readonly_ = readonly;
    auto&& _result_ = GetImpl()->UpdateTSIndexSignature(_context_, _origin_, _param_, _typeAnnotation_, _readonly_);
    return MakeResult(_result_);
}
KOALA_INTEROP_5(UpdateTSIndexSignature, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_TSIndexSignatureParamConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSIndexSignatureParamConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSIndexSignatureParamConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSIndexSignatureTypeAnnotationConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSIndexSignatureTypeAnnotationConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSIndexSignatureTypeAnnotationConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TSIndexSignatureReadonlyConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSIndexSignatureReadonlyConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSIndexSignatureReadonlyConst, KBoolean, KNativePointer, KNativePointer);

static KInt impl_TSIndexSignatureKindConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSIndexSignatureKindConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSIndexSignatureKindConst, KInt, KNativePointer, KNativePointer);

static KNativePointer impl_TSIndexSignatureTsTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSIndexSignatureTsTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSIndexSignatureTsTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSIndexSignatureTsType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSIndexSignatureTsType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSIndexSignatureTsType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSIndexSignatureSetTsType(KNativePointer context, KNativePointer instance, KNativePointer tsType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _tsType_ = reinterpret_cast<es2panda_Type *>(tsType);
    auto&& _result_ = GetImpl()->TSIndexSignatureSetTsType(_context_, _instance_, _tsType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(TSIndexSignatureSetTsType, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static void impl_TSSignatureDeclarationSetScope(KNativePointer context, KNativePointer instance, KNativePointer scope)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _scope_ = reinterpret_cast<es2panda_Scope *>(scope);
    GetImpl()->TSSignatureDeclarationSetScope(_context_, _instance_, _scope_);
}
KOALA_INTEROP_V3(TSSignatureDeclarationSetScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSSignatureDeclarationTypeParamsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSSignatureDeclarationTypeParamsConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSSignatureDeclarationTypeParamsConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSSignatureDeclarationTypeParams(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSSignatureDeclarationTypeParams(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSSignatureDeclarationTypeParams, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSSignatureDeclarationReturnTypeAnnotationConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSSignatureDeclarationReturnTypeAnnotationConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSSignatureDeclarationReturnTypeAnnotationConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSSignatureDeclarationReturnTypeAnnotation(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSSignatureDeclarationReturnTypeAnnotation(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSSignatureDeclarationReturnTypeAnnotation, KNativePointer, KNativePointer, KNativePointer);

static KInt impl_TSSignatureDeclarationKindConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSSignatureDeclarationKindConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSSignatureDeclarationKindConst, KInt, KNativePointer, KNativePointer);

static KNativePointer impl_TSSignatureDeclarationTsTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSSignatureDeclarationTsTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSSignatureDeclarationTsTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSSignatureDeclarationTsType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSSignatureDeclarationTsType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSSignatureDeclarationTsType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSSignatureDeclarationSetTsType(KNativePointer context, KNativePointer instance, KNativePointer tsType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _tsType_ = reinterpret_cast<es2panda_Type *>(tsType);
    auto&& _result_ = GetImpl()->TSSignatureDeclarationSetTsType(_context_, _instance_, _tsType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(TSSignatureDeclarationSetTsType, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSTypeAliasDeclaration(KNativePointer context, KNativePointer id, KNativePointer typeParams, KNativePointer typeAnnotation)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _id_ = reinterpret_cast<es2panda_AstNode *>(id);
    auto&& _typeParams_ = reinterpret_cast<es2panda_AstNode *>(typeParams);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    auto&& _result_ = GetImpl()->CreateTSTypeAliasDeclaration(_context_, _id_, _typeParams_, _typeAnnotation_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(CreateTSTypeAliasDeclaration, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSTypeAliasDeclaration(KNativePointer context, KNativePointer origin, KNativePointer id, KNativePointer typeParams, KNativePointer typeAnnotation)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _id_ = reinterpret_cast<es2panda_AstNode *>(id);
    auto&& _typeParams_ = reinterpret_cast<es2panda_AstNode *>(typeParams);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    auto&& _result_ = GetImpl()->UpdateTSTypeAliasDeclaration(_context_, _origin_, _id_, _typeParams_, _typeAnnotation_);
    return MakeResult(_result_);
}
KOALA_INTEROP_5(UpdateTSTypeAliasDeclaration, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSTypeAliasDeclaration1(KNativePointer context, KNativePointer id)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _id_ = reinterpret_cast<es2panda_AstNode *>(id);
    auto&& _result_ = GetImpl()->CreateTSTypeAliasDeclaration1(_context_, _id_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateTSTypeAliasDeclaration1, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSTypeAliasDeclaration1(KNativePointer context, KNativePointer origin, KNativePointer id)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _id_ = reinterpret_cast<es2panda_AstNode *>(id);
    auto&& _result_ = GetImpl()->UpdateTSTypeAliasDeclaration1(_context_, _origin_, _id_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateTSTypeAliasDeclaration1, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSTypeAliasDeclarationId(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSTypeAliasDeclarationId(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSTypeAliasDeclarationId, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSTypeAliasDeclarationIdConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSTypeAliasDeclarationIdConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSTypeAliasDeclarationIdConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSTypeAliasDeclarationTypeParamsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSTypeAliasDeclarationTypeParamsConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSTypeAliasDeclarationTypeParamsConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_TSTypeAliasDeclarationSetTypeParameters(KNativePointer context, KNativePointer instance, KNativePointer typeParams)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _typeParams_ = reinterpret_cast<es2panda_AstNode *>(typeParams);
    GetImpl()->TSTypeAliasDeclarationSetTypeParameters(_context_, _instance_, _typeParams_);
}
KOALA_INTEROP_V3(TSTypeAliasDeclarationSetTypeParameters, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSTypeAliasDeclarationTypeAnnotationConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSTypeAliasDeclarationTypeAnnotationConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSTypeAliasDeclarationTypeAnnotationConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_TSTypeAliasDeclarationSetTsTypeAnnotation(KNativePointer context, KNativePointer instance, KNativePointer typeAnnotation)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    GetImpl()->TSTypeAliasDeclarationSetTsTypeAnnotation(_context_, _instance_, _typeAnnotation_);
}
KOALA_INTEROP_V3(TSTypeAliasDeclarationSetTsTypeAnnotation, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSModuleIdent(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSModuleIdent(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSModuleIdent, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSModuleIdentConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSModuleIdentConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSModuleIdentConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ETSModuleIsETSScriptConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSModuleIsETSScriptConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ETSModuleIsETSScriptConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ETSModuleIsNamespaceConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSModuleIsNamespaceConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ETSModuleIsNamespaceConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ETSModuleIsNamespaceChainLastNodeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSModuleIsNamespaceChainLastNodeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ETSModuleIsNamespaceChainLastNodeConst, KBoolean, KNativePointer, KNativePointer);

static void impl_ETSModuleSetNamespaceChainLastNode(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    GetImpl()->ETSModuleSetNamespaceChainLastNode(_context_, _instance_);
}
KOALA_INTEROP_V2(ETSModuleSetNamespaceChainLastNode, KNativePointer, KNativePointer);

static void impl_ClassDefinitionSetScope(KNativePointer context, KNativePointer instance, KNativePointer scope)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _scope_ = reinterpret_cast<es2panda_Scope *>(scope);
    GetImpl()->ClassDefinitionSetScope(_context_, _instance_, _scope_);
}
KOALA_INTEROP_V3(ClassDefinitionSetScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassDefinitionIdentConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionIdentConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassDefinitionIdentConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassDefinitionIdent(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionIdent(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassDefinitionIdent, KNativePointer, KNativePointer, KNativePointer);

static void impl_ClassDefinitionSetIdent(KNativePointer context, KNativePointer instance, KNativePointer ident)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _ident_ = reinterpret_cast<es2panda_AstNode *>(ident);
    GetImpl()->ClassDefinitionSetIdent(_context_, _instance_, _ident_);
}
KOALA_INTEROP_V3(ClassDefinitionSetIdent, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassDefinitionInternalNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionInternalNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassDefinitionInternalNameConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_ClassDefinitionSetInternalName(KNativePointer context, KNativePointer instance, KString& internalName)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _internalName_ = MakeStringObject(internalName);
    GetImpl()->ClassDefinitionSetInternalName(_context_, _instance_, _internalName_.data());
}
KOALA_INTEROP_V3(ClassDefinitionSetInternalName, KNativePointer, KNativePointer, KString);

static KNativePointer impl_ClassDefinitionSuper(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionSuper(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassDefinitionSuper, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassDefinitionSuperConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionSuperConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassDefinitionSuperConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_ClassDefinitionSetSuper(KNativePointer context, KNativePointer instance, KNativePointer superClass)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _superClass_ = reinterpret_cast<es2panda_AstNode *>(superClass);
    GetImpl()->ClassDefinitionSetSuper(_context_, _instance_, _superClass_);
}
KOALA_INTEROP_V3(ClassDefinitionSetSuper, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ClassDefinitionIsGlobalConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionIsGlobalConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ClassDefinitionIsGlobalConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ClassDefinitionIsLocalConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionIsLocalConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ClassDefinitionIsLocalConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ClassDefinitionIsExternConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionIsExternConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ClassDefinitionIsExternConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ClassDefinitionIsFromExternalConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionIsFromExternalConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ClassDefinitionIsFromExternalConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ClassDefinitionIsInnerConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionIsInnerConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ClassDefinitionIsInnerConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ClassDefinitionIsGlobalInitializedConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionIsGlobalInitializedConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ClassDefinitionIsGlobalInitializedConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ClassDefinitionIsClassDefinitionCheckedConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionIsClassDefinitionCheckedConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ClassDefinitionIsClassDefinitionCheckedConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ClassDefinitionIsAnonymousConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionIsAnonymousConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ClassDefinitionIsAnonymousConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ClassDefinitionIsNamespaceTransformedConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionIsNamespaceTransformedConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ClassDefinitionIsNamespaceTransformedConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ClassDefinitionIsModuleConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionIsModuleConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ClassDefinitionIsModuleConst, KBoolean, KNativePointer, KNativePointer);

static void impl_ClassDefinitionSetGlobalInitialized(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    GetImpl()->ClassDefinitionSetGlobalInitialized(_context_, _instance_);
}
KOALA_INTEROP_V2(ClassDefinitionSetGlobalInitialized, KNativePointer, KNativePointer);

static void impl_ClassDefinitionSetInnerModifier(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    GetImpl()->ClassDefinitionSetInnerModifier(_context_, _instance_);
}
KOALA_INTEROP_V2(ClassDefinitionSetInnerModifier, KNativePointer, KNativePointer);

static void impl_ClassDefinitionSetClassDefinitionChecked(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    GetImpl()->ClassDefinitionSetClassDefinitionChecked(_context_, _instance_);
}
KOALA_INTEROP_V2(ClassDefinitionSetClassDefinitionChecked, KNativePointer, KNativePointer);

static void impl_ClassDefinitionSetAnonymousModifier(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    GetImpl()->ClassDefinitionSetAnonymousModifier(_context_, _instance_);
}
KOALA_INTEROP_V2(ClassDefinitionSetAnonymousModifier, KNativePointer, KNativePointer);

static void impl_ClassDefinitionSetNamespaceTransformed(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    GetImpl()->ClassDefinitionSetNamespaceTransformed(_context_, _instance_);
}
KOALA_INTEROP_V2(ClassDefinitionSetNamespaceTransformed, KNativePointer, KNativePointer);

static KInt impl_ClassDefinitionModifiersConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionModifiersConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ClassDefinitionModifiersConst, KInt, KNativePointer, KNativePointer);

static void impl_ClassDefinitionSetModifiers(KNativePointer context, KNativePointer instance, KInt modifiers)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _modifiers_ = static_cast<Es2pandaClassDefinitionModifiers>(modifiers);
    GetImpl()->ClassDefinitionSetModifiers(_context_, _instance_, _modifiers_);
}
KOALA_INTEROP_V3(ClassDefinitionSetModifiers, KNativePointer, KNativePointer, KInt);

static KNativePointer impl_ClassDefinitionCtor(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionCtor(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassDefinitionCtor, KNativePointer, KNativePointer, KNativePointer);

static void impl_ClassDefinitionSetCtor(KNativePointer context, KNativePointer instance, KNativePointer ctor)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _ctor_ = reinterpret_cast<es2panda_AstNode *>(ctor);
    GetImpl()->ClassDefinitionSetCtor(_context_, _instance_, _ctor_);
}
KOALA_INTEROP_V3(ClassDefinitionSetCtor, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassDefinitionTypeParamsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionTypeParamsConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassDefinitionTypeParamsConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassDefinitionTypeParams(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionTypeParams(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassDefinitionTypeParams, KNativePointer, KNativePointer, KNativePointer);

static void impl_ClassDefinitionSetTypeParams(KNativePointer context, KNativePointer instance, KNativePointer typeParams)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _typeParams_ = reinterpret_cast<es2panda_AstNode *>(typeParams);
    GetImpl()->ClassDefinitionSetTypeParams(_context_, _instance_, _typeParams_);
}
KOALA_INTEROP_V3(ClassDefinitionSetTypeParams, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassDefinitionSuperTypeParamsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionSuperTypeParamsConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassDefinitionSuperTypeParamsConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassDefinitionSuperTypeParams(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionSuperTypeParams(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassDefinitionSuperTypeParams, KNativePointer, KNativePointer, KNativePointer);

static KInt impl_ClassDefinitionLocalTypeCounter(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->ClassDefinitionLocalTypeCounter(_context_, nullptr);
    return _result_;
}
KOALA_INTEROP_1(ClassDefinitionLocalTypeCounter, KInt, KNativePointer);

static KInt impl_ClassDefinitionLocalIndexConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionLocalIndexConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ClassDefinitionLocalIndexConst, KInt, KNativePointer, KNativePointer);

static KNativePointer impl_ClassDefinitionLocalPrefixConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionLocalPrefixConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassDefinitionLocalPrefixConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ClassDefinitionCaptureVariable(KNativePointer context, KNativePointer instance, KNativePointer _var_)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& __var__ = reinterpret_cast<es2panda_Variable *>(_var_);
    auto&& _result_ = GetImpl()->ClassDefinitionCaptureVariable(_context_, _instance_, __var__);
    return _result_;
}
KOALA_INTEROP_3(ClassDefinitionCaptureVariable, KBoolean, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ClassDefinitionAddToLocalVariableIsNeeded(KNativePointer context, KNativePointer instance, KNativePointer _var_)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& __var__ = reinterpret_cast<es2panda_Variable *>(_var_);
    auto&& _result_ = GetImpl()->ClassDefinitionAddToLocalVariableIsNeeded(_context_, _instance_, __var__);
    return _result_;
}
KOALA_INTEROP_3(ClassDefinitionAddToLocalVariableIsNeeded, KBoolean, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ClassDefinitionIsLocalVariableNeededConst(KNativePointer context, KNativePointer instance, KNativePointer _var_)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& __var__ = reinterpret_cast<es2panda_Variable *>(_var_);
    auto&& _result_ = GetImpl()->ClassDefinitionIsLocalVariableNeededConst(_context_, _instance_, __var__);
    return _result_;
}
KOALA_INTEROP_3(ClassDefinitionIsLocalVariableNeededConst, KBoolean, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ClassDefinitionEraseCapturedVariable(KNativePointer context, KNativePointer instance, KNativePointer _var_)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& __var__ = reinterpret_cast<es2panda_Variable *>(_var_);
    auto&& _result_ = GetImpl()->ClassDefinitionEraseCapturedVariable(_context_, _instance_, __var__);
    return _result_;
}
KOALA_INTEROP_3(ClassDefinitionEraseCapturedVariable, KBoolean, KNativePointer, KNativePointer, KNativePointer);

static void impl_ClassDefinitionSetOrigEnumDecl(KNativePointer context, KNativePointer instance, KNativePointer enumDecl)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _enumDecl_ = reinterpret_cast<es2panda_AstNode *>(enumDecl);
    GetImpl()->ClassDefinitionSetOrigEnumDecl(_context_, _instance_, _enumDecl_);
}
KOALA_INTEROP_V3(ClassDefinitionSetOrigEnumDecl, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassDefinitionOrigEnumDeclConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionOrigEnumDeclConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassDefinitionOrigEnumDeclConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassDefinitionGetAnonClass(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionGetAnonClass(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassDefinitionGetAnonClass, KNativePointer, KNativePointer, KNativePointer);

static void impl_ClassDefinitionSetAnonClass(KNativePointer context, KNativePointer instance, KNativePointer anonClass)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _anonClass_ = reinterpret_cast<es2panda_AstNode *>(anonClass);
    GetImpl()->ClassDefinitionSetAnonClass(_context_, _instance_, _anonClass_);
}
KOALA_INTEROP_V3(ClassDefinitionSetAnonClass, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassDefinitionCtorConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionCtorConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassDefinitionCtorConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ClassDefinitionHasPrivateMethodConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionHasPrivateMethodConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ClassDefinitionHasPrivateMethodConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ClassDefinitionHasComputedInstanceFieldConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionHasComputedInstanceFieldConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ClassDefinitionHasComputedInstanceFieldConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ClassDefinitionHasMatchingPrivateKeyConst(KNativePointer context, KNativePointer instance, KString& name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _name_ = MakeStringObject(name);
    auto&& _result_ = GetImpl()->ClassDefinitionHasMatchingPrivateKeyConst(_context_, _instance_, _name_.data());
    return _result_;
}
KOALA_INTEROP_3(ClassDefinitionHasMatchingPrivateKeyConst, KBoolean, KNativePointer, KNativePointer, KString);

static KNativePointer impl_ClassDefinitionTsTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionTsTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassDefinitionTsTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassDefinitionTsType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassDefinitionTsType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassDefinitionTsType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassDefinitionSetTsType(KNativePointer context, KNativePointer instance, KNativePointer tsType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _tsType_ = reinterpret_cast<es2panda_Type *>(tsType);
    auto&& _result_ = GetImpl()->ClassDefinitionSetTsType(_context_, _instance_, _tsType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(ClassDefinitionSetTsType, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateAssignmentExpression(KNativePointer context, KNativePointer left, KNativePointer right, KInt assignmentOperator)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _left_ = reinterpret_cast<es2panda_AstNode *>(left);
    auto&& _right_ = reinterpret_cast<es2panda_AstNode *>(right);
    auto&& _assignmentOperator_ = static_cast<Es2pandaTokenType>(assignmentOperator);
    auto&& _result_ = GetImpl()->CreateAssignmentExpression(_context_, _left_, _right_, _assignmentOperator_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(CreateAssignmentExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KInt);

static KNativePointer impl_UpdateAssignmentExpression(KNativePointer context, KNativePointer origin, KNativePointer left, KNativePointer right, KInt assignmentOperator)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _left_ = reinterpret_cast<es2panda_AstNode *>(left);
    auto&& _right_ = reinterpret_cast<es2panda_AstNode *>(right);
    auto&& _assignmentOperator_ = static_cast<Es2pandaTokenType>(assignmentOperator);
    auto&& _result_ = GetImpl()->UpdateAssignmentExpression(_context_, _origin_, _left_, _right_, _assignmentOperator_);
    return MakeResult(_result_);
}
KOALA_INTEROP_5(UpdateAssignmentExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KInt);

static KNativePointer impl_CreateAssignmentExpression1(KNativePointer context, KInt type, KNativePointer left, KNativePointer right, KInt assignmentOperator)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _type_ = static_cast<Es2pandaAstNodeType>(type);
    auto&& _left_ = reinterpret_cast<es2panda_AstNode *>(left);
    auto&& _right_ = reinterpret_cast<es2panda_AstNode *>(right);
    auto&& _assignmentOperator_ = static_cast<Es2pandaTokenType>(assignmentOperator);
    auto&& _result_ = GetImpl()->CreateAssignmentExpression1(_context_, _type_, _left_, _right_, _assignmentOperator_);
    return MakeResult(_result_);
}
KOALA_INTEROP_5(CreateAssignmentExpression1, KNativePointer, KNativePointer, KInt, KNativePointer, KNativePointer, KInt);

static KNativePointer impl_UpdateAssignmentExpression1(KNativePointer context, KNativePointer origin, KInt type, KNativePointer left, KNativePointer right, KInt assignmentOperator)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _type_ = static_cast<Es2pandaAstNodeType>(type);
    auto&& _left_ = reinterpret_cast<es2panda_AstNode *>(left);
    auto&& _right_ = reinterpret_cast<es2panda_AstNode *>(right);
    auto&& _assignmentOperator_ = static_cast<Es2pandaTokenType>(assignmentOperator);
    auto&& _result_ = GetImpl()->UpdateAssignmentExpression1(_context_, _origin_, _type_, _left_, _right_, _assignmentOperator_);
    return MakeResult(_result_);
}
KOALA_INTEROP_6(UpdateAssignmentExpression1, KNativePointer, KNativePointer, KNativePointer, KInt, KNativePointer, KNativePointer, KInt);

static KNativePointer impl_AssignmentExpressionLeftConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AssignmentExpressionLeftConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AssignmentExpressionLeftConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AssignmentExpressionLeft(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AssignmentExpressionLeft(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AssignmentExpressionLeft, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AssignmentExpressionRight(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AssignmentExpressionRight(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AssignmentExpressionRight, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AssignmentExpressionRightConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AssignmentExpressionRightConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AssignmentExpressionRightConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_AssignmentExpressionSetRight(KNativePointer context, KNativePointer instance, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    GetImpl()->AssignmentExpressionSetRight(_context_, _instance_, _expr_);
}
KOALA_INTEROP_V3(AssignmentExpressionSetRight, KNativePointer, KNativePointer, KNativePointer);

static void impl_AssignmentExpressionSetLeft(KNativePointer context, KNativePointer instance, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    GetImpl()->AssignmentExpressionSetLeft(_context_, _instance_, _expr_);
}
KOALA_INTEROP_V3(AssignmentExpressionSetLeft, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AssignmentExpressionResultConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AssignmentExpressionResultConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AssignmentExpressionResultConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AssignmentExpressionResult(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AssignmentExpressionResult(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AssignmentExpressionResult, KNativePointer, KNativePointer, KNativePointer);

static KInt impl_AssignmentExpressionOperatorTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AssignmentExpressionOperatorTypeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AssignmentExpressionOperatorTypeConst, KInt, KNativePointer, KNativePointer);

static KInt impl_AssignmentExpressionSetOperatorType(KNativePointer context, KNativePointer instance, KInt tokenType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _tokenType_ = static_cast<Es2pandaTokenType>(tokenType);
    auto&& _result_ = GetImpl()->AssignmentExpressionSetOperatorType(_context_, _instance_, _tokenType_);
    return _result_;
}
KOALA_INTEROP_3(AssignmentExpressionSetOperatorType, KInt, KNativePointer, KNativePointer, KInt);

static void impl_AssignmentExpressionSetResult(KNativePointer context, KNativePointer instance, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    GetImpl()->AssignmentExpressionSetResult(_context_, _instance_, _expr_);
}
KOALA_INTEROP_V3(AssignmentExpressionSetResult, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_AssignmentExpressionIsLogicalExtendedConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AssignmentExpressionIsLogicalExtendedConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AssignmentExpressionIsLogicalExtendedConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_AssignmentExpressionTarget(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AssignmentExpressionTarget(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AssignmentExpressionTarget, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AssignmentExpressionTargetConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AssignmentExpressionTargetConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AssignmentExpressionTargetConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_AssignmentExpressionSetIgnoreConstAssign(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    GetImpl()->AssignmentExpressionSetIgnoreConstAssign(_context_, _instance_);
}
KOALA_INTEROP_V2(AssignmentExpressionSetIgnoreConstAssign, KNativePointer, KNativePointer);

static KBoolean impl_AssignmentExpressionIsIgnoreConstAssignConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AssignmentExpressionIsIgnoreConstAssignConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AssignmentExpressionIsIgnoreConstAssignConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_AssignmentExpressionConvertibleToAssignmentPatternLeft(KNativePointer context, KNativePointer instance, KBoolean mustBePattern)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _mustBePattern_ = mustBePattern;
    auto&& _result_ = GetImpl()->AssignmentExpressionConvertibleToAssignmentPatternLeft(_context_, _instance_, _mustBePattern_);
    return _result_;
}
KOALA_INTEROP_3(AssignmentExpressionConvertibleToAssignmentPatternLeft, KBoolean, KNativePointer, KNativePointer, KBoolean);

static KBoolean impl_AssignmentExpressionConvertibleToAssignmentPatternRight(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AssignmentExpressionConvertibleToAssignmentPatternRight(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(AssignmentExpressionConvertibleToAssignmentPatternRight, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_AssignmentExpressionConvertibleToAssignmentPattern(KNativePointer context, KNativePointer instance, KBoolean mustBePattern)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _mustBePattern_ = mustBePattern;
    auto&& _result_ = GetImpl()->AssignmentExpressionConvertibleToAssignmentPattern(_context_, _instance_, _mustBePattern_);
    return _result_;
}
KOALA_INTEROP_3(AssignmentExpressionConvertibleToAssignmentPattern, KBoolean, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_CreateAwaitExpression(KNativePointer context, KNativePointer argument)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _argument_ = reinterpret_cast<es2panda_AstNode *>(argument);
    auto&& _result_ = GetImpl()->CreateAwaitExpression(_context_, _argument_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateAwaitExpression, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateAwaitExpression(KNativePointer context, KNativePointer origin, KNativePointer argument)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _argument_ = reinterpret_cast<es2panda_AstNode *>(argument);
    auto&& _result_ = GetImpl()->UpdateAwaitExpression(_context_, _origin_, _argument_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateAwaitExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AwaitExpressionArgumentConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AwaitExpressionArgumentConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AwaitExpressionArgumentConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateBinaryExpression(KNativePointer context, KNativePointer left, KNativePointer right, KInt operatorType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _left_ = reinterpret_cast<es2panda_AstNode *>(left);
    auto&& _right_ = reinterpret_cast<es2panda_AstNode *>(right);
    auto&& _operatorType_ = static_cast<Es2pandaTokenType>(operatorType);
    auto&& _result_ = GetImpl()->CreateBinaryExpression(_context_, _left_, _right_, _operatorType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(CreateBinaryExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KInt);

static KNativePointer impl_UpdateBinaryExpression(KNativePointer context, KNativePointer origin, KNativePointer left, KNativePointer right, KInt operatorType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _left_ = reinterpret_cast<es2panda_AstNode *>(left);
    auto&& _right_ = reinterpret_cast<es2panda_AstNode *>(right);
    auto&& _operatorType_ = static_cast<Es2pandaTokenType>(operatorType);
    auto&& _result_ = GetImpl()->UpdateBinaryExpression(_context_, _origin_, _left_, _right_, _operatorType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_5(UpdateBinaryExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KInt);

static KNativePointer impl_BinaryExpressionLeftConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->BinaryExpressionLeftConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(BinaryExpressionLeftConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_BinaryExpressionLeft(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->BinaryExpressionLeft(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(BinaryExpressionLeft, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_BinaryExpressionRightConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->BinaryExpressionRightConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(BinaryExpressionRightConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_BinaryExpressionRight(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->BinaryExpressionRight(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(BinaryExpressionRight, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_BinaryExpressionResultConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->BinaryExpressionResultConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(BinaryExpressionResultConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_BinaryExpressionResult(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->BinaryExpressionResult(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(BinaryExpressionResult, KNativePointer, KNativePointer, KNativePointer);

static KInt impl_BinaryExpressionOperatorTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->BinaryExpressionOperatorTypeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(BinaryExpressionOperatorTypeConst, KInt, KNativePointer, KNativePointer);

static KBoolean impl_BinaryExpressionIsLogicalConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->BinaryExpressionIsLogicalConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(BinaryExpressionIsLogicalConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_BinaryExpressionIsLogicalExtendedConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->BinaryExpressionIsLogicalExtendedConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(BinaryExpressionIsLogicalExtendedConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_BinaryExpressionIsBitwiseConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->BinaryExpressionIsBitwiseConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(BinaryExpressionIsBitwiseConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_BinaryExpressionIsArithmeticConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->BinaryExpressionIsArithmeticConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(BinaryExpressionIsArithmeticConst, KBoolean, KNativePointer, KNativePointer);

static void impl_BinaryExpressionSetLeft(KNativePointer context, KNativePointer instance, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    GetImpl()->BinaryExpressionSetLeft(_context_, _instance_, _expr_);
}
KOALA_INTEROP_V3(BinaryExpressionSetLeft, KNativePointer, KNativePointer, KNativePointer);

static void impl_BinaryExpressionSetRight(KNativePointer context, KNativePointer instance, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    GetImpl()->BinaryExpressionSetRight(_context_, _instance_, _expr_);
}
KOALA_INTEROP_V3(BinaryExpressionSetRight, KNativePointer, KNativePointer, KNativePointer);

static void impl_BinaryExpressionSetResult(KNativePointer context, KNativePointer instance, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    GetImpl()->BinaryExpressionSetResult(_context_, _instance_, _expr_);
}
KOALA_INTEROP_V3(BinaryExpressionSetResult, KNativePointer, KNativePointer, KNativePointer);

static void impl_BinaryExpressionSetOperator(KNativePointer context, KNativePointer instance, KInt operatorType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _operatorType_ = static_cast<Es2pandaTokenType>(operatorType);
    GetImpl()->BinaryExpressionSetOperator(_context_, _instance_, _operatorType_);
}
KOALA_INTEROP_V3(BinaryExpressionSetOperator, KNativePointer, KNativePointer, KInt);

static KNativePointer impl_BinaryExpressionOperationType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->BinaryExpressionOperationType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(BinaryExpressionOperationType, KNativePointer, KNativePointer, KNativePointer);

static void impl_BinaryExpressionSetOperationType(KNativePointer context, KNativePointer instance, KNativePointer operationType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _operationType_ = reinterpret_cast<es2panda_Type *>(operationType);
    GetImpl()->BinaryExpressionSetOperationType(_context_, _instance_, _operationType_);
}
KOALA_INTEROP_V3(BinaryExpressionSetOperationType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_BinaryExpressionOperationTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->BinaryExpressionOperationTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(BinaryExpressionOperationTypeConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_BlockExpressionAddStatement(KNativePointer context, KNativePointer instance, KNativePointer statement)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _statement_ = reinterpret_cast<es2panda_AstNode *>(statement);
    GetImpl()->BlockExpressionAddStatement(_context_, _instance_, _statement_);
}
KOALA_INTEROP_V3(BlockExpressionAddStatement, KNativePointer, KNativePointer, KNativePointer);

static void impl_BlockExpressionSetScope(KNativePointer context, KNativePointer instance, KNativePointer scope)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _scope_ = reinterpret_cast<es2panda_Scope *>(scope);
    GetImpl()->BlockExpressionSetScope(_context_, _instance_, _scope_);
}
KOALA_INTEROP_V3(BlockExpressionSetScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateChainExpression(KNativePointer context, KNativePointer expression)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _expression_ = reinterpret_cast<es2panda_AstNode *>(expression);
    auto&& _result_ = GetImpl()->CreateChainExpression(_context_, _expression_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateChainExpression, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateChainExpression(KNativePointer context, KNativePointer origin, KNativePointer expression)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _expression_ = reinterpret_cast<es2panda_AstNode *>(expression);
    auto&& _result_ = GetImpl()->UpdateChainExpression(_context_, _origin_, _expression_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateChainExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ChainExpressionGetExpressionConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ChainExpressionGetExpressionConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ChainExpressionGetExpressionConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ChainExpressionGetExpression(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ChainExpressionGetExpression(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ChainExpressionGetExpression, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateClassExpression(KNativePointer context, KNativePointer def)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _def_ = reinterpret_cast<es2panda_AstNode *>(def);
    auto&& _result_ = GetImpl()->CreateClassExpression(_context_, _def_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateClassExpression, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateClassExpression(KNativePointer context, KNativePointer origin, KNativePointer def)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _def_ = reinterpret_cast<es2panda_AstNode *>(def);
    auto&& _result_ = GetImpl()->UpdateClassExpression(_context_, _origin_, _def_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateClassExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassExpressionDefinitionConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassExpressionDefinitionConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassExpressionDefinitionConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateConditionalExpression(KNativePointer context, KNativePointer test, KNativePointer consequent, KNativePointer alternate)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _test_ = reinterpret_cast<es2panda_AstNode *>(test);
    auto&& _consequent_ = reinterpret_cast<es2panda_AstNode *>(consequent);
    auto&& _alternate_ = reinterpret_cast<es2panda_AstNode *>(alternate);
    auto&& _result_ = GetImpl()->CreateConditionalExpression(_context_, _test_, _consequent_, _alternate_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(CreateConditionalExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateConditionalExpression(KNativePointer context, KNativePointer origin, KNativePointer test, KNativePointer consequent, KNativePointer alternate)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _test_ = reinterpret_cast<es2panda_AstNode *>(test);
    auto&& _consequent_ = reinterpret_cast<es2panda_AstNode *>(consequent);
    auto&& _alternate_ = reinterpret_cast<es2panda_AstNode *>(alternate);
    auto&& _result_ = GetImpl()->UpdateConditionalExpression(_context_, _origin_, _test_, _consequent_, _alternate_);
    return MakeResult(_result_);
}
KOALA_INTEROP_5(UpdateConditionalExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ConditionalExpressionTestConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ConditionalExpressionTestConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ConditionalExpressionTestConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ConditionalExpressionTest(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ConditionalExpressionTest(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ConditionalExpressionTest, KNativePointer, KNativePointer, KNativePointer);

static void impl_ConditionalExpressionSetTest(KNativePointer context, KNativePointer instance, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    GetImpl()->ConditionalExpressionSetTest(_context_, _instance_, _expr_);
}
KOALA_INTEROP_V3(ConditionalExpressionSetTest, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ConditionalExpressionConsequentConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ConditionalExpressionConsequentConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ConditionalExpressionConsequentConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ConditionalExpressionConsequent(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ConditionalExpressionConsequent(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ConditionalExpressionConsequent, KNativePointer, KNativePointer, KNativePointer);

static void impl_ConditionalExpressionSetConsequent(KNativePointer context, KNativePointer instance, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    GetImpl()->ConditionalExpressionSetConsequent(_context_, _instance_, _expr_);
}
KOALA_INTEROP_V3(ConditionalExpressionSetConsequent, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ConditionalExpressionAlternateConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ConditionalExpressionAlternateConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ConditionalExpressionAlternateConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ConditionalExpressionAlternate(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ConditionalExpressionAlternate(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ConditionalExpressionAlternate, KNativePointer, KNativePointer, KNativePointer);

static void impl_ConditionalExpressionSetAlternate(KNativePointer context, KNativePointer instance, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    GetImpl()->ConditionalExpressionSetAlternate(_context_, _instance_, _expr_);
}
KOALA_INTEROP_V3(ConditionalExpressionSetAlternate, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateETSClassLiteral(KNativePointer context, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    auto&& _result_ = GetImpl()->CreateETSClassLiteral(_context_, _expr_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateETSClassLiteral, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateETSClassLiteral(KNativePointer context, KNativePointer origin, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    auto&& _result_ = GetImpl()->UpdateETSClassLiteral(_context_, _origin_, _expr_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateETSClassLiteral, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSClassLiteralExprConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSClassLiteralExprConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSClassLiteralExprConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateETSLaunchExpression(KNativePointer context, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    auto&& _result_ = GetImpl()->CreateETSLaunchExpression(_context_, _expr_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateETSLaunchExpression, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateETSLaunchExpression(KNativePointer context, KNativePointer origin, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    auto&& _result_ = GetImpl()->UpdateETSLaunchExpression(_context_, _origin_, _expr_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateETSLaunchExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ETSLaunchExpressionIsStaticCallConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSLaunchExpressionIsStaticCallConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ETSLaunchExpressionIsStaticCallConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_ETSLaunchExpressionCallConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSLaunchExpressionCallConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSLaunchExpressionCallConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateETSNewArrayInstanceExpression(KNativePointer context, KNativePointer typeReference, KNativePointer dimension)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _typeReference_ = reinterpret_cast<es2panda_AstNode *>(typeReference);
    auto&& _dimension_ = reinterpret_cast<es2panda_AstNode *>(dimension);
    auto&& _result_ = GetImpl()->CreateETSNewArrayInstanceExpression(_context_, _typeReference_, _dimension_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateETSNewArrayInstanceExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateETSNewArrayInstanceExpression(KNativePointer context, KNativePointer origin, KNativePointer typeReference, KNativePointer dimension)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _typeReference_ = reinterpret_cast<es2panda_AstNode *>(typeReference);
    auto&& _dimension_ = reinterpret_cast<es2panda_AstNode *>(dimension);
    auto&& _result_ = GetImpl()->UpdateETSNewArrayInstanceExpression(_context_, _origin_, _typeReference_, _dimension_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdateETSNewArrayInstanceExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSNewArrayInstanceExpressionTypeReference(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSNewArrayInstanceExpressionTypeReference(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSNewArrayInstanceExpressionTypeReference, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSNewArrayInstanceExpressionTypeReferenceConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSNewArrayInstanceExpressionTypeReferenceConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSNewArrayInstanceExpressionTypeReferenceConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSNewArrayInstanceExpressionDimension(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSNewArrayInstanceExpressionDimension(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSNewArrayInstanceExpressionDimension, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSNewArrayInstanceExpressionDimensionConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSNewArrayInstanceExpressionDimensionConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSNewArrayInstanceExpressionDimensionConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSNewArrayInstanceExpressionSignatureConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSNewArrayInstanceExpressionSignatureConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSNewArrayInstanceExpressionSignatureConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSNewArrayInstanceExpressionSignature(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSNewArrayInstanceExpressionSignature(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSNewArrayInstanceExpressionSignature, KNativePointer, KNativePointer, KNativePointer);

static void impl_ETSNewArrayInstanceExpressionSetDimension(KNativePointer context, KNativePointer instance, KNativePointer dimension)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _dimension_ = reinterpret_cast<es2panda_AstNode *>(dimension);
    GetImpl()->ETSNewArrayInstanceExpressionSetDimension(_context_, _instance_, _dimension_);
}
KOALA_INTEROP_V3(ETSNewArrayInstanceExpressionSetDimension, KNativePointer, KNativePointer, KNativePointer);

static void impl_ETSNewArrayInstanceExpressionSetSignature(KNativePointer context, KNativePointer instance, KNativePointer signature)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _signature_ = reinterpret_cast<es2panda_Signature *>(signature);
    GetImpl()->ETSNewArrayInstanceExpressionSetSignature(_context_, _instance_, _signature_);
}
KOALA_INTEROP_V3(ETSNewArrayInstanceExpressionSetSignature, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSNewClassInstanceExpressionGetTypeRefConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSNewClassInstanceExpressionGetTypeRefConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSNewClassInstanceExpressionGetTypeRefConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSNewClassInstanceExpressionGetSignatureConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSNewClassInstanceExpressionGetSignatureConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSNewClassInstanceExpressionGetSignatureConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_ETSNewClassInstanceExpressionSetSignature(KNativePointer context, KNativePointer instance, KNativePointer signature)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _signature_ = reinterpret_cast<es2panda_Signature *>(signature);
    GetImpl()->ETSNewClassInstanceExpressionSetSignature(_context_, _instance_, _signature_);
}
KOALA_INTEROP_V3(ETSNewClassInstanceExpressionSetSignature, KNativePointer, KNativePointer, KNativePointer);

static void impl_ETSNewClassInstanceExpressionAddToArgumentsFront(KNativePointer context, KNativePointer instance, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    GetImpl()->ETSNewClassInstanceExpressionAddToArgumentsFront(_context_, _instance_, _expr_);
}
KOALA_INTEROP_V3(ETSNewClassInstanceExpressionAddToArgumentsFront, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ETSNewClassInstanceExpressionTypeIsAllowedForInstantiation(KNativePointer context, KNativePointer type)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _type_ = reinterpret_cast<es2panda_Type *>(type);
    auto&& _result_ = GetImpl()->ETSNewClassInstanceExpressionTypeIsAllowedForInstantiation(_context_, nullptr, _type_);
    return _result_;
}
KOALA_INTEROP_2(ETSNewClassInstanceExpressionTypeIsAllowedForInstantiation, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_ETSNewMultiDimArrayInstanceExpressionTypeReference(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSNewMultiDimArrayInstanceExpressionTypeReference(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSNewMultiDimArrayInstanceExpressionTypeReference, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSNewMultiDimArrayInstanceExpressionTypeReferenceConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSNewMultiDimArrayInstanceExpressionTypeReferenceConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSNewMultiDimArrayInstanceExpressionTypeReferenceConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSNewMultiDimArrayInstanceExpressionSignature(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSNewMultiDimArrayInstanceExpressionSignature(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSNewMultiDimArrayInstanceExpressionSignature, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSNewMultiDimArrayInstanceExpressionSignatureConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSNewMultiDimArrayInstanceExpressionSignatureConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSNewMultiDimArrayInstanceExpressionSignatureConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_ETSNewMultiDimArrayInstanceExpressionSetSignature(KNativePointer context, KNativePointer instance, KNativePointer signature)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _signature_ = reinterpret_cast<es2panda_Signature *>(signature);
    GetImpl()->ETSNewMultiDimArrayInstanceExpressionSetSignature(_context_, _instance_, _signature_);
}
KOALA_INTEROP_V3(ETSNewMultiDimArrayInstanceExpressionSetSignature, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateFunctionExpression(KNativePointer context, KNativePointer func)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _func_ = reinterpret_cast<es2panda_AstNode *>(func);
    auto&& _result_ = GetImpl()->CreateFunctionExpression(_context_, _func_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateFunctionExpression, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateFunctionExpression(KNativePointer context, KNativePointer origin, KNativePointer func)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _func_ = reinterpret_cast<es2panda_AstNode *>(func);
    auto&& _result_ = GetImpl()->UpdateFunctionExpression(_context_, _origin_, _func_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateFunctionExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateFunctionExpression1(KNativePointer context, KNativePointer namedExpr, KNativePointer func)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _namedExpr_ = reinterpret_cast<es2panda_AstNode *>(namedExpr);
    auto&& _func_ = reinterpret_cast<es2panda_AstNode *>(func);
    auto&& _result_ = GetImpl()->CreateFunctionExpression1(_context_, _namedExpr_, _func_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateFunctionExpression1, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateFunctionExpression1(KNativePointer context, KNativePointer origin, KNativePointer namedExpr, KNativePointer func)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _namedExpr_ = reinterpret_cast<es2panda_AstNode *>(namedExpr);
    auto&& _func_ = reinterpret_cast<es2panda_AstNode *>(func);
    auto&& _result_ = GetImpl()->UpdateFunctionExpression1(_context_, _origin_, _namedExpr_, _func_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdateFunctionExpression1, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_FunctionExpressionFunctionConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->FunctionExpressionFunctionConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(FunctionExpressionFunctionConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_FunctionExpressionFunction(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->FunctionExpressionFunction(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(FunctionExpressionFunction, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_FunctionExpressionIsAnonymousConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->FunctionExpressionIsAnonymousConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(FunctionExpressionIsAnonymousConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_FunctionExpressionId(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->FunctionExpressionId(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(FunctionExpressionId, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateImportExpression(KNativePointer context, KNativePointer source)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _source_ = reinterpret_cast<es2panda_AstNode *>(source);
    auto&& _result_ = GetImpl()->CreateImportExpression(_context_, _source_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateImportExpression, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateImportExpression(KNativePointer context, KNativePointer origin, KNativePointer source)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _source_ = reinterpret_cast<es2panda_AstNode *>(source);
    auto&& _result_ = GetImpl()->UpdateImportExpression(_context_, _origin_, _source_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateImportExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ImportExpressionSource(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ImportExpressionSource(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ImportExpressionSource, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ImportExpressionSourceConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ImportExpressionSourceConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ImportExpressionSourceConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_MaybeOptionalExpressionIsOptionalConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->MaybeOptionalExpressionIsOptionalConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(MaybeOptionalExpressionIsOptionalConst, KBoolean, KNativePointer, KNativePointer);

static void impl_MaybeOptionalExpressionClearOptional(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    GetImpl()->MaybeOptionalExpressionClearOptional(_context_, _instance_);
}
KOALA_INTEROP_V2(MaybeOptionalExpressionClearOptional, KNativePointer, KNativePointer);

static KNativePointer impl_CreateMetaProperty(KNativePointer context, KInt kind)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _kind_ = static_cast<Es2pandaMetaPropertyKind>(kind);
    auto&& _result_ = GetImpl()->CreateMetaProperty(_context_, _kind_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateMetaProperty, KNativePointer, KNativePointer, KInt);

static KNativePointer impl_UpdateMetaProperty(KNativePointer context, KNativePointer origin, KInt kind)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _kind_ = static_cast<Es2pandaMetaPropertyKind>(kind);
    auto&& _result_ = GetImpl()->UpdateMetaProperty(_context_, _origin_, _kind_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateMetaProperty, KNativePointer, KNativePointer, KNativePointer, KInt);

static KInt impl_MetaPropertyKindConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->MetaPropertyKindConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(MetaPropertyKindConst, KInt, KNativePointer, KNativePointer);

static KNativePointer impl_NewExpressionCalleeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->NewExpressionCalleeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(NewExpressionCalleeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateOmittedExpression(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateOmittedExpression(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateOmittedExpression, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateOmittedExpression(KNativePointer context, KNativePointer origin)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _result_ = GetImpl()->UpdateOmittedExpression(_context_, _origin_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateOmittedExpression, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreatePrefixAssertionExpression(KNativePointer context, KNativePointer expr, KNativePointer type)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    auto&& _type_ = reinterpret_cast<es2panda_AstNode *>(type);
    auto&& _result_ = GetImpl()->CreatePrefixAssertionExpression(_context_, _expr_, _type_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreatePrefixAssertionExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdatePrefixAssertionExpression(KNativePointer context, KNativePointer origin, KNativePointer expr, KNativePointer type)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    auto&& _type_ = reinterpret_cast<es2panda_AstNode *>(type);
    auto&& _result_ = GetImpl()->UpdatePrefixAssertionExpression(_context_, _origin_, _expr_, _type_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdatePrefixAssertionExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_PrefixAssertionExpressionExprConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->PrefixAssertionExpressionExprConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(PrefixAssertionExpressionExprConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_PrefixAssertionExpressionTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->PrefixAssertionExpressionTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(PrefixAssertionExpressionTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateProperty(KNativePointer context, KNativePointer key, KNativePointer value)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _key_ = reinterpret_cast<es2panda_AstNode *>(key);
    auto&& _value_ = reinterpret_cast<es2panda_AstNode *>(value);
    auto&& _result_ = GetImpl()->CreateProperty(_context_, _key_, _value_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateProperty, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateProperty(KNativePointer context, KNativePointer origin, KNativePointer key, KNativePointer value)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _key_ = reinterpret_cast<es2panda_AstNode *>(key);
    auto&& _value_ = reinterpret_cast<es2panda_AstNode *>(value);
    auto&& _result_ = GetImpl()->UpdateProperty(_context_, _origin_, _key_, _value_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdateProperty, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateProperty1(KNativePointer context, KInt kind, KNativePointer key, KNativePointer value, KBoolean isMethod, KBoolean isComputed)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _kind_ = static_cast<Es2pandaPropertyKind>(kind);
    auto&& _key_ = reinterpret_cast<es2panda_AstNode *>(key);
    auto&& _value_ = reinterpret_cast<es2panda_AstNode *>(value);
    auto&& _isMethod_ = isMethod;
    auto&& _isComputed_ = isComputed;
    auto&& _result_ = GetImpl()->CreateProperty1(_context_, _kind_, _key_, _value_, _isMethod_, _isComputed_);
    return MakeResult(_result_);
}
KOALA_INTEROP_6(CreateProperty1, KNativePointer, KNativePointer, KInt, KNativePointer, KNativePointer, KBoolean, KBoolean);

static KNativePointer impl_UpdateProperty1(KNativePointer context, KNativePointer origin, KInt kind, KNativePointer key, KNativePointer value, KBoolean isMethod, KBoolean isComputed)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _kind_ = static_cast<Es2pandaPropertyKind>(kind);
    auto&& _key_ = reinterpret_cast<es2panda_AstNode *>(key);
    auto&& _value_ = reinterpret_cast<es2panda_AstNode *>(value);
    auto&& _isMethod_ = isMethod;
    auto&& _isComputed_ = isComputed;
    auto&& _result_ = GetImpl()->UpdateProperty1(_context_, _origin_, _kind_, _key_, _value_, _isMethod_, _isComputed_);
    return MakeResult(_result_);
}
KOALA_INTEROP_7(UpdateProperty1, KNativePointer, KNativePointer, KNativePointer, KInt, KNativePointer, KNativePointer, KBoolean, KBoolean);

static KNativePointer impl_PropertyKey(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->PropertyKey(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(PropertyKey, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_PropertyKeyConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->PropertyKeyConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(PropertyKeyConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_PropertyValueConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->PropertyValueConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(PropertyValueConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_PropertyValue(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->PropertyValue(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(PropertyValue, KNativePointer, KNativePointer, KNativePointer);

static KInt impl_PropertyKindConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->PropertyKindConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(PropertyKindConst, KInt, KNativePointer, KNativePointer);

static KBoolean impl_PropertyIsMethodConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->PropertyIsMethodConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(PropertyIsMethodConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_PropertyIsShorthandConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->PropertyIsShorthandConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(PropertyIsShorthandConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_PropertyIsComputedConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->PropertyIsComputedConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(PropertyIsComputedConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_PropertyIsAccessorConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->PropertyIsAccessorConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(PropertyIsAccessorConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_PropertyIsAccessorKind(KNativePointer context, KInt kind)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _kind_ = static_cast<Es2pandaPropertyKind>(kind);
    auto&& _result_ = GetImpl()->PropertyIsAccessorKind(_context_, nullptr, _kind_);
    return _result_;
}
KOALA_INTEROP_2(PropertyIsAccessorKind, KBoolean, KNativePointer, KInt);

static KBoolean impl_PropertyConvertibleToPatternProperty(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->PropertyConvertibleToPatternProperty(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(PropertyConvertibleToPatternProperty, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_PropertyValidateExpression(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->PropertyValidateExpression(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(PropertyValidateExpression, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateSuperExpression(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateSuperExpression(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateSuperExpression, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateSuperExpression(KNativePointer context, KNativePointer origin)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _result_ = GetImpl()->UpdateSuperExpression(_context_, _origin_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateSuperExpression, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSClassImplements(KNativePointer context, KNativePointer expression, KNativePointer typeParameters)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _expression_ = reinterpret_cast<es2panda_AstNode *>(expression);
    auto&& _typeParameters_ = reinterpret_cast<es2panda_AstNode *>(typeParameters);
    auto&& _result_ = GetImpl()->CreateTSClassImplements(_context_, _expression_, _typeParameters_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateTSClassImplements, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSClassImplements(KNativePointer context, KNativePointer origin, KNativePointer expression, KNativePointer typeParameters)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _expression_ = reinterpret_cast<es2panda_AstNode *>(expression);
    auto&& _typeParameters_ = reinterpret_cast<es2panda_AstNode *>(typeParameters);
    auto&& _result_ = GetImpl()->UpdateTSClassImplements(_context_, _origin_, _expression_, _typeParameters_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdateTSClassImplements, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSClassImplements1(KNativePointer context, KNativePointer expression)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _expression_ = reinterpret_cast<es2panda_AstNode *>(expression);
    auto&& _result_ = GetImpl()->CreateTSClassImplements1(_context_, _expression_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateTSClassImplements1, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSClassImplements1(KNativePointer context, KNativePointer origin, KNativePointer expression)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _expression_ = reinterpret_cast<es2panda_AstNode *>(expression);
    auto&& _result_ = GetImpl()->UpdateTSClassImplements1(_context_, _origin_, _expression_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateTSClassImplements1, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSClassImplementsExpr(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSClassImplementsExpr(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSClassImplementsExpr, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSClassImplementsExprConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSClassImplementsExprConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSClassImplementsExprConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSClassImplementsTypeParametersConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSClassImplementsTypeParametersConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSClassImplementsTypeParametersConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSExternalModuleReference(KNativePointer context, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    auto&& _result_ = GetImpl()->CreateTSExternalModuleReference(_context_, _expr_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateTSExternalModuleReference, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSExternalModuleReference(KNativePointer context, KNativePointer origin, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    auto&& _result_ = GetImpl()->UpdateTSExternalModuleReference(_context_, _origin_, _expr_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateTSExternalModuleReference, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSExternalModuleReferenceExprConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSExternalModuleReferenceExprConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSExternalModuleReferenceExprConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSInterfaceHeritage(KNativePointer context, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    auto&& _result_ = GetImpl()->CreateTSInterfaceHeritage(_context_, _expr_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateTSInterfaceHeritage, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSInterfaceHeritage(KNativePointer context, KNativePointer origin, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    auto&& _result_ = GetImpl()->UpdateTSInterfaceHeritage(_context_, _origin_, _expr_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateTSInterfaceHeritage, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSInterfaceHeritageExpr(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSInterfaceHeritageExpr(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSInterfaceHeritageExpr, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSInterfaceHeritageExprConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSInterfaceHeritageExprConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSInterfaceHeritageExprConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSNonNullExpression(KNativePointer context, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    auto&& _result_ = GetImpl()->CreateTSNonNullExpression(_context_, _expr_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateTSNonNullExpression, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSNonNullExpression(KNativePointer context, KNativePointer origin, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    auto&& _result_ = GetImpl()->UpdateTSNonNullExpression(_context_, _origin_, _expr_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateTSNonNullExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSNonNullExpressionExprConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSNonNullExpressionExprConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSNonNullExpressionExprConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSNonNullExpressionExpr(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSNonNullExpressionExpr(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSNonNullExpressionExpr, KNativePointer, KNativePointer, KNativePointer);

static void impl_TSNonNullExpressionSetExpr(KNativePointer context, KNativePointer instance, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    GetImpl()->TSNonNullExpressionSetExpr(_context_, _instance_, _expr_);
}
KOALA_INTEROP_V3(TSNonNullExpressionSetExpr, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSNonNullExpressionOriginalTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSNonNullExpressionOriginalTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSNonNullExpressionOriginalTypeConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_TSNonNullExpressionSetOriginalType(KNativePointer context, KNativePointer instance, KNativePointer type)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _type_ = reinterpret_cast<es2panda_Type *>(type);
    GetImpl()->TSNonNullExpressionSetOriginalType(_context_, _instance_, _type_);
}
KOALA_INTEROP_V3(TSNonNullExpressionSetOriginalType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSParameterProperty(KNativePointer context, KInt accessibility, KNativePointer parameter, KBoolean readonly, KBoolean isStatic, KBoolean isExport)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _accessibility_ = static_cast<Es2pandaAccessibilityOption>(accessibility);
    auto&& _parameter_ = reinterpret_cast<es2panda_AstNode *>(parameter);
    auto&& _readonly_ = readonly;
    auto&& _isStatic_ = isStatic;
    auto&& _isExport_ = isExport;
    auto&& _result_ = GetImpl()->CreateTSParameterProperty(_context_, _accessibility_, _parameter_, _readonly_, _isStatic_, _isExport_);
    return MakeResult(_result_);
}
KOALA_INTEROP_6(CreateTSParameterProperty, KNativePointer, KNativePointer, KInt, KNativePointer, KBoolean, KBoolean, KBoolean);

static KNativePointer impl_UpdateTSParameterProperty(KNativePointer context, KNativePointer origin, KInt accessibility, KNativePointer parameter, KBoolean readonly, KBoolean isStatic, KBoolean isExport)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _accessibility_ = static_cast<Es2pandaAccessibilityOption>(accessibility);
    auto&& _parameter_ = reinterpret_cast<es2panda_AstNode *>(parameter);
    auto&& _readonly_ = readonly;
    auto&& _isStatic_ = isStatic;
    auto&& _isExport_ = isExport;
    auto&& _result_ = GetImpl()->UpdateTSParameterProperty(_context_, _origin_, _accessibility_, _parameter_, _readonly_, _isStatic_, _isExport_);
    return MakeResult(_result_);
}
KOALA_INTEROP_7(UpdateTSParameterProperty, KNativePointer, KNativePointer, KNativePointer, KInt, KNativePointer, KBoolean, KBoolean, KBoolean);

static KInt impl_TSParameterPropertyAccessibilityConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSParameterPropertyAccessibilityConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSParameterPropertyAccessibilityConst, KInt, KNativePointer, KNativePointer);

static KBoolean impl_TSParameterPropertyReadonlyConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSParameterPropertyReadonlyConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSParameterPropertyReadonlyConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TSParameterPropertyIsStaticConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSParameterPropertyIsStaticConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSParameterPropertyIsStaticConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TSParameterPropertyIsExportConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSParameterPropertyIsExportConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSParameterPropertyIsExportConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_TSParameterPropertyParameterConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSParameterPropertyParameterConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSParameterPropertyParameterConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSQualifiedName(KNativePointer context, KNativePointer left, KNativePointer right)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _left_ = reinterpret_cast<es2panda_AstNode *>(left);
    auto&& _right_ = reinterpret_cast<es2panda_AstNode *>(right);
    auto&& _result_ = GetImpl()->CreateTSQualifiedName(_context_, _left_, _right_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateTSQualifiedName, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSQualifiedName(KNativePointer context, KNativePointer origin, KNativePointer left, KNativePointer right)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _left_ = reinterpret_cast<es2panda_AstNode *>(left);
    auto&& _right_ = reinterpret_cast<es2panda_AstNode *>(right);
    auto&& _result_ = GetImpl()->UpdateTSQualifiedName(_context_, _origin_, _left_, _right_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdateTSQualifiedName, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSQualifiedNameLeftConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSQualifiedNameLeftConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSQualifiedNameLeftConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSQualifiedNameLeft(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSQualifiedNameLeft(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSQualifiedNameLeft, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSQualifiedNameRightConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSQualifiedNameRightConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSQualifiedNameRightConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSQualifiedNameRight(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSQualifiedNameRight(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSQualifiedNameRight, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSQualifiedNameNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSQualifiedNameNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSQualifiedNameNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSQualifiedNameResolveLeftMostQualifiedName(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSQualifiedNameResolveLeftMostQualifiedName(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSQualifiedNameResolveLeftMostQualifiedName, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSQualifiedNameResolveLeftMostQualifiedNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSQualifiedNameResolveLeftMostQualifiedNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSQualifiedNameResolveLeftMostQualifiedNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSTypeParameter(KNativePointer context, KNativePointer name, KNativePointer constraint, KNativePointer defaultType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = reinterpret_cast<es2panda_AstNode *>(name);
    auto&& _constraint_ = reinterpret_cast<es2panda_AstNode *>(constraint);
    auto&& _defaultType_ = reinterpret_cast<es2panda_AstNode *>(defaultType);
    auto&& _result_ = GetImpl()->CreateTSTypeParameter(_context_, _name_, _constraint_, _defaultType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(CreateTSTypeParameter, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSTypeParameter(KNativePointer context, KNativePointer origin, KNativePointer name, KNativePointer constraint, KNativePointer defaultType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _name_ = reinterpret_cast<es2panda_AstNode *>(name);
    auto&& _constraint_ = reinterpret_cast<es2panda_AstNode *>(constraint);
    auto&& _defaultType_ = reinterpret_cast<es2panda_AstNode *>(defaultType);
    auto&& _result_ = GetImpl()->UpdateTSTypeParameter(_context_, _origin_, _name_, _constraint_, _defaultType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_5(UpdateTSTypeParameter, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSTypeParameter1(KNativePointer context, KNativePointer name, KNativePointer constraint, KNativePointer defaultType, KInt flags)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = reinterpret_cast<es2panda_AstNode *>(name);
    auto&& _constraint_ = reinterpret_cast<es2panda_AstNode *>(constraint);
    auto&& _defaultType_ = reinterpret_cast<es2panda_AstNode *>(defaultType);
    auto&& _flags_ = static_cast<Es2pandaModifierFlags>(flags);
    auto&& _result_ = GetImpl()->CreateTSTypeParameter1(_context_, _name_, _constraint_, _defaultType_, _flags_);
    return MakeResult(_result_);
}
KOALA_INTEROP_5(CreateTSTypeParameter1, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KInt);

static KNativePointer impl_UpdateTSTypeParameter1(KNativePointer context, KNativePointer origin, KNativePointer name, KNativePointer constraint, KNativePointer defaultType, KInt flags)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _name_ = reinterpret_cast<es2panda_AstNode *>(name);
    auto&& _constraint_ = reinterpret_cast<es2panda_AstNode *>(constraint);
    auto&& _defaultType_ = reinterpret_cast<es2panda_AstNode *>(defaultType);
    auto&& _flags_ = static_cast<Es2pandaModifierFlags>(flags);
    auto&& _result_ = GetImpl()->UpdateTSTypeParameter1(_context_, _origin_, _name_, _constraint_, _defaultType_, _flags_);
    return MakeResult(_result_);
}
KOALA_INTEROP_6(UpdateTSTypeParameter1, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KInt);

static KNativePointer impl_TSTypeParameterNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSTypeParameterNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSTypeParameterNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSTypeParameterName(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSTypeParameterName(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSTypeParameterName, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSTypeParameterConstraint(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSTypeParameterConstraint(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSTypeParameterConstraint, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSTypeParameterConstraintConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSTypeParameterConstraintConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSTypeParameterConstraintConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_TSTypeParameterSetConstraint(KNativePointer context, KNativePointer instance, KNativePointer constraint)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _constraint_ = reinterpret_cast<es2panda_AstNode *>(constraint);
    GetImpl()->TSTypeParameterSetConstraint(_context_, _instance_, _constraint_);
}
KOALA_INTEROP_V3(TSTypeParameterSetConstraint, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSTypeParameterDefaultTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSTypeParameterDefaultTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSTypeParameterDefaultTypeConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_TSTypeParameterSetDefaultType(KNativePointer context, KNativePointer instance, KNativePointer defaultType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _defaultType_ = reinterpret_cast<es2panda_AstNode *>(defaultType);
    GetImpl()->TSTypeParameterSetDefaultType(_context_, _instance_, _defaultType_);
}
KOALA_INTEROP_V3(TSTypeParameterSetDefaultType, KNativePointer, KNativePointer, KNativePointer);

static void impl_TSTypeParameterDeclarationSetScope(KNativePointer context, KNativePointer instance, KNativePointer scope)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _scope_ = reinterpret_cast<es2panda_Scope *>(scope);
    GetImpl()->TSTypeParameterDeclarationSetScope(_context_, _instance_, _scope_);
}
KOALA_INTEROP_V3(TSTypeParameterDeclarationSetScope, KNativePointer, KNativePointer, KNativePointer);

static void impl_TSTypeParameterDeclarationAddParam(KNativePointer context, KNativePointer instance, KNativePointer param)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _param_ = reinterpret_cast<es2panda_AstNode *>(param);
    GetImpl()->TSTypeParameterDeclarationAddParam(_context_, _instance_, _param_);
}
KOALA_INTEROP_V3(TSTypeParameterDeclarationAddParam, KNativePointer, KNativePointer, KNativePointer);

static KUInt impl_TSTypeParameterDeclarationRequiredParamsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSTypeParameterDeclarationRequiredParamsConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSTypeParameterDeclarationRequiredParamsConst, KUInt, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTaggedTemplateExpression(KNativePointer context, KNativePointer tag, KNativePointer quasi, KNativePointer typeParams)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _tag_ = reinterpret_cast<es2panda_AstNode *>(tag);
    auto&& _quasi_ = reinterpret_cast<es2panda_AstNode *>(quasi);
    auto&& _typeParams_ = reinterpret_cast<es2panda_AstNode *>(typeParams);
    auto&& _result_ = GetImpl()->CreateTaggedTemplateExpression(_context_, _tag_, _quasi_, _typeParams_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(CreateTaggedTemplateExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTaggedTemplateExpression(KNativePointer context, KNativePointer origin, KNativePointer tag, KNativePointer quasi, KNativePointer typeParams)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _tag_ = reinterpret_cast<es2panda_AstNode *>(tag);
    auto&& _quasi_ = reinterpret_cast<es2panda_AstNode *>(quasi);
    auto&& _typeParams_ = reinterpret_cast<es2panda_AstNode *>(typeParams);
    auto&& _result_ = GetImpl()->UpdateTaggedTemplateExpression(_context_, _origin_, _tag_, _quasi_, _typeParams_);
    return MakeResult(_result_);
}
KOALA_INTEROP_5(UpdateTaggedTemplateExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TaggedTemplateExpressionTagConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TaggedTemplateExpressionTagConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TaggedTemplateExpressionTagConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TaggedTemplateExpressionQuasiConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TaggedTemplateExpressionQuasiConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TaggedTemplateExpressionQuasiConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TaggedTemplateExpressionTypeParamsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TaggedTemplateExpressionTypeParamsConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TaggedTemplateExpressionTypeParamsConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTemplateElement(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateTemplateElement(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateTemplateElement, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTemplateElement(KNativePointer context, KNativePointer origin)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _result_ = GetImpl()->UpdateTemplateElement(_context_, _origin_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateTemplateElement, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTemplateElement1(KNativePointer context, KString& raw, KString& cooked)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _raw_ = MakeStringObject(raw);
    auto&& _cooked_ = MakeStringObject(cooked);
    auto&& _result_ = GetImpl()->CreateTemplateElement1(_context_, _raw_.data(), _cooked_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateTemplateElement1, KNativePointer, KNativePointer, KString, KString);

static KNativePointer impl_UpdateTemplateElement1(KNativePointer context, KNativePointer origin, KString& raw, KString& cooked)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _raw_ = MakeStringObject(raw);
    auto&& _cooked_ = MakeStringObject(cooked);
    auto&& _result_ = GetImpl()->UpdateTemplateElement1(_context_, _origin_, _raw_.data(), _cooked_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdateTemplateElement1, KNativePointer, KNativePointer, KNativePointer, KString, KString);

static KNativePointer impl_TemplateElementRawConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TemplateElementRawConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TemplateElementRawConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TemplateElementCookedConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TemplateElementCookedConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TemplateElementCookedConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TemplateLiteralGetMultilineStringConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TemplateLiteralGetMultilineStringConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TemplateLiteralGetMultilineStringConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateThisExpression(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateThisExpression(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateThisExpression, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateThisExpression(KNativePointer context, KNativePointer origin)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _result_ = GetImpl()->UpdateThisExpression(_context_, _origin_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateThisExpression, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TypeNodeGetType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TypeNodeGetType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TypeNodeGetType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTypeofExpression(KNativePointer context, KNativePointer argument)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _argument_ = reinterpret_cast<es2panda_AstNode *>(argument);
    auto&& _result_ = GetImpl()->CreateTypeofExpression(_context_, _argument_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateTypeofExpression, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTypeofExpression(KNativePointer context, KNativePointer origin, KNativePointer argument)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _argument_ = reinterpret_cast<es2panda_AstNode *>(argument);
    auto&& _result_ = GetImpl()->UpdateTypeofExpression(_context_, _origin_, _argument_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateTypeofExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TypeofExpressionArgumentConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TypeofExpressionArgumentConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TypeofExpressionArgumentConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateUnaryExpression(KNativePointer context, KNativePointer argument, KInt unaryOperator)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _argument_ = reinterpret_cast<es2panda_AstNode *>(argument);
    auto&& _unaryOperator_ = static_cast<Es2pandaTokenType>(unaryOperator);
    auto&& _result_ = GetImpl()->CreateUnaryExpression(_context_, _argument_, _unaryOperator_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateUnaryExpression, KNativePointer, KNativePointer, KNativePointer, KInt);

static KNativePointer impl_UpdateUnaryExpression(KNativePointer context, KNativePointer origin, KNativePointer argument, KInt unaryOperator)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _argument_ = reinterpret_cast<es2panda_AstNode *>(argument);
    auto&& _unaryOperator_ = static_cast<Es2pandaTokenType>(unaryOperator);
    auto&& _result_ = GetImpl()->UpdateUnaryExpression(_context_, _origin_, _argument_, _unaryOperator_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdateUnaryExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KInt);

static KInt impl_UnaryExpressionOperatorTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->UnaryExpressionOperatorTypeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(UnaryExpressionOperatorTypeConst, KInt, KNativePointer, KNativePointer);

static KNativePointer impl_UnaryExpressionArgument(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->UnaryExpressionArgument(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UnaryExpressionArgument, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UnaryExpressionArgumentConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->UnaryExpressionArgumentConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UnaryExpressionArgumentConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateUpdateExpression(KNativePointer context, KNativePointer argument, KInt updateOperator, KBoolean isPrefix)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _argument_ = reinterpret_cast<es2panda_AstNode *>(argument);
    auto&& _updateOperator_ = static_cast<Es2pandaTokenType>(updateOperator);
    auto&& _isPrefix_ = isPrefix;
    auto&& _result_ = GetImpl()->CreateUpdateExpression(_context_, _argument_, _updateOperator_, _isPrefix_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(CreateUpdateExpression, KNativePointer, KNativePointer, KNativePointer, KInt, KBoolean);

static KNativePointer impl_UpdateUpdateExpression(KNativePointer context, KNativePointer origin, KNativePointer argument, KInt updateOperator, KBoolean isPrefix)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _argument_ = reinterpret_cast<es2panda_AstNode *>(argument);
    auto&& _updateOperator_ = static_cast<Es2pandaTokenType>(updateOperator);
    auto&& _isPrefix_ = isPrefix;
    auto&& _result_ = GetImpl()->UpdateUpdateExpression(_context_, _origin_, _argument_, _updateOperator_, _isPrefix_);
    return MakeResult(_result_);
}
KOALA_INTEROP_5(UpdateUpdateExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KInt, KBoolean);

static KInt impl_UpdateExpressionOperatorTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->UpdateExpressionOperatorTypeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(UpdateExpressionOperatorTypeConst, KInt, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateExpressionArgument(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->UpdateExpressionArgument(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateExpressionArgument, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateExpressionArgumentConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->UpdateExpressionArgumentConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateExpressionArgumentConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_UpdateExpressionIsPrefixConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->UpdateExpressionIsPrefixConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(UpdateExpressionIsPrefixConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_CreateYieldExpression(KNativePointer context, KNativePointer argument, KBoolean isDelegate)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _argument_ = reinterpret_cast<es2panda_AstNode *>(argument);
    auto&& _isDelegate_ = isDelegate;
    auto&& _result_ = GetImpl()->CreateYieldExpression(_context_, _argument_, _isDelegate_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateYieldExpression, KNativePointer, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_UpdateYieldExpression(KNativePointer context, KNativePointer origin, KNativePointer argument, KBoolean isDelegate)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _argument_ = reinterpret_cast<es2panda_AstNode *>(argument);
    auto&& _isDelegate_ = isDelegate;
    auto&& _result_ = GetImpl()->UpdateYieldExpression(_context_, _origin_, _argument_, _isDelegate_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdateYieldExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KBoolean);

static KBoolean impl_YieldExpressionHasDelegateConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->YieldExpressionHasDelegateConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(YieldExpressionHasDelegateConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_YieldExpressionArgumentConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->YieldExpressionArgumentConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(YieldExpressionArgumentConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateCatchClause(KNativePointer context, KNativePointer param, KNativePointer body)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _param_ = reinterpret_cast<es2panda_AstNode *>(param);
    auto&& _body_ = reinterpret_cast<es2panda_AstNode *>(body);
    auto&& _result_ = GetImpl()->CreateCatchClause(_context_, _param_, _body_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateCatchClause, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateCatchClause(KNativePointer context, KNativePointer origin, KNativePointer param, KNativePointer body)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _param_ = reinterpret_cast<es2panda_AstNode *>(param);
    auto&& _body_ = reinterpret_cast<es2panda_AstNode *>(body);
    auto&& _result_ = GetImpl()->UpdateCatchClause(_context_, _origin_, _param_, _body_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdateCatchClause, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CatchClauseParam(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->CatchClauseParam(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CatchClauseParam, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CatchClauseParamConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->CatchClauseParamConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CatchClauseParamConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CatchClauseBody(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->CatchClauseBody(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CatchClauseBody, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CatchClauseBodyConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->CatchClauseBodyConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CatchClauseBodyConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_CatchClauseSetScope(KNativePointer context, KNativePointer instance, KNativePointer scope)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _scope_ = reinterpret_cast<es2panda_Scope *>(scope);
    GetImpl()->CatchClauseSetScope(_context_, _instance_, _scope_);
}
KOALA_INTEROP_V3(CatchClauseSetScope, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_CatchClauseIsDefaultCatchClauseConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->CatchClauseIsDefaultCatchClauseConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(CatchClauseIsDefaultCatchClauseConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_CatchClauseTsTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->CatchClauseTsTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CatchClauseTsTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CatchClauseTsType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->CatchClauseTsType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CatchClauseTsType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CatchClauseSetTsType(KNativePointer context, KNativePointer instance, KNativePointer tsType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _tsType_ = reinterpret_cast<es2panda_Type *>(tsType);
    auto&& _result_ = GetImpl()->CatchClauseSetTsType(_context_, _instance_, _tsType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CatchClauseSetTsType, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassElementId(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassElementId(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassElementId, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassElementIdConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassElementIdConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassElementIdConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassElementKey(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassElementKey(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassElementKey, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassElementKeyConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassElementKeyConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassElementKeyConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassElementValue(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassElementValue(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassElementValue, KNativePointer, KNativePointer, KNativePointer);

static void impl_ClassElementSetValue(KNativePointer context, KNativePointer instance, KNativePointer value)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _value_ = reinterpret_cast<es2panda_AstNode *>(value);
    GetImpl()->ClassElementSetValue(_context_, _instance_, _value_);
}
KOALA_INTEROP_V3(ClassElementSetValue, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassElementValueConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassElementValueConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassElementValueConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ClassElementIsPrivateElementConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassElementIsPrivateElementConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ClassElementIsPrivateElementConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ClassElementIsComputedConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassElementIsComputedConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ClassElementIsComputedConst, KBoolean, KNativePointer, KNativePointer);

static void impl_ClassElementAddDecorator(KNativePointer context, KNativePointer instance, KNativePointer decorator)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _decorator_ = reinterpret_cast<es2panda_AstNode *>(decorator);
    GetImpl()->ClassElementAddDecorator(_context_, _instance_, _decorator_);
}
KOALA_INTEROP_V3(ClassElementAddDecorator, KNativePointer, KNativePointer, KNativePointer);

static KInt impl_ClassElementToPrivateFieldKindConst(KNativePointer context, KNativePointer instance, KBoolean isStatic)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _isStatic_ = isStatic;
    auto&& _result_ = GetImpl()->ClassElementToPrivateFieldKindConst(_context_, _instance_, _isStatic_);
    return _result_;
}
KOALA_INTEROP_3(ClassElementToPrivateFieldKindConst, KInt, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_ClassElementTsTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassElementTsTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassElementTsTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassElementTsType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassElementTsType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassElementTsType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassElementSetTsType(KNativePointer context, KNativePointer instance, KNativePointer tsType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _tsType_ = reinterpret_cast<es2panda_Type *>(tsType);
    auto&& _result_ = GetImpl()->ClassElementSetTsType(_context_, _instance_, _tsType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(ClassElementSetTsType, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static void impl_TSEnumDeclarationSetScope(KNativePointer context, KNativePointer instance, KNativePointer scope)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _scope_ = reinterpret_cast<es2panda_Scope *>(scope);
    GetImpl()->TSEnumDeclarationSetScope(_context_, _instance_, _scope_);
}
KOALA_INTEROP_V3(TSEnumDeclarationSetScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSEnumDeclarationKeyConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSEnumDeclarationKeyConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSEnumDeclarationKeyConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSEnumDeclarationKey(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSEnumDeclarationKey(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSEnumDeclarationKey, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSEnumDeclarationInternalNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSEnumDeclarationInternalNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSEnumDeclarationInternalNameConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_TSEnumDeclarationSetInternalName(KNativePointer context, KNativePointer instance, KString& internalName)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _internalName_ = MakeStringObject(internalName);
    GetImpl()->TSEnumDeclarationSetInternalName(_context_, _instance_, _internalName_.data());
}
KOALA_INTEROP_V3(TSEnumDeclarationSetInternalName, KNativePointer, KNativePointer, KString);

static KNativePointer impl_TSEnumDeclarationBoxedClassConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSEnumDeclarationBoxedClassConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSEnumDeclarationBoxedClassConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_TSEnumDeclarationSetBoxedClass(KNativePointer context, KNativePointer instance, KNativePointer wrapperClass)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _wrapperClass_ = reinterpret_cast<es2panda_AstNode *>(wrapperClass);
    GetImpl()->TSEnumDeclarationSetBoxedClass(_context_, _instance_, _wrapperClass_);
}
KOALA_INTEROP_V3(TSEnumDeclarationSetBoxedClass, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TSEnumDeclarationIsConstConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSEnumDeclarationIsConstConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSEnumDeclarationIsConstConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_TSEnumDeclarationTsTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSEnumDeclarationTsTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSEnumDeclarationTsTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSEnumDeclarationTsType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSEnumDeclarationTsType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSEnumDeclarationTsType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSEnumDeclarationSetTsType(KNativePointer context, KNativePointer instance, KNativePointer tsType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _tsType_ = reinterpret_cast<es2panda_Type *>(tsType);
    auto&& _result_ = GetImpl()->TSEnumDeclarationSetTsType(_context_, _instance_, _tsType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(TSEnumDeclarationSetTsType, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateVariableDeclarator(KNativePointer context, KInt flag, KNativePointer ident)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _flag_ = static_cast<Es2pandaVariableDeclaratorFlag>(flag);
    auto&& _ident_ = reinterpret_cast<es2panda_AstNode *>(ident);
    auto&& _result_ = GetImpl()->CreateVariableDeclarator(_context_, _flag_, _ident_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateVariableDeclarator, KNativePointer, KNativePointer, KInt, KNativePointer);

static KNativePointer impl_UpdateVariableDeclarator(KNativePointer context, KNativePointer origin, KInt flag, KNativePointer ident)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _flag_ = static_cast<Es2pandaVariableDeclaratorFlag>(flag);
    auto&& _ident_ = reinterpret_cast<es2panda_AstNode *>(ident);
    auto&& _result_ = GetImpl()->UpdateVariableDeclarator(_context_, _origin_, _flag_, _ident_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdateVariableDeclarator, KNativePointer, KNativePointer, KNativePointer, KInt, KNativePointer);

static KNativePointer impl_CreateVariableDeclarator1(KNativePointer context, KInt flag, KNativePointer ident, KNativePointer init)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _flag_ = static_cast<Es2pandaVariableDeclaratorFlag>(flag);
    auto&& _ident_ = reinterpret_cast<es2panda_AstNode *>(ident);
    auto&& _init_ = reinterpret_cast<es2panda_AstNode *>(init);
    auto&& _result_ = GetImpl()->CreateVariableDeclarator1(_context_, _flag_, _ident_, _init_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(CreateVariableDeclarator1, KNativePointer, KNativePointer, KInt, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateVariableDeclarator1(KNativePointer context, KNativePointer origin, KInt flag, KNativePointer ident, KNativePointer init)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _flag_ = static_cast<Es2pandaVariableDeclaratorFlag>(flag);
    auto&& _ident_ = reinterpret_cast<es2panda_AstNode *>(ident);
    auto&& _init_ = reinterpret_cast<es2panda_AstNode *>(init);
    auto&& _result_ = GetImpl()->UpdateVariableDeclarator1(_context_, _origin_, _flag_, _ident_, _init_);
    return MakeResult(_result_);
}
KOALA_INTEROP_5(UpdateVariableDeclarator1, KNativePointer, KNativePointer, KNativePointer, KInt, KNativePointer, KNativePointer);

static KNativePointer impl_VariableDeclaratorInit(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->VariableDeclaratorInit(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(VariableDeclaratorInit, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_VariableDeclaratorInitConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->VariableDeclaratorInitConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(VariableDeclaratorInitConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_VariableDeclaratorSetInit(KNativePointer context, KNativePointer instance, KNativePointer init)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _init_ = reinterpret_cast<es2panda_AstNode *>(init);
    GetImpl()->VariableDeclaratorSetInit(_context_, _instance_, _init_);
}
KOALA_INTEROP_V3(VariableDeclaratorSetInit, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_VariableDeclaratorId(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->VariableDeclaratorId(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(VariableDeclaratorId, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_VariableDeclaratorIdConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->VariableDeclaratorIdConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(VariableDeclaratorIdConst, KNativePointer, KNativePointer, KNativePointer);

static KInt impl_VariableDeclaratorFlag(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->VariableDeclaratorFlag(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(VariableDeclaratorFlag, KInt, KNativePointer, KNativePointer);

static KNativePointer impl_VariableDeclaratorTsTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->VariableDeclaratorTsTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(VariableDeclaratorTsTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_VariableDeclaratorTsType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->VariableDeclaratorTsType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(VariableDeclaratorTsType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_VariableDeclaratorSetTsType(KNativePointer context, KNativePointer instance, KNativePointer tsType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _tsType_ = reinterpret_cast<es2panda_Type *>(tsType);
    auto&& _result_ = GetImpl()->VariableDeclaratorSetTsType(_context_, _instance_, _tsType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(VariableDeclaratorSetTsType, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_AnnotatedExpressionTypeAnnotationConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->AnnotatedExpressionTypeAnnotationConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(AnnotatedExpressionTypeAnnotationConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_AnnotatedExpressionSetTsTypeAnnotation(KNativePointer context, KNativePointer instance, KNativePointer typeAnnotation)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    GetImpl()->AnnotatedExpressionSetTsTypeAnnotation(_context_, _instance_, _typeAnnotation_);
}
KOALA_INTEROP_V3(AnnotatedExpressionSetTsTypeAnnotation, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateArrowFunctionExpression(KNativePointer context, KNativePointer func)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _func_ = reinterpret_cast<es2panda_AstNode *>(func);
    auto&& _result_ = GetImpl()->CreateArrowFunctionExpression(_context_, _func_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateArrowFunctionExpression, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateArrowFunctionExpression(KNativePointer context, KNativePointer origin, KNativePointer func)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _func_ = reinterpret_cast<es2panda_AstNode *>(func);
    auto&& _result_ = GetImpl()->UpdateArrowFunctionExpression(_context_, _origin_, _func_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateArrowFunctionExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ArrowFunctionExpressionFunctionConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ArrowFunctionExpressionFunctionConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ArrowFunctionExpressionFunctionConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ArrowFunctionExpressionFunction(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ArrowFunctionExpressionFunction(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ArrowFunctionExpressionFunction, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ArrowFunctionExpressionCreateTypeAnnotation(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ArrowFunctionExpressionCreateTypeAnnotation(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ArrowFunctionExpressionCreateTypeAnnotation, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ArrowFunctionExpressionCreateReturnNodeFromType(KNativePointer context, KNativePointer instance, KNativePointer returnType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _returnType_ = reinterpret_cast<es2panda_Type *>(returnType);
    auto&& _result_ = GetImpl()->ArrowFunctionExpressionCreateReturnNodeFromType(_context_, _instance_, _returnType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(ArrowFunctionExpressionCreateReturnNodeFromType, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ArrowFunctionExpressionIsVarFromSubscopeConst(KNativePointer context, KNativePointer instance, KNativePointer _var_)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& __var__ = reinterpret_cast<es2panda_Variable *>(_var_);
    auto&& _result_ = GetImpl()->ArrowFunctionExpressionIsVarFromSubscopeConst(_context_, _instance_, __var__);
    return _result_;
}
KOALA_INTEROP_3(ArrowFunctionExpressionIsVarFromSubscopeConst, KBoolean, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateETSParameterExpression(KNativePointer context, KNativePointer identOrSpread, KNativePointer initializer)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _identOrSpread_ = reinterpret_cast<es2panda_AstNode *>(identOrSpread);
    auto&& _initializer_ = reinterpret_cast<es2panda_AstNode *>(initializer);
    auto&& _result_ = GetImpl()->CreateETSParameterExpression(_context_, _identOrSpread_, _initializer_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateETSParameterExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateETSParameterExpression(KNativePointer context, KNativePointer origin, KNativePointer identOrSpread, KNativePointer initializer)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _identOrSpread_ = reinterpret_cast<es2panda_AstNode *>(identOrSpread);
    auto&& _initializer_ = reinterpret_cast<es2panda_AstNode *>(initializer);
    auto&& _result_ = GetImpl()->UpdateETSParameterExpression(_context_, _origin_, _identOrSpread_, _initializer_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdateETSParameterExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSParameterExpressionNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSParameterExpressionNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSParameterExpressionNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSParameterExpressionIdentConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSParameterExpressionIdentConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSParameterExpressionIdentConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSParameterExpressionIdent(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSParameterExpressionIdent(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSParameterExpressionIdent, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSParameterExpressionRestParameterConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSParameterExpressionRestParameterConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSParameterExpressionRestParameterConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSParameterExpressionRestParameter(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSParameterExpressionRestParameter(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSParameterExpressionRestParameter, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSParameterExpressionInitializerConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSParameterExpressionInitializerConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSParameterExpressionInitializerConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSParameterExpressionInitializer(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSParameterExpressionInitializer(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSParameterExpressionInitializer, KNativePointer, KNativePointer, KNativePointer);

static void impl_ETSParameterExpressionSetLexerSaved(KNativePointer context, KNativePointer instance, KString& s)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _s_ = MakeStringObject(s);
    GetImpl()->ETSParameterExpressionSetLexerSaved(_context_, _instance_, _s_.data());
}
KOALA_INTEROP_V3(ETSParameterExpressionSetLexerSaved, KNativePointer, KNativePointer, KString);

static KNativePointer impl_ETSParameterExpressionLexerSavedConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSParameterExpressionLexerSavedConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSParameterExpressionLexerSavedConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSParameterExpressionVariableConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSParameterExpressionVariableConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSParameterExpressionVariableConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_ETSParameterExpressionSetVariable(KNativePointer context, KNativePointer instance, KNativePointer variable)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _variable_ = reinterpret_cast<es2panda_Variable *>(variable);
    GetImpl()->ETSParameterExpressionSetVariable(_context_, _instance_, _variable_);
}
KOALA_INTEROP_V3(ETSParameterExpressionSetVariable, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSParameterExpressionTypeAnnotationConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSParameterExpressionTypeAnnotationConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSParameterExpressionTypeAnnotationConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSParameterExpressionTypeAnnotation(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSParameterExpressionTypeAnnotation(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSParameterExpressionTypeAnnotation, KNativePointer, KNativePointer, KNativePointer);

static void impl_ETSParameterExpressionSetTsTypeAnnotation(KNativePointer context, KNativePointer instance, KNativePointer typeAnnotation)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    GetImpl()->ETSParameterExpressionSetTsTypeAnnotation(_context_, _instance_, _typeAnnotation_);
}
KOALA_INTEROP_V3(ETSParameterExpressionSetTsTypeAnnotation, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ETSParameterExpressionIsDefaultConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSParameterExpressionIsDefaultConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ETSParameterExpressionIsDefaultConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ETSParameterExpressionIsRestParameterConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSParameterExpressionIsRestParameterConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ETSParameterExpressionIsRestParameterConst, KBoolean, KNativePointer, KNativePointer);

static KUInt impl_ETSParameterExpressionGetRequiredParamsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSParameterExpressionGetRequiredParamsConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ETSParameterExpressionGetRequiredParamsConst, KUInt, KNativePointer, KNativePointer);

static void impl_ETSParameterExpressionSetRequiredParams(KNativePointer context, KNativePointer instance, KUInt value)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _value_ = value;
    GetImpl()->ETSParameterExpressionSetRequiredParams(_context_, _instance_, _value_);
}
KOALA_INTEROP_V3(ETSParameterExpressionSetRequiredParams, KNativePointer, KNativePointer, KUInt);

static void impl_ETSParameterExpressionSetInitializer(KNativePointer context, KNativePointer instance, KNativePointer initExpr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _initExpr_ = reinterpret_cast<es2panda_AstNode *>(initExpr);
    GetImpl()->ETSParameterExpressionSetInitializer(_context_, _instance_, _initExpr_);
}
KOALA_INTEROP_V3(ETSParameterExpressionSetInitializer, KNativePointer, KNativePointer, KNativePointer);

static void impl_TSInterfaceDeclarationSetScope(KNativePointer context, KNativePointer instance, KNativePointer scope)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _scope_ = reinterpret_cast<es2panda_Scope *>(scope);
    GetImpl()->TSInterfaceDeclarationSetScope(_context_, _instance_, _scope_);
}
KOALA_INTEROP_V3(TSInterfaceDeclarationSetScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSInterfaceDeclarationBody(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSInterfaceDeclarationBody(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSInterfaceDeclarationBody, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSInterfaceDeclarationBodyConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSInterfaceDeclarationBodyConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSInterfaceDeclarationBodyConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSInterfaceDeclarationId(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSInterfaceDeclarationId(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSInterfaceDeclarationId, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSInterfaceDeclarationIdConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSInterfaceDeclarationIdConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSInterfaceDeclarationIdConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSInterfaceDeclarationInternalNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSInterfaceDeclarationInternalNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSInterfaceDeclarationInternalNameConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_TSInterfaceDeclarationSetInternalName(KNativePointer context, KNativePointer instance, KString& internalName)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _internalName_ = MakeStringObject(internalName);
    GetImpl()->TSInterfaceDeclarationSetInternalName(_context_, _instance_, _internalName_.data());
}
KOALA_INTEROP_V3(TSInterfaceDeclarationSetInternalName, KNativePointer, KNativePointer, KString);

static KBoolean impl_TSInterfaceDeclarationIsStaticConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSInterfaceDeclarationIsStaticConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSInterfaceDeclarationIsStaticConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TSInterfaceDeclarationIsFromExternalConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSInterfaceDeclarationIsFromExternalConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSInterfaceDeclarationIsFromExternalConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_TSInterfaceDeclarationTypeParamsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSInterfaceDeclarationTypeParamsConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSInterfaceDeclarationTypeParamsConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSInterfaceDeclarationTypeParams(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSInterfaceDeclarationTypeParams(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSInterfaceDeclarationTypeParams, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSInterfaceDeclarationGetAnonClass(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSInterfaceDeclarationGetAnonClass(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSInterfaceDeclarationGetAnonClass, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSInterfaceDeclarationGetAnonClassConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSInterfaceDeclarationGetAnonClassConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSInterfaceDeclarationGetAnonClassConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_TSInterfaceDeclarationSetAnonClass(KNativePointer context, KNativePointer instance, KNativePointer anonClass)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _anonClass_ = reinterpret_cast<es2panda_AstNode *>(anonClass);
    GetImpl()->TSInterfaceDeclarationSetAnonClass(_context_, _instance_, _anonClass_);
}
KOALA_INTEROP_V3(TSInterfaceDeclarationSetAnonClass, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSInterfaceDeclarationTsTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSInterfaceDeclarationTsTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSInterfaceDeclarationTsTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSInterfaceDeclarationTsType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSInterfaceDeclarationTsType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSInterfaceDeclarationTsType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSInterfaceDeclarationSetTsType(KNativePointer context, KNativePointer instance, KNativePointer tsType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _tsType_ = reinterpret_cast<es2panda_Type *>(tsType);
    auto&& _result_ = GetImpl()->TSInterfaceDeclarationSetTsType(_context_, _instance_, _tsType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(TSInterfaceDeclarationSetTsType, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateClassStaticBlock(KNativePointer context, KNativePointer value)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _value_ = reinterpret_cast<es2panda_AstNode *>(value);
    auto&& _result_ = GetImpl()->CreateClassStaticBlock(_context_, _value_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateClassStaticBlock, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateClassStaticBlock(KNativePointer context, KNativePointer origin, KNativePointer value)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _value_ = reinterpret_cast<es2panda_AstNode *>(value);
    auto&& _result_ = GetImpl()->UpdateClassStaticBlock(_context_, _origin_, _value_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateClassStaticBlock, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassStaticBlockFunction(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassStaticBlockFunction(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassStaticBlockFunction, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassStaticBlockFunctionConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassStaticBlockFunctionConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassStaticBlockFunctionConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassStaticBlockNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassStaticBlockNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassStaticBlockNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateMethodDefinition(KNativePointer context, KInt kind, KNativePointer key, KNativePointer value, KInt modifiers, KBoolean isComputed)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _kind_ = static_cast<Es2pandaMethodDefinitionKind>(kind);
    auto&& _key_ = reinterpret_cast<es2panda_AstNode *>(key);
    auto&& _value_ = reinterpret_cast<es2panda_AstNode *>(value);
    auto&& _modifiers_ = static_cast<Es2pandaModifierFlags>(modifiers);
    auto&& _isComputed_ = isComputed;
    auto&& _result_ = GetImpl()->CreateMethodDefinition(_context_, _kind_, _key_, _value_, _modifiers_, _isComputed_);
    return MakeResult(_result_);
}
KOALA_INTEROP_6(CreateMethodDefinition, KNativePointer, KNativePointer, KInt, KNativePointer, KNativePointer, KInt, KBoolean);

static KNativePointer impl_UpdateMethodDefinition(KNativePointer context, KNativePointer origin, KInt kind, KNativePointer key, KNativePointer value, KInt modifiers, KBoolean isComputed)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _kind_ = static_cast<Es2pandaMethodDefinitionKind>(kind);
    auto&& _key_ = reinterpret_cast<es2panda_AstNode *>(key);
    auto&& _value_ = reinterpret_cast<es2panda_AstNode *>(value);
    auto&& _modifiers_ = static_cast<Es2pandaModifierFlags>(modifiers);
    auto&& _isComputed_ = isComputed;
    auto&& _result_ = GetImpl()->UpdateMethodDefinition(_context_, _origin_, _kind_, _key_, _value_, _modifiers_, _isComputed_);
    return MakeResult(_result_);
}
KOALA_INTEROP_7(UpdateMethodDefinition, KNativePointer, KNativePointer, KNativePointer, KInt, KNativePointer, KNativePointer, KInt, KBoolean);

static KInt impl_MethodDefinitionKindConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->MethodDefinitionKindConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(MethodDefinitionKindConst, KInt, KNativePointer, KNativePointer);

static KBoolean impl_MethodDefinitionIsConstructorConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->MethodDefinitionIsConstructorConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(MethodDefinitionIsConstructorConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_MethodDefinitionIsExtensionMethodConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->MethodDefinitionIsExtensionMethodConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(MethodDefinitionIsExtensionMethodConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_MethodDefinitionBaseOverloadMethodConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->MethodDefinitionBaseOverloadMethodConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(MethodDefinitionBaseOverloadMethodConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_MethodDefinitionBaseOverloadMethod(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->MethodDefinitionBaseOverloadMethod(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(MethodDefinitionBaseOverloadMethod, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_MethodDefinitionAsyncPairMethodConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->MethodDefinitionAsyncPairMethodConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(MethodDefinitionAsyncPairMethodConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_MethodDefinitionAsyncPairMethod(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->MethodDefinitionAsyncPairMethod(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(MethodDefinitionAsyncPairMethod, KNativePointer, KNativePointer, KNativePointer);

static void impl_MethodDefinitionClearOverloads(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    GetImpl()->MethodDefinitionClearOverloads(_context_, _instance_);
}
KOALA_INTEROP_V2(MethodDefinitionClearOverloads, KNativePointer, KNativePointer);

static void impl_MethodDefinitionAddOverload(KNativePointer context, KNativePointer instance, KNativePointer overload)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _overload_ = reinterpret_cast<es2panda_AstNode *>(overload);
    GetImpl()->MethodDefinitionAddOverload(_context_, _instance_, _overload_);
}
KOALA_INTEROP_V3(MethodDefinitionAddOverload, KNativePointer, KNativePointer, KNativePointer);

static void impl_MethodDefinitionSetBaseOverloadMethod(KNativePointer context, KNativePointer instance, KNativePointer baseOverloadMethod)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _baseOverloadMethod_ = reinterpret_cast<es2panda_AstNode *>(baseOverloadMethod);
    GetImpl()->MethodDefinitionSetBaseOverloadMethod(_context_, _instance_, _baseOverloadMethod_);
}
KOALA_INTEROP_V3(MethodDefinitionSetBaseOverloadMethod, KNativePointer, KNativePointer, KNativePointer);

static void impl_MethodDefinitionSetAsyncPairMethod(KNativePointer context, KNativePointer instance, KNativePointer method)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _method_ = reinterpret_cast<es2panda_AstNode *>(method);
    GetImpl()->MethodDefinitionSetAsyncPairMethod(_context_, _instance_, _method_);
}
KOALA_INTEROP_V3(MethodDefinitionSetAsyncPairMethod, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_MethodDefinitionHasOverload(KNativePointer context, KNativePointer instance, KNativePointer overload)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _overload_ = reinterpret_cast<es2panda_AstNode *>(overload);
    auto&& _result_ = GetImpl()->MethodDefinitionHasOverload(_context_, _instance_, _overload_);
    return _result_;
}
KOALA_INTEROP_3(MethodDefinitionHasOverload, KBoolean, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_MethodDefinitionFunction(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->MethodDefinitionFunction(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(MethodDefinitionFunction, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_MethodDefinitionFunctionConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->MethodDefinitionFunctionConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(MethodDefinitionFunctionConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateBigIntLiteral(KNativePointer context, KString& src)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _src_ = MakeStringObject(src);
    auto&& _result_ = GetImpl()->CreateBigIntLiteral(_context_, _src_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateBigIntLiteral, KNativePointer, KNativePointer, KString);

static KNativePointer impl_UpdateBigIntLiteral(KNativePointer context, KNativePointer origin, KString& src)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _src_ = MakeStringObject(src);
    auto&& _result_ = GetImpl()->UpdateBigIntLiteral(_context_, _origin_, _src_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateBigIntLiteral, KNativePointer, KNativePointer, KNativePointer, KString);

static KNativePointer impl_BigIntLiteralStrConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->BigIntLiteralStrConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(BigIntLiteralStrConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateBooleanLiteral(KNativePointer context, KBoolean value)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _value_ = value;
    auto&& _result_ = GetImpl()->CreateBooleanLiteral(_context_, _value_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateBooleanLiteral, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_UpdateBooleanLiteral(KNativePointer context, KNativePointer origin, KBoolean value)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _value_ = value;
    auto&& _result_ = GetImpl()->UpdateBooleanLiteral(_context_, _origin_, _value_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateBooleanLiteral, KNativePointer, KNativePointer, KNativePointer, KBoolean);

static KBoolean impl_BooleanLiteralValueConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->BooleanLiteralValueConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(BooleanLiteralValueConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_CreateCharLiteral(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateCharLiteral(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateCharLiteral, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateCharLiteral(KNativePointer context, KNativePointer origin)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _result_ = GetImpl()->UpdateCharLiteral(_context_, _origin_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateCharLiteral, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateCharLiteral1(KNativePointer context, KInt character)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _character_ = character;
    auto&& _result_ = GetImpl()->CreateCharLiteral1(_context_, _character_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateCharLiteral1, KNativePointer, KNativePointer, KInt);

static KNativePointer impl_UpdateCharLiteral1(KNativePointer context, KNativePointer origin, KInt character)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _character_ = character;
    auto&& _result_ = GetImpl()->UpdateCharLiteral1(_context_, _origin_, _character_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateCharLiteral1, KNativePointer, KNativePointer, KNativePointer, KInt);

static KInt impl_CharLiteralCharConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->CharLiteralCharConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(CharLiteralCharConst, KInt, KNativePointer, KNativePointer);

static KNativePointer impl_CreateNullLiteral(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateNullLiteral(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateNullLiteral, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateNullLiteral(KNativePointer context, KNativePointer origin)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _result_ = GetImpl()->UpdateNullLiteral(_context_, _origin_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateNullLiteral, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_NumberLiteralStrConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->NumberLiteralStrConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(NumberLiteralStrConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_SetNumberLiteralInt(KNativePointer instance, KInt new_value)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _new_value_ = new_value;
    auto&& _result_ = GetImpl()->SetNumberLiteralInt(_instance_, _new_value_);
    return _result_;
}
KOALA_INTEROP_2(SetNumberLiteralInt, KBoolean, KNativePointer, KInt);

static KBoolean impl_SetNumberLiteralLong(KNativePointer instance, KLong new_value)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _new_value_ = new_value;
    auto&& _result_ = GetImpl()->SetNumberLiteralLong(_instance_, _new_value_);
    return _result_;
}
KOALA_INTEROP_2(SetNumberLiteralLong, KBoolean, KNativePointer, KLong);

static KBoolean impl_SetNumberLiteralDouble(KNativePointer instance, KFloat new_value)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _new_value_ = new_value;
    auto&& _result_ = GetImpl()->SetNumberLiteralDouble(_instance_, _new_value_);
    return _result_;
}
KOALA_INTEROP_2(SetNumberLiteralDouble, KBoolean, KNativePointer, KFloat);

static KBoolean impl_SetNumberLiteralFloat(KNativePointer instance, KFloat new_value)
{
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _new_value_ = new_value;
    auto&& _result_ = GetImpl()->SetNumberLiteralFloat(_instance_, _new_value_);
    return _result_;
}
KOALA_INTEROP_2(SetNumberLiteralFloat, KBoolean, KNativePointer, KFloat);

static KNativePointer impl_CreateNumberLiteral(KNativePointer context, KInt value)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _value_ = value;
    auto&& _result_ = GetImpl()->CreateNumberLiteral(_context_, _value_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateNumberLiteral, KNativePointer, KNativePointer, KInt);

static KNativePointer impl_CreateNumberLiteral1(KNativePointer context, KLong value)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _value_ = value;
    auto&& _result_ = GetImpl()->CreateNumberLiteral1(_context_, _value_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateNumberLiteral1, KNativePointer, KNativePointer, KLong);

static KNativePointer impl_CreateNumberLiteral2(KNativePointer context, KFloat value)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _value_ = value;
    auto&& _result_ = GetImpl()->CreateNumberLiteral2(_context_, _value_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateNumberLiteral2, KNativePointer, KNativePointer, KFloat);

static KNativePointer impl_CreateNumberLiteral3(KNativePointer context, KFloat value)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _value_ = value;
    auto&& _result_ = GetImpl()->CreateNumberLiteral3(_context_, _value_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateNumberLiteral3, KNativePointer, KNativePointer, KFloat);

static KNativePointer impl_UpdateNumberLiteral(KNativePointer context, KNativePointer original, KInt value)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _original_ = reinterpret_cast<es2panda_AstNode *>(original);
    auto&& _value_ = value;
    auto&& _result_ = GetImpl()->UpdateNumberLiteral(_context_, _original_, _value_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateNumberLiteral, KNativePointer, KNativePointer, KNativePointer, KInt);

static KNativePointer impl_UpdateNumberLiteral1(KNativePointer context, KNativePointer original, KLong value)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _original_ = reinterpret_cast<es2panda_AstNode *>(original);
    auto&& _value_ = value;
    auto&& _result_ = GetImpl()->UpdateNumberLiteral1(_context_, _original_, _value_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateNumberLiteral1, KNativePointer, KNativePointer, KNativePointer, KLong);

static KNativePointer impl_UpdateNumberLiteral2(KNativePointer context, KNativePointer original, KFloat value)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _original_ = reinterpret_cast<es2panda_AstNode *>(original);
    auto&& _value_ = value;
    auto&& _result_ = GetImpl()->UpdateNumberLiteral2(_context_, _original_, _value_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateNumberLiteral2, KNativePointer, KNativePointer, KNativePointer, KFloat);

static KNativePointer impl_UpdateNumberLiteral3(KNativePointer context, KNativePointer original, KFloat value)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _original_ = reinterpret_cast<es2panda_AstNode *>(original);
    auto&& _value_ = value;
    auto&& _result_ = GetImpl()->UpdateNumberLiteral3(_context_, _original_, _value_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateNumberLiteral3, KNativePointer, KNativePointer, KNativePointer, KFloat);

static KNativePointer impl_CreateRegExpLiteral(KNativePointer context, KString& pattern, KInt flags, KString& flagsStr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _pattern_ = MakeStringObject(pattern);
    auto&& _flags_ = static_cast<Es2pandaRegExpFlags>(flags);
    auto&& _flagsStr_ = MakeStringObject(flagsStr);
    auto&& _result_ = GetImpl()->CreateRegExpLiteral(_context_, _pattern_.data(), _flags_, _flagsStr_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_4(CreateRegExpLiteral, KNativePointer, KNativePointer, KString, KInt, KString);

static KNativePointer impl_UpdateRegExpLiteral(KNativePointer context, KNativePointer origin, KString& pattern, KInt flags, KString& flagsStr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _pattern_ = MakeStringObject(pattern);
    auto&& _flags_ = static_cast<Es2pandaRegExpFlags>(flags);
    auto&& _flagsStr_ = MakeStringObject(flagsStr);
    auto&& _result_ = GetImpl()->UpdateRegExpLiteral(_context_, _origin_, _pattern_.data(), _flags_, _flagsStr_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_5(UpdateRegExpLiteral, KNativePointer, KNativePointer, KNativePointer, KString, KInt, KString);

static KNativePointer impl_RegExpLiteralPatternConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->RegExpLiteralPatternConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(RegExpLiteralPatternConst, KNativePointer, KNativePointer, KNativePointer);

static KInt impl_RegExpLiteralFlagsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->RegExpLiteralFlagsConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(RegExpLiteralFlagsConst, KInt, KNativePointer, KNativePointer);

static KNativePointer impl_CreateStringLiteral(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateStringLiteral(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateStringLiteral, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateStringLiteral(KNativePointer context, KNativePointer origin)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _result_ = GetImpl()->UpdateStringLiteral(_context_, _origin_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateStringLiteral, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateStringLiteral1(KNativePointer context, KString& str)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _str_ = MakeStringObject(str);
    auto&& _result_ = GetImpl()->CreateStringLiteral1(_context_, _str_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateStringLiteral1, KNativePointer, KNativePointer, KString);

static KNativePointer impl_UpdateStringLiteral1(KNativePointer context, KNativePointer origin, KString& str)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _str_ = MakeStringObject(str);
    auto&& _result_ = GetImpl()->UpdateStringLiteral1(_context_, _origin_, _str_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateStringLiteral1, KNativePointer, KNativePointer, KNativePointer, KString);

static KNativePointer impl_StringLiteralStrConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->StringLiteralStrConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(StringLiteralStrConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateUndefinedLiteral(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateUndefinedLiteral(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateUndefinedLiteral, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateUndefinedLiteral(KNativePointer context, KNativePointer origin)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _result_ = GetImpl()->UpdateUndefinedLiteral(_context_, _origin_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateUndefinedLiteral, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CallExpressionCalleeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->CallExpressionCalleeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CallExpressionCalleeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CallExpressionCallee(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->CallExpressionCallee(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CallExpressionCallee, KNativePointer, KNativePointer, KNativePointer);

static void impl_CallExpressionSetCallee(KNativePointer context, KNativePointer instance, KNativePointer callee)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _callee_ = reinterpret_cast<es2panda_AstNode *>(callee);
    GetImpl()->CallExpressionSetCallee(_context_, _instance_, _callee_);
}
KOALA_INTEROP_V3(CallExpressionSetCallee, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CallExpressionTypeParamsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->CallExpressionTypeParamsConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CallExpressionTypeParamsConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CallExpressionTypeParams(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->CallExpressionTypeParams(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CallExpressionTypeParams, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_CallExpressionHasTrailingCommaConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->CallExpressionHasTrailingCommaConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(CallExpressionHasTrailingCommaConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_CallExpressionSignature(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->CallExpressionSignature(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CallExpressionSignature, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CallExpressionSignatureConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->CallExpressionSignatureConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CallExpressionSignatureConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_CallExpressionSetSignature(KNativePointer context, KNativePointer instance, KNativePointer signature)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _signature_ = reinterpret_cast<es2panda_Signature *>(signature);
    GetImpl()->CallExpressionSetSignature(_context_, _instance_, _signature_);
}
KOALA_INTEROP_V3(CallExpressionSetSignature, KNativePointer, KNativePointer, KNativePointer);

static void impl_CallExpressionSetTypeParams(KNativePointer context, KNativePointer instance, KNativePointer typeParams)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _typeParams_ = reinterpret_cast<es2panda_AstNode *>(typeParams);
    GetImpl()->CallExpressionSetTypeParams(_context_, _instance_, _typeParams_);
}
KOALA_INTEROP_V3(CallExpressionSetTypeParams, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CallExpressionUncheckedTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->CallExpressionUncheckedTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CallExpressionUncheckedTypeConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_CallExpressionSetUncheckedType(KNativePointer context, KNativePointer instance, KNativePointer type)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _type_ = reinterpret_cast<es2panda_Type *>(type);
    GetImpl()->CallExpressionSetUncheckedType(_context_, _instance_, _type_);
}
KOALA_INTEROP_V3(CallExpressionSetUncheckedType, KNativePointer, KNativePointer, KNativePointer);

static void impl_CallExpressionSetTrailingBlock(KNativePointer context, KNativePointer instance, KNativePointer block)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _block_ = reinterpret_cast<es2panda_AstNode *>(block);
    GetImpl()->CallExpressionSetTrailingBlock(_context_, _instance_, _block_);
}
KOALA_INTEROP_V3(CallExpressionSetTrailingBlock, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_CallExpressionIsExtensionAccessorCall(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->CallExpressionIsExtensionAccessorCall(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(CallExpressionIsExtensionAccessorCall, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_CallExpressionTrailingBlockConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->CallExpressionTrailingBlockConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CallExpressionTrailingBlockConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_CallExpressionSetIsTrailingBlockInNewLine(KNativePointer context, KNativePointer instance, KBoolean isNewLine)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _isNewLine_ = isNewLine;
    GetImpl()->CallExpressionSetIsTrailingBlockInNewLine(_context_, _instance_, _isNewLine_);
}
KOALA_INTEROP_V3(CallExpressionSetIsTrailingBlockInNewLine, KNativePointer, KNativePointer, KBoolean);

static KBoolean impl_CallExpressionIsTrailingBlockInNewLineConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->CallExpressionIsTrailingBlockInNewLineConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(CallExpressionIsTrailingBlockInNewLineConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_CreateMemberExpression(KNativePointer context, KNativePointer object, KNativePointer property, KInt kind, KBoolean computed, KBoolean optional)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _object_ = reinterpret_cast<es2panda_AstNode *>(object);
    auto&& _property_ = reinterpret_cast<es2panda_AstNode *>(property);
    auto&& _kind_ = static_cast<Es2pandaMemberExpressionKind>(kind);
    auto&& _computed_ = computed;
    auto&& _optional_ = optional;
    auto&& _result_ = GetImpl()->CreateMemberExpression(_context_, _object_, _property_, _kind_, _computed_, _optional_);
    return MakeResult(_result_);
}
KOALA_INTEROP_6(CreateMemberExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KInt, KBoolean, KBoolean);

static KNativePointer impl_UpdateMemberExpression(KNativePointer context, KNativePointer origin, KNativePointer object, KNativePointer property, KInt kind, KBoolean computed, KBoolean optional)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _object_ = reinterpret_cast<es2panda_AstNode *>(object);
    auto&& _property_ = reinterpret_cast<es2panda_AstNode *>(property);
    auto&& _kind_ = static_cast<Es2pandaMemberExpressionKind>(kind);
    auto&& _computed_ = computed;
    auto&& _optional_ = optional;
    auto&& _result_ = GetImpl()->UpdateMemberExpression(_context_, _origin_, _object_, _property_, _kind_, _computed_, _optional_);
    return MakeResult(_result_);
}
KOALA_INTEROP_7(UpdateMemberExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KInt, KBoolean, KBoolean);

static KNativePointer impl_MemberExpressionObject(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->MemberExpressionObject(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(MemberExpressionObject, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_MemberExpressionObjectConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->MemberExpressionObjectConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(MemberExpressionObjectConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_MemberExpressionSetObject(KNativePointer context, KNativePointer instance, KNativePointer object)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _object_ = reinterpret_cast<es2panda_AstNode *>(object);
    GetImpl()->MemberExpressionSetObject(_context_, _instance_, _object_);
}
KOALA_INTEROP_V3(MemberExpressionSetObject, KNativePointer, KNativePointer, KNativePointer);

static void impl_MemberExpressionSetProperty(KNativePointer context, KNativePointer instance, KNativePointer prop)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _prop_ = reinterpret_cast<es2panda_AstNode *>(prop);
    GetImpl()->MemberExpressionSetProperty(_context_, _instance_, _prop_);
}
KOALA_INTEROP_V3(MemberExpressionSetProperty, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_MemberExpressionProperty(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->MemberExpressionProperty(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(MemberExpressionProperty, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_MemberExpressionPropertyConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->MemberExpressionPropertyConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(MemberExpressionPropertyConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_MemberExpressionPropVar(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->MemberExpressionPropVar(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(MemberExpressionPropVar, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_MemberExpressionPropVarConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->MemberExpressionPropVarConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(MemberExpressionPropVarConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_MemberExpressionIsComputedConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->MemberExpressionIsComputedConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(MemberExpressionIsComputedConst, KBoolean, KNativePointer, KNativePointer);

static KInt impl_MemberExpressionKindConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->MemberExpressionKindConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(MemberExpressionKindConst, KInt, KNativePointer, KNativePointer);

static void impl_MemberExpressionAddMemberKind(KNativePointer context, KNativePointer instance, KInt kind)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _kind_ = static_cast<Es2pandaMemberExpressionKind>(kind);
    GetImpl()->MemberExpressionAddMemberKind(_context_, _instance_, _kind_);
}
KOALA_INTEROP_V3(MemberExpressionAddMemberKind, KNativePointer, KNativePointer, KInt);

static KBoolean impl_MemberExpressionHasMemberKindConst(KNativePointer context, KNativePointer instance, KInt kind)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _kind_ = static_cast<Es2pandaMemberExpressionKind>(kind);
    auto&& _result_ = GetImpl()->MemberExpressionHasMemberKindConst(_context_, _instance_, _kind_);
    return _result_;
}
KOALA_INTEROP_3(MemberExpressionHasMemberKindConst, KBoolean, KNativePointer, KNativePointer, KInt);

static void impl_MemberExpressionRemoveMemberKind(KNativePointer context, KNativePointer instance, KInt kind)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _kind_ = static_cast<Es2pandaMemberExpressionKind>(kind);
    GetImpl()->MemberExpressionRemoveMemberKind(_context_, _instance_, _kind_);
}
KOALA_INTEROP_V3(MemberExpressionRemoveMemberKind, KNativePointer, KNativePointer, KInt);

static KNativePointer impl_MemberExpressionObjTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->MemberExpressionObjTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(MemberExpressionObjTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_MemberExpressionExtensionAccessorReturnTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->MemberExpressionExtensionAccessorReturnTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(MemberExpressionExtensionAccessorReturnTypeConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_MemberExpressionSetExtensionAccessorReturnType(KNativePointer context, KNativePointer instance, KNativePointer eaccReturnType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _eaccReturnType_ = reinterpret_cast<es2panda_Type *>(eaccReturnType);
    GetImpl()->MemberExpressionSetExtensionAccessorReturnType(_context_, _instance_, _eaccReturnType_);
}
KOALA_INTEROP_V3(MemberExpressionSetExtensionAccessorReturnType, KNativePointer, KNativePointer, KNativePointer);

static void impl_MemberExpressionSetPropVar(KNativePointer context, KNativePointer instance, KNativePointer propVar)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _propVar_ = reinterpret_cast<es2panda_Variable *>(propVar);
    GetImpl()->MemberExpressionSetPropVar(_context_, _instance_, _propVar_);
}
KOALA_INTEROP_V3(MemberExpressionSetPropVar, KNativePointer, KNativePointer, KNativePointer);

static void impl_MemberExpressionSetObjectType(KNativePointer context, KNativePointer instance, KNativePointer objType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _objType_ = reinterpret_cast<es2panda_Type *>(objType);
    GetImpl()->MemberExpressionSetObjectType(_context_, _instance_, _objType_);
}
KOALA_INTEROP_V3(MemberExpressionSetObjectType, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_MemberExpressionIsIgnoreBoxConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->MemberExpressionIsIgnoreBoxConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(MemberExpressionIsIgnoreBoxConst, KBoolean, KNativePointer, KNativePointer);

static void impl_MemberExpressionSetIgnoreBox(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    GetImpl()->MemberExpressionSetIgnoreBox(_context_, _instance_);
}
KOALA_INTEROP_V2(MemberExpressionSetIgnoreBox, KNativePointer, KNativePointer);

static KNativePointer impl_MemberExpressionUncheckedTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->MemberExpressionUncheckedTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(MemberExpressionUncheckedTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_MemberExpressionIsPrivateReferenceConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->MemberExpressionIsPrivateReferenceConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(MemberExpressionIsPrivateReferenceConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_MemberExpressionGetExtensionAccessorReturnType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->MemberExpressionGetExtensionAccessorReturnType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(MemberExpressionGetExtensionAccessorReturnType, KNativePointer, KNativePointer, KNativePointer);

static void impl_ETSFunctionTypeIrSetScope(KNativePointer context, KNativePointer instance, KNativePointer scope)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _scope_ = reinterpret_cast<es2panda_Scope *>(scope);
    GetImpl()->ETSFunctionTypeIrSetScope(_context_, _instance_, _scope_);
}
KOALA_INTEROP_V3(ETSFunctionTypeIrSetScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSFunctionTypeIrTypeParamsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSFunctionTypeIrTypeParamsConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSFunctionTypeIrTypeParamsConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSFunctionTypeIrTypeParams(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSFunctionTypeIrTypeParams(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSFunctionTypeIrTypeParams, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSFunctionTypeIrReturnTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSFunctionTypeIrReturnTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSFunctionTypeIrReturnTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSFunctionTypeIrReturnType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSFunctionTypeIrReturnType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSFunctionTypeIrReturnType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSFunctionTypeIrFunctionalInterface(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSFunctionTypeIrFunctionalInterface(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSFunctionTypeIrFunctionalInterface, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSFunctionTypeIrFunctionalInterfaceConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSFunctionTypeIrFunctionalInterfaceConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSFunctionTypeIrFunctionalInterfaceConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_ETSFunctionTypeIrSetFunctionalInterface(KNativePointer context, KNativePointer instance, KNativePointer functionalInterface)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _functionalInterface_ = reinterpret_cast<es2panda_AstNode *>(functionalInterface);
    GetImpl()->ETSFunctionTypeIrSetFunctionalInterface(_context_, _instance_, _functionalInterface_);
}
KOALA_INTEROP_V3(ETSFunctionTypeIrSetFunctionalInterface, KNativePointer, KNativePointer, KNativePointer);

static KInt impl_ETSFunctionTypeIrFlags(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSFunctionTypeIrFlags(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ETSFunctionTypeIrFlags, KInt, KNativePointer, KNativePointer);

static KBoolean impl_ETSFunctionTypeIrIsThrowingConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSFunctionTypeIrIsThrowingConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ETSFunctionTypeIrIsThrowingConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ETSFunctionTypeIrIsRethrowingConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSFunctionTypeIrIsRethrowingConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ETSFunctionTypeIrIsRethrowingConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ETSFunctionTypeIrIsExtensionFunctionConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSFunctionTypeIrIsExtensionFunctionConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ETSFunctionTypeIrIsExtensionFunctionConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_CreateETSPrimitiveType(KNativePointer context, KInt type)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _type_ = static_cast<Es2pandaPrimitiveType>(type);
    auto&& _result_ = GetImpl()->CreateETSPrimitiveType(_context_, _type_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateETSPrimitiveType, KNativePointer, KNativePointer, KInt);

static KNativePointer impl_UpdateETSPrimitiveType(KNativePointer context, KNativePointer origin, KInt type)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _type_ = static_cast<Es2pandaPrimitiveType>(type);
    auto&& _result_ = GetImpl()->UpdateETSPrimitiveType(_context_, _origin_, _type_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateETSPrimitiveType, KNativePointer, KNativePointer, KNativePointer, KInt);

static KInt impl_ETSPrimitiveTypeGetPrimitiveTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSPrimitiveTypeGetPrimitiveTypeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ETSPrimitiveTypeGetPrimitiveTypeConst, KInt, KNativePointer, KNativePointer);

static KNativePointer impl_CreateETSTuple(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateETSTuple(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateETSTuple, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateETSTuple(KNativePointer context, KNativePointer origin)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _result_ = GetImpl()->UpdateETSTuple(_context_, _origin_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateETSTuple, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ETSTupleHasSpreadTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSTupleHasSpreadTypeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ETSTupleHasSpreadTypeConst, KBoolean, KNativePointer, KNativePointer);

static void impl_ETSTupleSetSpreadType(KNativePointer context, KNativePointer instance, KNativePointer newSpreadType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _newSpreadType_ = reinterpret_cast<es2panda_AstNode *>(newSpreadType);
    GetImpl()->ETSTupleSetSpreadType(_context_, _instance_, _newSpreadType_);
}
KOALA_INTEROP_V3(ETSTupleSetSpreadType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateETSTypeReference(KNativePointer context, KNativePointer part)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _part_ = reinterpret_cast<es2panda_AstNode *>(part);
    auto&& _result_ = GetImpl()->CreateETSTypeReference(_context_, _part_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateETSTypeReference, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateETSTypeReference(KNativePointer context, KNativePointer origin, KNativePointer part)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _part_ = reinterpret_cast<es2panda_AstNode *>(part);
    auto&& _result_ = GetImpl()->UpdateETSTypeReference(_context_, _origin_, _part_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateETSTypeReference, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSTypeReferencePart(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSTypeReferencePart(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSTypeReferencePart, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSTypeReferencePartConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSTypeReferencePartConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSTypeReferencePartConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSTypeReferenceBaseNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSTypeReferenceBaseNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSTypeReferenceBaseNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateETSTypeReferencePart(KNativePointer context, KNativePointer name, KNativePointer typeParams, KNativePointer prev)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = reinterpret_cast<es2panda_AstNode *>(name);
    auto&& _typeParams_ = reinterpret_cast<es2panda_AstNode *>(typeParams);
    auto&& _prev_ = reinterpret_cast<es2panda_AstNode *>(prev);
    auto&& _result_ = GetImpl()->CreateETSTypeReferencePart(_context_, _name_, _typeParams_, _prev_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(CreateETSTypeReferencePart, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateETSTypeReferencePart(KNativePointer context, KNativePointer origin, KNativePointer name, KNativePointer typeParams, KNativePointer prev)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _name_ = reinterpret_cast<es2panda_AstNode *>(name);
    auto&& _typeParams_ = reinterpret_cast<es2panda_AstNode *>(typeParams);
    auto&& _prev_ = reinterpret_cast<es2panda_AstNode *>(prev);
    auto&& _result_ = GetImpl()->UpdateETSTypeReferencePart(_context_, _origin_, _name_, _typeParams_, _prev_);
    return MakeResult(_result_);
}
KOALA_INTEROP_5(UpdateETSTypeReferencePart, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateETSTypeReferencePart1(KNativePointer context, KNativePointer name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = reinterpret_cast<es2panda_AstNode *>(name);
    auto&& _result_ = GetImpl()->CreateETSTypeReferencePart1(_context_, _name_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateETSTypeReferencePart1, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateETSTypeReferencePart1(KNativePointer context, KNativePointer origin, KNativePointer name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _name_ = reinterpret_cast<es2panda_AstNode *>(name);
    auto&& _result_ = GetImpl()->UpdateETSTypeReferencePart1(_context_, _origin_, _name_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateETSTypeReferencePart1, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSTypeReferencePartPrevious(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSTypeReferencePartPrevious(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSTypeReferencePartPrevious, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSTypeReferencePartPreviousConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSTypeReferencePartPreviousConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSTypeReferencePartPreviousConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSTypeReferencePartName(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSTypeReferencePartName(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSTypeReferencePartName, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSTypeReferencePartTypeParams(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSTypeReferencePartTypeParams(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSTypeReferencePartTypeParams, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSTypeReferencePartNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSTypeReferencePartNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSTypeReferencePartNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateETSWildcardType(KNativePointer context, KNativePointer typeReference, KInt flags)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _typeReference_ = reinterpret_cast<es2panda_AstNode *>(typeReference);
    auto&& _flags_ = static_cast<Es2pandaModifierFlags>(flags);
    auto&& _result_ = GetImpl()->CreateETSWildcardType(_context_, _typeReference_, _flags_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateETSWildcardType, KNativePointer, KNativePointer, KNativePointer, KInt);

static KNativePointer impl_UpdateETSWildcardType(KNativePointer context, KNativePointer origin, KNativePointer typeReference, KInt flags)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _typeReference_ = reinterpret_cast<es2panda_AstNode *>(typeReference);
    auto&& _flags_ = static_cast<Es2pandaModifierFlags>(flags);
    auto&& _result_ = GetImpl()->UpdateETSWildcardType(_context_, _origin_, _typeReference_, _flags_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdateETSWildcardType, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KInt);

static KNativePointer impl_ETSWildcardTypeTypeReference(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSWildcardTypeTypeReference(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSWildcardTypeTypeReference, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSWildcardTypeTypeReferenceConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ETSWildcardTypeTypeReferenceConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSWildcardTypeTypeReferenceConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateNamedType(KNativePointer context, KNativePointer name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = reinterpret_cast<es2panda_AstNode *>(name);
    auto&& _result_ = GetImpl()->CreateNamedType(_context_, _name_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateNamedType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateNamedType(KNativePointer context, KNativePointer origin, KNativePointer name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _name_ = reinterpret_cast<es2panda_AstNode *>(name);
    auto&& _result_ = GetImpl()->UpdateNamedType(_context_, _origin_, _name_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateNamedType, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_NamedTypeNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->NamedTypeNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(NamedTypeNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_NamedTypeTypeParamsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->NamedTypeTypeParamsConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(NamedTypeTypeParamsConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_NamedTypeIsNullableConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->NamedTypeIsNullableConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(NamedTypeIsNullableConst, KBoolean, KNativePointer, KNativePointer);

static void impl_NamedTypeSetNullable(KNativePointer context, KNativePointer instance, KBoolean nullable)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _nullable_ = nullable;
    GetImpl()->NamedTypeSetNullable(_context_, _instance_, _nullable_);
}
KOALA_INTEROP_V3(NamedTypeSetNullable, KNativePointer, KNativePointer, KBoolean);

static void impl_NamedTypeSetNext(KNativePointer context, KNativePointer instance, KNativePointer next)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _next_ = reinterpret_cast<es2panda_AstNode *>(next);
    GetImpl()->NamedTypeSetNext(_context_, _instance_, _next_);
}
KOALA_INTEROP_V3(NamedTypeSetNext, KNativePointer, KNativePointer, KNativePointer);

static void impl_NamedTypeSetTypeParams(KNativePointer context, KNativePointer instance, KNativePointer typeParams)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _typeParams_ = reinterpret_cast<es2panda_AstNode *>(typeParams);
    GetImpl()->NamedTypeSetTypeParams(_context_, _instance_, _typeParams_);
}
KOALA_INTEROP_V3(NamedTypeSetTypeParams, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateOpaqueTypeNode(KNativePointer context, KNativePointer type)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _type_ = reinterpret_cast<es2panda_Type *>(type);
    auto&& _result_ = GetImpl()->CreateOpaqueTypeNode(_context_, _type_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateOpaqueTypeNode, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateOpaqueTypeNode(KNativePointer context, KNativePointer origin, KNativePointer type)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _type_ = reinterpret_cast<es2panda_Type *>(type);
    auto&& _result_ = GetImpl()->UpdateOpaqueTypeNode(_context_, _origin_, _type_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateOpaqueTypeNode, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateOpaqueTypeNode1(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateOpaqueTypeNode1(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateOpaqueTypeNode1, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateOpaqueTypeNode1(KNativePointer context, KNativePointer origin)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _result_ = GetImpl()->UpdateOpaqueTypeNode1(_context_, _origin_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateOpaqueTypeNode1, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSAnyKeyword(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateTSAnyKeyword(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateTSAnyKeyword, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSAnyKeyword(KNativePointer context, KNativePointer origin)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _result_ = GetImpl()->UpdateTSAnyKeyword(_context_, _origin_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateTSAnyKeyword, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSArrayType(KNativePointer context, KNativePointer elementType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _elementType_ = reinterpret_cast<es2panda_AstNode *>(elementType);
    auto&& _result_ = GetImpl()->CreateTSArrayType(_context_, _elementType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateTSArrayType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSArrayType(KNativePointer context, KNativePointer origin, KNativePointer elementType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _elementType_ = reinterpret_cast<es2panda_AstNode *>(elementType);
    auto&& _result_ = GetImpl()->UpdateTSArrayType(_context_, _origin_, _elementType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateTSArrayType, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSArrayTypeElementTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSArrayTypeElementTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSArrayTypeElementTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSBigintKeyword(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateTSBigintKeyword(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateTSBigintKeyword, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSBigintKeyword(KNativePointer context, KNativePointer origin)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _result_ = GetImpl()->UpdateTSBigintKeyword(_context_, _origin_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateTSBigintKeyword, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSBooleanKeyword(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateTSBooleanKeyword(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateTSBooleanKeyword, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSBooleanKeyword(KNativePointer context, KNativePointer origin)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _result_ = GetImpl()->UpdateTSBooleanKeyword(_context_, _origin_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateTSBooleanKeyword, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSConditionalType(KNativePointer context, KNativePointer checkType, KNativePointer extendsType, KNativePointer trueType, KNativePointer falseType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _checkType_ = reinterpret_cast<es2panda_AstNode *>(checkType);
    auto&& _extendsType_ = reinterpret_cast<es2panda_AstNode *>(extendsType);
    auto&& _trueType_ = reinterpret_cast<es2panda_AstNode *>(trueType);
    auto&& _falseType_ = reinterpret_cast<es2panda_AstNode *>(falseType);
    auto&& _result_ = GetImpl()->CreateTSConditionalType(_context_, _checkType_, _extendsType_, _trueType_, _falseType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_5(CreateTSConditionalType, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSConditionalType(KNativePointer context, KNativePointer origin, KNativePointer checkType, KNativePointer extendsType, KNativePointer trueType, KNativePointer falseType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _checkType_ = reinterpret_cast<es2panda_AstNode *>(checkType);
    auto&& _extendsType_ = reinterpret_cast<es2panda_AstNode *>(extendsType);
    auto&& _trueType_ = reinterpret_cast<es2panda_AstNode *>(trueType);
    auto&& _falseType_ = reinterpret_cast<es2panda_AstNode *>(falseType);
    auto&& _result_ = GetImpl()->UpdateTSConditionalType(_context_, _origin_, _checkType_, _extendsType_, _trueType_, _falseType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_6(UpdateTSConditionalType, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSConditionalTypeCheckTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSConditionalTypeCheckTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSConditionalTypeCheckTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSConditionalTypeExtendsTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSConditionalTypeExtendsTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSConditionalTypeExtendsTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSConditionalTypeTrueTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSConditionalTypeTrueTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSConditionalTypeTrueTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSConditionalTypeFalseTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSConditionalTypeFalseTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSConditionalTypeFalseTypeConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_TSConstructorTypeSetScope(KNativePointer context, KNativePointer instance, KNativePointer scope)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _scope_ = reinterpret_cast<es2panda_Scope *>(scope);
    GetImpl()->TSConstructorTypeSetScope(_context_, _instance_, _scope_);
}
KOALA_INTEROP_V3(TSConstructorTypeSetScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSConstructorTypeTypeParamsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSConstructorTypeTypeParamsConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSConstructorTypeTypeParamsConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSConstructorTypeTypeParams(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSConstructorTypeTypeParams(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSConstructorTypeTypeParams, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSConstructorTypeReturnTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSConstructorTypeReturnTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSConstructorTypeReturnTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSConstructorTypeReturnType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSConstructorTypeReturnType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSConstructorTypeReturnType, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TSConstructorTypeAbstractConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSConstructorTypeAbstractConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSConstructorTypeAbstractConst, KBoolean, KNativePointer, KNativePointer);

static void impl_TSFunctionTypeSetScope(KNativePointer context, KNativePointer instance, KNativePointer scope)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _scope_ = reinterpret_cast<es2panda_Scope *>(scope);
    GetImpl()->TSFunctionTypeSetScope(_context_, _instance_, _scope_);
}
KOALA_INTEROP_V3(TSFunctionTypeSetScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSFunctionTypeTypeParamsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSFunctionTypeTypeParamsConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSFunctionTypeTypeParamsConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSFunctionTypeTypeParams(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSFunctionTypeTypeParams(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSFunctionTypeTypeParams, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSFunctionTypeReturnTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSFunctionTypeReturnTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSFunctionTypeReturnTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSFunctionTypeReturnType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSFunctionTypeReturnType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSFunctionTypeReturnType, KNativePointer, KNativePointer, KNativePointer);

static void impl_TSFunctionTypeSetNullable(KNativePointer context, KNativePointer instance, KBoolean nullable)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _nullable_ = nullable;
    GetImpl()->TSFunctionTypeSetNullable(_context_, _instance_, _nullable_);
}
KOALA_INTEROP_V3(TSFunctionTypeSetNullable, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_CreateTSImportType(KNativePointer context, KNativePointer param, KNativePointer typeParams, KNativePointer qualifier, KBoolean isTypeof)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _param_ = reinterpret_cast<es2panda_AstNode *>(param);
    auto&& _typeParams_ = reinterpret_cast<es2panda_AstNode *>(typeParams);
    auto&& _qualifier_ = reinterpret_cast<es2panda_AstNode *>(qualifier);
    auto&& _isTypeof_ = isTypeof;
    auto&& _result_ = GetImpl()->CreateTSImportType(_context_, _param_, _typeParams_, _qualifier_, _isTypeof_);
    return MakeResult(_result_);
}
KOALA_INTEROP_5(CreateTSImportType, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_UpdateTSImportType(KNativePointer context, KNativePointer origin, KNativePointer param, KNativePointer typeParams, KNativePointer qualifier, KBoolean isTypeof)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _param_ = reinterpret_cast<es2panda_AstNode *>(param);
    auto&& _typeParams_ = reinterpret_cast<es2panda_AstNode *>(typeParams);
    auto&& _qualifier_ = reinterpret_cast<es2panda_AstNode *>(qualifier);
    auto&& _isTypeof_ = isTypeof;
    auto&& _result_ = GetImpl()->UpdateTSImportType(_context_, _origin_, _param_, _typeParams_, _qualifier_, _isTypeof_);
    return MakeResult(_result_);
}
KOALA_INTEROP_6(UpdateTSImportType, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_TSImportTypeParamConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSImportTypeParamConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSImportTypeParamConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSImportTypeTypeParamsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSImportTypeTypeParamsConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSImportTypeTypeParamsConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSImportTypeQualifierConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSImportTypeQualifierConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSImportTypeQualifierConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TSImportTypeIsTypeofConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSImportTypeIsTypeofConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSImportTypeIsTypeofConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSIndexedAccessType(KNativePointer context, KNativePointer objectType, KNativePointer indexType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _objectType_ = reinterpret_cast<es2panda_AstNode *>(objectType);
    auto&& _indexType_ = reinterpret_cast<es2panda_AstNode *>(indexType);
    auto&& _result_ = GetImpl()->CreateTSIndexedAccessType(_context_, _objectType_, _indexType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateTSIndexedAccessType, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSIndexedAccessType(KNativePointer context, KNativePointer origin, KNativePointer objectType, KNativePointer indexType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _objectType_ = reinterpret_cast<es2panda_AstNode *>(objectType);
    auto&& _indexType_ = reinterpret_cast<es2panda_AstNode *>(indexType);
    auto&& _result_ = GetImpl()->UpdateTSIndexedAccessType(_context_, _origin_, _objectType_, _indexType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdateTSIndexedAccessType, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSIndexedAccessTypeObjectTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSIndexedAccessTypeObjectTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSIndexedAccessTypeObjectTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSIndexedAccessTypeIndexTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSIndexedAccessTypeIndexTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSIndexedAccessTypeIndexTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSInferType(KNativePointer context, KNativePointer typeParam)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _typeParam_ = reinterpret_cast<es2panda_AstNode *>(typeParam);
    auto&& _result_ = GetImpl()->CreateTSInferType(_context_, _typeParam_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateTSInferType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSInferType(KNativePointer context, KNativePointer origin, KNativePointer typeParam)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _typeParam_ = reinterpret_cast<es2panda_AstNode *>(typeParam);
    auto&& _result_ = GetImpl()->UpdateTSInferType(_context_, _origin_, _typeParam_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateTSInferType, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSInferTypeTypeParamConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSInferTypeTypeParamConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSInferTypeTypeParamConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSLiteralType(KNativePointer context, KNativePointer literal)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _literal_ = reinterpret_cast<es2panda_AstNode *>(literal);
    auto&& _result_ = GetImpl()->CreateTSLiteralType(_context_, _literal_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateTSLiteralType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSLiteralType(KNativePointer context, KNativePointer origin, KNativePointer literal)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _literal_ = reinterpret_cast<es2panda_AstNode *>(literal);
    auto&& _result_ = GetImpl()->UpdateTSLiteralType(_context_, _origin_, _literal_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateTSLiteralType, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSLiteralTypeLiteralConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSLiteralTypeLiteralConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSLiteralTypeLiteralConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSMappedType(KNativePointer context, KNativePointer typeParameter, KNativePointer typeAnnotation, KInt readonly, KInt optional)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _typeParameter_ = reinterpret_cast<es2panda_AstNode *>(typeParameter);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    auto&& _readonly_ = static_cast<Es2pandaMappedOption>(readonly);
    auto&& _optional_ = static_cast<Es2pandaMappedOption>(optional);
    auto&& _result_ = GetImpl()->CreateTSMappedType(_context_, _typeParameter_, _typeAnnotation_, _readonly_, _optional_);
    return MakeResult(_result_);
}
KOALA_INTEROP_5(CreateTSMappedType, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KInt, KInt);

static KNativePointer impl_UpdateTSMappedType(KNativePointer context, KNativePointer origin, KNativePointer typeParameter, KNativePointer typeAnnotation, KInt readonly, KInt optional)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _typeParameter_ = reinterpret_cast<es2panda_AstNode *>(typeParameter);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    auto&& _readonly_ = static_cast<Es2pandaMappedOption>(readonly);
    auto&& _optional_ = static_cast<Es2pandaMappedOption>(optional);
    auto&& _result_ = GetImpl()->UpdateTSMappedType(_context_, _origin_, _typeParameter_, _typeAnnotation_, _readonly_, _optional_);
    return MakeResult(_result_);
}
KOALA_INTEROP_6(UpdateTSMappedType, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KInt, KInt);

static KNativePointer impl_TSMappedTypeTypeParameter(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSMappedTypeTypeParameter(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSMappedTypeTypeParameter, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSMappedTypeTypeAnnotation(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSMappedTypeTypeAnnotation(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSMappedTypeTypeAnnotation, KNativePointer, KNativePointer, KNativePointer);

static KInt impl_TSMappedTypeReadonly(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSMappedTypeReadonly(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSMappedTypeReadonly, KInt, KNativePointer, KNativePointer);

static KInt impl_TSMappedTypeOptional(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSMappedTypeOptional(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSMappedTypeOptional, KInt, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSNamedTupleMember(KNativePointer context, KNativePointer label, KNativePointer elementType, KBoolean optional)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _label_ = reinterpret_cast<es2panda_AstNode *>(label);
    auto&& _elementType_ = reinterpret_cast<es2panda_AstNode *>(elementType);
    auto&& _optional_ = optional;
    auto&& _result_ = GetImpl()->CreateTSNamedTupleMember(_context_, _label_, _elementType_, _optional_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(CreateTSNamedTupleMember, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_UpdateTSNamedTupleMember(KNativePointer context, KNativePointer origin, KNativePointer label, KNativePointer elementType, KBoolean optional)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _label_ = reinterpret_cast<es2panda_AstNode *>(label);
    auto&& _elementType_ = reinterpret_cast<es2panda_AstNode *>(elementType);
    auto&& _optional_ = optional;
    auto&& _result_ = GetImpl()->UpdateTSNamedTupleMember(_context_, _origin_, _label_, _elementType_, _optional_);
    return MakeResult(_result_);
}
KOALA_INTEROP_5(UpdateTSNamedTupleMember, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_TSNamedTupleMemberLabelConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSNamedTupleMemberLabelConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSNamedTupleMemberLabelConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSNamedTupleMemberElementType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSNamedTupleMemberElementType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSNamedTupleMemberElementType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSNamedTupleMemberElementTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSNamedTupleMemberElementTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSNamedTupleMemberElementTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TSNamedTupleMemberIsOptionalConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSNamedTupleMemberIsOptionalConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSNamedTupleMemberIsOptionalConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSNeverKeyword(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateTSNeverKeyword(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateTSNeverKeyword, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSNeverKeyword(KNativePointer context, KNativePointer origin)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _result_ = GetImpl()->UpdateTSNeverKeyword(_context_, _origin_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateTSNeverKeyword, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSNullKeyword(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateTSNullKeyword(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateTSNullKeyword, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSNullKeyword(KNativePointer context, KNativePointer origin)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _result_ = GetImpl()->UpdateTSNullKeyword(_context_, _origin_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateTSNullKeyword, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSNumberKeyword(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateTSNumberKeyword(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateTSNumberKeyword, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSNumberKeyword(KNativePointer context, KNativePointer origin)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _result_ = GetImpl()->UpdateTSNumberKeyword(_context_, _origin_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateTSNumberKeyword, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSObjectKeyword(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateTSObjectKeyword(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateTSObjectKeyword, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSObjectKeyword(KNativePointer context, KNativePointer origin)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _result_ = GetImpl()->UpdateTSObjectKeyword(_context_, _origin_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateTSObjectKeyword, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSParenthesizedType(KNativePointer context, KNativePointer type)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _type_ = reinterpret_cast<es2panda_AstNode *>(type);
    auto&& _result_ = GetImpl()->CreateTSParenthesizedType(_context_, _type_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateTSParenthesizedType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSParenthesizedType(KNativePointer context, KNativePointer origin, KNativePointer type)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _type_ = reinterpret_cast<es2panda_AstNode *>(type);
    auto&& _result_ = GetImpl()->UpdateTSParenthesizedType(_context_, _origin_, _type_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateTSParenthesizedType, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSParenthesizedTypeTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSParenthesizedTypeTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSParenthesizedTypeTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSStringKeyword(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateTSStringKeyword(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateTSStringKeyword, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSStringKeyword(KNativePointer context, KNativePointer origin)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _result_ = GetImpl()->UpdateTSStringKeyword(_context_, _origin_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateTSStringKeyword, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSThisType(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateTSThisType(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateTSThisType, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSThisType(KNativePointer context, KNativePointer origin)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _result_ = GetImpl()->UpdateTSThisType(_context_, _origin_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateTSThisType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSTypeOperator(KNativePointer context, KNativePointer type, KInt operatorType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _type_ = reinterpret_cast<es2panda_AstNode *>(type);
    auto&& _operatorType_ = static_cast<Es2pandaTSOperatorType>(operatorType);
    auto&& _result_ = GetImpl()->CreateTSTypeOperator(_context_, _type_, _operatorType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateTSTypeOperator, KNativePointer, KNativePointer, KNativePointer, KInt);

static KNativePointer impl_UpdateTSTypeOperator(KNativePointer context, KNativePointer origin, KNativePointer type, KInt operatorType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _type_ = reinterpret_cast<es2panda_AstNode *>(type);
    auto&& _operatorType_ = static_cast<Es2pandaTSOperatorType>(operatorType);
    auto&& _result_ = GetImpl()->UpdateTSTypeOperator(_context_, _origin_, _type_, _operatorType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdateTSTypeOperator, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KInt);

static KNativePointer impl_TSTypeOperatorTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSTypeOperatorTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSTypeOperatorTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TSTypeOperatorIsReadonlyConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSTypeOperatorIsReadonlyConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSTypeOperatorIsReadonlyConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TSTypeOperatorIsKeyofConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSTypeOperatorIsKeyofConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSTypeOperatorIsKeyofConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TSTypeOperatorIsUniqueConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSTypeOperatorIsUniqueConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSTypeOperatorIsUniqueConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSTypePredicate(KNativePointer context, KNativePointer parameterName, KNativePointer typeAnnotation, KBoolean asserts)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _parameterName_ = reinterpret_cast<es2panda_AstNode *>(parameterName);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    auto&& _asserts_ = asserts;
    auto&& _result_ = GetImpl()->CreateTSTypePredicate(_context_, _parameterName_, _typeAnnotation_, _asserts_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(CreateTSTypePredicate, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_UpdateTSTypePredicate(KNativePointer context, KNativePointer origin, KNativePointer parameterName, KNativePointer typeAnnotation, KBoolean asserts)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _parameterName_ = reinterpret_cast<es2panda_AstNode *>(parameterName);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    auto&& _asserts_ = asserts;
    auto&& _result_ = GetImpl()->UpdateTSTypePredicate(_context_, _origin_, _parameterName_, _typeAnnotation_, _asserts_);
    return MakeResult(_result_);
}
KOALA_INTEROP_5(UpdateTSTypePredicate, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_TSTypePredicateParameterNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSTypePredicateParameterNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSTypePredicateParameterNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSTypePredicateTypeAnnotationConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSTypePredicateTypeAnnotationConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSTypePredicateTypeAnnotationConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TSTypePredicateAssertsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSTypePredicateAssertsConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSTypePredicateAssertsConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSTypeQuery(KNativePointer context, KNativePointer exprName)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _exprName_ = reinterpret_cast<es2panda_AstNode *>(exprName);
    auto&& _result_ = GetImpl()->CreateTSTypeQuery(_context_, _exprName_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateTSTypeQuery, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSTypeQuery(KNativePointer context, KNativePointer origin, KNativePointer exprName)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _exprName_ = reinterpret_cast<es2panda_AstNode *>(exprName);
    auto&& _result_ = GetImpl()->UpdateTSTypeQuery(_context_, _origin_, _exprName_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateTSTypeQuery, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSTypeQueryExprNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSTypeQueryExprNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSTypeQueryExprNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSTypeReference(KNativePointer context, KNativePointer typeName, KNativePointer typeParams)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _typeName_ = reinterpret_cast<es2panda_AstNode *>(typeName);
    auto&& _typeParams_ = reinterpret_cast<es2panda_AstNode *>(typeParams);
    auto&& _result_ = GetImpl()->CreateTSTypeReference(_context_, _typeName_, _typeParams_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateTSTypeReference, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSTypeReference(KNativePointer context, KNativePointer origin, KNativePointer typeName, KNativePointer typeParams)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _typeName_ = reinterpret_cast<es2panda_AstNode *>(typeName);
    auto&& _typeParams_ = reinterpret_cast<es2panda_AstNode *>(typeParams);
    auto&& _result_ = GetImpl()->UpdateTSTypeReference(_context_, _origin_, _typeName_, _typeParams_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdateTSTypeReference, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSTypeReferenceTypeParamsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSTypeReferenceTypeParamsConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSTypeReferenceTypeParamsConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSTypeReferenceTypeNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSTypeReferenceTypeNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSTypeReferenceTypeNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSTypeReferenceBaseNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSTypeReferenceBaseNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSTypeReferenceBaseNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSUndefinedKeyword(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateTSUndefinedKeyword(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateTSUndefinedKeyword, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSUndefinedKeyword(KNativePointer context, KNativePointer origin)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _result_ = GetImpl()->UpdateTSUndefinedKeyword(_context_, _origin_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateTSUndefinedKeyword, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSUnknownKeyword(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateTSUnknownKeyword(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateTSUnknownKeyword, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSUnknownKeyword(KNativePointer context, KNativePointer origin)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _result_ = GetImpl()->UpdateTSUnknownKeyword(_context_, _origin_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateTSUnknownKeyword, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSVoidKeyword(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateTSVoidKeyword(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateTSVoidKeyword, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSVoidKeyword(KNativePointer context, KNativePointer origin)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _result_ = GetImpl()->UpdateTSVoidKeyword(_context_, _origin_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateTSVoidKeyword, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ArrayExpressionIsDeclarationConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ArrayExpressionIsDeclarationConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ArrayExpressionIsDeclarationConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ArrayExpressionIsOptionalConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ArrayExpressionIsOptionalConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ArrayExpressionIsOptionalConst, KBoolean, KNativePointer, KNativePointer);

static void impl_ArrayExpressionSetDeclaration(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    GetImpl()->ArrayExpressionSetDeclaration(_context_, _instance_);
}
KOALA_INTEROP_V2(ArrayExpressionSetDeclaration, KNativePointer, KNativePointer);

static void impl_ArrayExpressionSetOptional(KNativePointer context, KNativePointer instance, KBoolean optional)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _optional_ = optional;
    GetImpl()->ArrayExpressionSetOptional(_context_, _instance_, _optional_);
}
KOALA_INTEROP_V3(ArrayExpressionSetOptional, KNativePointer, KNativePointer, KBoolean);

static void impl_ArrayExpressionSetPreferredType(KNativePointer context, KNativePointer instance, KNativePointer preferredType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _preferredType_ = reinterpret_cast<es2panda_Type *>(preferredType);
    GetImpl()->ArrayExpressionSetPreferredType(_context_, _instance_, _preferredType_);
}
KOALA_INTEROP_V3(ArrayExpressionSetPreferredType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ArrayExpressionGetPreferredType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ArrayExpressionGetPreferredType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ArrayExpressionGetPreferredType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ArrayExpressionGetPreferredTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ArrayExpressionGetPreferredTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ArrayExpressionGetPreferredTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ArrayExpressionConvertibleToArrayPattern(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ArrayExpressionConvertibleToArrayPattern(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ArrayExpressionConvertibleToArrayPattern, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_ArrayExpressionValidateExpression(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ArrayExpressionValidateExpression(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ArrayExpressionValidateExpression, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ArrayExpressionHandleNestedArrayExpression(KNativePointer context, KNativePointer instance, KNativePointer currentElement, KBoolean isPreferredTuple, KUInt idx)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _currentElement_ = reinterpret_cast<es2panda_AstNode *>(currentElement);
    auto&& _isPreferredTuple_ = isPreferredTuple;
    auto&& _idx_ = idx;
    auto&& _result_ = GetImpl()->ArrayExpressionHandleNestedArrayExpression(_context_, _instance_, _currentElement_, _isPreferredTuple_, _idx_);
    return _result_;
}
KOALA_INTEROP_5(ArrayExpressionHandleNestedArrayExpression, KBoolean, KNativePointer, KNativePointer, KNativePointer, KBoolean, KUInt);

static void impl_ArrayExpressionGetPrefferedTypeFromFuncParam(KNativePointer context, KNativePointer instance, KNativePointer param, KInt flags)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _param_ = reinterpret_cast<es2panda_Type *>(param);
    auto&& _flags_ = static_cast<Es2pandaTypeRelationFlag>(flags);
    GetImpl()->ArrayExpressionGetPrefferedTypeFromFuncParam(_context_, _instance_, _param_, _flags_);
}
KOALA_INTEROP_V4(ArrayExpressionGetPrefferedTypeFromFuncParam, KNativePointer, KNativePointer, KNativePointer, KInt);

static KNativePointer impl_ArrayExpressionTypeAnnotationConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ArrayExpressionTypeAnnotationConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ArrayExpressionTypeAnnotationConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_ArrayExpressionSetTsTypeAnnotation(KNativePointer context, KNativePointer instance, KNativePointer typeAnnotation)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    GetImpl()->ArrayExpressionSetTsTypeAnnotation(_context_, _instance_, _typeAnnotation_);
}
KOALA_INTEROP_V3(ArrayExpressionSetTsTypeAnnotation, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateIdentifier(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateIdentifier(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateIdentifier, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateIdentifier(KNativePointer context, KNativePointer origin)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _result_ = GetImpl()->UpdateIdentifier(_context_, _origin_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UpdateIdentifier, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateIdentifier1(KNativePointer context, KString& name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _result_ = GetImpl()->CreateIdentifier1(_context_, _name_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateIdentifier1, KNativePointer, KNativePointer, KString);

static KNativePointer impl_UpdateIdentifier1(KNativePointer context, KNativePointer origin, KString& name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _name_ = MakeStringObject(name);
    auto&& _result_ = GetImpl()->UpdateIdentifier1(_context_, _origin_, _name_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UpdateIdentifier1, KNativePointer, KNativePointer, KNativePointer, KString);

static KNativePointer impl_CreateIdentifier2(KNativePointer context, KString& name, KNativePointer typeAnnotation)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    auto&& _result_ = GetImpl()->CreateIdentifier2(_context_, _name_.data(), _typeAnnotation_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateIdentifier2, KNativePointer, KNativePointer, KString, KNativePointer);

static KNativePointer impl_UpdateIdentifier2(KNativePointer context, KNativePointer origin, KString& name, KNativePointer typeAnnotation)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _name_ = MakeStringObject(name);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    auto&& _result_ = GetImpl()->UpdateIdentifier2(_context_, _origin_, _name_.data(), _typeAnnotation_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdateIdentifier2, KNativePointer, KNativePointer, KNativePointer, KString, KNativePointer);

static KNativePointer impl_IdentifierNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IdentifierNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(IdentifierNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_IdentifierName(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IdentifierName(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(IdentifierName, KNativePointer, KNativePointer, KNativePointer);

static void impl_IdentifierSetName(KNativePointer context, KNativePointer instance, KString& newName)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _newName_ = MakeStringObject(newName);
    GetImpl()->IdentifierSetName(_context_, _instance_, _newName_.data());
}
KOALA_INTEROP_V3(IdentifierSetName, KNativePointer, KNativePointer, KString);

static KBoolean impl_IdentifierIsErrorPlaceHolderConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IdentifierIsErrorPlaceHolderConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(IdentifierIsErrorPlaceHolderConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_IdentifierIsOptionalConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IdentifierIsOptionalConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(IdentifierIsOptionalConst, KBoolean, KNativePointer, KNativePointer);

static void impl_IdentifierSetOptional(KNativePointer context, KNativePointer instance, KBoolean optional)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _optional_ = optional;
    GetImpl()->IdentifierSetOptional(_context_, _instance_, _optional_);
}
KOALA_INTEROP_V3(IdentifierSetOptional, KNativePointer, KNativePointer, KBoolean);

static KBoolean impl_IdentifierIsTdzConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IdentifierIsTdzConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(IdentifierIsTdzConst, KBoolean, KNativePointer, KNativePointer);

static void impl_IdentifierSetTdz(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    GetImpl()->IdentifierSetTdz(_context_, _instance_);
}
KOALA_INTEROP_V2(IdentifierSetTdz, KNativePointer, KNativePointer);

static void impl_IdentifierSetAccessor(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    GetImpl()->IdentifierSetAccessor(_context_, _instance_);
}
KOALA_INTEROP_V2(IdentifierSetAccessor, KNativePointer, KNativePointer);

static KBoolean impl_IdentifierIsAccessorConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IdentifierIsAccessorConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(IdentifierIsAccessorConst, KBoolean, KNativePointer, KNativePointer);

static void impl_IdentifierSetMutator(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    GetImpl()->IdentifierSetMutator(_context_, _instance_);
}
KOALA_INTEROP_V2(IdentifierSetMutator, KNativePointer, KNativePointer);

static KBoolean impl_IdentifierIsMutatorConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IdentifierIsMutatorConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(IdentifierIsMutatorConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_IdentifierIsReceiverConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IdentifierIsReceiverConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(IdentifierIsReceiverConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_IdentifierIsPrivateIdentConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IdentifierIsPrivateIdentConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(IdentifierIsPrivateIdentConst, KBoolean, KNativePointer, KNativePointer);

static void impl_IdentifierSetPrivate(KNativePointer context, KNativePointer instance, KBoolean isPrivate)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _isPrivate_ = isPrivate;
    GetImpl()->IdentifierSetPrivate(_context_, _instance_, _isPrivate_);
}
KOALA_INTEROP_V3(IdentifierSetPrivate, KNativePointer, KNativePointer, KBoolean);

static KBoolean impl_IdentifierIsIgnoreBoxConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IdentifierIsIgnoreBoxConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(IdentifierIsIgnoreBoxConst, KBoolean, KNativePointer, KNativePointer);

static void impl_IdentifierSetIgnoreBox(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    GetImpl()->IdentifierSetIgnoreBox(_context_, _instance_);
}
KOALA_INTEROP_V2(IdentifierSetIgnoreBox, KNativePointer, KNativePointer);

static KBoolean impl_IdentifierIsAnnotationDeclConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IdentifierIsAnnotationDeclConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(IdentifierIsAnnotationDeclConst, KBoolean, KNativePointer, KNativePointer);

static void impl_IdentifierSetAnnotationDecl(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    GetImpl()->IdentifierSetAnnotationDecl(_context_, _instance_);
}
KOALA_INTEROP_V2(IdentifierSetAnnotationDecl, KNativePointer, KNativePointer);

static KBoolean impl_IdentifierIsAnnotationUsageConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IdentifierIsAnnotationUsageConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(IdentifierIsAnnotationUsageConst, KBoolean, KNativePointer, KNativePointer);

static void impl_IdentifierSetAnnotationUsage(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    GetImpl()->IdentifierSetAnnotationUsage(_context_, _instance_);
}
KOALA_INTEROP_V2(IdentifierSetAnnotationUsage, KNativePointer, KNativePointer);

static KNativePointer impl_IdentifierCloneReference(KNativePointer context, KNativePointer instance, KNativePointer parent)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _parent_ = reinterpret_cast<es2panda_AstNode *>(parent);
    auto&& _result_ = GetImpl()->IdentifierCloneReference(_context_, _instance_, _parent_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(IdentifierCloneReference, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_IdentifierValidateExpression(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IdentifierValidateExpression(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(IdentifierValidateExpression, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_IdentifierTypeAnnotationConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->IdentifierTypeAnnotationConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(IdentifierTypeAnnotationConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_IdentifierSetTsTypeAnnotation(KNativePointer context, KNativePointer instance, KNativePointer typeAnnotation)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    GetImpl()->IdentifierSetTsTypeAnnotation(_context_, _instance_, _typeAnnotation_);
}
KOALA_INTEROP_V3(IdentifierSetTsTypeAnnotation, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ObjectExpressionIsDeclarationConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ObjectExpressionIsDeclarationConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ObjectExpressionIsDeclarationConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ObjectExpressionIsOptionalConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ObjectExpressionIsOptionalConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ObjectExpressionIsOptionalConst, KBoolean, KNativePointer, KNativePointer);

static void impl_ObjectExpressionSetPreferredType(KNativePointer context, KNativePointer instance, KNativePointer preferredType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _preferredType_ = reinterpret_cast<es2panda_Type *>(preferredType);
    GetImpl()->ObjectExpressionSetPreferredType(_context_, _instance_, _preferredType_);
}
KOALA_INTEROP_V3(ObjectExpressionSetPreferredType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ObjectExpressionPreferredTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ObjectExpressionPreferredTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ObjectExpressionPreferredTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ObjectExpressionValidateExpression(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ObjectExpressionValidateExpression(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ObjectExpressionValidateExpression, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ObjectExpressionConvertibleToObjectPattern(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ObjectExpressionConvertibleToObjectPattern(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ObjectExpressionConvertibleToObjectPattern, KBoolean, KNativePointer, KNativePointer);

static void impl_ObjectExpressionSetDeclaration(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    GetImpl()->ObjectExpressionSetDeclaration(_context_, _instance_);
}
KOALA_INTEROP_V2(ObjectExpressionSetDeclaration, KNativePointer, KNativePointer);

static void impl_ObjectExpressionSetOptional(KNativePointer context, KNativePointer instance, KBoolean optional)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _optional_ = optional;
    GetImpl()->ObjectExpressionSetOptional(_context_, _instance_, _optional_);
}
KOALA_INTEROP_V3(ObjectExpressionSetOptional, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_ObjectExpressionTypeAnnotationConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ObjectExpressionTypeAnnotationConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ObjectExpressionTypeAnnotationConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_ObjectExpressionSetTsTypeAnnotation(KNativePointer context, KNativePointer instance, KNativePointer typeAnnotation)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    GetImpl()->ObjectExpressionSetTsTypeAnnotation(_context_, _instance_, _typeAnnotation_);
}
KOALA_INTEROP_V3(ObjectExpressionSetTsTypeAnnotation, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateSpreadElement(KNativePointer context, KInt nodeType, KNativePointer argument)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _nodeType_ = static_cast<Es2pandaAstNodeType>(nodeType);
    auto&& _argument_ = reinterpret_cast<es2panda_AstNode *>(argument);
    auto&& _result_ = GetImpl()->CreateSpreadElement(_context_, _nodeType_, _argument_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateSpreadElement, KNativePointer, KNativePointer, KInt, KNativePointer);

static KNativePointer impl_UpdateSpreadElement(KNativePointer context, KNativePointer origin, KInt nodeType, KNativePointer argument)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _nodeType_ = static_cast<Es2pandaAstNodeType>(nodeType);
    auto&& _argument_ = reinterpret_cast<es2panda_AstNode *>(argument);
    auto&& _result_ = GetImpl()->UpdateSpreadElement(_context_, _origin_, _nodeType_, _argument_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdateSpreadElement, KNativePointer, KNativePointer, KNativePointer, KInt, KNativePointer);

static KNativePointer impl_SpreadElementArgumentConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->SpreadElementArgumentConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(SpreadElementArgumentConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_SpreadElementArgument(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->SpreadElementArgument(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(SpreadElementArgument, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_SpreadElementIsOptionalConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->SpreadElementIsOptionalConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(SpreadElementIsOptionalConst, KBoolean, KNativePointer, KNativePointer);

static void impl_SpreadElementSetOptional(KNativePointer context, KNativePointer instance, KBoolean optional)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _optional_ = optional;
    GetImpl()->SpreadElementSetOptional(_context_, _instance_, _optional_);
}
KOALA_INTEROP_V3(SpreadElementSetOptional, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_SpreadElementValidateExpression(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->SpreadElementValidateExpression(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(SpreadElementValidateExpression, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_SpreadElementConvertibleToRest(KNativePointer context, KNativePointer instance, KBoolean isDeclaration, KBoolean allowPattern)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _isDeclaration_ = isDeclaration;
    auto&& _allowPattern_ = allowPattern;
    auto&& _result_ = GetImpl()->SpreadElementConvertibleToRest(_context_, _instance_, _isDeclaration_, _allowPattern_);
    return _result_;
}
KOALA_INTEROP_4(SpreadElementConvertibleToRest, KBoolean, KNativePointer, KNativePointer, KBoolean, KBoolean);

static KNativePointer impl_SpreadElementTypeAnnotationConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->SpreadElementTypeAnnotationConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(SpreadElementTypeAnnotationConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_SpreadElementSetTsTypeAnnotation(KNativePointer context, KNativePointer instance, KNativePointer typeAnnotation)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    GetImpl()->SpreadElementSetTsTypeAnnotation(_context_, _instance_, _typeAnnotation_);
}
KOALA_INTEROP_V3(SpreadElementSetTsTypeAnnotation, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSAsExpression(KNativePointer context, KNativePointer expression, KNativePointer typeAnnotation, KBoolean isConst)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _expression_ = reinterpret_cast<es2panda_AstNode *>(expression);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    auto&& _isConst_ = isConst;
    auto&& _result_ = GetImpl()->CreateTSAsExpression(_context_, _expression_, _typeAnnotation_, _isConst_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(CreateTSAsExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_UpdateTSAsExpression(KNativePointer context, KNativePointer origin, KNativePointer expression, KNativePointer typeAnnotation, KBoolean isConst)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _expression_ = reinterpret_cast<es2panda_AstNode *>(expression);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    auto&& _isConst_ = isConst;
    auto&& _result_ = GetImpl()->UpdateTSAsExpression(_context_, _origin_, _expression_, _typeAnnotation_, _isConst_);
    return MakeResult(_result_);
}
KOALA_INTEROP_5(UpdateTSAsExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_TSAsExpressionExprConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSAsExpressionExprConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSAsExpressionExprConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSAsExpressionExpr(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSAsExpressionExpr(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSAsExpressionExpr, KNativePointer, KNativePointer, KNativePointer);

static void impl_TSAsExpressionSetExpr(KNativePointer context, KNativePointer instance, KNativePointer expr)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _expr_ = reinterpret_cast<es2panda_AstNode *>(expr);
    GetImpl()->TSAsExpressionSetExpr(_context_, _instance_, _expr_);
}
KOALA_INTEROP_V3(TSAsExpressionSetExpr, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TSAsExpressionIsConstConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSAsExpressionIsConstConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TSAsExpressionIsConstConst, KBoolean, KNativePointer, KNativePointer);

static void impl_TSAsExpressionSetUncheckedCast(KNativePointer context, KNativePointer instance, KBoolean isUncheckedCast)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _isUncheckedCast_ = isUncheckedCast;
    GetImpl()->TSAsExpressionSetUncheckedCast(_context_, _instance_, _isUncheckedCast_);
}
KOALA_INTEROP_V3(TSAsExpressionSetUncheckedCast, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_TSAsExpressionTypeAnnotationConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSAsExpressionTypeAnnotationConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSAsExpressionTypeAnnotationConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_TSAsExpressionSetTsTypeAnnotation(KNativePointer context, KNativePointer instance, KNativePointer typeAnnotation)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    GetImpl()->TSAsExpressionSetTsTypeAnnotation(_context_, _instance_, _typeAnnotation_);
}
KOALA_INTEROP_V3(TSAsExpressionSetTsTypeAnnotation, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTSTypeAssertion(KNativePointer context, KNativePointer typeAnnotation, KNativePointer expression)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    auto&& _expression_ = reinterpret_cast<es2panda_AstNode *>(expression);
    auto&& _result_ = GetImpl()->CreateTSTypeAssertion(_context_, _typeAnnotation_, _expression_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateTSTypeAssertion, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UpdateTSTypeAssertion(KNativePointer context, KNativePointer origin, KNativePointer typeAnnotation, KNativePointer expression)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    auto&& _expression_ = reinterpret_cast<es2panda_AstNode *>(expression);
    auto&& _result_ = GetImpl()->UpdateTSTypeAssertion(_context_, _origin_, _typeAnnotation_, _expression_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(UpdateTSTypeAssertion, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSTypeAssertionGetExpressionConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSTypeAssertionGetExpressionConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSTypeAssertionGetExpressionConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TSTypeAssertionTypeAnnotationConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->TSTypeAssertionTypeAnnotationConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TSTypeAssertionTypeAnnotationConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_TSTypeAssertionSetTsTypeAnnotation(KNativePointer context, KNativePointer instance, KNativePointer typeAnnotation)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    GetImpl()->TSTypeAssertionSetTsTypeAnnotation(_context_, _instance_, _typeAnnotation_);
}
KOALA_INTEROP_V3(TSTypeAssertionSetTsTypeAnnotation, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateClassProperty(KNativePointer context, KNativePointer key, KNativePointer value, KNativePointer typeAnnotation, KInt modifiers, KBoolean isComputed)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _key_ = reinterpret_cast<es2panda_AstNode *>(key);
    auto&& _value_ = reinterpret_cast<es2panda_AstNode *>(value);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    auto&& _modifiers_ = static_cast<Es2pandaModifierFlags>(modifiers);
    auto&& _isComputed_ = isComputed;
    auto&& _result_ = GetImpl()->CreateClassProperty(_context_, _key_, _value_, _typeAnnotation_, _modifiers_, _isComputed_);
    return MakeResult(_result_);
}
KOALA_INTEROP_6(CreateClassProperty, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KInt, KBoolean);

static KNativePointer impl_UpdateClassProperty(KNativePointer context, KNativePointer origin, KNativePointer key, KNativePointer value, KNativePointer typeAnnotation, KInt modifiers, KBoolean isComputed)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _origin_ = reinterpret_cast<es2panda_AstNode *>(origin);
    auto&& _key_ = reinterpret_cast<es2panda_AstNode *>(key);
    auto&& _value_ = reinterpret_cast<es2panda_AstNode *>(value);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    auto&& _modifiers_ = static_cast<Es2pandaModifierFlags>(modifiers);
    auto&& _isComputed_ = isComputed;
    auto&& _result_ = GetImpl()->UpdateClassProperty(_context_, _origin_, _key_, _value_, _typeAnnotation_, _modifiers_, _isComputed_);
    return MakeResult(_result_);
}
KOALA_INTEROP_7(UpdateClassProperty, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KInt, KBoolean);

static KNativePointer impl_ClassPropertyTypeAnnotationConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _result_ = GetImpl()->ClassPropertyTypeAnnotationConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassPropertyTypeAnnotationConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_ClassPropertySetTypeAnnotation(KNativePointer context, KNativePointer instance, KNativePointer typeAnnotation)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_AstNode *>(instance);
    auto&& _typeAnnotation_ = reinterpret_cast<es2panda_AstNode *>(typeAnnotation);
    GetImpl()->ClassPropertySetTypeAnnotation(_context_, _instance_, _typeAnnotation_);
}
KOALA_INTEROP_V3(ClassPropertySetTypeAnnotation, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_BoundContextFormRecordNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_BoundContext *>(instance);
    auto&& _result_ = GetImpl()->BoundContextFormRecordNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(BoundContextFormRecordNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateCheckMessage(KNativePointer context, KString& cause, KNativePointer node)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _cause_ = MakeStringObject(cause);
    auto&& _node_ = reinterpret_cast<es2panda_AstNode *>(node);
    auto&& _result_ = GetImpl()->CreateCheckMessage(_context_, _cause_.data(), _node_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateCheckMessage, KNativePointer, KNativePointer, KString, KNativePointer);

static KNativePointer impl_CheckMessageToStringConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_VerifierMessage *>(instance);
    auto&& _result_ = GetImpl()->CheckMessageToStringConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CheckMessageToStringConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateCheckerContext(KNativePointer context, KInt newStatus)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _newStatus_ = static_cast<Es2pandaCheckerStatus>(newStatus);
    auto&& _result_ = GetImpl()->CreateCheckerContext(_context_, _newStatus_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateCheckerContext, KNativePointer, KNativePointer, KInt);

static KNativePointer impl_CreateCheckerContext1(KNativePointer context, KInt newStatus, KNativePointer containingClass)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _newStatus_ = static_cast<Es2pandaCheckerStatus>(newStatus);
    auto&& _containingClass_ = reinterpret_cast<es2panda_Type *>(containingClass);
    auto&& _result_ = GetImpl()->CreateCheckerContext1(_context_, _newStatus_, _containingClass_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateCheckerContext1, KNativePointer, KNativePointer, KInt, KNativePointer);

static KNativePointer impl_CreateCheckerContext2(KNativePointer context, KInt newStatus, KNativePointer containingClass, KNativePointer containingSignature)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _newStatus_ = static_cast<Es2pandaCheckerStatus>(newStatus);
    auto&& _containingClass_ = reinterpret_cast<es2panda_Type *>(containingClass);
    auto&& _containingSignature_ = reinterpret_cast<es2panda_Signature *>(containingSignature);
    auto&& _result_ = GetImpl()->CreateCheckerContext2(_context_, _newStatus_, _containingClass_, _containingSignature_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(CreateCheckerContext2, KNativePointer, KNativePointer, KInt, KNativePointer, KNativePointer);

static KInt impl_CheckerContextStatusConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_CheckerContext *>(instance);
    auto&& _result_ = GetImpl()->CheckerContextStatusConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(CheckerContextStatusConst, KInt, KNativePointer, KNativePointer);

static KNativePointer impl_CheckerContextContainingClassConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_CheckerContext *>(instance);
    auto&& _result_ = GetImpl()->CheckerContextContainingClassConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CheckerContextContainingClassConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CheckerContextContainingSignatureConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_CheckerContext *>(instance);
    auto&& _result_ = GetImpl()->CheckerContextContainingSignatureConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CheckerContextContainingSignatureConst, KNativePointer, KNativePointer, KNativePointer);

static KInt impl_CheckerContextStatus(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_CheckerContext *>(instance);
    auto&& _result_ = GetImpl()->CheckerContextStatus(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(CheckerContextStatus, KInt, KNativePointer, KNativePointer);

static void impl_CheckerContextSetContainingSignature(KNativePointer context, KNativePointer instance, KNativePointer containingSignature)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_CheckerContext *>(instance);
    auto&& _containingSignature_ = reinterpret_cast<es2panda_Signature *>(containingSignature);
    GetImpl()->CheckerContextSetContainingSignature(_context_, _instance_, _containingSignature_);
}
KOALA_INTEROP_V3(CheckerContextSetContainingSignature, KNativePointer, KNativePointer, KNativePointer);

static void impl_CheckerContextSetContainingClass(KNativePointer context, KNativePointer instance, KNativePointer containingClass)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_CheckerContext *>(instance);
    auto&& _containingClass_ = reinterpret_cast<es2panda_Type *>(containingClass);
    GetImpl()->CheckerContextSetContainingClass(_context_, _instance_, _containingClass_);
}
KOALA_INTEROP_V3(CheckerContextSetContainingClass, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CheckerContextContainingLambdaConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_CheckerContext *>(instance);
    auto&& _result_ = GetImpl()->CheckerContextContainingLambdaConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CheckerContextContainingLambdaConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_CheckerContextSetContainingLambda(KNativePointer context, KNativePointer instance, KNativePointer containingLambda)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_CheckerContext *>(instance);
    auto&& _containingLambda_ = reinterpret_cast<es2panda_AstNode *>(containingLambda);
    GetImpl()->CheckerContextSetContainingLambda(_context_, _instance_, _containingLambda_);
}
KOALA_INTEROP_V3(CheckerContextSetContainingLambda, KNativePointer, KNativePointer, KNativePointer);

static void impl_CheckerContextClearSmartCasts(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_CheckerContext *>(instance);
    GetImpl()->CheckerContextClearSmartCasts(_context_, _instance_);
}
KOALA_INTEROP_V2(CheckerContextClearSmartCasts, KNativePointer, KNativePointer);

static void impl_CheckerContextRemoveSmartCast(KNativePointer context, KNativePointer instance, KNativePointer variable)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_CheckerContext *>(instance);
    auto&& _variable_ = reinterpret_cast<es2panda_Variable *>(variable);
    GetImpl()->CheckerContextRemoveSmartCast(_context_, _instance_, _variable_);
}
KOALA_INTEROP_V3(CheckerContextRemoveSmartCast, KNativePointer, KNativePointer, KNativePointer);

static void impl_CheckerContextSetSmartCast(KNativePointer context, KNativePointer instance, KNativePointer variable, KNativePointer smartType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_CheckerContext *>(instance);
    auto&& _variable_ = reinterpret_cast<es2panda_Variable *>(variable);
    auto&& _smartType_ = reinterpret_cast<es2panda_Type *>(smartType);
    GetImpl()->CheckerContextSetSmartCast(_context_, _instance_, _variable_, _smartType_);
}
KOALA_INTEROP_V4(CheckerContextSetSmartCast, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CheckerContextGetSmartCastConst(KNativePointer context, KNativePointer instance, KNativePointer variable)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_CheckerContext *>(instance);
    auto&& _variable_ = reinterpret_cast<es2panda_Variable *>(variable);
    auto&& _result_ = GetImpl()->CheckerContextGetSmartCastConst(_context_, _instance_, _variable_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CheckerContextGetSmartCastConst, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_CheckerContextIsInTestExpressionConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_CheckerContext *>(instance);
    auto&& _result_ = GetImpl()->CheckerContextIsInTestExpressionConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(CheckerContextIsInTestExpressionConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_CheckerContextIsInLoopConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_CheckerContext *>(instance);
    auto&& _result_ = GetImpl()->CheckerContextIsInLoopConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(CheckerContextIsInLoopConst, KBoolean, KNativePointer, KNativePointer);

static void impl_CheckerContextEnterPath(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_CheckerContext *>(instance);
    GetImpl()->CheckerContextEnterPath(_context_, _instance_);
}
KOALA_INTEROP_V2(CheckerContextEnterPath, KNativePointer, KNativePointer);

static KBoolean impl_CheckerContextExitPath(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_CheckerContext *>(instance);
    auto&& _result_ = GetImpl()->CheckerContextExitPath(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(CheckerContextExitPath, KBoolean, KNativePointer, KNativePointer);

static void impl_CheckerContextCheckTestSmartCastCondition(KNativePointer context, KNativePointer instance, KInt operatorType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_CheckerContext *>(instance);
    auto&& _operatorType_ = static_cast<Es2pandaTokenType>(operatorType);
    GetImpl()->CheckerContextCheckTestSmartCastCondition(_context_, _instance_, _operatorType_);
}
KOALA_INTEROP_V3(CheckerContextCheckTestSmartCastCondition, KNativePointer, KNativePointer, KInt);

static void impl_CheckerContextCheckIdentifierSmartCastCondition(KNativePointer context, KNativePointer instance, KNativePointer identifier)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_CheckerContext *>(instance);
    auto&& _identifier_ = reinterpret_cast<es2panda_AstNode *>(identifier);
    GetImpl()->CheckerContextCheckIdentifierSmartCastCondition(_context_, _instance_, _identifier_);
}
KOALA_INTEROP_V3(CheckerContextCheckIdentifierSmartCastCondition, KNativePointer, KNativePointer, KNativePointer);

static void impl_CheckerContextCheckUnarySmartCastCondition(KNativePointer context, KNativePointer instance, KNativePointer unaryExpression)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_CheckerContext *>(instance);
    auto&& _unaryExpression_ = reinterpret_cast<es2panda_AstNode *>(unaryExpression);
    GetImpl()->CheckerContextCheckUnarySmartCastCondition(_context_, _instance_, _unaryExpression_);
}
KOALA_INTEROP_V3(CheckerContextCheckUnarySmartCastCondition, KNativePointer, KNativePointer, KNativePointer);

static void impl_CheckerContextCheckBinarySmartCastCondition(KNativePointer context, KNativePointer instance, KNativePointer binaryExpression)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_CheckerContext *>(instance);
    auto&& _binaryExpression_ = reinterpret_cast<es2panda_AstNode *>(binaryExpression);
    GetImpl()->CheckerContextCheckBinarySmartCastCondition(_context_, _instance_, _binaryExpression_);
}
KOALA_INTEROP_V3(CheckerContextCheckBinarySmartCastCondition, KNativePointer, KNativePointer, KNativePointer);

static void impl_CheckerContextOnBreakStatement(KNativePointer context, KNativePointer instance, KNativePointer breakStatement)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_CheckerContext *>(instance);
    auto&& _breakStatement_ = reinterpret_cast<es2panda_AstNode *>(breakStatement);
    GetImpl()->CheckerContextOnBreakStatement(_context_, _instance_, _breakStatement_);
}
KOALA_INTEROP_V3(CheckerContextOnBreakStatement, KNativePointer, KNativePointer, KNativePointer);

static void impl_CheckerContextCombineBreakSmartCasts(KNativePointer context, KNativePointer instance, KNativePointer targetStatement)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_CheckerContext *>(instance);
    auto&& _targetStatement_ = reinterpret_cast<es2panda_AstNode *>(targetStatement);
    GetImpl()->CheckerContextCombineBreakSmartCasts(_context_, _instance_, _targetStatement_);
}
KOALA_INTEROP_V3(CheckerContextCombineBreakSmartCasts, KNativePointer, KNativePointer, KNativePointer);

static KInt impl_DeclTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Decl *>(instance);
    auto&& _result_ = GetImpl()->DeclTypeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(DeclTypeConst, KInt, KNativePointer, KNativePointer);

static KNativePointer impl_DeclNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Decl *>(instance);
    auto&& _result_ = GetImpl()->DeclNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(DeclNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_DeclNode(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Decl *>(instance);
    auto&& _result_ = GetImpl()->DeclNode(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(DeclNode, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_DeclNodeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Decl *>(instance);
    auto&& _result_ = GetImpl()->DeclNodeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(DeclNodeConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_DeclBindNode(KNativePointer context, KNativePointer instance, KNativePointer node)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Decl *>(instance);
    auto&& _node_ = reinterpret_cast<es2panda_AstNode *>(node);
    GetImpl()->DeclBindNode(_context_, _instance_, _node_);
}
KOALA_INTEROP_V3(DeclBindNode, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_DeclIsLetOrConstDeclConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Decl *>(instance);
    auto&& _result_ = GetImpl()->DeclIsLetOrConstDeclConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(DeclIsLetOrConstDeclConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_DeclPossibleTDZConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Decl *>(instance);
    auto&& _result_ = GetImpl()->DeclPossibleTDZConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(DeclPossibleTDZConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_CreateAnnotationDecl(KNativePointer context, KString& name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _result_ = GetImpl()->CreateAnnotationDecl(_context_, _name_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateAnnotationDecl, KNativePointer, KNativePointer, KString);

static KNativePointer impl_CreateAnnotationDecl1(KNativePointer context, KString& name, KNativePointer node)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _node_ = reinterpret_cast<es2panda_AstNode *>(node);
    auto&& _result_ = GetImpl()->CreateAnnotationDecl1(_context_, _name_.data(), _node_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateAnnotationDecl1, KNativePointer, KNativePointer, KString, KNativePointer);

static KNativePointer impl_CreateClassDecl(KNativePointer context, KString& name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _result_ = GetImpl()->CreateClassDecl(_context_, _name_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateClassDecl, KNativePointer, KNativePointer, KString);

static KNativePointer impl_CreateClassDecl1(KNativePointer context, KString& name, KNativePointer node)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _node_ = reinterpret_cast<es2panda_AstNode *>(node);
    auto&& _result_ = GetImpl()->CreateClassDecl1(_context_, _name_.data(), _node_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateClassDecl1, KNativePointer, KNativePointer, KString, KNativePointer);

static KNativePointer impl_CreateConstDecl(KNativePointer context, KString& name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _result_ = GetImpl()->CreateConstDecl(_context_, _name_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateConstDecl, KNativePointer, KNativePointer, KString);

static KNativePointer impl_CreateConstDecl1(KNativePointer context, KString& name, KNativePointer declNode)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _declNode_ = reinterpret_cast<es2panda_AstNode *>(declNode);
    auto&& _result_ = GetImpl()->CreateConstDecl1(_context_, _name_.data(), _declNode_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateConstDecl1, KNativePointer, KNativePointer, KString, KNativePointer);

static KNativePointer impl_CreateEnumDecl(KNativePointer context, KString& name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _result_ = GetImpl()->CreateEnumDecl(_context_, _name_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateEnumDecl, KNativePointer, KNativePointer, KString);

static KNativePointer impl_CreateEnumLiteralDecl(KNativePointer context, KString& name, KBoolean isConst)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _isConst_ = isConst;
    auto&& _result_ = GetImpl()->CreateEnumLiteralDecl(_context_, _name_.data(), _isConst_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateEnumLiteralDecl, KNativePointer, KNativePointer, KString, KBoolean);

static KNativePointer impl_CreateEnumLiteralDecl1(KNativePointer context, KString& name, KNativePointer declNode, KBoolean isConst)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _declNode_ = reinterpret_cast<es2panda_AstNode *>(declNode);
    auto&& _isConst_ = isConst;
    auto&& _result_ = GetImpl()->CreateEnumLiteralDecl1(_context_, _name_.data(), _declNode_, _isConst_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(CreateEnumLiteralDecl1, KNativePointer, KNativePointer, KString, KNativePointer, KBoolean);

static KBoolean impl_EnumLiteralDeclIsConstConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Decl *>(instance);
    auto&& _result_ = GetImpl()->EnumLiteralDeclIsConstConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(EnumLiteralDeclIsConstConst, KBoolean, KNativePointer, KNativePointer);

static void impl_EnumLiteralDeclBindScope(KNativePointer context, KNativePointer instance, KNativePointer scope)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Decl *>(instance);
    auto&& _scope_ = reinterpret_cast<es2panda_Scope *>(scope);
    GetImpl()->EnumLiteralDeclBindScope(_context_, _instance_, _scope_);
}
KOALA_INTEROP_V3(EnumLiteralDeclBindScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_EnumLiteralDeclScope(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Decl *>(instance);
    auto&& _result_ = GetImpl()->EnumLiteralDeclScope(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(EnumLiteralDeclScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateExportDecl(KNativePointer context, KString& exportName, KString& localName)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _exportName_ = MakeStringObject(exportName);
    auto&& _localName_ = MakeStringObject(localName);
    auto&& _result_ = GetImpl()->CreateExportDecl(_context_, _exportName_.data(), _localName_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateExportDecl, KNativePointer, KNativePointer, KString, KString);

static KNativePointer impl_CreateExportDecl1(KNativePointer context, KString& exportName, KString& localName, KNativePointer node)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _exportName_ = MakeStringObject(exportName);
    auto&& _localName_ = MakeStringObject(localName);
    auto&& _node_ = reinterpret_cast<es2panda_AstNode *>(node);
    auto&& _result_ = GetImpl()->CreateExportDecl1(_context_, _exportName_.data(), _localName_.data(), _node_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(CreateExportDecl1, KNativePointer, KNativePointer, KString, KString, KNativePointer);

static KNativePointer impl_ExportDeclExportNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Decl *>(instance);
    auto&& _result_ = GetImpl()->ExportDeclExportNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ExportDeclExportNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ExportDeclLocalNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Decl *>(instance);
    auto&& _result_ = GetImpl()->ExportDeclLocalNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ExportDeclLocalNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateImportDecl(KNativePointer context, KString& importName, KString& localName)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _importName_ = MakeStringObject(importName);
    auto&& _localName_ = MakeStringObject(localName);
    auto&& _result_ = GetImpl()->CreateImportDecl(_context_, _importName_.data(), _localName_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateImportDecl, KNativePointer, KNativePointer, KString, KString);

static KNativePointer impl_CreateImportDecl1(KNativePointer context, KString& importName, KString& localName, KNativePointer node)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _importName_ = MakeStringObject(importName);
    auto&& _localName_ = MakeStringObject(localName);
    auto&& _node_ = reinterpret_cast<es2panda_AstNode *>(node);
    auto&& _result_ = GetImpl()->CreateImportDecl1(_context_, _importName_.data(), _localName_.data(), _node_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(CreateImportDecl1, KNativePointer, KNativePointer, KString, KString, KNativePointer);

static KNativePointer impl_ImportDeclImportNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Decl *>(instance);
    auto&& _result_ = GetImpl()->ImportDeclImportNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ImportDeclImportNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ImportDeclLocalNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Decl *>(instance);
    auto&& _result_ = GetImpl()->ImportDeclLocalNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ImportDeclLocalNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateLabelDecl(KNativePointer context, KString& name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _result_ = GetImpl()->CreateLabelDecl(_context_, _name_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateLabelDecl, KNativePointer, KNativePointer, KString);

static KNativePointer impl_CreateLabelDecl1(KNativePointer context, KString& name, KNativePointer declNode)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _declNode_ = reinterpret_cast<es2panda_AstNode *>(declNode);
    auto&& _result_ = GetImpl()->CreateLabelDecl1(_context_, _name_.data(), _declNode_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateLabelDecl1, KNativePointer, KNativePointer, KString, KNativePointer);

static KNativePointer impl_CreateLetDecl(KNativePointer context, KString& name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _result_ = GetImpl()->CreateLetDecl(_context_, _name_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateLetDecl, KNativePointer, KNativePointer, KString);

static KNativePointer impl_CreateLetDecl1(KNativePointer context, KString& name, KNativePointer declNode)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _declNode_ = reinterpret_cast<es2panda_AstNode *>(declNode);
    auto&& _result_ = GetImpl()->CreateLetDecl1(_context_, _name_.data(), _declNode_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateLetDecl1, KNativePointer, KNativePointer, KString, KNativePointer);

static KNativePointer impl_CreateMethodDecl(KNativePointer context, KString& name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _result_ = GetImpl()->CreateMethodDecl(_context_, _name_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateMethodDecl, KNativePointer, KNativePointer, KString);

static KNativePointer impl_CreateNameSpaceDecl(KNativePointer context, KString& name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _result_ = GetImpl()->CreateNameSpaceDecl(_context_, _name_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateNameSpaceDecl, KNativePointer, KNativePointer, KString);

static KNativePointer impl_CreateParameterDecl(KNativePointer context, KString& name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _result_ = GetImpl()->CreateParameterDecl(_context_, _name_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateParameterDecl, KNativePointer, KNativePointer, KString);

static KNativePointer impl_CreatePropertyDecl(KNativePointer context, KString& name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _result_ = GetImpl()->CreatePropertyDecl(_context_, _name_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreatePropertyDecl, KNativePointer, KNativePointer, KString);

static KNativePointer impl_CreateReadonlyDecl(KNativePointer context, KString& name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _result_ = GetImpl()->CreateReadonlyDecl(_context_, _name_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateReadonlyDecl, KNativePointer, KNativePointer, KString);

static KNativePointer impl_CreateReadonlyDecl1(KNativePointer context, KString& name, KNativePointer declNode)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _declNode_ = reinterpret_cast<es2panda_AstNode *>(declNode);
    auto&& _result_ = GetImpl()->CreateReadonlyDecl1(_context_, _name_.data(), _declNode_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateReadonlyDecl1, KNativePointer, KNativePointer, KString, KNativePointer);

static KNativePointer impl_CreateTypeAliasDecl(KNativePointer context, KString& name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _result_ = GetImpl()->CreateTypeAliasDecl(_context_, _name_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateTypeAliasDecl, KNativePointer, KNativePointer, KString);

static KNativePointer impl_CreateTypeAliasDecl1(KNativePointer context, KString& name, KNativePointer node)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _node_ = reinterpret_cast<es2panda_AstNode *>(node);
    auto&& _result_ = GetImpl()->CreateTypeAliasDecl1(_context_, _name_.data(), _node_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateTypeAliasDecl1, KNativePointer, KNativePointer, KString, KNativePointer);

static KNativePointer impl_CreateTypeParameterDecl(KNativePointer context, KString& name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _result_ = GetImpl()->CreateTypeParameterDecl(_context_, _name_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateTypeParameterDecl, KNativePointer, KNativePointer, KString);

static KNativePointer impl_CreateVarDecl(KNativePointer context, KString& name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _result_ = GetImpl()->CreateVarDecl(_context_, _name_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateVarDecl, KNativePointer, KNativePointer, KString);

static KNativePointer impl_CreateFunctionDecl(KNativePointer context, KString& name, KNativePointer node)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _node_ = reinterpret_cast<es2panda_AstNode *>(node);
    auto&& _result_ = GetImpl()->CreateFunctionDecl(_context_, _name_.data(), _node_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateFunctionDecl, KNativePointer, KNativePointer, KString, KNativePointer);

static KNativePointer impl_CreateInterfaceDecl(KNativePointer context, KString& name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _result_ = GetImpl()->CreateInterfaceDecl(_context_, _name_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateInterfaceDecl, KNativePointer, KNativePointer, KString);

static KNativePointer impl_CreateInterfaceDecl1(KNativePointer context, KString& name, KNativePointer declNode)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _declNode_ = reinterpret_cast<es2panda_AstNode *>(declNode);
    auto&& _result_ = GetImpl()->CreateInterfaceDecl1(_context_, _name_.data(), _declNode_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateInterfaceDecl1, KNativePointer, KNativePointer, KString, KNativePointer);

static void impl_ETSBinderResolveReferenceForScope(KNativePointer context, KNativePointer node, KNativePointer scope)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _node_ = reinterpret_cast<es2panda_AstNode *>(node);
    auto&& _scope_ = reinterpret_cast<es2panda_Scope *>(scope);
    GetImpl()->ETSBinderResolveReferenceForScope(_context_, _node_, _scope_);
}
KOALA_INTEROP_V3(ETSBinderResolveReferenceForScope, KNativePointer, KNativePointer, KNativePointer);

static void impl_ETSBinderResolveReferencesForScope(KNativePointer context, KNativePointer parent, KNativePointer scope)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _parent_ = reinterpret_cast<es2panda_AstNode *>(parent);
    auto&& _scope_ = reinterpret_cast<es2panda_Scope *>(scope);
    GetImpl()->ETSBinderResolveReferencesForScope(_context_, _parent_, _scope_);
}
KOALA_INTEROP_V3(ETSBinderResolveReferencesForScope, KNativePointer, KNativePointer, KNativePointer);

static void impl_ETSBinderResolveReferencesForScopeWithContext(KNativePointer context, KNativePointer node, KNativePointer scope)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _node_ = reinterpret_cast<es2panda_AstNode *>(node);
    auto&& _scope_ = reinterpret_cast<es2panda_Scope *>(scope);
    GetImpl()->ETSBinderResolveReferencesForScopeWithContext(_context_, _node_, _scope_);
}
KOALA_INTEROP_V3(ETSBinderResolveReferencesForScopeWithContext, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSParserGetGlobalProgramAbsName(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->ETSParserGetGlobalProgramAbsName(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(ETSParserGetGlobalProgramAbsName, KNativePointer, KNativePointer);

static KNativePointer impl_ETSParserFormattingFileName(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->ETSParserFormattingFileName(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(ETSParserFormattingFileName, KNativePointer, KNativePointer);

static KNativePointer impl_ETSParserCreateExpression(KNativePointer context, KString& sourceCode, KInt flags)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _sourceCode_ = MakeStringObject(sourceCode);
    auto&& _flags_ = static_cast<Es2pandaExpressionParseFlags>(flags);
    auto&& _result_ = GetImpl()->ETSParserCreateExpression(_context_, _sourceCode_.data(), _flags_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(ETSParserCreateExpression, KNativePointer, KNativePointer, KString, KInt);

static KNativePointer impl_ETSParserParseTopLevelAnnotation(KNativePointer context, KInt memberModifiers)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _memberModifiers_ = static_cast<Es2pandaModifierFlags>(memberModifiers);
    auto&& _result_ = GetImpl()->ETSParserParseTopLevelAnnotation(_context_, _memberModifiers_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSParserParseTopLevelAnnotation, KNativePointer, KNativePointer, KInt);

static KUInt impl_ETSParserGetNamespaceNestedRank(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->ETSParserGetNamespaceNestedRank(_context_);
    return _result_;
}
KOALA_INTEROP_1(ETSParserGetNamespaceNestedRank, KUInt, KNativePointer);

static void impl_ETSParserIncrementNamespaceNestedRank(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    GetImpl()->ETSParserIncrementNamespaceNestedRank(_context_);
}
KOALA_INTEROP_V1(ETSParserIncrementNamespaceNestedRank, KNativePointer);

static void impl_ETSParserDecrementNamespaceNestedRank(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    GetImpl()->ETSParserDecrementNamespaceNestedRank(_context_);
}
KOALA_INTEROP_V1(ETSParserDecrementNamespaceNestedRank, KNativePointer);

static KNativePointer impl_FunctionSignatureTypeParams(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_FunctionSignature *>(instance);
    auto&& _result_ = GetImpl()->FunctionSignatureTypeParams(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(FunctionSignatureTypeParams, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_FunctionSignatureTypeParamsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_FunctionSignature *>(instance);
    auto&& _result_ = GetImpl()->FunctionSignatureTypeParamsConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(FunctionSignatureTypeParamsConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_FunctionSignatureReturnType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_FunctionSignature *>(instance);
    auto&& _result_ = GetImpl()->FunctionSignatureReturnType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(FunctionSignatureReturnType, KNativePointer, KNativePointer, KNativePointer);

static void impl_FunctionSignatureSetReturnType(KNativePointer context, KNativePointer instance, KNativePointer type)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_FunctionSignature *>(instance);
    auto&& _type_ = reinterpret_cast<es2panda_AstNode *>(type);
    GetImpl()->FunctionSignatureSetReturnType(_context_, _instance_, _type_);
}
KOALA_INTEROP_V3(FunctionSignatureSetReturnType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_FunctionSignatureReturnTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_FunctionSignature *>(instance);
    auto&& _result_ = GetImpl()->FunctionSignatureReturnTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(FunctionSignatureReturnTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_FunctionSignatureClone(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_FunctionSignature *>(instance);
    auto&& _result_ = GetImpl()->FunctionSignatureClone(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(FunctionSignatureClone, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_FunctionSignatureHasReceiverConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_FunctionSignature *>(instance);
    auto&& _result_ = GetImpl()->FunctionSignatureHasReceiverConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(FunctionSignatureHasReceiverConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_CreateGlobalTypesHolder(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateGlobalTypesHolder(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateGlobalTypesHolder, KNativePointer, KNativePointer);

static void impl_GlobalTypesHolderAddETSEscompatLayer(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    GetImpl()->GlobalTypesHolderAddETSEscompatLayer(_context_, _instance_);
}
KOALA_INTEROP_V2(GlobalTypesHolderAddETSEscompatLayer, KNativePointer, KNativePointer);

static void impl_GlobalTypesHolderAddEtsSpecificTypes(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    GetImpl()->GlobalTypesHolderAddEtsSpecificTypes(_context_, _instance_);
}
KOALA_INTEROP_V2(GlobalTypesHolderAddEtsSpecificTypes, KNativePointer, KNativePointer);

static void impl_GlobalTypesHolderAddEtsSpecificBuiltinTypes(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    GetImpl()->GlobalTypesHolderAddEtsSpecificBuiltinTypes(_context_, _instance_);
}
KOALA_INTEROP_V2(GlobalTypesHolderAddEtsSpecificBuiltinTypes, KNativePointer, KNativePointer);

static void impl_GlobalTypesHolderAddTSSpecificTypes(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    GetImpl()->GlobalTypesHolderAddTSSpecificTypes(_context_, _instance_);
}
KOALA_INTEROP_V2(GlobalTypesHolderAddTSSpecificTypes, KNativePointer, KNativePointer);

static void impl_GlobalTypesHolderAddFunctionTypes(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    GetImpl()->GlobalTypesHolderAddFunctionTypes(_context_, _instance_);
}
KOALA_INTEROP_V2(GlobalTypesHolderAddFunctionTypes, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalNumberType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalNumberType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalNumberType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalAnyType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalAnyType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalAnyType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalStringType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalStringType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalStringType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalBooleanType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalBooleanType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalBooleanType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalVoidType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalVoidType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalVoidType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalNullType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalNullType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalNullType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalUndefinedType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalUndefinedType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalUndefinedType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalUnknownType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalUnknownType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalUnknownType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalNeverType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalNeverType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalNeverType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalNonPrimitiveType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalNonPrimitiveType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalNonPrimitiveType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalBigintType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalBigintType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalBigintType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalFalseType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalFalseType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalFalseType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalTrueType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalTrueType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalTrueType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalNumberOrBigintType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalNumberOrBigintType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalNumberOrBigintType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalStringOrNumberType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalStringOrNumberType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalStringOrNumberType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalZeroType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalZeroType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalZeroType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalEmptyStringType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalEmptyStringType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalEmptyStringType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalZeroBigintType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalZeroBigintType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalZeroBigintType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalPrimitiveType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalPrimitiveType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalPrimitiveType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalEmptyTupleType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalEmptyTupleType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalEmptyTupleType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalEmptyObjectType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalEmptyObjectType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalEmptyObjectType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalResolvingReturnType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalResolvingReturnType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalResolvingReturnType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalErrorType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalErrorType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalErrorType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalByteType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalByteType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalByteType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalShortType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalShortType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalShortType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalIntType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalIntType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalIntType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalLongType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalLongType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalLongType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalFloatType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalFloatType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalFloatType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalDoubleType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalDoubleType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalDoubleType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalCharType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalCharType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalCharType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalETSBooleanType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalETSBooleanType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalETSBooleanType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalETSStringLiteralType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalETSStringLiteralType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalETSStringLiteralType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalETSVoidType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalETSVoidType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalETSVoidType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalETSObjectType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalETSObjectType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalETSObjectType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalETSNullType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalETSNullType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalETSNullType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalETSUndefinedType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalETSUndefinedType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalETSUndefinedType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalETSNeverType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalETSNeverType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalETSNeverType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalETSNullishType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalETSNullishType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalETSNullishType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalETSNullishObjectType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalETSNullishObjectType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalETSNullishObjectType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalWildcardType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalWildcardType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalWildcardType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalETSBooleanBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalETSBooleanBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalETSBooleanBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalByteBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalByteBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalByteBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalCharBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalCharBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalCharBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalComparableBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalComparableBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalComparableBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalConsoleBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalConsoleBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalConsoleBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalDoubleBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalDoubleBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalDoubleBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalExceptionBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalExceptionBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalExceptionBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalFloatBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalFloatBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalFloatBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalFloatingBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalFloatingBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalFloatingBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalIntegerBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalIntegerBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalIntegerBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalIntegralBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalIntegralBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalIntegralBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalLongBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalLongBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalLongBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalErrorBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalErrorBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalErrorBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalRuntimeBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalRuntimeBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalRuntimeBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalShortBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalShortBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalShortBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalStackTraceElementBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalStackTraceElementBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalStackTraceElementBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalStackTraceBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalStackTraceBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalStackTraceBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalArrayIndexOutOfBoundsErrorBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalArrayIndexOutOfBoundsErrorBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalArrayIndexOutOfBoundsErrorBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalArithmeticErrorBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalArithmeticErrorBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalArithmeticErrorBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalClassCastErrorBuiltinTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalClassCastErrorBuiltinTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalClassCastErrorBuiltinTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalETSStringBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalETSStringBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalETSStringBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalETSBigIntBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalETSBigIntBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalETSBigIntBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalETSBigIntLiteralType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalETSBigIntLiteralType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalETSBigIntLiteralType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalStringBuilderBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalStringBuilderBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalStringBuilderBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalTypeBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalTypeBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalTypeBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalTypesBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalTypesBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalTypesBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalPromiseBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalPromiseBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalPromiseBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalBoxBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalBoxBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalBoxBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalBooleanBoxBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalBooleanBoxBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalBooleanBoxBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalByteBoxBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalByteBoxBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalByteBoxBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalCharBoxBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalCharBoxBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalCharBoxBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalShortBoxBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalShortBoxBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalShortBoxBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalIntBoxBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalIntBoxBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalIntBoxBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalLongBoxBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalLongBoxBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalLongBoxBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalFloatBoxBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalFloatBoxBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalFloatBoxBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalDoubleBoxBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalDoubleBoxBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalDoubleBoxBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KUInt impl_GlobalTypesHolderVariadicFunctionTypeThreshold(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderVariadicFunctionTypeThreshold(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(GlobalTypesHolderVariadicFunctionTypeThreshold, KUInt, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalFunctionBuiltinType(KNativePointer context, KNativePointer instance, KUInt nargs, KInt flags)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _nargs_ = nargs;
    auto&& _flags_ = static_cast<Es2pandaScriptFunctionFlags>(flags);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalFunctionBuiltinType(_context_, _instance_, _nargs_, _flags_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(GlobalTypesHolderGlobalFunctionBuiltinType, KNativePointer, KNativePointer, KNativePointer, KUInt, KInt);

static KNativePointer impl_GlobalTypesHolderGlobalArrayBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalArrayBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalArrayBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalAssertionErrorBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalAssertionErrorBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalAssertionErrorBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalDivideByZeroErrorBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalDivideByZeroErrorBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalDivideByZeroErrorBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalNullPointerErrorBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalNullPointerErrorBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalNullPointerErrorBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalUncaughtExceptionErrorBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalUncaughtExceptionErrorBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalUncaughtExceptionErrorBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalMapBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalMapBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalMapBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalRegExpBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalRegExpBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalRegExpBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalSetBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalSetBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalSetBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalJSRuntimeBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalJSRuntimeBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalJSRuntimeBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalJSValueBuiltinType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalJSValueBuiltinType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalJSValueBuiltinType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_GlobalTypesHolderGlobalTypeError(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _result_ = GetImpl()->GlobalTypesHolderGlobalTypeError(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(GlobalTypesHolderGlobalTypeError, KNativePointer, KNativePointer, KNativePointer);

static void impl_GlobalTypesHolderInitializeBuiltin(KNativePointer context, KNativePointer instance, KString& name, KNativePointer type)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(instance);
    auto&& _name_ = MakeStringObject(name);
    auto&& _type_ = reinterpret_cast<es2panda_Type *>(type);
    GetImpl()->GlobalTypesHolderInitializeBuiltin(_context_, _instance_, _name_.data(), _type_);
}
KOALA_INTEROP_V4(GlobalTypesHolderInitializeBuiltin, KNativePointer, KNativePointer, KString, KNativePointer);

static KNativePointer impl_ImportSourceSourceConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_ImportSource *>(instance);
    auto&& _result_ = GetImpl()->ImportSourceSourceConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ImportSourceSourceConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ImportSourceSource(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_ImportSource *>(instance);
    auto&& _result_ = GetImpl()->ImportSourceSource(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ImportSourceSource, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ImportSourceResolvedSourceConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_ImportSource *>(instance);
    auto&& _result_ = GetImpl()->ImportSourceResolvedSourceConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ImportSourceResolvedSourceConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ImportSourceResolvedSource(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_ImportSource *>(instance);
    auto&& _result_ = GetImpl()->ImportSourceResolvedSource(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ImportSourceResolvedSource, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ImportSourceHasDeclConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_ImportSource *>(instance);
    auto&& _result_ = GetImpl()->ImportSourceHasDeclConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ImportSourceHasDeclConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_CreateRecordTable(KNativePointer context, KInt flags)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _flags_ = static_cast<Es2pandaRecordTableFlags>(flags);
    auto&& _result_ = GetImpl()->CreateRecordTable(_context_, _flags_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateRecordTable, KNativePointer, KNativePointer, KInt);

static KBoolean impl_RecordTableIsExternalConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_RecordTable *>(instance);
    auto&& _result_ = GetImpl()->RecordTableIsExternalConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(RecordTableIsExternalConst, KBoolean, KNativePointer, KNativePointer);

static void impl_RecordTableSetClassDefinition(KNativePointer context, KNativePointer instance, KNativePointer classDefinition)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_RecordTable *>(instance);
    auto&& _classDefinition_ = reinterpret_cast<es2panda_AstNode *>(classDefinition);
    GetImpl()->RecordTableSetClassDefinition(_context_, _instance_, _classDefinition_);
}
KOALA_INTEROP_V3(RecordTableSetClassDefinition, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_RecordTableClassDefinition(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_RecordTable *>(instance);
    auto&& _result_ = GetImpl()->RecordTableClassDefinition(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(RecordTableClassDefinition, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_RecordTableClassDefinitionConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_RecordTable *>(instance);
    auto&& _result_ = GetImpl()->RecordTableClassDefinitionConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(RecordTableClassDefinitionConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_RecordTableSetInterfaceDeclaration(KNativePointer context, KNativePointer instance, KNativePointer interfaceDeclaration)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_RecordTable *>(instance);
    auto&& _interfaceDeclaration_ = reinterpret_cast<es2panda_AstNode *>(interfaceDeclaration);
    GetImpl()->RecordTableSetInterfaceDeclaration(_context_, _instance_, _interfaceDeclaration_);
}
KOALA_INTEROP_V3(RecordTableSetInterfaceDeclaration, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_RecordTableInterfaceDeclaration(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_RecordTable *>(instance);
    auto&& _result_ = GetImpl()->RecordTableInterfaceDeclaration(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(RecordTableInterfaceDeclaration, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_RecordTableInterfaceDeclarationConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_RecordTable *>(instance);
    auto&& _result_ = GetImpl()->RecordTableInterfaceDeclarationConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(RecordTableInterfaceDeclarationConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_RecordTableSetAnnotationDeclaration(KNativePointer context, KNativePointer instance, KNativePointer annotationDeclaration)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_RecordTable *>(instance);
    auto&& _annotationDeclaration_ = reinterpret_cast<es2panda_AstNode *>(annotationDeclaration);
    GetImpl()->RecordTableSetAnnotationDeclaration(_context_, _instance_, _annotationDeclaration_);
}
KOALA_INTEROP_V3(RecordTableSetAnnotationDeclaration, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_RecordTableAnnotationDeclaration(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_RecordTable *>(instance);
    auto&& _result_ = GetImpl()->RecordTableAnnotationDeclaration(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(RecordTableAnnotationDeclaration, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_RecordTableAnnotationDeclarationConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_RecordTable *>(instance);
    auto&& _result_ = GetImpl()->RecordTableAnnotationDeclarationConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(RecordTableAnnotationDeclarationConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_RecordTableSetProgram(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_RecordTable *>(instance);
    GetImpl()->RecordTableSetProgram(_context_, _instance_);
}
KOALA_INTEROP_V2(RecordTableSetProgram, KNativePointer, KNativePointer);

static KNativePointer impl_RecordTableRecordNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_RecordTable *>(instance);
    auto&& _result_ = GetImpl()->RecordTableRecordNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(RecordTableRecordNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateResolveResult(KNativePointer context, KNativePointer v, KInt kind)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _v_ = reinterpret_cast<es2panda_Variable *>(v);
    auto&& _kind_ = static_cast<Es2pandaResolvedKind>(kind);
    auto&& _result_ = GetImpl()->CreateResolveResult(_context_, _v_, _kind_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateResolveResult, KNativePointer, KNativePointer, KNativePointer, KInt);

static KNativePointer impl_ResolveResultVariable(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_ResolveResult *>(instance);
    auto&& _result_ = GetImpl()->ResolveResultVariable(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ResolveResultVariable, KNativePointer, KNativePointer, KNativePointer);

static KInt impl_ResolveResultKind(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_ResolveResult *>(instance);
    auto&& _result_ = GetImpl()->ResolveResultKind(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ResolveResultKind, KInt, KNativePointer, KNativePointer);

static KInt impl_ScopeTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeTypeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScopeTypeConst, KInt, KNativePointer, KNativePointer);

static KBoolean impl_ScopeIsVariableScopeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeIsVariableScopeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScopeIsVariableScopeConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ScopeIsFunctionVariableScopeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeIsFunctionVariableScopeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ScopeIsFunctionVariableScopeConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_ScopeAsFunctionVariableScope(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeAsFunctionVariableScope(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ScopeAsFunctionVariableScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ScopeAsFunctionVariableScopeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeAsFunctionVariableScopeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ScopeAsFunctionVariableScopeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ScopeAsVariableScope(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeAsVariableScope(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ScopeAsVariableScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ScopeAsVariableScopeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeAsVariableScopeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ScopeAsVariableScopeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ScopeEnclosingVariableScope(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeEnclosingVariableScope(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ScopeEnclosingVariableScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ScopeEnclosingVariableScopeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeEnclosingVariableScopeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ScopeEnclosingVariableScopeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ScopeEnclosingClassScope(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeEnclosingClassScope(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ScopeEnclosingClassScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ScopeEnclosingClassScopeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeEnclosingClassScopeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ScopeEnclosingClassScopeConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_ScopeAddFlag(KNativePointer context, KNativePointer instance, KInt flag)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _flag_ = static_cast<Es2pandaScopeFlags>(flag);
    GetImpl()->ScopeAddFlag(_context_, _instance_, _flag_);
}
KOALA_INTEROP_V3(ScopeAddFlag, KNativePointer, KNativePointer, KInt);

static void impl_ScopeClearFlag(KNativePointer context, KNativePointer instance, KInt flag)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _flag_ = static_cast<Es2pandaScopeFlags>(flag);
    GetImpl()->ScopeClearFlag(_context_, _instance_, _flag_);
}
KOALA_INTEROP_V3(ScopeClearFlag, KNativePointer, KNativePointer, KInt);

static KBoolean impl_ScopeHasFlagConst(KNativePointer context, KNativePointer instance, KInt flag)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _flag_ = static_cast<Es2pandaScopeFlags>(flag);
    auto&& _result_ = GetImpl()->ScopeHasFlagConst(_context_, _instance_, _flag_);
    return _result_;
}
KOALA_INTEROP_3(ScopeHasFlagConst, KBoolean, KNativePointer, KNativePointer, KInt);

static void impl_ScopeSetParent(KNativePointer context, KNativePointer instance, KNativePointer parent)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _parent_ = reinterpret_cast<es2panda_Scope *>(parent);
    GetImpl()->ScopeSetParent(_context_, _instance_, _parent_);
}
KOALA_INTEROP_V3(ScopeSetParent, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ScopeParent(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeParent(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ScopeParent, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ScopeParentConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeParentConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ScopeParentConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ScopeScopeStartConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeScopeStartConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ScopeScopeStartConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ScopeScopeEndConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeScopeEndConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ScopeScopeEndConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_ScopeSetScopeStart(KNativePointer context, KNativePointer instance, KNativePointer ins)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _ins_ = reinterpret_cast<es2panda_IRNode *>(ins);
    GetImpl()->ScopeSetScopeStart(_context_, _instance_, _ins_);
}
KOALA_INTEROP_V3(ScopeSetScopeStart, KNativePointer, KNativePointer, KNativePointer);

static void impl_ScopeSetScopeEnd(KNativePointer context, KNativePointer instance, KNativePointer ins)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _ins_ = reinterpret_cast<es2panda_IRNode *>(ins);
    GetImpl()->ScopeSetScopeEnd(_context_, _instance_, _ins_);
}
KOALA_INTEROP_V3(ScopeSetScopeEnd, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ScopeNode(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeNode(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ScopeNode, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ScopeNodeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeNodeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ScopeNodeConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_ScopeBindNode(KNativePointer context, KNativePointer instance, KNativePointer node)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _node_ = reinterpret_cast<es2panda_AstNode *>(node);
    GetImpl()->ScopeBindNode(_context_, _instance_, _node_);
}
KOALA_INTEROP_V3(ScopeBindNode, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ScopeFindLocalConst(KNativePointer context, KNativePointer instance, KString& name, KInt options)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _name_ = MakeStringObject(name);
    auto&& _options_ = static_cast<Es2pandaResolveBindingOptions>(options);
    auto&& _result_ = GetImpl()->ScopeFindLocalConst(_context_, _instance_, _name_.data(), _options_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(ScopeFindLocalConst, KNativePointer, KNativePointer, KNativePointer, KString, KInt);

static KBoolean impl_ScopeIsSuperscopeOfConst(KNativePointer context, KNativePointer instance, KNativePointer subscope)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _subscope_ = reinterpret_cast<es2panda_Scope *>(subscope);
    auto&& _result_ = GetImpl()->ScopeIsSuperscopeOfConst(_context_, _instance_, _subscope_);
    return _result_;
}
KOALA_INTEROP_3(ScopeIsSuperscopeOfConst, KBoolean, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ScopeFind(KNativePointer context, KNativePointer instance, KString& name, KInt options)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _name_ = MakeStringObject(name);
    auto&& _options_ = static_cast<Es2pandaResolveBindingOptions>(options);
    auto&& _result_ = GetImpl()->ScopeFind(_context_, _instance_, _name_.data(), _options_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(ScopeFind, KNativePointer, KNativePointer, KNativePointer, KString, KInt);

static KNativePointer impl_ScopeFindDeclConst(KNativePointer context, KNativePointer instance, KString& name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _name_ = MakeStringObject(name);
    auto&& _result_ = GetImpl()->ScopeFindDeclConst(_context_, _instance_, _name_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_3(ScopeFindDeclConst, KNativePointer, KNativePointer, KNativePointer, KString);

static KBoolean impl_ScopeIsVariableScope(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeIsVariableScope(_instance_);
    return _result_;
}
KOALA_INTEROP_1(ScopeIsVariableScope, KBoolean, KNativePointer);

static KBoolean impl_ScopeIsParamScope(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeIsParamScope(_instance_);
    return _result_;
}
KOALA_INTEROP_1(ScopeIsParamScope, KBoolean, KNativePointer);

static KBoolean impl_ScopeIsCatchParamScope(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeIsCatchParamScope(_instance_);
    return _result_;
}
KOALA_INTEROP_1(ScopeIsCatchParamScope, KBoolean, KNativePointer);

static KBoolean impl_ScopeIsFunctionParamScope(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeIsFunctionParamScope(_instance_);
    return _result_;
}
KOALA_INTEROP_1(ScopeIsFunctionParamScope, KBoolean, KNativePointer);

static KBoolean impl_ScopeIsCatchScope(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeIsCatchScope(_instance_);
    return _result_;
}
KOALA_INTEROP_1(ScopeIsCatchScope, KBoolean, KNativePointer);

static KBoolean impl_ScopeIsClassScope(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeIsClassScope(_instance_);
    return _result_;
}
KOALA_INTEROP_1(ScopeIsClassScope, KBoolean, KNativePointer);

static KBoolean impl_ScopeIsAnnotationScope(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeIsAnnotationScope(_instance_);
    return _result_;
}
KOALA_INTEROP_1(ScopeIsAnnotationScope, KBoolean, KNativePointer);

static KBoolean impl_ScopeIsAnnotationParamScope(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeIsAnnotationParamScope(_instance_);
    return _result_;
}
KOALA_INTEROP_1(ScopeIsAnnotationParamScope, KBoolean, KNativePointer);

static KBoolean impl_ScopeIsLocalScope(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeIsLocalScope(_instance_);
    return _result_;
}
KOALA_INTEROP_1(ScopeIsLocalScope, KBoolean, KNativePointer);

static KBoolean impl_ScopeIsLocalScopeWithTypeAlias(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeIsLocalScopeWithTypeAlias(_instance_);
    return _result_;
}
KOALA_INTEROP_1(ScopeIsLocalScopeWithTypeAlias, KBoolean, KNativePointer);

static KBoolean impl_ScopeIsLoopScope(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeIsLoopScope(_instance_);
    return _result_;
}
KOALA_INTEROP_1(ScopeIsLoopScope, KBoolean, KNativePointer);

static KBoolean impl_ScopeIsLoopDeclarationScope(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeIsLoopDeclarationScope(_instance_);
    return _result_;
}
KOALA_INTEROP_1(ScopeIsLoopDeclarationScope, KBoolean, KNativePointer);

static KBoolean impl_ScopeIsFunctionScope(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeIsFunctionScope(_instance_);
    return _result_;
}
KOALA_INTEROP_1(ScopeIsFunctionScope, KBoolean, KNativePointer);

static KBoolean impl_ScopeIsGlobalScope(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeIsGlobalScope(_instance_);
    return _result_;
}
KOALA_INTEROP_1(ScopeIsGlobalScope, KBoolean, KNativePointer);

static KBoolean impl_ScopeIsModuleScope(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ScopeIsModuleScope(_instance_);
    return _result_;
}
KOALA_INTEROP_1(ScopeIsModuleScope, KBoolean, KNativePointer);

static KNativePointer impl_CreateLocalScope(KNativePointer context, KNativePointer parent)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _parent_ = reinterpret_cast<es2panda_Scope *>(parent);
    auto&& _result_ = GetImpl()->CreateLocalScope(_context_, _parent_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateLocalScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateLocalScope1(KNativePointer context, KNativePointer parent, KInt flags)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _parent_ = reinterpret_cast<es2panda_Scope *>(parent);
    auto&& _flags_ = static_cast<Es2pandaScopeFlags>(flags);
    auto&& _result_ = GetImpl()->CreateLocalScope1(_context_, _parent_, _flags_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateLocalScope1, KNativePointer, KNativePointer, KNativePointer, KInt);

static KUInt impl_VariableScopeNextSlot(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->VariableScopeNextSlot(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(VariableScopeNextSlot, KUInt, KNativePointer, KNativePointer);

static KUInt impl_VariableScopeLexicalSlotsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->VariableScopeLexicalSlotsConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(VariableScopeLexicalSlotsConst, KUInt, KNativePointer, KNativePointer);

static KBoolean impl_VariableScopeNeedLexEnvConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->VariableScopeNeedLexEnvConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(VariableScopeNeedLexEnvConst, KBoolean, KNativePointer, KNativePointer);

static KUInt impl_VariableScopeEvalBindingsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->VariableScopeEvalBindingsConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(VariableScopeEvalBindingsConst, KUInt, KNativePointer, KNativePointer);

static void impl_VariableScopeCheckDirectEval(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    GetImpl()->VariableScopeCheckDirectEval(_context_, _instance_);
}
KOALA_INTEROP_V2(VariableScopeCheckDirectEval, KNativePointer, KNativePointer);

static KNativePointer impl_CreateLocalScopeWithTypeAlias(KNativePointer context, KNativePointer parent)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _parent_ = reinterpret_cast<es2panda_Scope *>(parent);
    auto&& _result_ = GetImpl()->CreateLocalScopeWithTypeAlias(_context_, _parent_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateLocalScopeWithTypeAlias, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateLocalScopeWithTypeAlias1(KNativePointer context, KNativePointer parent, KInt flags)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _parent_ = reinterpret_cast<es2panda_Scope *>(parent);
    auto&& _flags_ = static_cast<Es2pandaScopeFlags>(flags);
    auto&& _result_ = GetImpl()->CreateLocalScopeWithTypeAlias1(_context_, _parent_, _flags_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateLocalScopeWithTypeAlias1, KNativePointer, KNativePointer, KNativePointer, KInt);

static KNativePointer impl_LocalScopeWithTypeAliasTypeAliasScopeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->LocalScopeWithTypeAliasTypeAliasScopeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(LocalScopeWithTypeAliasTypeAliasScopeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_LocalScopeWithTypeAliasTypeAliasScope(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->LocalScopeWithTypeAliasTypeAliasScope(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(LocalScopeWithTypeAliasTypeAliasScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateAnnotationParamScope(KNativePointer context, KNativePointer parent)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _parent_ = reinterpret_cast<es2panda_Scope *>(parent);
    auto&& _result_ = GetImpl()->CreateAnnotationParamScope(_context_, _parent_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateAnnotationParamScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateCatchParamScope(KNativePointer context, KNativePointer parent)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _parent_ = reinterpret_cast<es2panda_Scope *>(parent);
    auto&& _result_ = GetImpl()->CreateCatchParamScope(_context_, _parent_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateCatchParamScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateFunctionParamScope(KNativePointer context, KNativePointer parent)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _parent_ = reinterpret_cast<es2panda_Scope *>(parent);
    auto&& _result_ = GetImpl()->CreateFunctionParamScope(_context_, _parent_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateFunctionParamScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_FunctionParamScopeGetFunctionScopeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->FunctionParamScopeGetFunctionScopeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(FunctionParamScopeGetFunctionScopeConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_FunctionParamScopeBindFunctionScope(KNativePointer context, KNativePointer instance, KNativePointer funcScope)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _funcScope_ = reinterpret_cast<es2panda_Scope *>(funcScope);
    GetImpl()->FunctionParamScopeBindFunctionScope(_context_, _instance_, _funcScope_);
}
KOALA_INTEROP_V3(FunctionParamScopeBindFunctionScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_FunctionParamScopeNameVarConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->FunctionParamScopeNameVarConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(FunctionParamScopeNameVarConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_FunctionParamScopeBindName(KNativePointer context, KNativePointer instance, KString& name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _name_ = MakeStringObject(name);
    GetImpl()->FunctionParamScopeBindName(_context_, _instance_, _name_.data());
}
KOALA_INTEROP_V3(FunctionParamScopeBindName, KNativePointer, KNativePointer, KString);

static KNativePointer impl_CreateLoopDeclarationScope(KNativePointer context, KNativePointer parent)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _parent_ = reinterpret_cast<es2panda_Scope *>(parent);
    auto&& _result_ = GetImpl()->CreateLoopDeclarationScope(_context_, _parent_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateLoopDeclarationScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_LoopDeclarationScopeInitScope(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->LoopDeclarationScopeInitScope(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(LoopDeclarationScopeInitScope, KNativePointer, KNativePointer, KNativePointer);

static void impl_LoopDeclarationScopeConvertToVariableScope(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    GetImpl()->LoopDeclarationScopeConvertToVariableScope(_context_, _instance_);
}
KOALA_INTEROP_V2(LoopDeclarationScopeConvertToVariableScope, KNativePointer, KNativePointer);

static KNativePointer impl_CreateLoopScope(KNativePointer context, KNativePointer parent)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _parent_ = reinterpret_cast<es2panda_Scope *>(parent);
    auto&& _result_ = GetImpl()->CreateLoopScope(_context_, _parent_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateLoopScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_LoopScopeDeclScope(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->LoopScopeDeclScope(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(LoopScopeDeclScope, KNativePointer, KNativePointer, KNativePointer);

static void impl_LoopScopeBindDecls(KNativePointer context, KNativePointer instance, KNativePointer declScope)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _declScope_ = reinterpret_cast<es2panda_Scope *>(declScope);
    GetImpl()->LoopScopeBindDecls(_context_, _instance_, _declScope_);
}
KOALA_INTEROP_V3(LoopScopeBindDecls, KNativePointer, KNativePointer, KNativePointer);

static void impl_LoopScopeConvertToVariableScope(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    GetImpl()->LoopScopeConvertToVariableScope(_context_, _instance_);
}
KOALA_INTEROP_V2(LoopScopeConvertToVariableScope, KNativePointer, KNativePointer);

static KNativePointer impl_CreateClassScope(KNativePointer context, KNativePointer parent)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _parent_ = reinterpret_cast<es2panda_Scope *>(parent);
    auto&& _result_ = GetImpl()->CreateClassScope(_context_, _parent_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateClassScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassScopeStaticDeclScope(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ClassScopeStaticDeclScope(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassScopeStaticDeclScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassScopeStaticDeclScopeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ClassScopeStaticDeclScopeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassScopeStaticDeclScopeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassScopeStaticFieldScope(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ClassScopeStaticFieldScope(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassScopeStaticFieldScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassScopeStaticFieldScopeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ClassScopeStaticFieldScopeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassScopeStaticFieldScopeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassScopeStaticMethodScope(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ClassScopeStaticMethodScope(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassScopeStaticMethodScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassScopeStaticMethodScopeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ClassScopeStaticMethodScopeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassScopeStaticMethodScopeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassScopeInstanceFieldScope(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ClassScopeInstanceFieldScope(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassScopeInstanceFieldScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassScopeInstanceFieldScopeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ClassScopeInstanceFieldScopeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassScopeInstanceFieldScopeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassScopeInstanceMethodScope(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ClassScopeInstanceMethodScope(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassScopeInstanceMethodScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassScopeInstanceMethodScopeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ClassScopeInstanceMethodScopeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassScopeInstanceMethodScopeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassScopeInstanceDeclScope(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ClassScopeInstanceDeclScope(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassScopeInstanceDeclScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ClassScopeInstanceDeclScopeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ClassScopeInstanceDeclScopeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ClassScopeInstanceDeclScopeConst, KNativePointer, KNativePointer, KNativePointer);

static KUInt impl_ClassScopeGetAndIncrementAnonymousClassIdxConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ClassScopeGetAndIncrementAnonymousClassIdxConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ClassScopeGetAndIncrementAnonymousClassIdxConst, KUInt, KNativePointer, KNativePointer);

static void impl_ClassScopeSetBindingProps(KNativePointer context, KNativePointer instance, KNativePointer newDecl, KNativePointer props, KBoolean isStatic)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _newDecl_ = reinterpret_cast<es2panda_Decl *>(newDecl);
    auto&& _props_ = reinterpret_cast<es2panda_BindingProps *>(props);
    auto&& _isStatic_ = isStatic;
    GetImpl()->ClassScopeSetBindingProps(_context_, _instance_, _newDecl_, _props_, _isStatic_);
}
KOALA_INTEROP_V5(ClassScopeSetBindingProps, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_CreateAnnotationScope(KNativePointer context, KNativePointer parent)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _parent_ = reinterpret_cast<es2panda_Scope *>(parent);
    auto&& _result_ = GetImpl()->CreateAnnotationScope(_context_, _parent_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateAnnotationScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateCatchScope(KNativePointer context, KNativePointer parent)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _parent_ = reinterpret_cast<es2panda_Scope *>(parent);
    auto&& _result_ = GetImpl()->CreateCatchScope(_context_, _parent_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateCatchScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateFunctionScope(KNativePointer context, KNativePointer parent)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _parent_ = reinterpret_cast<es2panda_Scope *>(parent);
    auto&& _result_ = GetImpl()->CreateFunctionScope(_context_, _parent_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateFunctionScope, KNativePointer, KNativePointer, KNativePointer);

static void impl_FunctionScopeBindName(KNativePointer context, KNativePointer instance, KString& name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _name_ = MakeStringObject(name);
    GetImpl()->FunctionScopeBindName(_context_, _instance_, _name_.data());
}
KOALA_INTEROP_V3(FunctionScopeBindName, KNativePointer, KNativePointer, KString);

static void impl_FunctionScopeBindInternalName(KNativePointer context, KNativePointer instance, KString& internalName)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _internalName_ = MakeStringObject(internalName);
    GetImpl()->FunctionScopeBindInternalName(_context_, _instance_, _internalName_.data());
}
KOALA_INTEROP_V3(FunctionScopeBindInternalName, KNativePointer, KNativePointer, KString);

static KNativePointer impl_FunctionScopeNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->FunctionScopeNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(FunctionScopeNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_FunctionScopeInternalNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->FunctionScopeInternalNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(FunctionScopeInternalNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_FunctionScopeTypeAliasScopeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->FunctionScopeTypeAliasScopeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(FunctionScopeTypeAliasScopeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateGlobalScope(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateGlobalScope(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateGlobalScope, KNativePointer, KNativePointer);

static KBoolean impl_GlobalScopeIsForeignBindingConst(KNativePointer context, KNativePointer instance, KString& name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _name_ = MakeStringObject(name);
    auto&& _result_ = GetImpl()->GlobalScopeIsForeignBindingConst(_context_, _instance_, _name_.data());
    return _result_;
}
KOALA_INTEROP_3(GlobalScopeIsForeignBindingConst, KBoolean, KNativePointer, KNativePointer, KString);

static KNativePointer impl_CreateModuleScope(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateModuleScope(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateModuleScope, KNativePointer, KNativePointer);

static void impl_ModuleScopeAddExportDecl(KNativePointer context, KNativePointer instance, KNativePointer exportDecl, KNativePointer decl)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _exportDecl_ = reinterpret_cast<es2panda_AstNode *>(exportDecl);
    auto&& _decl_ = reinterpret_cast<es2panda_Decl *>(decl);
    GetImpl()->ModuleScopeAddExportDecl(_context_, _instance_, _exportDecl_, _decl_);
}
KOALA_INTEROP_V4(ModuleScopeAddExportDecl, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ModuleScopeExportAnalysis(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Scope *>(instance);
    auto&& _result_ = GetImpl()->ModuleScopeExportAnalysis(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ModuleScopeExportAnalysis, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_CreateSignature(KNativePointer context, KNativePointer signatureInfo, KNativePointer returnType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _signatureInfo_ = reinterpret_cast<es2panda_SignatureInfo *>(signatureInfo);
    auto&& _returnType_ = reinterpret_cast<es2panda_Type *>(returnType);
    auto&& _result_ = GetImpl()->CreateSignature(_context_, _signatureInfo_, _returnType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateSignature, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateSignature1(KNativePointer context, KNativePointer signatureInfo, KNativePointer returnType, KString& internalName)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _signatureInfo_ = reinterpret_cast<es2panda_SignatureInfo *>(signatureInfo);
    auto&& _returnType_ = reinterpret_cast<es2panda_Type *>(returnType);
    auto&& _internalName_ = MakeStringObject(internalName);
    auto&& _result_ = GetImpl()->CreateSignature1(_context_, _signatureInfo_, _returnType_, _internalName_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_4(CreateSignature1, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KString);

static KNativePointer impl_CreateSignature2(KNativePointer context, KNativePointer signatureInfo, KNativePointer returnType, KNativePointer func)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _signatureInfo_ = reinterpret_cast<es2panda_SignatureInfo *>(signatureInfo);
    auto&& _returnType_ = reinterpret_cast<es2panda_Type *>(returnType);
    auto&& _func_ = reinterpret_cast<es2panda_AstNode *>(func);
    auto&& _result_ = GetImpl()->CreateSignature2(_context_, _signatureInfo_, _returnType_, _func_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(CreateSignature2, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_SignatureGetSignatureInfoConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _result_ = GetImpl()->SignatureGetSignatureInfoConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(SignatureGetSignatureInfoConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_SignatureGetSignatureInfo(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _result_ = GetImpl()->SignatureGetSignatureInfo(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(SignatureGetSignatureInfo, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_SignatureReturnTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _result_ = GetImpl()->SignatureReturnTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(SignatureReturnTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_SignatureReturnType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _result_ = GetImpl()->SignatureReturnType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(SignatureReturnType, KNativePointer, KNativePointer, KNativePointer);

static KUInt impl_SignatureMinArgCountConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _result_ = GetImpl()->SignatureMinArgCountConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(SignatureMinArgCountConst, KUInt, KNativePointer, KNativePointer);

static void impl_SignatureMinArgCount(KNativePointer context, KNativePointer instance, KUInt count)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _count_ = count;
    GetImpl()->SignatureMinArgCount(_context_, _instance_, _count_);
}
KOALA_INTEROP_V3(SignatureMinArgCount, KNativePointer, KNativePointer, KUInt);

static KUInt impl_SignatureOptionalArgCountConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _result_ = GetImpl()->SignatureOptionalArgCountConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(SignatureOptionalArgCountConst, KUInt, KNativePointer, KNativePointer);

static void impl_SignatureSetReturnType(KNativePointer context, KNativePointer instance, KNativePointer type)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _type_ = reinterpret_cast<es2panda_Type *>(type);
    GetImpl()->SignatureSetReturnType(_context_, _instance_, _type_);
}
KOALA_INTEROP_V3(SignatureSetReturnType, KNativePointer, KNativePointer, KNativePointer);

static void impl_SignatureSetOwner(KNativePointer context, KNativePointer instance, KNativePointer owner)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _owner_ = reinterpret_cast<es2panda_Type *>(owner);
    GetImpl()->SignatureSetOwner(_context_, _instance_, _owner_);
}
KOALA_INTEROP_V3(SignatureSetOwner, KNativePointer, KNativePointer, KNativePointer);

static void impl_SignatureSetOwnerVar(KNativePointer context, KNativePointer instance, KNativePointer owner)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _owner_ = reinterpret_cast<es2panda_Variable *>(owner);
    GetImpl()->SignatureSetOwnerVar(_context_, _instance_, _owner_);
}
KOALA_INTEROP_V3(SignatureSetOwnerVar, KNativePointer, KNativePointer, KNativePointer);

static void impl_SignatureSetFunction(KNativePointer context, KNativePointer instance, KNativePointer _function_)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& __function__ = reinterpret_cast<es2panda_AstNode *>(_function_);
    GetImpl()->SignatureSetFunction(_context_, _instance_, __function__);
}
KOALA_INTEROP_V3(SignatureSetFunction, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_SignatureFunction(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _result_ = GetImpl()->SignatureFunction(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(SignatureFunction, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_SignatureOwner(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _result_ = GetImpl()->SignatureOwner(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(SignatureOwner, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_SignatureOwnerConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _result_ = GetImpl()->SignatureOwnerConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(SignatureOwnerConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_SignatureOwnerVar(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _result_ = GetImpl()->SignatureOwnerVar(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(SignatureOwnerVar, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_SignatureFunctionConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _result_ = GetImpl()->SignatureFunctionConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(SignatureFunctionConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_SignatureRestVarConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _result_ = GetImpl()->SignatureRestVarConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(SignatureRestVarConst, KNativePointer, KNativePointer, KNativePointer);

static KUInt impl_SignatureProtectionFlagConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _result_ = GetImpl()->SignatureProtectionFlagConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(SignatureProtectionFlagConst, KUInt, KNativePointer, KNativePointer);

static KInt impl_SignatureFlagsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _result_ = GetImpl()->SignatureFlagsConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(SignatureFlagsConst, KInt, KNativePointer, KNativePointer);

static void impl_SignatureAddSignatureFlag(KNativePointer context, KNativePointer instance, KInt flag)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _flag_ = static_cast<Es2pandaSignatureFlags>(flag);
    GetImpl()->SignatureAddSignatureFlag(_context_, _instance_, _flag_);
}
KOALA_INTEROP_V3(SignatureAddSignatureFlag, KNativePointer, KNativePointer, KInt);

static void impl_SignatureRemoveSignatureFlag(KNativePointer context, KNativePointer instance, KInt flag)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _flag_ = static_cast<Es2pandaSignatureFlags>(flag);
    GetImpl()->SignatureRemoveSignatureFlag(_context_, _instance_, _flag_);
}
KOALA_INTEROP_V3(SignatureRemoveSignatureFlag, KNativePointer, KNativePointer, KInt);

static KBoolean impl_SignatureHasSignatureFlagConst(KNativePointer context, KNativePointer instance, KInt flag)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _flag_ = static_cast<Es2pandaSignatureFlags>(flag);
    auto&& _result_ = GetImpl()->SignatureHasSignatureFlagConst(_context_, _instance_, _flag_);
    return _result_;
}
KOALA_INTEROP_3(SignatureHasSignatureFlagConst, KBoolean, KNativePointer, KNativePointer, KInt);

static KBoolean impl_SignatureHasRestParameterConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _result_ = GetImpl()->SignatureHasRestParameterConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(SignatureHasRestParameterConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_SignatureIsFinalConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _result_ = GetImpl()->SignatureIsFinalConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(SignatureIsFinalConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_SignatureIsTypeAnnotationConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _result_ = GetImpl()->SignatureIsTypeAnnotationConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(SignatureIsTypeAnnotationConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_SignatureThrowsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _result_ = GetImpl()->SignatureThrowsConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(SignatureThrowsConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_SignatureRethrowsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _result_ = GetImpl()->SignatureRethrowsConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(SignatureRethrowsConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_SignatureThrowingConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _result_ = GetImpl()->SignatureThrowingConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(SignatureThrowingConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_SignatureInternalNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _result_ = GetImpl()->SignatureInternalNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(SignatureInternalNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_SignatureCopy(KNativePointer context, KNativePointer instance, KNativePointer relation, KNativePointer globalTypes)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _globalTypes_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(globalTypes);
    auto&& _result_ = GetImpl()->SignatureCopy(_context_, _instance_, _relation_, _globalTypes_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(SignatureCopy, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_SignatureClone(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _result_ = GetImpl()->SignatureClone(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(SignatureClone, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_SignatureToStringConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _result_ = GetImpl()->SignatureToStringConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(SignatureToStringConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_SignatureCompatible(KNativePointer context, KNativePointer instance, KNativePointer relation, KNativePointer other)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _other_ = reinterpret_cast<es2panda_Signature *>(other);
    GetImpl()->SignatureCompatible(_context_, _instance_, _relation_, _other_);
}
KOALA_INTEROP_V4(SignatureCompatible, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static void impl_SignatureAssignmentTarget(KNativePointer context, KNativePointer instance, KNativePointer relation, KNativePointer source)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _source_ = reinterpret_cast<es2panda_Signature *>(source);
    GetImpl()->SignatureAssignmentTarget(_context_, _instance_, _relation_, _source_);
}
KOALA_INTEROP_V4(SignatureAssignmentTarget, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_SignatureBoxPrimitives(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Signature *>(instance);
    auto&& _result_ = GetImpl()->SignatureBoxPrimitives(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(SignatureBoxPrimitives, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateSrcDumper(KNativePointer context, KNativePointer node)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _node_ = reinterpret_cast<es2panda_AstNode *>(node);
    auto&& _result_ = GetImpl()->CreateSrcDumper(_context_, _node_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateSrcDumper, KNativePointer, KNativePointer, KNativePointer);

static void impl_SrcDumperAdd(KNativePointer context, KNativePointer instance, KString& str)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_SrcDumper *>(instance);
    auto&& _str_ = MakeStringObject(str);
    GetImpl()->SrcDumperAdd(_context_, _instance_, _str_.data());
}
KOALA_INTEROP_V3(SrcDumperAdd, KNativePointer, KNativePointer, KString);

static void impl_SrcDumperAdd1(KNativePointer context, KNativePointer instance, KInt i)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_SrcDumper *>(instance);
    auto&& _i_ = i;
    GetImpl()->SrcDumperAdd1(_context_, _instance_, _i_);
}
KOALA_INTEROP_V3(SrcDumperAdd1, KNativePointer, KNativePointer, KInt);

static void impl_SrcDumperAdd2(KNativePointer context, KNativePointer instance, KLong l)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_SrcDumper *>(instance);
    auto&& _l_ = l;
    GetImpl()->SrcDumperAdd2(_context_, _instance_, _l_);
}
KOALA_INTEROP_V3(SrcDumperAdd2, KNativePointer, KNativePointer, KLong);

static void impl_SrcDumperAdd3(KNativePointer context, KNativePointer instance, KFloat f)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_SrcDumper *>(instance);
    auto&& _f_ = f;
    GetImpl()->SrcDumperAdd3(_context_, _instance_, _f_);
}
KOALA_INTEROP_V3(SrcDumperAdd3, KNativePointer, KNativePointer, KFloat);

static void impl_SrcDumperAdd4(KNativePointer context, KNativePointer instance, KFloat d)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_SrcDumper *>(instance);
    auto&& _d_ = d;
    GetImpl()->SrcDumperAdd4(_context_, _instance_, _d_);
}
KOALA_INTEROP_V3(SrcDumperAdd4, KNativePointer, KNativePointer, KFloat);

static KNativePointer impl_SrcDumperStrConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_SrcDumper *>(instance);
    auto&& _result_ = GetImpl()->SrcDumperStrConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(SrcDumperStrConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_SrcDumperIncrIndent(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_SrcDumper *>(instance);
    GetImpl()->SrcDumperIncrIndent(_context_, _instance_);
}
KOALA_INTEROP_V2(SrcDumperIncrIndent, KNativePointer, KNativePointer);

static void impl_SrcDumperDecrIndent(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_SrcDumper *>(instance);
    GetImpl()->SrcDumperDecrIndent(_context_, _instance_);
}
KOALA_INTEROP_V2(SrcDumperDecrIndent, KNativePointer, KNativePointer);

static void impl_SrcDumperEndl(KNativePointer context, KNativePointer instance, KUInt num)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_SrcDumper *>(instance);
    auto&& _num_ = num;
    GetImpl()->SrcDumperEndl(_context_, _instance_, _num_);
}
KOALA_INTEROP_V3(SrcDumperEndl, KNativePointer, KNativePointer, KUInt);

static KBoolean impl_TypeIsETSStringTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsETSStringTypeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeIsETSStringTypeConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypeIsETSBigIntTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsETSBigIntTypeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeIsETSBigIntTypeConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypeIsETSArrowTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsETSArrowTypeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeIsETSArrowTypeConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypeIsETSPrimitiveTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsETSPrimitiveTypeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeIsETSPrimitiveTypeConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypeIsETSReferenceTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsETSReferenceTypeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeIsETSReferenceTypeConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypeIsETSAsyncFuncReturnTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsETSAsyncFuncReturnTypeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeIsETSAsyncFuncReturnTypeConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypeIsETSUnboxableObjectConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsETSUnboxableObjectConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeIsETSUnboxableObjectConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypePossiblyETSNullConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypePossiblyETSNullConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypePossiblyETSNullConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypePossiblyETSUndefinedConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypePossiblyETSUndefinedConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypePossiblyETSUndefinedConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypePossiblyETSNullishConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypePossiblyETSNullishConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypePossiblyETSNullishConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypeDefinitelyETSNullishConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeDefinitelyETSNullishConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeDefinitelyETSNullishConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypeDefinitelyNotETSNullishConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeDefinitelyNotETSNullishConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeDefinitelyNotETSNullishConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypePossiblyETSStringConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypePossiblyETSStringConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypePossiblyETSStringConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypePossiblyETSValueTypedConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypePossiblyETSValueTypedConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypePossiblyETSValueTypedConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypePossiblyETSValueTypedExceptNullishConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypePossiblyETSValueTypedExceptNullishConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypePossiblyETSValueTypedExceptNullishConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_TypeAsETSStringType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeAsETSStringType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TypeAsETSStringType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TypeAsETSStringTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeAsETSStringTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TypeAsETSStringTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TypeAsETSBigIntTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeAsETSBigIntTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TypeAsETSBigIntTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TypeIsETSDynamicTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsETSDynamicTypeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeIsETSDynamicTypeConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_TypeAsETSDynamicType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeAsETSDynamicType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TypeAsETSDynamicType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TypeAsETSDynamicTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeAsETSDynamicTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TypeAsETSDynamicTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TypeAsETSAsyncFuncReturnType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeAsETSAsyncFuncReturnType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TypeAsETSAsyncFuncReturnType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TypeAsETSAsyncFuncReturnTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeAsETSAsyncFuncReturnTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TypeAsETSAsyncFuncReturnTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TypeIsETSDynamicFunctionTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsETSDynamicFunctionTypeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeIsETSDynamicFunctionTypeConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_TypeAsETSDynamicFunctionType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeAsETSDynamicFunctionType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TypeAsETSDynamicFunctionType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TypeAsETSDynamicFunctionTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeAsETSDynamicFunctionTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TypeAsETSDynamicFunctionTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TypeIsConditionalExprTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsConditionalExprTypeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeIsConditionalExprTypeConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypeIsConstantTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsConstantTypeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeIsConstantTypeConst, KBoolean, KNativePointer, KNativePointer);

static KUInt impl_TypeIdConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIdConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeIdConst, KUInt, KNativePointer, KNativePointer);

static void impl_TypeSetVariable(KNativePointer context, KNativePointer instance, KNativePointer variable)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _variable_ = reinterpret_cast<es2panda_Variable *>(variable);
    GetImpl()->TypeSetVariable(_context_, _instance_, _variable_);
}
KOALA_INTEROP_V3(TypeSetVariable, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TypeVariable(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeVariable(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TypeVariable, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TypeVariableConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeVariableConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TypeVariableConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TypeToAssemblerTypeViewConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeToAssemblerTypeViewConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TypeToAssemblerTypeViewConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TypeIsLambdaObjectConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsLambdaObjectConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeIsLambdaObjectConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_TypeToStringConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeToStringConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TypeToStringConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TypeToStringPreciseConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeToStringPreciseConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TypeToStringPreciseConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TypeToStringAsSrcConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeToStringAsSrcConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TypeToStringAsSrcConst, KNativePointer, KNativePointer, KNativePointer);

static KInt impl_TypeGetTypeFactsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeGetTypeFactsConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeGetTypeFactsConst, KInt, KNativePointer, KNativePointer);

static KUInt impl_TypeRankConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeRankConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeRankConst, KUInt, KNativePointer, KNativePointer);

static void impl_TypeIdentical(KNativePointer context, KNativePointer instance, KNativePointer relation, KNativePointer other)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _other_ = reinterpret_cast<es2panda_Type *>(other);
    GetImpl()->TypeIdentical(_context_, _instance_, _relation_, _other_);
}
KOALA_INTEROP_V4(TypeIdentical, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static void impl_TypeAssignmentTarget(KNativePointer context, KNativePointer instance, KNativePointer relation, KNativePointer source)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _source_ = reinterpret_cast<es2panda_Type *>(source);
    GetImpl()->TypeAssignmentTarget(_context_, _instance_, _relation_, _source_);
}
KOALA_INTEROP_V4(TypeAssignmentTarget, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TypeAssignmentSource(KNativePointer context, KNativePointer instance, KNativePointer relation, KNativePointer target)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _target_ = reinterpret_cast<es2panda_Type *>(target);
    auto&& _result_ = GetImpl()->TypeAssignmentSource(_context_, _instance_, _relation_, _target_);
    return _result_;
}
KOALA_INTEROP_4(TypeAssignmentSource, KBoolean, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static void impl_TypeCompare(KNativePointer context, KNativePointer instance, KNativePointer relation, KNativePointer other)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _other_ = reinterpret_cast<es2panda_Type *>(other);
    GetImpl()->TypeCompare(_context_, _instance_, _relation_, _other_);
}
KOALA_INTEROP_V4(TypeCompare, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static void impl_TypeCast(KNativePointer context, KNativePointer instance, KNativePointer relation, KNativePointer target)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _target_ = reinterpret_cast<es2panda_Type *>(target);
    GetImpl()->TypeCast(_context_, _instance_, _relation_, _target_);
}
KOALA_INTEROP_V4(TypeCast, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static void impl_TypeCastTarget(KNativePointer context, KNativePointer instance, KNativePointer relation, KNativePointer source)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _source_ = reinterpret_cast<es2panda_Type *>(source);
    GetImpl()->TypeCastTarget(_context_, _instance_, _relation_, _source_);
}
KOALA_INTEROP_V4(TypeCastTarget, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static void impl_TypeIsSupertypeOf(KNativePointer context, KNativePointer instance, KNativePointer relation, KNativePointer source)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _source_ = reinterpret_cast<es2panda_Type *>(source);
    GetImpl()->TypeIsSupertypeOf(_context_, _instance_, _relation_, _source_);
}
KOALA_INTEROP_V4(TypeIsSupertypeOf, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static void impl_TypeIsSubtypeOf(KNativePointer context, KNativePointer instance, KNativePointer relation, KNativePointer target)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _target_ = reinterpret_cast<es2panda_Type *>(target);
    GetImpl()->TypeIsSubtypeOf(_context_, _instance_, _relation_, _target_);
}
KOALA_INTEROP_V4(TypeIsSubtypeOf, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TypeAsSuper(KNativePointer context, KNativePointer instance, KNativePointer sourceVar)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _sourceVar_ = reinterpret_cast<es2panda_Variable *>(sourceVar);
    auto&& _result_ = GetImpl()->TypeAsSuper(_context_, _instance_, _sourceVar_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(TypeAsSuper, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KUInt impl_TypeGetPrecedence(KNativePointer context, KNativePointer type)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _type_ = reinterpret_cast<es2panda_Type *>(type);
    auto&& _result_ = GetImpl()->TypeGetPrecedence(_context_, nullptr, _type_);
    return _result_;
}
KOALA_INTEROP_2(TypeGetPrecedence, KUInt, KNativePointer, KNativePointer);

static KNativePointer impl_TypeInstantiate(KNativePointer context, KNativePointer instance, KNativePointer relation, KNativePointer globalTypes)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _globalTypes_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(globalTypes);
    auto&& _result_ = GetImpl()->TypeInstantiate(_context_, _instance_, _relation_, _globalTypes_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(TypeInstantiate, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TypeClone(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeClone(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TypeClone, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TypeIsArrayType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsArrayType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsArrayType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsAnyType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsAnyType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsAnyType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsBigintLiteralType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsBigintLiteralType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsBigintLiteralType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsNumberType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsNumberType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsNumberType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsStringType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsStringType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsStringType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsBooleanType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsBooleanType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsBooleanType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsVoidType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsVoidType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsVoidType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsNullType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsNullType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsNullType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsUndefinedType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsUndefinedType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsUndefinedType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsUnknownType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsUnknownType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsUnknownType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsNeverType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsNeverType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsNeverType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsUnionType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsUnionType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsUnionType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsObjectType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsObjectType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsObjectType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsBigintType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsBigintType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsBigintType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsBooleanLiteralType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsBooleanLiteralType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsBooleanLiteralType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsNumberLiteralType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsNumberLiteralType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsNumberLiteralType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsStringLiteralType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsStringLiteralType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsStringLiteralType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsEnumType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsEnumType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsEnumType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsEnumLiteralType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsEnumLiteralType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsEnumLiteralType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsTypeParameter(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsTypeParameter(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsTypeParameter, KBoolean, KNativePointer);

static KBoolean impl_TypeIsTypeReference(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsTypeReference(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsTypeReference, KBoolean, KNativePointer);

static KBoolean impl_TypeIsByteType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsByteType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsByteType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsShortType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsShortType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsShortType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsIntType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsIntType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsIntType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsLongType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsLongType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsLongType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsFloatType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsFloatType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsFloatType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsDoubleType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsDoubleType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsDoubleType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsCharType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsCharType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsCharType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsETSBooleanType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsETSBooleanType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsETSBooleanType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsETSVoidType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsETSVoidType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsETSVoidType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsETSNullType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsETSNullType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsETSNullType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsETSUndefinedType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsETSUndefinedType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsETSUndefinedType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsETSNeverType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsETSNeverType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsETSNeverType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsETSFunctionType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsETSFunctionType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsETSFunctionType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsETSObjectType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsETSObjectType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsETSObjectType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsETSArrayType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsETSArrayType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsETSArrayType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsETSUnionType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsETSUnionType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsETSUnionType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsNonPrimitiveType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsNonPrimitiveType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsNonPrimitiveType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsWildcardType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsWildcardType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsWildcardType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsETSTypeParameter(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsETSTypeParameter(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsETSTypeParameter, KBoolean, KNativePointer);

static KBoolean impl_TypeIsETSNonNullishType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsETSNonNullishType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsETSNonNullishType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsETSReadonlyType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsETSReadonlyType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsETSReadonlyType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsETSIntEnumType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsETSIntEnumType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsETSIntEnumType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsETSStringEnumType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsETSStringEnumType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsETSStringEnumType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsETSEnumType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsETSEnumType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsETSEnumType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsETSExtensionFuncHelperType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsETSExtensionFuncHelperType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsETSExtensionFuncHelperType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsETSTupleType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsETSTupleType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsETSTupleType, KBoolean, KNativePointer);

static KBoolean impl_TypeIsETSPartialTypeParameter(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsETSPartialTypeParameter(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsETSPartialTypeParameter, KBoolean, KNativePointer);

static KBoolean impl_TypeIsTypeError(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsTypeError(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsTypeError, KBoolean, KNativePointer);

static KBoolean impl_TypeIsETSTypeAliasType(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeIsETSTypeAliasType(_instance_);
    return _result_;
}
KOALA_INTEROP_1(TypeIsETSTypeAliasType, KBoolean, KNativePointer);

static KNativePointer impl_CreateAnyType(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateAnyType(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateAnyType, KNativePointer, KNativePointer);

static KNativePointer impl_CreateArrayType(KNativePointer context, KNativePointer elementType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _elementType_ = reinterpret_cast<es2panda_Type *>(elementType);
    auto&& _result_ = GetImpl()->CreateArrayType(_context_, _elementType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateArrayType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ArrayTypeElementType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ArrayTypeElementType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ArrayTypeElementType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ArrayTypeElementTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ArrayTypeElementTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ArrayTypeElementTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateBigintLiteralType(KNativePointer context, KString& value, KBoolean negative)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _value_ = MakeStringObject(value);
    auto&& _negative_ = negative;
    auto&& _result_ = GetImpl()->CreateBigintLiteralType(_context_, _value_.data(), _negative_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateBigintLiteralType, KNativePointer, KNativePointer, KString, KBoolean);

static KNativePointer impl_BigintLiteralTypeValueConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->BigintLiteralTypeValueConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(BigintLiteralTypeValueConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_BigintLiteralTypeNegativeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->BigintLiteralTypeNegativeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(BigintLiteralTypeNegativeConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_CreateBigintType(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateBigintType(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateBigintType, KNativePointer, KNativePointer);

static KNativePointer impl_CreateBooleanLiteralType(KNativePointer context, KBoolean value)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _value_ = value;
    auto&& _result_ = GetImpl()->CreateBooleanLiteralType(_context_, _value_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateBooleanLiteralType, KNativePointer, KNativePointer, KBoolean);

static KBoolean impl_BooleanLiteralTypeValueConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->BooleanLiteralTypeValueConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(BooleanLiteralTypeValueConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_CreateBooleanType(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateBooleanType(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateBooleanType, KNativePointer, KNativePointer);

static KNativePointer impl_CreateByteType(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateByteType(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateByteType, KNativePointer, KNativePointer);

static KNativePointer impl_CreateCharType(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateCharType(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateCharType, KNativePointer, KNativePointer);

static KNativePointer impl_CreateDoubleType(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateDoubleType(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateDoubleType, KNativePointer, KNativePointer);

static KNativePointer impl_CreateETSArrayType(KNativePointer context, KNativePointer elementType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _elementType_ = reinterpret_cast<es2panda_Type *>(elementType);
    auto&& _result_ = GetImpl()->CreateETSArrayType(_context_, _elementType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateETSArrayType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSArrayTypeElementType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSArrayTypeElementType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSArrayTypeElementType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSArrayTypeElementTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSArrayTypeElementTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSArrayTypeElementTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateETSBooleanType(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateETSBooleanType(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateETSBooleanType, KNativePointer, KNativePointer);

static KNativePointer impl_ETSEnumTypeGetDeclConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSEnumTypeGetDeclConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSEnumTypeGetDeclConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSEnumTypeBoxedTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSEnumTypeBoxedTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSEnumTypeBoxedTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSEnumTypeGetMemberVarConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSEnumTypeGetMemberVarConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSEnumTypeGetMemberVarConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSEnumTypeGetNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSEnumTypeGetNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSEnumTypeGetNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSEnumTypeLookupConstantConst(KNativePointer context, KNativePointer instance, KNativePointer expression, KNativePointer prop)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _expression_ = reinterpret_cast<es2panda_AstNode *>(expression);
    auto&& _prop_ = reinterpret_cast<es2panda_AstNode *>(prop);
    auto&& _result_ = GetImpl()->ETSEnumTypeLookupConstantConst(_context_, _instance_, _expression_, _prop_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(ETSEnumTypeLookupConstantConst, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ETSEnumTypeIsLiteralTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSEnumTypeIsLiteralTypeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ETSEnumTypeIsLiteralTypeConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ETSEnumTypeIsSameEnumTypeConst(KNativePointer context, KNativePointer instance, KNativePointer other)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _other_ = reinterpret_cast<es2panda_Type *>(other);
    auto&& _result_ = GetImpl()->ETSEnumTypeIsSameEnumTypeConst(_context_, _instance_, _other_);
    return _result_;
}
KOALA_INTEROP_3(ETSEnumTypeIsSameEnumTypeConst, KBoolean, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ETSEnumTypeIsSameEnumLiteralTypeConst(KNativePointer context, KNativePointer instance, KNativePointer other)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _other_ = reinterpret_cast<es2panda_Type *>(other);
    auto&& _result_ = GetImpl()->ETSEnumTypeIsSameEnumLiteralTypeConst(_context_, _instance_, _other_);
    return _result_;
}
KOALA_INTEROP_3(ETSEnumTypeIsSameEnumLiteralTypeConst, KBoolean, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ETSEnumTypeIsEnumInstanceExpressionConst(KNativePointer context, KNativePointer instance, KNativePointer expression)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _expression_ = reinterpret_cast<es2panda_AstNode *>(expression);
    auto&& _result_ = GetImpl()->ETSEnumTypeIsEnumInstanceExpressionConst(_context_, _instance_, _expression_);
    return _result_;
}
KOALA_INTEROP_3(ETSEnumTypeIsEnumInstanceExpressionConst, KBoolean, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ETSEnumTypeIsEnumLiteralExpressionConst(KNativePointer context, KNativePointer instance, KNativePointer expression)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _expression_ = reinterpret_cast<es2panda_AstNode *>(expression);
    auto&& _result_ = GetImpl()->ETSEnumTypeIsEnumLiteralExpressionConst(_context_, _instance_, _expression_);
    return _result_;
}
KOALA_INTEROP_3(ETSEnumTypeIsEnumLiteralExpressionConst, KBoolean, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ETSEnumTypeIsEnumTypeExpressionConst(KNativePointer context, KNativePointer instance, KNativePointer expression)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _expression_ = reinterpret_cast<es2panda_AstNode *>(expression);
    auto&& _result_ = GetImpl()->ETSEnumTypeIsEnumTypeExpressionConst(_context_, _instance_, _expression_);
    return _result_;
}
KOALA_INTEROP_3(ETSEnumTypeIsEnumTypeExpressionConst, KBoolean, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSFunctionTypeCheckerCallSignatureConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSFunctionTypeCheckerCallSignatureConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSFunctionTypeCheckerCallSignatureConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSFunctionTypeCheckerNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSFunctionTypeCheckerNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSFunctionTypeCheckerNameConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ETSFunctionTypeCheckerHasFunctionalInterfaceConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSFunctionTypeCheckerHasFunctionalInterfaceConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ETSFunctionTypeCheckerHasFunctionalInterfaceConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_ETSFunctionTypeCheckerFunctionalInterfaceConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSFunctionTypeCheckerFunctionalInterfaceConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSFunctionTypeCheckerFunctionalInterfaceConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_ETSFunctionTypeCheckerAddCallSignature(KNativePointer context, KNativePointer instance, KNativePointer signature)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _signature_ = reinterpret_cast<es2panda_Signature *>(signature);
    GetImpl()->ETSFunctionTypeCheckerAddCallSignature(_context_, _instance_, _signature_);
}
KOALA_INTEROP_V3(ETSFunctionTypeCheckerAddCallSignature, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSFunctionTypeCheckerFindSignatureConst(KNativePointer context, KNativePointer instance, KNativePointer func)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _func_ = reinterpret_cast<es2panda_AstNode *>(func);
    auto&& _result_ = GetImpl()->ETSFunctionTypeCheckerFindSignatureConst(_context_, _instance_, _func_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(ETSFunctionTypeCheckerFindSignatureConst, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSFunctionTypeCheckerFindGetterConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSFunctionTypeCheckerFindGetterConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSFunctionTypeCheckerFindGetterConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSFunctionTypeCheckerFindSetterConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSFunctionTypeCheckerFindSetterConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSFunctionTypeCheckerFindSetterConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSFunctionTypeCheckerFirstAbstractSignatureConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSFunctionTypeCheckerFirstAbstractSignatureConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSFunctionTypeCheckerFirstAbstractSignatureConst, KNativePointer, KNativePointer, KNativePointer);

static KInt impl_ETSFunctionTypeCheckerCastFunctionParamsConst(KNativePointer context, KNativePointer instance, KNativePointer relation, KNativePointer targetInvokeSig)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _targetInvokeSig_ = reinterpret_cast<es2panda_Signature *>(targetInvokeSig);
    auto&& _result_ = GetImpl()->ETSFunctionTypeCheckerCastFunctionParamsConst(_context_, _instance_, _relation_, _targetInvokeSig_);
    return _result_;
}
KOALA_INTEROP_4(ETSFunctionTypeCheckerCastFunctionParamsConst, KInt, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateETSNonNullishType(KNativePointer context, KNativePointer tparam)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _tparam_ = reinterpret_cast<es2panda_Type *>(tparam);
    auto&& _result_ = GetImpl()->CreateETSNonNullishType(_context_, _tparam_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateETSNonNullishType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSNonNullishTypeGetUnderlyingConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSNonNullishTypeGetUnderlyingConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSNonNullishTypeGetUnderlyingConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateETSObjectType(KNativePointer context, KString& name, KString& internalName, KNativePointer declNode, KInt flags)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _internalName_ = MakeStringObject(internalName);
    auto&& _declNode_ = reinterpret_cast<es2panda_AstNode *>(declNode);
    auto&& _flags_ = static_cast<Es2pandaETSObjectFlags>(flags);
    auto&& _result_ = GetImpl()->CreateETSObjectType(_context_, _name_.data(), _internalName_.data(), _declNode_, _flags_);
    return MakeResult(_result_);
}
KOALA_INTEROP_5(CreateETSObjectType, KNativePointer, KNativePointer, KString, KString, KNativePointer, KInt);

static void impl_ETSObjectTypeAddConstructSignature(KNativePointer context, KNativePointer instance, KNativePointer signature)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _signature_ = reinterpret_cast<es2panda_Signature *>(signature);
    GetImpl()->ETSObjectTypeAddConstructSignature(_context_, _instance_, _signature_);
}
KOALA_INTEROP_V3(ETSObjectTypeAddConstructSignature, KNativePointer, KNativePointer, KNativePointer);

static void impl_ETSObjectTypeAddInterface(KNativePointer context, KNativePointer instance, KNativePointer _interface_)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& __interface__ = reinterpret_cast<es2panda_Type *>(_interface_);
    GetImpl()->ETSObjectTypeAddInterface(_context_, _instance_, __interface__);
}
KOALA_INTEROP_V3(ETSObjectTypeAddInterface, KNativePointer, KNativePointer, KNativePointer);

static void impl_ETSObjectTypeSetSuperType(KNativePointer context, KNativePointer instance, KNativePointer _super_)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& __super__ = reinterpret_cast<es2panda_Type *>(_super_);
    GetImpl()->ETSObjectTypeSetSuperType(_context_, _instance_, __super__);
}
KOALA_INTEROP_V3(ETSObjectTypeSetSuperType, KNativePointer, KNativePointer, KNativePointer);

static void impl_ETSObjectTypeSetEnclosingType(KNativePointer context, KNativePointer instance, KNativePointer enclosingType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _enclosingType_ = reinterpret_cast<es2panda_Type *>(enclosingType);
    GetImpl()->ETSObjectTypeSetEnclosingType(_context_, _instance_, _enclosingType_);
}
KOALA_INTEROP_V3(ETSObjectTypeSetEnclosingType, KNativePointer, KNativePointer, KNativePointer);

static void impl_ETSObjectTypeSetRelation(KNativePointer context, KNativePointer instance, KNativePointer relation)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    GetImpl()->ETSObjectTypeSetRelation(_context_, _instance_, _relation_);
}
KOALA_INTEROP_V3(ETSObjectTypeSetRelation, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSObjectTypeGetRelationConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSObjectTypeGetRelationConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSObjectTypeGetRelationConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSObjectTypeGetDeclNodeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSObjectTypeGetDeclNodeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSObjectTypeGetDeclNodeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSObjectTypeSuperTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSObjectTypeSuperTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSObjectTypeSuperTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSObjectTypeSuperType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSObjectTypeSuperType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSObjectTypeSuperType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSObjectTypeEnclosingTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSObjectTypeEnclosingTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSObjectTypeEnclosingTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSObjectTypeEnclosingType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSObjectTypeEnclosingType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSObjectTypeEnclosingType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSObjectTypeOutermostClass(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSObjectTypeOutermostClass(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSObjectTypeOutermostClass, KNativePointer, KNativePointer, KNativePointer);

static void impl_ETSObjectTypeSetBaseType(KNativePointer context, KNativePointer instance, KNativePointer baseType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _baseType_ = reinterpret_cast<es2panda_Type *>(baseType);
    GetImpl()->ETSObjectTypeSetBaseType(_context_, _instance_, _baseType_);
}
KOALA_INTEROP_V3(ETSObjectTypeSetBaseType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSObjectTypeGetBaseType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSObjectTypeGetBaseType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSObjectTypeGetBaseType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSObjectTypeGetBaseTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSObjectTypeGetBaseTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSObjectTypeGetBaseTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSObjectTypeGetConstOriginalBaseTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSObjectTypeGetConstOriginalBaseTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSObjectTypeGetConstOriginalBaseTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSObjectTypeGetOriginalBaseTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSObjectTypeGetOriginalBaseTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSObjectTypeGetOriginalBaseTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ETSObjectTypeIsGlobalETSObjectTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSObjectTypeIsGlobalETSObjectTypeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ETSObjectTypeIsGlobalETSObjectTypeConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ETSObjectTypeIsPropertyInherited(KNativePointer context, KNativePointer instance, KNativePointer _var_)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& __var__ = reinterpret_cast<es2panda_Variable *>(_var_);
    auto&& _result_ = GetImpl()->ETSObjectTypeIsPropertyInherited(_context_, _instance_, __var__);
    return _result_;
}
KOALA_INTEROP_3(ETSObjectTypeIsPropertyInherited, KBoolean, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ETSObjectTypeIsPropertyOfAscendantConst(KNativePointer context, KNativePointer instance, KNativePointer _var_)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& __var__ = reinterpret_cast<es2panda_Variable *>(_var_);
    auto&& _result_ = GetImpl()->ETSObjectTypeIsPropertyOfAscendantConst(_context_, _instance_, __var__);
    return _result_;
}
KOALA_INTEROP_3(ETSObjectTypeIsPropertyOfAscendantConst, KBoolean, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ETSObjectTypeIsSignatureInherited(KNativePointer context, KNativePointer instance, KNativePointer signature)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _signature_ = reinterpret_cast<es2panda_Signature *>(signature);
    auto&& _result_ = GetImpl()->ETSObjectTypeIsSignatureInherited(_context_, _instance_, _signature_);
    return _result_;
}
KOALA_INTEROP_3(ETSObjectTypeIsSignatureInherited, KBoolean, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ETSObjectTypeIsDescendantOfConst(KNativePointer context, KNativePointer instance, KNativePointer ascendant)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _ascendant_ = reinterpret_cast<es2panda_Type *>(ascendant);
    auto&& _result_ = GetImpl()->ETSObjectTypeIsDescendantOfConst(_context_, _instance_, _ascendant_);
    return _result_;
}
KOALA_INTEROP_3(ETSObjectTypeIsDescendantOfConst, KBoolean, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSObjectTypeNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSObjectTypeNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSObjectTypeNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSObjectTypeAssemblerNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSObjectTypeAssemblerNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSObjectTypeAssemblerNameConst, KNativePointer, KNativePointer, KNativePointer);

static KInt impl_ETSObjectTypeObjectFlagsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSObjectTypeObjectFlagsConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ETSObjectTypeObjectFlagsConst, KInt, KNativePointer, KNativePointer);

static void impl_ETSObjectTypeAddObjectFlag(KNativePointer context, KNativePointer instance, KInt flag)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _flag_ = static_cast<Es2pandaETSObjectFlags>(flag);
    GetImpl()->ETSObjectTypeAddObjectFlag(_context_, _instance_, _flag_);
}
KOALA_INTEROP_V3(ETSObjectTypeAddObjectFlag, KNativePointer, KNativePointer, KInt);

static void impl_ETSObjectTypeRemoveObjectFlag(KNativePointer context, KNativePointer instance, KInt flag)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _flag_ = static_cast<Es2pandaETSObjectFlags>(flag);
    GetImpl()->ETSObjectTypeRemoveObjectFlag(_context_, _instance_, _flag_);
}
KOALA_INTEROP_V3(ETSObjectTypeRemoveObjectFlag, KNativePointer, KNativePointer, KInt);

static KBoolean impl_ETSObjectTypeHasObjectFlagConst(KNativePointer context, KNativePointer instance, KInt flag)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _flag_ = static_cast<Es2pandaETSObjectFlags>(flag);
    auto&& _result_ = GetImpl()->ETSObjectTypeHasObjectFlagConst(_context_, _instance_, _flag_);
    return _result_;
}
KOALA_INTEROP_3(ETSObjectTypeHasObjectFlagConst, KBoolean, KNativePointer, KNativePointer, KInt);

static KInt impl_ETSObjectTypeBuiltInKindConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSObjectTypeBuiltInKindConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ETSObjectTypeBuiltInKindConst, KInt, KNativePointer, KNativePointer);

static KInt impl_ETSObjectTypeUnboxableKindConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSObjectTypeUnboxableKindConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ETSObjectTypeUnboxableKindConst, KInt, KNativePointer, KNativePointer);

static KNativePointer impl_ETSObjectTypeGetUnboxedEnumTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSObjectTypeGetUnboxedEnumTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSObjectTypeGetUnboxedEnumTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSObjectTypeGetInstantiatedType(KNativePointer context, KNativePointer instance, KString& hash)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _hash_ = MakeStringObject(hash);
    auto&& _result_ = GetImpl()->ETSObjectTypeGetInstantiatedType(_context_, _instance_, _hash_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_3(ETSObjectTypeGetInstantiatedType, KNativePointer, KNativePointer, KNativePointer, KString);

static KNativePointer impl_ETSObjectTypeGetTypeArgumentScopeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSObjectTypeGetTypeArgumentScopeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSObjectTypeGetTypeArgumentScopeConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ETSObjectTypeIsGenericConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSObjectTypeIsGenericConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ETSObjectTypeIsGenericConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ETSObjectTypeIsPartialConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSObjectTypeIsPartialConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ETSObjectTypeIsPartialConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_ETSObjectTypeGetPropertyConst(KNativePointer context, KNativePointer instance, KString& name, KInt flags)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _name_ = MakeStringObject(name);
    auto&& _flags_ = static_cast<Es2pandaPropertySearchFlags>(flags);
    auto&& _result_ = GetImpl()->ETSObjectTypeGetPropertyConst(_context_, _instance_, _name_.data(), _flags_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(ETSObjectTypeGetPropertyConst, KNativePointer, KNativePointer, KNativePointer, KString, KInt);

static KNativePointer impl_ETSObjectTypeCopyProperty(KNativePointer context, KNativePointer instance, KNativePointer prop, KNativePointer relation, KNativePointer globalTypes)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _prop_ = reinterpret_cast<es2panda_Variable *>(prop);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _globalTypes_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(globalTypes);
    auto&& _result_ = GetImpl()->ETSObjectTypeCopyProperty(_context_, _instance_, _prop_, _relation_, _globalTypes_);
    return MakeResult(_result_);
}
KOALA_INTEROP_5(ETSObjectTypeCopyProperty, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSObjectTypeCreateSyntheticVarFromEverySignatureConst(KNativePointer context, KNativePointer instance, KString& name, KInt flags)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _name_ = MakeStringObject(name);
    auto&& _flags_ = static_cast<Es2pandaPropertySearchFlags>(flags);
    auto&& _result_ = GetImpl()->ETSObjectTypeCreateSyntheticVarFromEverySignatureConst(_context_, _instance_, _name_.data(), _flags_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(ETSObjectTypeCreateSyntheticVarFromEverySignatureConst, KNativePointer, KNativePointer, KNativePointer, KString, KInt);

static KBoolean impl_ETSObjectTypeCheckIdenticalFlagsConst(KNativePointer context, KNativePointer instance, KNativePointer other)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _other_ = reinterpret_cast<es2panda_Type *>(other);
    auto&& _result_ = GetImpl()->ETSObjectTypeCheckIdenticalFlagsConst(_context_, _instance_, _other_);
    return _result_;
}
KOALA_INTEROP_3(ETSObjectTypeCheckIdenticalFlagsConst, KBoolean, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ETSObjectTypeIsBoxedPrimitiveConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSObjectTypeIsBoxedPrimitiveConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ETSObjectTypeIsBoxedPrimitiveConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ETSObjectTypeCastNumericObject(KNativePointer context, KNativePointer instance, KNativePointer relation, KNativePointer target)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _target_ = reinterpret_cast<es2panda_Type *>(target);
    auto&& _result_ = GetImpl()->ETSObjectTypeCastNumericObject(_context_, _instance_, _relation_, _target_);
    return _result_;
}
KOALA_INTEROP_4(ETSObjectTypeCastNumericObject, KBoolean, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ETSObjectTypeDefaultObjectTypeChecks(KNativePointer context, KNativePointer instance, KNativePointer relation, KNativePointer source)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _source_ = reinterpret_cast<es2panda_Type *>(source);
    auto&& _result_ = GetImpl()->ETSObjectTypeDefaultObjectTypeChecks(_context_, _instance_, _relation_, _source_);
    return _result_;
}
KOALA_INTEROP_4(ETSObjectTypeDefaultObjectTypeChecks, KBoolean, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSObjectTypeNameToDescriptor(KNativePointer context, KString& name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _result_ = GetImpl()->ETSObjectTypeNameToDescriptor(_context_, nullptr, _name_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSObjectTypeNameToDescriptor, KNativePointer, KNativePointer, KString);

static void impl_ETSObjectTypeAddReExports(KNativePointer context, KNativePointer instance, KNativePointer reExport)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _reExport_ = reinterpret_cast<es2panda_Type *>(reExport);
    GetImpl()->ETSObjectTypeAddReExports(_context_, _instance_, _reExport_);
}
KOALA_INTEROP_V3(ETSObjectTypeAddReExports, KNativePointer, KNativePointer, KNativePointer);

static void impl_ETSObjectTypeAddReExportAlias(KNativePointer context, KNativePointer instance, KString& value, KString& key)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _value_ = MakeStringObject(value);
    auto&& _key_ = MakeStringObject(key);
    GetImpl()->ETSObjectTypeAddReExportAlias(_context_, _instance_, _value_.data(), _key_.data());
}
KOALA_INTEROP_V4(ETSObjectTypeAddReExportAlias, KNativePointer, KNativePointer, KString, KString);

static KNativePointer impl_ETSObjectTypeGetReExportAliasValueConst(KNativePointer context, KNativePointer instance, KString& key)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _key_ = MakeStringObject(key);
    auto&& _result_ = GetImpl()->ETSObjectTypeGetReExportAliasValueConst(_context_, _instance_, _key_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_3(ETSObjectTypeGetReExportAliasValueConst, KNativePointer, KNativePointer, KNativePointer, KString);

static KBoolean impl_ETSObjectTypeIsReExportHaveAliasValueConst(KNativePointer context, KNativePointer instance, KString& key)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _key_ = MakeStringObject(key);
    auto&& _result_ = GetImpl()->ETSObjectTypeIsReExportHaveAliasValueConst(_context_, _instance_, _key_.data());
    return _result_;
}
KOALA_INTEROP_3(ETSObjectTypeIsReExportHaveAliasValueConst, KBoolean, KNativePointer, KNativePointer, KString);

static KBoolean impl_ETSObjectTypeIsSameBasedGenericConst(KNativePointer context, KNativePointer instance, KNativePointer relation, KNativePointer other)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _other_ = reinterpret_cast<es2panda_Type *>(other);
    auto&& _result_ = GetImpl()->ETSObjectTypeIsSameBasedGenericConst(_context_, _instance_, _relation_, _other_);
    return _result_;
}
KOALA_INTEROP_4(ETSObjectTypeIsSameBasedGenericConst, KBoolean, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KUInt impl_ETSObjectTypeGetPrecedence(KNativePointer context, KNativePointer type)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _type_ = reinterpret_cast<es2panda_Type *>(type);
    auto&& _result_ = GetImpl()->ETSObjectTypeGetPrecedence(_context_, nullptr, _type_);
    return _result_;
}
KOALA_INTEROP_2(ETSObjectTypeGetPrecedence, KUInt, KNativePointer, KNativePointer);

static KBoolean impl_ETSObjectTypeIsPropertiesInstantiatedConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSObjectTypeIsPropertiesInstantiatedConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ETSObjectTypeIsPropertiesInstantiatedConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_CreateETSTypeParameter(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateETSTypeParameter(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateETSTypeParameter, KNativePointer, KNativePointer);

static KNativePointer impl_CreateETSTypeParameter1(KNativePointer context, KNativePointer defaultType, KNativePointer constraintType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _defaultType_ = reinterpret_cast<es2panda_Type *>(defaultType);
    auto&& _constraintType_ = reinterpret_cast<es2panda_Type *>(constraintType);
    auto&& _result_ = GetImpl()->CreateETSTypeParameter1(_context_, _defaultType_, _constraintType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateETSTypeParameter1, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static void impl_ETSTypeParameterSetDeclNode(KNativePointer context, KNativePointer instance, KNativePointer decl)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _decl_ = reinterpret_cast<es2panda_AstNode *>(decl);
    GetImpl()->ETSTypeParameterSetDeclNode(_context_, _instance_, _decl_);
}
KOALA_INTEROP_V3(ETSTypeParameterSetDeclNode, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSTypeParameterGetDeclNodeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSTypeParameterGetDeclNodeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSTypeParameterGetDeclNodeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSTypeParameterGetOriginalConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSTypeParameterGetOriginalConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSTypeParameterGetOriginalConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSTypeParameterNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSTypeParameterNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSTypeParameterNameConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_ETSTypeParameterSetDefaultType(KNativePointer context, KNativePointer instance, KNativePointer type)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _type_ = reinterpret_cast<es2panda_Type *>(type);
    GetImpl()->ETSTypeParameterSetDefaultType(_context_, _instance_, _type_);
}
KOALA_INTEROP_V3(ETSTypeParameterSetDefaultType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSTypeParameterGetDefaultTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSTypeParameterGetDefaultTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSTypeParameterGetDefaultTypeConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_ETSTypeParameterSetConstraintType(KNativePointer context, KNativePointer instance, KNativePointer type)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _type_ = reinterpret_cast<es2panda_Type *>(type);
    GetImpl()->ETSTypeParameterSetConstraintType(_context_, _instance_, _type_);
}
KOALA_INTEROP_V3(ETSTypeParameterSetConstraintType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSTypeParameterGetConstraintTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSTypeParameterGetConstraintTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSTypeParameterGetConstraintTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSUnionTypeCheckerFindTypeIsCastableToThisConst(KNativePointer context, KNativePointer instance, KNativePointer node, KNativePointer relation, KNativePointer source)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _node_ = reinterpret_cast<es2panda_AstNode *>(node);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _source_ = reinterpret_cast<es2panda_Type *>(source);
    auto&& _result_ = GetImpl()->ETSUnionTypeCheckerFindTypeIsCastableToThisConst(_context_, _instance_, _node_, _relation_, _source_);
    return MakeResult(_result_);
}
KOALA_INTEROP_5(ETSUnionTypeCheckerFindTypeIsCastableToThisConst, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSUnionTypeCheckerFindTypeIsCastableToSomeTypeConst(KNativePointer context, KNativePointer instance, KNativePointer node, KNativePointer relation, KNativePointer target)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _node_ = reinterpret_cast<es2panda_AstNode *>(node);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _target_ = reinterpret_cast<es2panda_Type *>(target);
    auto&& _result_ = GetImpl()->ETSUnionTypeCheckerFindTypeIsCastableToSomeTypeConst(_context_, _instance_, _node_, _relation_, _target_);
    return MakeResult(_result_);
}
KOALA_INTEROP_5(ETSUnionTypeCheckerFindTypeIsCastableToSomeTypeConst, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSUnionTypeCheckerFindUnboxableTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSUnionTypeCheckerFindUnboxableTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSUnionTypeCheckerFindUnboxableTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ETSUnionTypeCheckerHasObjectTypeConst(KNativePointer context, KNativePointer instance, KInt flag)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _flag_ = static_cast<Es2pandaETSObjectFlags>(flag);
    auto&& _result_ = GetImpl()->ETSUnionTypeCheckerHasObjectTypeConst(_context_, _instance_, _flag_);
    return _result_;
}
KOALA_INTEROP_3(ETSUnionTypeCheckerHasObjectTypeConst, KBoolean, KNativePointer, KNativePointer, KInt);

static KBoolean impl_ETSUnionTypeCheckerHasTypeConst(KNativePointer context, KNativePointer instance, KNativePointer type)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _type_ = reinterpret_cast<es2panda_Type *>(type);
    auto&& _result_ = GetImpl()->ETSUnionTypeCheckerHasTypeConst(_context_, _instance_, _type_);
    return _result_;
}
KOALA_INTEROP_3(ETSUnionTypeCheckerHasTypeConst, KBoolean, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ETSUnionTypeCheckerIsOverlapWith(KNativePointer context, KNativePointer instance, KNativePointer relation, KNativePointer type)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _type_ = reinterpret_cast<es2panda_Type *>(type);
    auto&& _result_ = GetImpl()->ETSUnionTypeCheckerIsOverlapWith(_context_, _instance_, _relation_, _type_);
    return _result_;
}
KOALA_INTEROP_4(ETSUnionTypeCheckerIsOverlapWith, KBoolean, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSUnionTypeCheckerFindExactOrBoxedTypeConst(KNativePointer context, KNativePointer instance, KNativePointer type)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _type_ = reinterpret_cast<es2panda_Type *>(type);
    auto&& _result_ = GetImpl()->ETSUnionTypeCheckerFindExactOrBoxedTypeConst(_context_, _instance_, _type_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(ETSUnionTypeCheckerFindExactOrBoxedTypeConst, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSUnionTypeCheckerGetAssemblerLUBConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSUnionTypeCheckerGetAssemblerLUBConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSUnionTypeCheckerGetAssemblerLUBConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSUnionTypeCheckerGetAssignableTypeConst(KNativePointer context, KNativePointer instance, KNativePointer sourceType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _sourceType_ = reinterpret_cast<es2panda_Type *>(sourceType);
    auto&& _result_ = GetImpl()->ETSUnionTypeCheckerGetAssignableTypeConst(_context_, _instance_, _sourceType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(ETSUnionTypeCheckerGetAssignableTypeConst, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateETSVoidType(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateETSVoidType(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateETSVoidType, KNativePointer, KNativePointer);

static KNativePointer impl_CreateEnumLiteralType(KNativePointer context, KString& name, KNativePointer scope, KInt kind)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _name_ = MakeStringObject(name);
    auto&& _scope_ = reinterpret_cast<es2panda_Scope *>(scope);
    auto&& _kind_ = static_cast<Es2pandaEnumLiteralTypeKind>(kind);
    auto&& _result_ = GetImpl()->CreateEnumLiteralType(_context_, _name_.data(), _scope_, _kind_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(CreateEnumLiteralType, KNativePointer, KNativePointer, KString, KNativePointer, KInt);

static KNativePointer impl_EnumLiteralTypeScope(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->EnumLiteralTypeScope(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(EnumLiteralTypeScope, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_EnumLiteralTypeScopeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->EnumLiteralTypeScopeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(EnumLiteralTypeScopeConst, KNativePointer, KNativePointer, KNativePointer);

static KInt impl_EnumLiteralTypeKindConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->EnumLiteralTypeKindConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(EnumLiteralTypeKindConst, KInt, KNativePointer, KNativePointer);

static KNativePointer impl_CreateEnumType(KNativePointer context, KNativePointer enumLiteralVar, KNativePointer enumVar)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _enumLiteralVar_ = reinterpret_cast<es2panda_Variable *>(enumLiteralVar);
    auto&& _enumVar_ = reinterpret_cast<es2panda_Variable *>(enumVar);
    auto&& _result_ = GetImpl()->CreateEnumType(_context_, _enumLiteralVar_, _enumVar_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateEnumType, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_EnumTypeEnumLiteralVarConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->EnumTypeEnumLiteralVarConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(EnumTypeEnumLiteralVarConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_EnumTypeEnumVarConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->EnumTypeEnumVarConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(EnumTypeEnumVarConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateFloatType(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateFloatType(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateFloatType, KNativePointer, KNativePointer);

static KNativePointer impl_CreateIntType(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateIntType(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateIntType, KNativePointer, KNativePointer);

static KNativePointer impl_CreateLongType(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateLongType(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateLongType, KNativePointer, KNativePointer);

static KNativePointer impl_CreateNeverType(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateNeverType(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateNeverType, KNativePointer, KNativePointer);

static KNativePointer impl_CreateNonPrimitiveType(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateNonPrimitiveType(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateNonPrimitiveType, KNativePointer, KNativePointer);

static KNativePointer impl_CreateNullType(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateNullType(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateNullType, KNativePointer, KNativePointer);

static KNativePointer impl_CreateNumberLiteralType(KNativePointer context, KFloat value)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _value_ = value;
    auto&& _result_ = GetImpl()->CreateNumberLiteralType(_context_, _value_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateNumberLiteralType, KNativePointer, KNativePointer, KFloat);

static KFloat impl_NumberLiteralTypeValueConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->NumberLiteralTypeValueConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(NumberLiteralTypeValueConst, KFloat, KNativePointer, KNativePointer);

static KNativePointer impl_CreateNumberType(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateNumberType(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateNumberType, KNativePointer, KNativePointer);

static KInt impl_ObjectTypeKindConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ObjectTypeKindConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ObjectTypeKindConst, KInt, KNativePointer, KNativePointer);

static KNativePointer impl_ObjectTypeStringIndexInfoConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ObjectTypeStringIndexInfoConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ObjectTypeStringIndexInfoConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ObjectTypeNumberIndexInfoConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ObjectTypeNumberIndexInfoConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ObjectTypeNumberIndexInfoConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ObjectTypeStringIndexInfo(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ObjectTypeStringIndexInfo(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ObjectTypeStringIndexInfo, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ObjectTypeNumberIndexInfo(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ObjectTypeNumberIndexInfo(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ObjectTypeNumberIndexInfo, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ObjectTypeDesc(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ObjectTypeDesc(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ObjectTypeDesc, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ObjectTypeDescConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ObjectTypeDescConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ObjectTypeDescConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_ObjectTypeAddProperty(KNativePointer context, KNativePointer instance, KNativePointer prop)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _prop_ = reinterpret_cast<es2panda_Variable *>(prop);
    GetImpl()->ObjectTypeAddProperty(_context_, _instance_, _prop_);
}
KOALA_INTEROP_V3(ObjectTypeAddProperty, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ObjectTypeGetPropertyConst(KNativePointer context, KNativePointer instance, KString& name, KBoolean searchInBase)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _name_ = MakeStringObject(name);
    auto&& _searchInBase_ = searchInBase;
    auto&& _result_ = GetImpl()->ObjectTypeGetPropertyConst(_context_, _instance_, _name_.data(), _searchInBase_);
    return MakeResult(_result_);
}
KOALA_INTEROP_4(ObjectTypeGetPropertyConst, KNativePointer, KNativePointer, KNativePointer, KString, KBoolean);

static void impl_ObjectTypeAddCallSignature(KNativePointer context, KNativePointer instance, KNativePointer signature)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _signature_ = reinterpret_cast<es2panda_Signature *>(signature);
    GetImpl()->ObjectTypeAddCallSignature(_context_, _instance_, _signature_);
}
KOALA_INTEROP_V3(ObjectTypeAddCallSignature, KNativePointer, KNativePointer, KNativePointer);

static void impl_ObjectTypeAddConstructSignature(KNativePointer context, KNativePointer instance, KNativePointer signature)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _signature_ = reinterpret_cast<es2panda_Signature *>(signature);
    GetImpl()->ObjectTypeAddConstructSignature(_context_, _instance_, _signature_);
}
KOALA_INTEROP_V3(ObjectTypeAddConstructSignature, KNativePointer, KNativePointer, KNativePointer);

static void impl_ObjectTypeAddObjectFlag(KNativePointer context, KNativePointer instance, KInt flag)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _flag_ = static_cast<Es2pandaObjectFlags>(flag);
    GetImpl()->ObjectTypeAddObjectFlag(_context_, _instance_, _flag_);
}
KOALA_INTEROP_V3(ObjectTypeAddObjectFlag, KNativePointer, KNativePointer, KInt);

static void impl_ObjectTypeRemoveObjectFlag(KNativePointer context, KNativePointer instance, KInt flag)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _flag_ = static_cast<Es2pandaObjectFlags>(flag);
    GetImpl()->ObjectTypeRemoveObjectFlag(_context_, _instance_, _flag_);
}
KOALA_INTEROP_V3(ObjectTypeRemoveObjectFlag, KNativePointer, KNativePointer, KInt);

static KBoolean impl_ObjectTypeHasObjectFlagConst(KNativePointer context, KNativePointer instance, KInt flag)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _flag_ = static_cast<Es2pandaObjectFlags>(flag);
    auto&& _result_ = GetImpl()->ObjectTypeHasObjectFlagConst(_context_, _instance_, _flag_);
    return _result_;
}
KOALA_INTEROP_3(ObjectTypeHasObjectFlagConst, KBoolean, KNativePointer, KNativePointer, KInt);

static KBoolean impl_ObjectTypeFindPropertyAndCheckIdentical(KNativePointer context, KNativePointer instance, KNativePointer relation, KNativePointer otherObj)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _otherObj_ = reinterpret_cast<es2panda_Type *>(otherObj);
    auto&& _result_ = GetImpl()->ObjectTypeFindPropertyAndCheckIdentical(_context_, _instance_, _relation_, _otherObj_);
    return _result_;
}
KOALA_INTEROP_4(ObjectTypeFindPropertyAndCheckIdentical, KBoolean, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ObjectTypeIdenticalPropertiesHelper(KNativePointer context, KNativePointer instance, KNativePointer relation, KNativePointer otherObj)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _otherObj_ = reinterpret_cast<es2panda_Type *>(otherObj);
    auto&& _result_ = GetImpl()->ObjectTypeIdenticalPropertiesHelper(_context_, _instance_, _relation_, _otherObj_);
    return _result_;
}
KOALA_INTEROP_4(ObjectTypeIdenticalPropertiesHelper, KBoolean, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static void impl_ObjectTypeCheckExcessProperties(KNativePointer context, KNativePointer instance, KNativePointer relation, KNativePointer source)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _source_ = reinterpret_cast<es2panda_Type *>(source);
    GetImpl()->ObjectTypeCheckExcessProperties(_context_, _instance_, _relation_, _source_);
}
KOALA_INTEROP_V4(ObjectTypeCheckExcessProperties, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static void impl_ObjectTypeAssignProperties(KNativePointer context, KNativePointer instance, KNativePointer relation, KNativePointer source)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _source_ = reinterpret_cast<es2panda_Type *>(source);
    GetImpl()->ObjectTypeAssignProperties(_context_, _instance_, _relation_, _source_);
}
KOALA_INTEROP_V4(ObjectTypeAssignProperties, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static void impl_ObjectTypeAssignSignatures(KNativePointer context, KNativePointer instance, KNativePointer relation, KNativePointer source, KBoolean assignCallSignatures)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _source_ = reinterpret_cast<es2panda_Type *>(source);
    auto&& _assignCallSignatures_ = assignCallSignatures;
    GetImpl()->ObjectTypeAssignSignatures(_context_, _instance_, _relation_, _source_, _assignCallSignatures_);
}
KOALA_INTEROP_V5(ObjectTypeAssignSignatures, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KBoolean);

static void impl_ObjectTypeAssignIndexInfo(KNativePointer context, KNativePointer instance, KNativePointer relation, KNativePointer source, KBoolean assignNumberInfo)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _source_ = reinterpret_cast<es2panda_Type *>(source);
    auto&& _assignNumberInfo_ = assignNumberInfo;
    GetImpl()->ObjectTypeAssignIndexInfo(_context_, _instance_, _relation_, _source_, _assignNumberInfo_);
}
KOALA_INTEROP_V5(ObjectTypeAssignIndexInfo, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KBoolean);

static KNativePointer impl_CreateShortType(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateShortType(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateShortType, KNativePointer, KNativePointer);

static KNativePointer impl_CreateStringLiteralType(KNativePointer context, KString& value)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _value_ = MakeStringObject(value);
    auto&& _result_ = GetImpl()->CreateStringLiteralType(_context_, _value_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateStringLiteralType, KNativePointer, KNativePointer, KString);

static KNativePointer impl_StringLiteralTypeValueConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->StringLiteralTypeValueConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(StringLiteralTypeValueConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateStringType(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateStringType(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateStringType, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTypeParameter(KNativePointer context, KNativePointer constraint, KNativePointer defaultType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _constraint_ = reinterpret_cast<es2panda_Type *>(constraint);
    auto&& _defaultType_ = reinterpret_cast<es2panda_Type *>(defaultType);
    auto&& _result_ = GetImpl()->CreateTypeParameter(_context_, _constraint_, _defaultType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateTypeParameter, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TypeParameterConstraintTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeParameterConstraintTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TypeParameterConstraintTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TypeParameterDefaultType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeParameterDefaultType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TypeParameterDefaultType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TypeParameterDefaultTypeRef(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeParameterDefaultTypeRef(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TypeParameterDefaultTypeRef, KNativePointer, KNativePointer, KNativePointer);

static void impl_TypeParameterSetDefaultType(KNativePointer context, KNativePointer instance, KNativePointer type)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _type_ = reinterpret_cast<es2panda_Type *>(type);
    GetImpl()->TypeParameterSetDefaultType(_context_, _instance_, _type_);
}
KOALA_INTEROP_V3(TypeParameterSetDefaultType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TypeReferenceRef(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeReferenceRef(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TypeReferenceRef, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_TypeReferenceRefConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->TypeReferenceRefConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TypeReferenceRefConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateUndefinedType(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateUndefinedType(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateUndefinedType, KNativePointer, KNativePointer);

static void impl_UnionTypeAddConstituentType(KNativePointer context, KNativePointer instance, KNativePointer type, KNativePointer relation)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _type_ = reinterpret_cast<es2panda_Type *>(type);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    GetImpl()->UnionTypeAddConstituentType(_context_, _instance_, _type_, _relation_);
}
KOALA_INTEROP_V4(UnionTypeAddConstituentType, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UnionTypeMergedObjectType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->UnionTypeMergedObjectType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(UnionTypeMergedObjectType, KNativePointer, KNativePointer, KNativePointer);

static void impl_UnionTypeSetMergedObjectType(KNativePointer context, KNativePointer instance, KNativePointer type)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _type_ = reinterpret_cast<es2panda_Type *>(type);
    GetImpl()->UnionTypeSetMergedObjectType(_context_, _instance_, _type_);
}
KOALA_INTEROP_V3(UnionTypeSetMergedObjectType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_UnionTypeHandleUnionType(KNativePointer context, KNativePointer unionType, KNativePointer globalTypesHolder)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _unionType_ = reinterpret_cast<es2panda_Type *>(unionType);
    auto&& _globalTypesHolder_ = reinterpret_cast<es2panda_GlobalTypesHolder *>(globalTypesHolder);
    auto&& _result_ = GetImpl()->UnionTypeHandleUnionType(_context_, nullptr, _unionType_, _globalTypesHolder_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(UnionTypeHandleUnionType, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static void impl_UnionTypeRemoveRedundantLiteralTypesFromUnion(KNativePointer context, KNativePointer type)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _type_ = reinterpret_cast<es2panda_Type *>(type);
    GetImpl()->UnionTypeRemoveRedundantLiteralTypesFromUnion(_context_, nullptr, _type_);
}
KOALA_INTEROP_V2(UnionTypeRemoveRedundantLiteralTypesFromUnion, KNativePointer, KNativePointer);

static KNativePointer impl_CreateUnknownType(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateUnknownType(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateUnknownType, KNativePointer, KNativePointer);

static KNativePointer impl_CreateVoidType(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateVoidType(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateVoidType, KNativePointer, KNativePointer);

static KNativePointer impl_CreateWildcardType(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateWildcardType(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateWildcardType, KNativePointer, KNativePointer);

static KNativePointer impl_CreateETSTupleType(KNativePointer context, KNativePointer elementType, KNativePointer spreadType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _elementType_ = reinterpret_cast<es2panda_Type *>(elementType);
    auto&& _spreadType_ = reinterpret_cast<es2panda_Type *>(spreadType);
    auto&& _result_ = GetImpl()->CreateETSTupleType(_context_, _elementType_, _spreadType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateETSTupleType, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ETSTupleTypeHasSpreadTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSTupleTypeHasSpreadTypeConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ETSTupleTypeHasSpreadTypeConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_ETSTupleTypeGetSpreadTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSTupleTypeGetSpreadTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSTupleTypeGetSpreadTypeConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_ETSTupleTypeSetSpreadType(KNativePointer context, KNativePointer instance, KNativePointer newSpreadType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _newSpreadType_ = reinterpret_cast<es2panda_Type *>(newSpreadType);
    GetImpl()->ETSTupleTypeSetSpreadType(_context_, _instance_, _newSpreadType_);
}
KOALA_INTEROP_V3(ETSTupleTypeSetSpreadType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSTupleTypeGetTypeAtIndexConst(KNativePointer context, KNativePointer instance, KInt index)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _index_ = index;
    auto&& _result_ = GetImpl()->ETSTupleTypeGetTypeAtIndexConst(_context_, _instance_, _index_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(ETSTupleTypeGetTypeAtIndexConst, KNativePointer, KNativePointer, KNativePointer, KInt);

static KNativePointer impl_CreateETSAsyncFuncReturnType(KNativePointer context, KNativePointer relation, KNativePointer promiseType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _promiseType_ = reinterpret_cast<es2panda_Type *>(promiseType);
    auto&& _result_ = GetImpl()->CreateETSAsyncFuncReturnType(_context_, _relation_, _promiseType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateETSAsyncFuncReturnType, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSAsyncFuncReturnTypeGetPromiseTypeArgConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSAsyncFuncReturnTypeGetPromiseTypeArgConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSAsyncFuncReturnTypeGetPromiseTypeArgConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSAsyncFuncReturnTypeGetPromiseTypeArg(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSAsyncFuncReturnTypeGetPromiseTypeArg(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSAsyncFuncReturnTypeGetPromiseTypeArg, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSAsyncFuncReturnTypePromiseTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSAsyncFuncReturnTypePromiseTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSAsyncFuncReturnTypePromiseTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSAsyncFuncReturnTypePromiseType(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSAsyncFuncReturnTypePromiseType(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSAsyncFuncReturnTypePromiseType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateETSBigIntType(KNativePointer context, KNativePointer _super_)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& __super__ = reinterpret_cast<es2panda_Type *>(_super_);
    auto&& _result_ = GetImpl()->CreateETSBigIntType(_context_, __super__);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateETSBigIntType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateETSBigIntType1(KNativePointer context, KNativePointer _super_, KNativePointer relation, KString& value)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& __super__ = reinterpret_cast<es2panda_Type *>(_super_);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _value_ = MakeStringObject(value);
    auto&& _result_ = GetImpl()->CreateETSBigIntType1(_context_, __super__, _relation_, _value_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_4(CreateETSBigIntType1, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KString);

static KNativePointer impl_ETSBigIntTypeGetValueConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSBigIntTypeGetValueConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSBigIntTypeGetValueConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ETSDynamicTypeGetPropertyDynamicConst(KNativePointer context, KNativePointer instance, KString& name)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _name_ = MakeStringObject(name);
    auto&& _result_ = GetImpl()->ETSDynamicTypeGetPropertyDynamicConst(_context_, _instance_, _name_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_3(ETSDynamicTypeGetPropertyDynamicConst, KNativePointer, KNativePointer, KNativePointer, KString);

static KBoolean impl_ETSDynamicTypeHasDeclConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSDynamicTypeHasDeclConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ETSDynamicTypeHasDeclConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_ETSDynamicTypeIsConvertible(KNativePointer context, KNativePointer target)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _target_ = reinterpret_cast<es2panda_Type *>(target);
    auto&& _result_ = GetImpl()->ETSDynamicTypeIsConvertible(_context_, nullptr, _target_);
    return _result_;
}
KOALA_INTEROP_2(ETSDynamicTypeIsConvertible, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_CreateETSStringType(KNativePointer context, KNativePointer _super_)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& __super__ = reinterpret_cast<es2panda_Type *>(_super_);
    auto&& _result_ = GetImpl()->CreateETSStringType(_context_, __super__);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(CreateETSStringType, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateETSStringType1(KNativePointer context, KNativePointer _super_, KNativePointer relation)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& __super__ = reinterpret_cast<es2panda_Type *>(_super_);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _result_ = GetImpl()->CreateETSStringType1(_context_, __super__, _relation_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateETSStringType1, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateETSStringType2(KNativePointer context, KNativePointer _super_, KNativePointer relation, KString& value)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& __super__ = reinterpret_cast<es2panda_Type *>(_super_);
    auto&& _relation_ = reinterpret_cast<es2panda_TypeRelation *>(relation);
    auto&& _value_ = MakeStringObject(value);
    auto&& _result_ = GetImpl()->CreateETSStringType2(_context_, __super__, _relation_, _value_.data());
    return MakeResult(_result_);
}
KOALA_INTEROP_4(CreateETSStringType2, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KString);

static KNativePointer impl_ETSStringTypeGetValueConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _result_ = GetImpl()->ETSStringTypeGetValueConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ETSStringTypeGetValueConst, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_ETSStringTypeIsConvertibleToConst(KNativePointer context, KNativePointer instance, KNativePointer to)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Type *>(instance);
    auto&& _to_ = reinterpret_cast<es2panda_Type *>(to);
    auto&& _result_ = GetImpl()->ETSStringTypeIsConvertibleToConst(_context_, _instance_, _to_);
    return _result_;
}
KOALA_INTEROP_3(ETSStringTypeIsConvertibleToConst, KBoolean, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_CreateTypeRelation(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateTypeRelation(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateTypeRelation, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationIsTrueConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _result_ = GetImpl()->TypeRelationIsTrueConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeRelationIsTrueConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationIsErrorConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _result_ = GetImpl()->TypeRelationIsErrorConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeRelationIsErrorConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationApplyNarrowingConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _result_ = GetImpl()->TypeRelationApplyNarrowingConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeRelationApplyNarrowingConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationApplyWideningConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _result_ = GetImpl()->TypeRelationApplyWideningConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeRelationApplyWideningConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationApplyBoxingConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _result_ = GetImpl()->TypeRelationApplyBoxingConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeRelationApplyBoxingConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationApplyUnboxingConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _result_ = GetImpl()->TypeRelationApplyUnboxingConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeRelationApplyUnboxingConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationApplyStringToCharConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _result_ = GetImpl()->TypeRelationApplyStringToCharConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeRelationApplyStringToCharConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationNoReturnTypeCheckConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _result_ = GetImpl()->TypeRelationNoReturnTypeCheckConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeRelationNoReturnTypeCheckConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationDirectReturnConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _result_ = GetImpl()->TypeRelationDirectReturnConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeRelationDirectReturnConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationInAssignmentContextConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _result_ = GetImpl()->TypeRelationInAssignmentContextConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeRelationInAssignmentContextConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationOnlyCheckWideningConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _result_ = GetImpl()->TypeRelationOnlyCheckWideningConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeRelationOnlyCheckWideningConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationOnlyCheckBoxingUnboxingConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _result_ = GetImpl()->TypeRelationOnlyCheckBoxingUnboxingConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeRelationOnlyCheckBoxingUnboxingConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationIgnoreTypeParametersConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _result_ = GetImpl()->TypeRelationIgnoreTypeParametersConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeRelationIgnoreTypeParametersConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationInCastingContextConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _result_ = GetImpl()->TypeRelationInCastingContextConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeRelationInCastingContextConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationUncheckedCastConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _result_ = GetImpl()->TypeRelationUncheckedCastConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeRelationUncheckedCastConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationNoThrowConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _result_ = GetImpl()->TypeRelationNoThrowConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeRelationNoThrowConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationNoThrowGenericTypeAliasConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _result_ = GetImpl()->TypeRelationNoThrowGenericTypeAliasConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeRelationNoThrowGenericTypeAliasConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationIsOverridingCheckConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _result_ = GetImpl()->TypeRelationIsOverridingCheckConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeRelationIsOverridingCheckConst, KBoolean, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationIsBridgeCheckConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _result_ = GetImpl()->TypeRelationIsBridgeCheckConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeRelationIsBridgeCheckConst, KBoolean, KNativePointer, KNativePointer);

static KInt impl_TypeRelationGetTypeRelationFlagsConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _result_ = GetImpl()->TypeRelationGetTypeRelationFlagsConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(TypeRelationGetTypeRelationFlagsConst, KInt, KNativePointer, KNativePointer);

static KNativePointer impl_TypeRelationGetNodeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _result_ = GetImpl()->TypeRelationGetNodeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(TypeRelationGetNodeConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_TypeRelationIncreaseTypeRecursionCount(KNativePointer context, KNativePointer instance, KNativePointer type)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _type_ = reinterpret_cast<es2panda_Type *>(type);
    GetImpl()->TypeRelationIncreaseTypeRecursionCount(_context_, _instance_, _type_);
}
KOALA_INTEROP_V3(TypeRelationIncreaseTypeRecursionCount, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationIsAtTypeDepthLimit(KNativePointer context, KNativePointer instance, KNativePointer type)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _type_ = reinterpret_cast<es2panda_Type *>(type);
    auto&& _result_ = GetImpl()->TypeRelationIsAtTypeDepthLimit(_context_, _instance_, _type_);
    return _result_;
}
KOALA_INTEROP_3(TypeRelationIsAtTypeDepthLimit, KBoolean, KNativePointer, KNativePointer, KNativePointer);

static void impl_TypeRelationDecreaseTypeRecursionCount(KNativePointer context, KNativePointer instance, KNativePointer type)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _type_ = reinterpret_cast<es2panda_Type *>(type);
    GetImpl()->TypeRelationDecreaseTypeRecursionCount(_context_, _instance_, _type_);
}
KOALA_INTEROP_V3(TypeRelationDecreaseTypeRecursionCount, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationIsIdenticalTo(KNativePointer context, KNativePointer instance, KNativePointer source, KNativePointer target)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _source_ = reinterpret_cast<es2panda_Type *>(source);
    auto&& _target_ = reinterpret_cast<es2panda_Type *>(target);
    auto&& _result_ = GetImpl()->TypeRelationIsIdenticalTo(_context_, _instance_, _source_, _target_);
    return _result_;
}
KOALA_INTEROP_4(TypeRelationIsIdenticalTo, KBoolean, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationIsIdenticalTo1(KNativePointer context, KNativePointer instance, KNativePointer source, KNativePointer target)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _source_ = reinterpret_cast<es2panda_Type *>(source);
    auto&& _target_ = reinterpret_cast<es2panda_Type *>(target);
    auto&& _result_ = GetImpl()->TypeRelationIsIdenticalTo1(_context_, _instance_, _source_, _target_);
    return _result_;
}
KOALA_INTEROP_4(TypeRelationIsIdenticalTo1, KBoolean, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationIsIdenticalTo2(KNativePointer context, KNativePointer instance, KNativePointer source, KNativePointer target)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _source_ = reinterpret_cast<es2panda_IndexInfo *>(source);
    auto&& _target_ = reinterpret_cast<es2panda_IndexInfo *>(target);
    auto&& _result_ = GetImpl()->TypeRelationIsIdenticalTo2(_context_, _instance_, _source_, _target_);
    return _result_;
}
KOALA_INTEROP_4(TypeRelationIsIdenticalTo2, KBoolean, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationIsCompatibleTo(KNativePointer context, KNativePointer instance, KNativePointer source, KNativePointer target)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _source_ = reinterpret_cast<es2panda_Signature *>(source);
    auto&& _target_ = reinterpret_cast<es2panda_Signature *>(target);
    auto&& _result_ = GetImpl()->TypeRelationIsCompatibleTo(_context_, _instance_, _source_, _target_);
    return _result_;
}
KOALA_INTEROP_4(TypeRelationIsCompatibleTo, KBoolean, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationIsAssignableTo(KNativePointer context, KNativePointer instance, KNativePointer source, KNativePointer target)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _source_ = reinterpret_cast<es2panda_Type *>(source);
    auto&& _target_ = reinterpret_cast<es2panda_Type *>(target);
    auto&& _result_ = GetImpl()->TypeRelationIsAssignableTo(_context_, _instance_, _source_, _target_);
    return _result_;
}
KOALA_INTEROP_4(TypeRelationIsAssignableTo, KBoolean, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationIsAssignableTo1(KNativePointer context, KNativePointer instance, KNativePointer source, KNativePointer target)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _source_ = reinterpret_cast<es2panda_Type *>(source);
    auto&& _target_ = reinterpret_cast<es2panda_Type *>(target);
    auto&& _result_ = GetImpl()->TypeRelationIsAssignableTo1(_context_, _instance_, _source_, _target_);
    return _result_;
}
KOALA_INTEROP_4(TypeRelationIsAssignableTo1, KBoolean, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationIsComparableTo(KNativePointer context, KNativePointer instance, KNativePointer source, KNativePointer target)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _source_ = reinterpret_cast<es2panda_Type *>(source);
    auto&& _target_ = reinterpret_cast<es2panda_Type *>(target);
    auto&& _result_ = GetImpl()->TypeRelationIsComparableTo(_context_, _instance_, _source_, _target_);
    return _result_;
}
KOALA_INTEROP_4(TypeRelationIsComparableTo, KBoolean, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationIsCastableTo(KNativePointer context, KNativePointer instance, KNativePointer source, KNativePointer target)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _source_ = reinterpret_cast<es2panda_Type *>(source);
    auto&& _target_ = reinterpret_cast<es2panda_Type *>(target);
    auto&& _result_ = GetImpl()->TypeRelationIsCastableTo(_context_, _instance_, _source_, _target_);
    return _result_;
}
KOALA_INTEROP_4(TypeRelationIsCastableTo, KBoolean, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationIsSupertypeOf(KNativePointer context, KNativePointer instance, KNativePointer _super_, KNativePointer sub)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& __super__ = reinterpret_cast<es2panda_Type *>(_super_);
    auto&& _sub_ = reinterpret_cast<es2panda_Type *>(sub);
    auto&& _result_ = GetImpl()->TypeRelationIsSupertypeOf(_context_, _instance_, __super__, _sub_);
    return _result_;
}
KOALA_INTEROP_4(TypeRelationIsSupertypeOf, KBoolean, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationIsLegalBoxedPrimitiveConversion(KNativePointer context, KNativePointer instance, KNativePointer target, KNativePointer source)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _target_ = reinterpret_cast<es2panda_Type *>(target);
    auto&& _source_ = reinterpret_cast<es2panda_Type *>(source);
    auto&& _result_ = GetImpl()->TypeRelationIsLegalBoxedPrimitiveConversion(_context_, _instance_, _target_, _source_);
    return _result_;
}
KOALA_INTEROP_4(TypeRelationIsLegalBoxedPrimitiveConversion, KBoolean, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationIsSupertypeOf1(KNativePointer context, KNativePointer instance, KNativePointer _super_, KNativePointer sub)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& __super__ = reinterpret_cast<es2panda_Type *>(_super_);
    auto&& _sub_ = reinterpret_cast<es2panda_Type *>(sub);
    auto&& _result_ = GetImpl()->TypeRelationIsSupertypeOf1(_context_, _instance_, __super__, _sub_);
    return _result_;
}
KOALA_INTEROP_4(TypeRelationIsSupertypeOf1, KBoolean, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_TypeRelationResult(KNativePointer context, KNativePointer instance, KBoolean res)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _res_ = res;
    auto&& _result_ = GetImpl()->TypeRelationResult(_context_, _instance_, _res_);
    return _result_;
}
KOALA_INTEROP_3(TypeRelationResult, KBoolean, KNativePointer, KNativePointer, KBoolean);

static void impl_TypeRelationResult1(KNativePointer context, KNativePointer instance, KInt res)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _res_ = static_cast<Es2pandaRelationResult>(res);
    GetImpl()->TypeRelationResult1(_context_, _instance_, _res_);
}
KOALA_INTEROP_V3(TypeRelationResult1, KNativePointer, KNativePointer, KInt);

static void impl_TypeRelationSetNode(KNativePointer context, KNativePointer instance, KNativePointer node)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _node_ = reinterpret_cast<es2panda_AstNode *>(node);
    GetImpl()->TypeRelationSetNode(_context_, _instance_, _node_);
}
KOALA_INTEROP_V3(TypeRelationSetNode, KNativePointer, KNativePointer, KNativePointer);

static void impl_TypeRelationSetFlags(KNativePointer context, KNativePointer instance, KInt flags)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _flags_ = static_cast<Es2pandaTypeRelationFlag>(flags);
    GetImpl()->TypeRelationSetFlags(_context_, _instance_, _flags_);
}
KOALA_INTEROP_V3(TypeRelationSetFlags, KNativePointer, KNativePointer, KInt);

static void impl_TypeRelationRemoveFlags(KNativePointer context, KNativePointer instance, KInt flags)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_TypeRelation *>(instance);
    auto&& _flags_ = static_cast<Es2pandaTypeRelationFlag>(flags);
    GetImpl()->TypeRelationRemoveFlags(_context_, _instance_, _flags_);
}
KOALA_INTEROP_V3(TypeRelationRemoveFlags, KNativePointer, KNativePointer, KInt);

static KNativePointer impl_CreateValidationInfo(KNativePointer context)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _result_ = GetImpl()->CreateValidationInfo(_context_);
    return MakeResult(_result_);
}
KOALA_INTEROP_1(CreateValidationInfo, KNativePointer, KNativePointer);

static KBoolean impl_ValidationInfoFailConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_ValidationInfo *>(instance);
    auto&& _result_ = GetImpl()->ValidationInfoFailConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(ValidationInfoFailConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_VariableDeclarationConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Variable *>(instance);
    auto&& _result_ = GetImpl()->VariableDeclarationConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(VariableDeclarationConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_VariableDeclaration(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Variable *>(instance);
    auto&& _result_ = GetImpl()->VariableDeclaration(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(VariableDeclaration, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_VariableTsTypeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Variable *>(instance);
    auto&& _result_ = GetImpl()->VariableTsTypeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(VariableTsTypeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_VariableGetScopeConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Variable *>(instance);
    auto&& _result_ = GetImpl()->VariableGetScopeConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(VariableGetScopeConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_VariableSetTsType(KNativePointer context, KNativePointer instance, KNativePointer tsType)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Variable *>(instance);
    auto&& _tsType_ = reinterpret_cast<es2panda_Type *>(tsType);
    auto&& _result_ = GetImpl()->VariableSetTsType(_context_, _instance_, _tsType_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(VariableSetTsType, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static void impl_VariableSetScope(KNativePointer context, KNativePointer instance, KNativePointer scope)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Variable *>(instance);
    auto&& _scope_ = reinterpret_cast<es2panda_Scope *>(scope);
    GetImpl()->VariableSetScope(_context_, _instance_, _scope_);
}
KOALA_INTEROP_V3(VariableSetScope, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_VariableLexicalBoundConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Variable *>(instance);
    auto&& _result_ = GetImpl()->VariableLexicalBoundConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(VariableLexicalBoundConst, KBoolean, KNativePointer, KNativePointer);

static KNativePointer impl_VariableNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Variable *>(instance);
    auto&& _result_ = GetImpl()->VariableNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(VariableNameConst, KNativePointer, KNativePointer, KNativePointer);

static void impl_VariableSetLexical(KNativePointer context, KNativePointer instance, KNativePointer scope)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Variable *>(instance);
    auto&& _scope_ = reinterpret_cast<es2panda_Scope *>(scope);
    GetImpl()->VariableSetLexical(_context_, _instance_, _scope_);
}
KOALA_INTEROP_V3(VariableSetLexical, KNativePointer, KNativePointer, KNativePointer);

static KBoolean impl_VariableIsLocalVariable(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Variable *>(instance);
    auto&& _result_ = GetImpl()->VariableIsLocalVariable(_instance_);
    return _result_;
}
KOALA_INTEROP_1(VariableIsLocalVariable, KBoolean, KNativePointer);

static KBoolean impl_VariableIsGlobalVariable(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Variable *>(instance);
    auto&& _result_ = GetImpl()->VariableIsGlobalVariable(_instance_);
    return _result_;
}
KOALA_INTEROP_1(VariableIsGlobalVariable, KBoolean, KNativePointer);

static KBoolean impl_VariableIsModuleVariable(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Variable *>(instance);
    auto&& _result_ = GetImpl()->VariableIsModuleVariable(_instance_);
    return _result_;
}
KOALA_INTEROP_1(VariableIsModuleVariable, KBoolean, KNativePointer);

static KBoolean impl_VariableIsEnumVariable(KNativePointer instance)
{
    auto&& _instance_ = reinterpret_cast<es2panda_Variable *>(instance);
    auto&& _result_ = GetImpl()->VariableIsEnumVariable(_instance_);
    return _result_;
}
KOALA_INTEROP_1(VariableIsEnumVariable, KBoolean, KNativePointer);

static KNativePointer impl_CreateEnumVariable(KNativePointer context, KNativePointer decl, KBoolean backReference)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _decl_ = reinterpret_cast<es2panda_Decl *>(decl);
    auto&& _backReference_ = backReference;
    auto&& _result_ = GetImpl()->CreateEnumVariable(_context_, _decl_, _backReference_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(CreateEnumVariable, KNativePointer, KNativePointer, KNativePointer, KBoolean);

static KBoolean impl_EnumVariableBackReferenceConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Variable *>(instance);
    auto&& _result_ = GetImpl()->EnumVariableBackReferenceConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(EnumVariableBackReferenceConst, KBoolean, KNativePointer, KNativePointer);

static void impl_EnumVariableSetBackReference(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Variable *>(instance);
    GetImpl()->EnumVariableSetBackReference(_context_, _instance_);
}
KOALA_INTEROP_V2(EnumVariableSetBackReference, KNativePointer, KNativePointer);

static void impl_EnumVariableResetDecl(KNativePointer context, KNativePointer instance, KNativePointer decl)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Variable *>(instance);
    auto&& _decl_ = reinterpret_cast<es2panda_Decl *>(decl);
    GetImpl()->EnumVariableResetDecl(_context_, _instance_, _decl_);
}
KOALA_INTEROP_V3(EnumVariableResetDecl, KNativePointer, KNativePointer, KNativePointer);

static void impl_LocalVariableBindLexEnvSlot(KNativePointer context, KNativePointer instance, KUInt slot)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Variable *>(instance);
    auto&& _slot_ = slot;
    GetImpl()->LocalVariableBindLexEnvSlot(_context_, _instance_, _slot_);
}
KOALA_INTEROP_V3(LocalVariableBindLexEnvSlot, KNativePointer, KNativePointer, KUInt);

static KNativePointer impl_LocalVariableVregConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Variable *>(instance);
    auto&& _result_ = GetImpl()->LocalVariableVregConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(LocalVariableVregConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_LocalVariableVreg(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Variable *>(instance);
    auto&& _result_ = GetImpl()->LocalVariableVreg(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(LocalVariableVreg, KNativePointer, KNativePointer, KNativePointer);

static KUInt impl_LocalVariableLexIdxConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Variable *>(instance);
    auto&& _result_ = GetImpl()->LocalVariableLexIdxConst(_context_, _instance_);
    return _result_;
}
KOALA_INTEROP_2(LocalVariableLexIdxConst, KUInt, KNativePointer, KNativePointer);

static KNativePointer impl_LocalVariableCopyConst(KNativePointer context, KNativePointer instance, KNativePointer decl)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Variable *>(instance);
    auto&& _decl_ = reinterpret_cast<es2panda_Decl *>(decl);
    auto&& _result_ = GetImpl()->LocalVariableCopyConst(_context_, _instance_, _decl_);
    return MakeResult(_result_);
}
KOALA_INTEROP_3(LocalVariableCopyConst, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ModuleVariableModuleReg(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Variable *>(instance);
    auto&& _result_ = GetImpl()->ModuleVariableModuleReg(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ModuleVariableModuleReg, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ModuleVariableModuleRegConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Variable *>(instance);
    auto&& _result_ = GetImpl()->ModuleVariableModuleRegConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ModuleVariableModuleRegConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ModuleVariableExoticNameConst(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Variable *>(instance);
    auto&& _result_ = GetImpl()->ModuleVariableExoticNameConst(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ModuleVariableExoticNameConst, KNativePointer, KNativePointer, KNativePointer);

static KNativePointer impl_ModuleVariableExoticName(KNativePointer context, KNativePointer instance)
{
    auto&& _context_ = reinterpret_cast<es2panda_Context *>(context);
    auto&& _instance_ = reinterpret_cast<es2panda_Variable *>(instance);
    auto&& _result_ = GetImpl()->ModuleVariableExoticName(_context_, _instance_);
    return MakeResult(_result_);
}
KOALA_INTEROP_2(ModuleVariableExoticName, KNativePointer, KNativePointer, KNativePointer);

// from koala

es2panda_AstNode * __parentNode;
es2panda_Context * __context;
std::vector<void*> __children;
 
static void visitChild(es2panda_AstNode *node) {
    __children.emplace_back(node);
}

static void changeParent(es2panda_AstNode *child)
{
    GetImpl()->AstNodeSetParent(__context, child, __parentNode);
}

static void SetRightParent(es2panda_AstNode *node, void *arg)
{
    es2panda_Context *ctx = static_cast<es2panda_Context *>(arg);
    __context = ctx;
    __parentNode = node;

    GetImpl()->AstNodeIterateConst(ctx, node, changeParent);
}

KNativePointer impl_CreateImportSource(
    KNativePointer contextPtr,
    KNativePointer sourcePtr,
    KNativePointer resolvedSourcePtr,
    KBoolean hasDeclT
) {
    auto context = reinterpret_cast<es2panda_Context*>(contextPtr);
    auto source = reinterpret_cast<es2panda_AstNode*>(sourcePtr);
    auto resolvedSource = reinterpret_cast<es2panda_AstNode*>(resolvedSourcePtr);
    auto hasDecl = static_cast<bool>(hasDeclT);

    return GetImpl()->CreateImportSource(context, source, resolvedSource, hasDecl);
}
KOALA_INTEROP_4(CreateImportSource, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KBoolean)

KNativePointer impl_AstNodeChildren(
    KNativePointer contextPtr,
    KNativePointer nodePtr
) {
    auto context = reinterpret_cast<es2panda_Context*>(contextPtr);
    auto node = reinterpret_cast<es2panda_AstNode*>(nodePtr);
    __context = context;
    __children.clear();

    GetImpl()->AstNodeIterateConst(context, node, visitChild);
    return new std::vector(__children);
}
KOALA_INTEROP_2(AstNodeChildren, KNativePointer, KNativePointer, KNativePointer)

KNativePointer impl_AstNodeUpdateChildren(KNativePointer contextPtr, KNativePointer nodePtr) {
    auto context = reinterpret_cast<es2panda_Context*>(contextPtr);
    auto node = reinterpret_cast<es2panda_AstNode*>(nodePtr);
    __parentNode = node;

    GetImpl()->AstNodeIterateConst(context, node, changeParent);
    return node;
}
KOALA_INTEROP_2(AstNodeUpdateChildren, KNativePointer, KNativePointer, KNativePointer)

KNativePointer impl_BlockStatementStatements(KNativePointer contextPtr, KNativePointer nodePtr) {
    auto context = reinterpret_cast<es2panda_Context*>(contextPtr);
    auto node = reinterpret_cast<es2panda_AstNode*>(nodePtr);
    size_t n;
    auto statements = GetImpl()->BlockStatementStatements(context, node, &n);
    return new std::vector<void*>(statements, statements + n);
}
KOALA_INTEROP_2(BlockStatementStatements, KNativePointer, KNativePointer, KNativePointer)

KNativePointer impl_BlockStatementSetStatements(
    KNativePointer contextPtr,
    KNativePointer nodePtr,
    KNativePointerArray statementsPtr,
    KInt statementsLen
) {
    auto context = reinterpret_cast<es2panda_Context*>(contextPtr);
    auto node = reinterpret_cast<es2panda_AstNode*>(nodePtr);
    auto statements = reinterpret_cast<es2panda_AstNode**>(statementsPtr);

    GetImpl()->BlockStatementSetStatements(context, node, statements, statementsLen);
    return node;
}
KOALA_INTEROP_4(BlockStatementSetStatements, KNativePointer, KNativePointer, KNativePointer, KNativePointerArray, KInt)

KNativePointer impl_TSUnionTypeTypesConst(KNativePointer contextPtr, KNativePointer nodePtr, KNativePointer returnLen) {
    auto context = reinterpret_cast<es2panda_Context*>(contextPtr);
    auto node = reinterpret_cast<es2panda_AstNode*>(nodePtr);
    std::size_t params_len = 0;
    auto params = GetImpl()->TSUnionTypeTypesConst(context, node, &params_len);

    return new std::vector<void*>(params, params + params_len);
}
KOALA_INTEROP_3(TSUnionTypeTypesConst, KNativePointer, KNativePointer, KNativePointer, KNativePointer)

KNativePointer impl_CreateETSUnionTypeIr(
    KNativePointer contextPtr,
    KNativePointerArray typesPtr,
    KInt typesLen
) {
    auto context = reinterpret_cast<es2panda_Context*>(contextPtr);
    auto types = reinterpret_cast<es2panda_AstNode**>(typesPtr);

    return GetImpl()->CreateETSUnionTypeIr(context, types, typesLen);
}
KOALA_INTEROP_3(CreateETSUnionTypeIr, KNativePointer, KNativePointer, KNativePointerArray, KInt)

KNativePointer impl_CreateETSFunctionTypeIr(KNativePointer contextPtr, KNativePointer signaturePtr, KInt funcFlagsT) {
    auto context = reinterpret_cast<es2panda_Context*>(contextPtr);
    auto signature = reinterpret_cast<es2panda_FunctionSignature*>(signaturePtr);
    auto funcFlags = Es2pandaScriptFunctionFlags(funcFlagsT);

    return GetImpl()->CreateETSFunctionTypeIr(context, signature, funcFlags);
}
KOALA_INTEROP_3(CreateETSFunctionTypeIr, KNativePointer, KNativePointer, KNativePointer, KInt)

KNativePointer impl_ImportDeclarationSpecifiersConst(KNativePointer context, KNativePointer receiver)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto _receiver = reinterpret_cast<es2panda_AstNode*>(receiver);
    std::size_t length;
    auto result = GetImpl()->ImportDeclarationSpecifiersConst(_context, _receiver, &length);
    return (void*)new std::vector<void*>(result, result + length);
}
KOALA_INTEROP_2(ImportDeclarationSpecifiersConst, KNativePointer, KNativePointer, KNativePointer);

KNativePointer impl_CreateETSImportDeclaration(KNativePointer context, KNativePointer source, KNativePointerArray specifiers, KUInt specifiersLen, KInt importKind)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto _source = reinterpret_cast<es2panda_ImportSource*>(source);
    const auto _specifiers = reinterpret_cast<es2panda_AstNode**>(specifiers);
    const auto _specifiersLen = static_cast<KUInt>(specifiersLen);
    const auto _importKind = static_cast<Es2pandaImportKinds>(importKind);
    auto result = GetImpl()->CreateETSImportDeclaration(_context, _source, _specifiers, _specifiersLen, _importKind);
    return result;
}
KOALA_INTEROP_5(CreateETSImportDeclaration, KNativePointer, KNativePointer, KNativePointer, KNativePointerArray, KUInt, KInt);

KNativePointer impl_ScriptFunctionParams(KNativePointer context, KNativePointer receiver)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto _receiver = reinterpret_cast<es2panda_AstNode*>(receiver);
    std::size_t length;
    auto result = GetImpl()->ScriptFunctionParams(_context, _receiver, &length);
    return new std::vector<void*>(result, result + length);
}
KOALA_INTEROP_2(ScriptFunctionParams, KNativePointer, KNativePointer, KNativePointer);

KNativePointer impl_CreateScriptFunction(KNativePointer context, KNativePointer databody, KNativePointer datasignature, KInt datafuncFlags, KInt dataflags)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto _databody = reinterpret_cast<es2panda_AstNode*>(databody);
    const auto _datasignature = reinterpret_cast<es2panda_FunctionSignature*>(datasignature);
    const auto _datafuncFlags = static_cast<KInt>(datafuncFlags);
    const auto _dataflags = static_cast<KInt>(dataflags);
    auto result = GetImpl()->CreateScriptFunction(_context, _databody, _datasignature, _datafuncFlags, _dataflags);
    return result;
}
KOALA_INTEROP_5(CreateScriptFunction, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KInt, KInt);

KNativePointer impl_ScriptFunctionAnnotations(KNativePointer context, KNativePointer receiver)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto _receiver = reinterpret_cast<es2panda_AstNode*>(receiver);
    std::size_t length;
    auto result = GetImpl()->ScriptFunctionAnnotations(_context, _receiver, &length);
    return new std::vector<void*>(result, result + length);
}
KOALA_INTEROP_2(ScriptFunctionAnnotations, KNativePointer, KNativePointer, KNativePointer);

void impl_ScriptFunctionSetAnnotations(KNativePointer context, KNativePointer receiver, KNativePointerArray annotations, KUInt annotationsLen)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto _receiver = reinterpret_cast<es2panda_AstNode*>(receiver);
    const auto _annotations = reinterpret_cast<es2panda_AstNode**>(annotations);
    const auto _annotationsLen = static_cast<KUInt>(annotationsLen);
    GetImpl()->ScriptFunctionSetAnnotations(_context, _receiver, _annotations, _annotationsLen);
    return ;
}
KOALA_INTEROP_V4(ScriptFunctionSetAnnotations, KNativePointer, KNativePointer, KNativePointerArray, KUInt);

KNativePointer impl_AnnotationUsageIrPropertiesConst(KNativePointer context, KNativePointer receiver)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto _receiver = reinterpret_cast<es2panda_AstNode*>(receiver);
    std::size_t length;
    auto result = GetImpl()->AnnotationUsageIrPropertiesConst(_context, _receiver, &length);
    return (void*)new std::vector<void*>(result, result + length);
}
KOALA_INTEROP_2(AnnotationUsageIrPropertiesConst, KNativePointer, KNativePointer, KNativePointer);

KNativePointer impl_CreateAnnotationUsageIr(KNativePointer context, KNativePointer expr)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto _expr = reinterpret_cast<es2panda_AstNode*>(expr);
    auto result = GetImpl()->CreateAnnotationUsageIr(_context, _expr);
    return result;
}
KOALA_INTEROP_2(CreateAnnotationUsageIr, KNativePointer, KNativePointer, KNativePointer);

KNativePointer impl_CreateBlockStatement(KNativePointer context, KNativePointerArray statementList, KUInt statementListLen)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto _statementList = reinterpret_cast<es2panda_AstNode**>(statementList);
    const auto _statementListLen = static_cast<KUInt>(statementListLen);
    auto result = GetImpl()->CreateBlockStatement(_context, _statementList, _statementListLen);
    return result;
}
KOALA_INTEROP_3(CreateBlockStatement, KNativePointer, KNativePointer, KNativePointerArray, KUInt);

KNativePointer impl_CreateFunctionDeclaration(KNativePointer context, KNativePointer func, KNativePointerArray annotations, KUInt annotationsLen, KBoolean isAnonymous)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto _func = reinterpret_cast<es2panda_AstNode*>(func);
    const auto _annotations = reinterpret_cast<es2panda_AstNode**>(annotations);
    const auto _annotationsLen = static_cast<KUInt>(annotationsLen);
    const auto _isAnonymous = static_cast<KBoolean>(isAnonymous);
    auto result = GetImpl()->CreateFunctionDeclaration(_context, _func, _annotations, _annotationsLen, _isAnonymous);
    return result;
}
KOALA_INTEROP_5(CreateFunctionDeclaration, KNativePointer, KNativePointer, KNativePointer, KNativePointerArray, KUInt, KBoolean);

KNativePointer impl_VariableDeclarationDeclaratorsConst(KNativePointer context, KNativePointer receiver)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto _receiver = reinterpret_cast<es2panda_AstNode*>(receiver);
    std::size_t length;
    auto result = GetImpl()->VariableDeclarationDeclaratorsConst(_context, _receiver, &length);
    return (void*)new std::vector<void*>(result, result + length);
}
KOALA_INTEROP_2(VariableDeclarationDeclaratorsConst, KNativePointer, KNativePointer, KNativePointer);

KNativePointer impl_CreateVariableDeclaration(KNativePointer context, KInt kind, KNativePointerArray declarators, KUInt declaratorsLen)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto _kind = static_cast<Es2pandaVariableDeclarationKind>(kind);
    const auto _declarators = reinterpret_cast<es2panda_AstNode**>(declarators);
    const auto _declaratorsLen = static_cast<KUInt>(declaratorsLen);
    auto result = GetImpl()->CreateVariableDeclaration(_context, _kind, _declarators, _declaratorsLen);
    return result;
}
KOALA_INTEROP_4(CreateVariableDeclaration, KNativePointer, KNativePointer, KInt, KNativePointerArray, KUInt);

KNativePointer impl_UpdateAnnotationUsageIr(KNativePointer context, KNativePointer original, KNativePointer expr)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto _original = reinterpret_cast<es2panda_AstNode*>(original);
    const auto _expr = reinterpret_cast<es2panda_AstNode*>(expr);
    auto result = GetImpl()->UpdateAnnotationUsageIr(_context, _original, _expr);
    return result;
}
KOALA_INTEROP_3(UpdateAnnotationUsageIr, KNativePointer, KNativePointer, KNativePointer, KNativePointer);

KNativePointer impl_CreateAnnotationUsageIr1(KNativePointer context, KNativePointer expr, KNativePointerArray properties, KUInt propertiesLen)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto _expr = reinterpret_cast<es2panda_AstNode*>(expr);
    const auto _properties = reinterpret_cast<es2panda_AstNode**>(properties);
    const auto _propertiesLen = static_cast<KUInt>(propertiesLen);
    auto result = GetImpl()->CreateAnnotationUsageIr1(_context, _expr, _properties, _propertiesLen);
    return result;
}
KOALA_INTEROP_4(CreateAnnotationUsageIr1, KNativePointer, KNativePointer, KNativePointer, KNativePointerArray, KUInt);

KNativePointer impl_UpdateAnnotationUsageIr1(KNativePointer context, KNativePointer original, KNativePointer expr, KNativePointerArray properties, KUInt propertiesLen)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto _original = reinterpret_cast<es2panda_AstNode*>(original);
    const auto _expr = reinterpret_cast<es2panda_AstNode*>(expr);
    const auto _properties = reinterpret_cast<es2panda_AstNode**>(properties);
    const auto _propertiesLen = static_cast<KUInt>(propertiesLen);
    auto result = GetImpl()->UpdateAnnotationUsageIr1(_context, _original, _expr, _properties, _propertiesLen);
    return result;
}
KOALA_INTEROP_5(UpdateAnnotationUsageIr1, KNativePointer, KNativePointer, KNativePointer, KNativePointer, KNativePointerArray, KUInt);

KNativePointer impl_AnnotationUsageIrProperties(KNativePointer context, KNativePointer receiver)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto _receiver = reinterpret_cast<es2panda_AstNode*>(receiver);
    std::size_t length;
    auto result = GetImpl()->AnnotationUsageIrProperties(_context, _receiver, &length);
    return new std::vector<void*>(result, result + length);
}
KOALA_INTEROP_2(AnnotationUsageIrProperties, KNativePointer, KNativePointer, KNativePointer);

KNativePointer impl_AnnotationUsageIrPropertiesPtrConst(KNativePointer context, KNativePointer receiver)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto _receiver = reinterpret_cast<es2panda_AstNode*>(receiver);
    std::size_t length;
    auto result = GetImpl()->AnnotationUsageIrPropertiesPtrConst(_context, _receiver, &length);
    return (void*)new std::vector<void*>(result, result + length);
}
KOALA_INTEROP_2(AnnotationUsageIrPropertiesPtrConst, KNativePointer, KNativePointer, KNativePointer);

KNativePointer impl_ClassDefinitionBody(KNativePointer context, KNativePointer receiver)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto _receiver = reinterpret_cast<es2panda_AstNode*>(receiver);
    std::size_t length;
    auto result = GetImpl()->ClassDefinitionBody(_context, _receiver, &length);
    return new std::vector<void*>(result, result + length);
}
KOALA_INTEROP_2(ClassDefinitionBody, KNativePointer, KNativePointer, KNativePointer);

KNativePointer impl_CreateClassDefinition1(KNativePointer context, KNativePointer ident, KNativePointerArray body, KUInt bodyLen, KInt modifiers, KInt flags)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto _ident = reinterpret_cast<es2panda_AstNode*>(ident);
    const auto _body = reinterpret_cast<es2panda_AstNode**>(body);
    const auto _bodyLen = static_cast<KUInt>(bodyLen);
    const auto _modifiers = static_cast<Es2pandaClassDefinitionModifiers>(modifiers);
    const auto _flags = static_cast<Es2pandaModifierFlags>(flags);
    auto result = GetImpl()->CreateClassDefinition1(_context, _ident, _body, _bodyLen, _modifiers, _flags);
    return result;
}
KOALA_INTEROP_6(CreateClassDefinition1, KNativePointer, KNativePointer, KNativePointer, KNativePointerArray, KUInt, KInt, KInt);


KNativePointer impl_TSTypeParameterDeclarationParamsConst(KNativePointer context, KNativePointer receiver)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto _receiver = reinterpret_cast<es2panda_AstNode*>(receiver);
    std::size_t length;
    auto result = GetImpl()->TSTypeParameterDeclarationParamsConst(_context, _receiver, &length);
    return (void*)new std::vector<void*>(result, result + length);
}
KOALA_INTEROP_2(TSTypeParameterDeclarationParamsConst, KNativePointer, KNativePointer, KNativePointer);

KNativePointer impl_CreateTSTypeParameterDeclaration(KNativePointer context, KNativePointerArray params, KUInt paramsLen, KUInt requiredParams)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto _params = reinterpret_cast<es2panda_AstNode**>(params);
    const auto _paramsLen = static_cast<KUInt>(paramsLen);
    const auto _requiredParams = static_cast<KUInt>(requiredParams);
    auto result = GetImpl()->CreateTSTypeParameterDeclaration(_context, _params, _paramsLen, _requiredParams);
    return result;
}
KOALA_INTEROP_4(CreateTSTypeParameterDeclaration, KNativePointer, KNativePointer, KNativePointerArray, KUInt, KUInt);

KNativePointer impl_CreateTSTypeParameterInstantiation(KNativePointer context, KNativePointerArray params, KUInt paramsLen)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto _params = reinterpret_cast<es2panda_AstNode**>(params);
    const auto _paramsLen = static_cast<KUInt>(paramsLen);
    auto result = GetImpl()->CreateTSTypeParameterInstantiation(_context, _params, _paramsLen);
    return result;
}
KOALA_INTEROP_3(CreateTSTypeParameterInstantiation, KNativePointer, KNativePointer, KNativePointerArray, KUInt);

KNativePointer impl_CreateETSNullTypeIr(KNativePointer context)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    auto result = GetImpl()->CreateETSNullTypeIr(_context);
    return result;
}
KOALA_INTEROP_1(CreateETSNullTypeIr, KNativePointer, KNativePointer);

KNativePointer impl_UpdateETSNullTypeIr(KNativePointer context, KNativePointer original)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto _original = reinterpret_cast<es2panda_AstNode*>(original);
    auto result = GetImpl()->UpdateETSNullTypeIr(_context, _original);
    return result;
}
KOALA_INTEROP_2(UpdateETSNullTypeIr, KNativePointer, KNativePointer, KNativePointer);

KNativePointer impl_ETSParameterExpressionAnnotations(KNativePointer context, KNativePointer receiver)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto _receiver = reinterpret_cast<es2panda_AstNode*>(receiver);
    std::size_t length;
    auto result = GetImpl()->ETSParameterExpressionAnnotations(_context, _receiver, &length);
    return new std::vector<void*>(result, result + length);
}
KOALA_INTEROP_2(ETSParameterExpressionAnnotations, KNativePointer, KNativePointer, KNativePointer);

void impl_ETSParameterExpressionSetAnnotations(KNativePointer context, KNativePointer receiver, KNativePointerArray annotations, KUInt annotationsLen)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto _receiver = reinterpret_cast<es2panda_AstNode*>(receiver);
    const auto _annotations = reinterpret_cast<es2panda_AstNode**>(annotations);
    const auto _annotationsLen = static_cast<KUInt>(annotationsLen);
    GetImpl()->ETSParameterExpressionSetAnnotations(_context, _receiver, _annotations, _annotationsLen);
    return ;
}
KOALA_INTEROP_V4(ETSParameterExpressionSetAnnotations, KNativePointer, KNativePointer, KNativePointerArray, KUInt);

KNativePointer impl_CreateTSInterfaceDeclaration(KNativePointer context, KNativePointerArray _extends, KUInt extendsLen, KNativePointer id, KNativePointer typeParams, KNativePointer body, KBoolean isStatic, KBoolean isExternal)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto __extends = reinterpret_cast<es2panda_AstNode**>(_extends);
    const auto _extendsLen = static_cast<KUInt>(extendsLen);
    const auto _id = reinterpret_cast<es2panda_AstNode*>(id);
    const auto _typeParams = reinterpret_cast<es2panda_AstNode*>(typeParams);
    const auto _body = reinterpret_cast<es2panda_AstNode*>(body);
    const auto _isStatic = static_cast<KBoolean>(isStatic);
    const auto _isExternal = static_cast<KBoolean>(isExternal);
    auto result = GetImpl()->CreateTSInterfaceDeclaration(_context, __extends, _extendsLen, _id, _typeParams, _body, _isStatic, _isExternal);
    return result;
}
KOALA_INTEROP_8(CreateTSInterfaceDeclaration, KNativePointer, KNativePointer, KNativePointerArray, KUInt, KNativePointer, KNativePointer, KNativePointer, KBoolean, KBoolean);

KNativePointer impl_CallExpressionArguments(KNativePointer context, KNativePointer receiver)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto _receiver = reinterpret_cast<es2panda_AstNode*>(receiver);
    std::size_t length;
    auto result = GetImpl()->CallExpressionArguments(_context, _receiver, &length);
    return new std::vector<void*>(result, result + length);
}
KOALA_INTEROP_2(CallExpressionArguments, KNativePointer, KNativePointer, KNativePointer);

KNativePointer impl_CreateCallExpression(KNativePointer context, KNativePointer callee, KNativePointerArray _arguments, KUInt argumentsLen, KNativePointer typeParams, KBoolean optional_arg, KBoolean trailingComma)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto _callee = reinterpret_cast<es2panda_AstNode*>(callee);
    const auto __arguments = reinterpret_cast<es2panda_AstNode**>(_arguments);
    const auto _argumentsLen = static_cast<KUInt>(argumentsLen);
    const auto _typeParams = reinterpret_cast<es2panda_AstNode*>(typeParams);
    const auto _optional_arg = static_cast<KBoolean>(optional_arg);
    const auto _trailingComma = static_cast<KBoolean>(trailingComma);
    auto result = GetImpl()->CreateCallExpression(_context, _callee, __arguments, _argumentsLen, _typeParams, _optional_arg, _trailingComma);
    return result;
}
KOALA_INTEROP_7(CreateCallExpression, KNativePointer, KNativePointer, KNativePointer, KNativePointerArray, KUInt, KNativePointer, KBoolean, KBoolean);

KNativePointer impl_CreateTSUnionType(KNativePointer context, KNativePointerArray types, KUInt typesLen)
{
    const auto _context = reinterpret_cast<es2panda_Context*>(context);
    const auto _types = reinterpret_cast<es2panda_AstNode**>(types);
    const auto _typesLen = static_cast<KUInt>(typesLen);
    auto result = GetImpl()->CreateTSUnionType(_context, _types, _typesLen);
    return result;
}
KOALA_INTEROP_3(CreateTSUnionType, KNativePointer, KNativePointer, KNativePointerArray, KUInt);

KInt impl_IdentifierIdentifierFlags(KNativePointer contextPtr, KNativePointer nodePtr) {
    // auto context = reinterpret_cast<es2panda_Context*>(contextPtr);
    // auto node = reinterpret_cast<es2panda_AstNode*>(nodePtr);

    // return
    //     (GetImpl()->IdentifierIsOptionalConst(context, node) ? (1 << 0) : 0) |
    //     (GetImpl()->IdentifierIsReferenceConst(context, node, Es2pandaScriptExtension::SCRIPT_EXTENSION_TS) ? (1 << 1) : 0) |
    //     (GetImpl()->IdentifierIsTdzConst(context, node) ? (1 << 2) : 0);
    return 0;
}
KOALA_INTEROP_2(IdentifierIdentifierFlags, KInt, KNativePointer, KNativePointer)

KNativePointer impl_CreateFunctionSignature(
    KNativePointer contextPtr,
    KNativePointer typeParamsPtr,
    KNativePointerArray paramsPtr,
    KInt paramsLen,
    KNativePointer returnTypeAnnotationPtr,
    KBoolean hasReceiver
) {
    auto context = reinterpret_cast<es2panda_Context*>(contextPtr);
    auto typeParams = reinterpret_cast<es2panda_AstNode*>(typeParamsPtr);
    auto params = reinterpret_cast<es2panda_AstNode**>(paramsPtr);
    auto returnTypeAnnotation = reinterpret_cast<es2panda_AstNode*>(returnTypeAnnotationPtr);

    return GetImpl()->CreateFunctionSignature(context, typeParams, params, paramsLen, returnTypeAnnotation, hasReceiver);
}
KOALA_INTEROP_6(CreateFunctionSignature, KNativePointer, KNativePointer, KNativePointer, KNativePointerArray, KInt, KNativePointer, KBoolean)
 
// KBoolean impl_CheckerStartChecker(KNativePointer contextPtr) {
//     auto context = reinterpret_cast<es2panda_Context*>(contextPtr);
//     return GetImpl()->CheckerStartChecker(context);
// }
// KOALA_INTEROP_1(CheckerStartChecker, KBoolean, KNativePointer)

KNativePointer impl_AnnotationAllowedAnnotations(KNativePointer contextPtr, KNativePointer nodePtr, KNativePointer returnLen) {
    auto context = reinterpret_cast<es2panda_Context*>(contextPtr);
    auto node = reinterpret_cast<es2panda_AstNode*>(nodePtr);
    std::size_t params_len = 0;
    auto annotations = GetImpl()->AnnotationAllowedAnnotations(context, node, &params_len);
    return new std::vector<void*>(annotations, annotations + params_len);
}
KOALA_INTEROP_3(AnnotationAllowedAnnotations, KNativePointer, KNativePointer, KNativePointer, KNativePointer)

KNativePointer impl_AstNodeUpdateAll(KNativePointer contextPtr, KNativePointer programPtr) {
    auto context = reinterpret_cast<es2panda_Context*>(contextPtr);
    auto program = reinterpret_cast<es2panda_AstNode*>(programPtr);

    GetImpl()->AstNodeForEach(program, SetRightParent, context);
    return program;
}
KOALA_INTEROP_2(AstNodeUpdateAll, KNativePointer, KNativePointer, KNativePointer)

} // namespace Es2panda::Bridge
