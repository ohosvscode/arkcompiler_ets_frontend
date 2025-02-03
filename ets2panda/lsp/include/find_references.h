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
    using ark::es2panda::parser::Program;
    using ark::es2panda::ir::AstNode;
    using ark::es2panda::SourceFile;
    using ark::es2panda::public_lib::Context;
    using ark::es2panda::lsp::CancellationToken;
    using ark::es2panda::ir::CallExpression;
    using ark::es2panda::lexer::SourceLocation;

    struct TokenInfo {
        checker::VerifiedType type;
        std::string name;
    };

    // Search the token within a context
    vector<SourceLocation> findFunctionReferencesFromNode(const SourceFile &file, AstNode *token);
    vector<vector<SourceLocation>> findFunctionReferences(const vector<SourceFile> &files, const SourceFile &file, size_t position);
}
/*
function findReferencedSymbols(program: Program, cancellationToken: CancellationToken, sourceFiles: readonly SourceFile[], sourceFile: SourceFile, position: number): ReferencedSymbol[] | undefined {
*/

#endif