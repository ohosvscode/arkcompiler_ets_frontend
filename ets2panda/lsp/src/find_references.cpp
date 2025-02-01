#include "find_references.h"
#include "public/es2panda_lib.h"

namespace ark::es2panda::lsp {

    vector<AstNode*> findFunctionReferencesFromNode(const SourceFile &srcFile, TokenInfo tokenInfo) {
        (void)srcFile;
        (void)tokenInfo;

        Initializer &initializer = Initializer::GetInstance();
        auto fp = std::string {srcFile.filePath};
        auto context = initializer.CreateContext(fp.c_str(), ES2PANDA_STATE_CHECKED);
        auto context = reinterpret_cast<Context*> (initializer.CreateContext(fp.c_str(), ES2PANDA_STATE_CHECKED));
        auto ast = context->parserProgram->Ast();
        vector<AstNode*> 
        initializer.DestroyContext(context);

        return {};
    }

    vector<vector<AstNode*>> findFunctionReferences(const vector<SourceFile> &srcFiles, const SourceFile &srcFile, size_t position) {
        (void)srcFiles;
        (void)srcFile;
        (void)position;
        vector<vector<AstNode*>> result;

        Initializer &initializer = Initializer::GetInstance();
        auto fp = std::string {srcFile.filePath};
        auto context = initializer.CreateContext(fp.c_str(), ES2PANDA_STATE_CHECKED);

        auto token = GetTouchingToken(context, position, false);
        if(token == nullptr) {
            printf("Token not found\n");
            return {};
        }
        if(!token->IsIdentifier()) {
            token = token->FindChild([](AstNode *node) {
                return node->IsIdentifier();
            });
            if(!token) {
                printf("Token not an identifier\n");
                return {};
            }
        }
        std::string name = std::string{token->AsIdentifier()->Name()};
        auto type = token->Check(reinterpret_cast<public_lib::Context *>(context)->checker->AsETSChecker());
        (void)type;
        auto tokenInfo = TokenInfo {type , name};
        printf("Token Name: %s\n", name.c_str());
        initializer.DestroyContext(context);

        result.push_back(findFunctionReferencesFromNode(srcFiles.front(), tokenInfo));
        
        return result;
    }

}