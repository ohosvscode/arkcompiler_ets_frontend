#ifndef FIND_REFERENCES_H
#define FIND_REFERENCES_H

#include <vector>

#include "ir/astNode.h"
#include "parser/program/program.h"
#include "es2panda.h"
#include "public/public.h"
#include "cancellation_token.h"
#include "internal_api.h"

namespace ark::es2panda::lsp {

    using std::vector;
    using std::set;
    using std::map;
    using ark::es2panda::parser::Program;
    using ark::es2panda::ir::AstNode;
    using ark::es2panda::SourceFile;
    using ark::es2panda::public_lib::Context;
    using ark::es2panda::lsp::CancellationToken;
    using ark::es2panda::ir::CallExpression;
    using ark::es2panda::lexer::SourcePosition;

    struct SourcePosCmp {
        bool operator()(const SourcePosition &p1, const SourcePosition &p2) const {
            return p1.index == p2.index && p1.line == p2.line;
        }
    };

    typedef set<SourcePosition, SourcePosCmp> PositionList;
    vector<PositionList> findFunctionReferences(const vector<SourceFile> &files, const SourceFile &file, size_t position);
}
/*
function findReferencedSymbols(program: Program, cancellationToken: CancellationToken, sourceFiles: readonly SourceFile[], sourceFile: SourceFile, position: number): ReferencedSymbol[] | undefined {
*/

#endif