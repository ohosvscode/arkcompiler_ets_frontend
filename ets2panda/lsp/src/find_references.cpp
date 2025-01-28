#include "find_references.h"
#include "internal_api.h"

namespace ark::es2panda::lsp {
    vector<AstNode*> findReferences(es2panda_Context *currentCtx, size_t pos, es2panda_Context *searchCtx) {
        (void) currentCtx;
        (void) searchCtx;
        (void) pos;
        // auto node = GetTouchingToken(context, position, false);
        return {};
    }
    // vector<AstNode*> findReferences(es2panda_Context *context, CancellationToken *cancellationToken, const vector<SourceFile> sourceFiles, const SourceFile &sourceFile, size_t position) {
    //     (void) program;
    //     (void) cancellationToken;
    //     (void) sourceFiles;
    //     (void) sourceFile;
    //     (void) position;
    //     auto node = GetTouchingToken(context, position, false);
    //     return {};
    // }
}