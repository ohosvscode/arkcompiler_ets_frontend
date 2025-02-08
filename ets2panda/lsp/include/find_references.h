#ifndef FIND_REFERENCES_H
#define FIND_REFERENCES_H

#include <vector>

#include "ir/astNode.h"
#include "parser/program/program.h"
#include "es2panda.h"
#include "public/public.h"
#include "public/es2panda_lib.h"
#include "cancellation_token.h"
#include "internal_api.h"

namespace {
    typedef std::vector<ark::es2panda::lexer::SourcePosition> PositionList;
    typedef std::map<std::string, PositionList> FileRefMap;
}

namespace ark::es2panda::lsp {
    // Returns a map of file path and reference position list
    // NOTE(muhammet): Should it have C linkage?
    FileRefMap findFunctionReferences(const std::vector<SourceFile> &files, const ark::es2panda::SourceFile &file, size_t position);
}
/*
function findReferencedSymbols(program: Program, cancellationToken: CancellationToken, sourceFiles: readonly SourceFile[], sourceFile: SourceFile, position: number): ReferencedSymbol[] | undefined {
*/

#endif