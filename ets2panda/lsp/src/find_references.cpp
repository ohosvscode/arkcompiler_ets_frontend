#include "find_references.h"
#include "public/es2panda_lib.h"

namespace ark::es2panda::lsp {

    struct TokenInfo {
        checker::Type* type;
        std::string name;
    };

    extern "C" vector<AstNode*> findFunctionReferencesFromNode(const SourceFile &srcFile, AstNode* token) {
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
        // Initializer &initializer = Initializer::GetInstance();
        // auto fp = std::string {srcFile.filePath};
        // auto context = initializer.CreateContext(fp.c_str(), ES2PANDA_STATE_CHECKED);
        // initializer.DestroyContext(context);
        return {};
    }

    extern "C" vector<vector<AstNode*>> findFunctionReferences(const vector<SourceFile> &srcFiles, const SourceFile &srcFile, size_t position) {
        (void)srcFiles;
        (void)srcFile;
        (void)position;
        vector<vector<AstNode*>> result;

        auto impl_ = es2panda_GetImpl(ES2PANDA_LIB_VERSION);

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
                result.push_back(findFunctionReferencesFromNode(fl, token));
            }
        } else {
            printf("Token is not a call expression\n");
            printf("%s\n", token->DumpJSON().c_str());
            return {};
        }

        impl_->DestroyContext(context);
        return result;
    }

}