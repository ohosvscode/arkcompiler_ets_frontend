#include "services/find_references.h"

namespace ark::es2panda::lsp {
    vector<SourceFile*> findReferences(Program *program, CancellationToken *cancellationToken, const vector<SourceFile> sourceFiles, const SourceFile &sourceFile, size_t position) {
        (void) program;
        (void) cancellationToken;
        (void) sourceFiles;
        (void) sourceFile;
        (void) position;
        return {};
    }
}