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

    // Search the touching token from the current context within another context
    vector<AstNode*> findReferences(es2panda_Context *currentCtx, size_t pos, es2panda_Context *searchCtx);
    // vector<AstNode*> findReferences(es2panda_Context *context, CancellationToken *cancellationToken, const vector<SourceFile> sourceFiles, const SourceFile &sourceFile, size_t position);
}
/*
function findReferencedSymbols(program: Program, cancellationToken: CancellationToken, sourceFiles: readonly SourceFile[], sourceFile: SourceFile, position: number): ReferencedSymbol[] | undefined {
*/