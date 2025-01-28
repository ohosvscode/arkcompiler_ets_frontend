#include "find_references.h"
#include "internal_api.h"

namespace ark::es2panda::lsp {
    vector<AstNode*> findReferences(es2panda_Context *ctx, AstNode* token) {
        (void) ctx;
        (void) token;
        auto name = std::string(token->Id()->Name());
        // Determin what consitutes a valid reference from the parent nodes
        auto isValidReference = [name, &token](AstNode *node) {
            (void) token;
            printf("Comparing %s and node %s\n", std::string{name}.c_str(), std::string{node->Id()->Name()}.c_str());
            return node->IsIdentifier();
        };
        // Get the AST from the context
        auto pctx = reinterpret_cast<Context*>(ctx);
        auto ast = reinterpret_cast<Program*>(pctx->parserProgram)->Ast();
        ast->FindChild([](AstNode *node) {
            if(node->IsIdentifier()) {
                auto identifier = node->AsIdentifier();
                (void)identifier;
            }
            if(node->IsMethodDefinition()) {
                auto name = node->AsMethodDefinition()->Function()->Id()->Name();
                printf("MethodDefinition name %s\n", std::string{name}.c_str());
            }
            return node->IsMethodDefinition() && node->AsMethodDefinition()->Function()->Id()->Name() == "dummy";
        });
        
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