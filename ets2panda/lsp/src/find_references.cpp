#include "find_references.h"
#include "internal_api.h"

namespace ark::es2panda::lsp {


    vector<AstNode*> findFunctionReferences(const SourceFile &srcFile, AstNode* token) {
        (void)srcFile;
        (void)token;
        if(!token->IsCallExpression()) {
            printf("Token is not a call expression\n");
            return {};
        }
        auto call = token->AsCallExpression();
        auto callee = call->Callee();
        if(callee->IsIdentifier()) {
            auto name = std::string{callee->AsIdentifier()->Name()};
            auto type = callee->Type();
            (void)name;
            (void)type;
            printf("Callee Name: %s\n", name.c_str());
            printf("%s\n", callee->DumpJSON().c_str());
        }
        Initializer &initializer = Initializer::GetInstance();
        auto fp = std::string {srcFile.filePath};
        auto context = initializer.CreateContext(fp.c_str(), ES2PANDA_STATE_CHECKED);
        initializer.DestroyContext(context);
        return {};
    }

    vector<vector<AstNode*>> findFunctionReferences(const vector<SourceFile> &srcFiles, SourceFile srcFile, size_t position) {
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
        if(token->IsExpressionStatement()) {
            token = token->FindChild([](AstNode *node) {
                (void) node;
                return true;
            });
        }
        if(token->IsCallExpression()) {
            // auto call = token->AsCallExpression();

            for(auto &fl : srcFiles) {
                result.push_back(findFunctionReferences(fl, token));
            }
        } else {
            printf("Token is not a call expression\n");
            return {};
        }

        initializer.DestroyContext(context);
        return result;
    }
}