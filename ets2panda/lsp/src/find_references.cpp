#include "find_references.h"
#include "public/es2panda_lib.h"

namespace ark::es2panda::lsp {

    vector<AstNode*> findFunctionReferencesFromNode(const SourceFile &srcFile, AstNode *token) {
        (void)srcFile;
        (void)token;

        if(token->IsIdentifier()) {
            printf("Token is an identifier\n");
        }

        Initializer &initializer = Initializer::GetInstance();
        auto fp = std::string {srcFile.filePath};
        auto context = initializer.CreateContext(fp.c_str(), ES2PANDA_STATE_CHECKED);
        auto pctx = reinterpret_cast<Context*> (context);
        auto ast = pctx->parserProgram->Ast();
        (void) ast;
        initializer.DestroyContext(context);

        auto tokenName = token->AsIdentifier()->Name();
        auto tokenType = token->Check(pctx->checker->AsETSChecker());

        vector<AstNode*> res;
        auto cb = [tokenName, tokenType, pctx, &res](AstNode *node) {
            auto nodeType = node->Check(pctx->checker->AsETSChecker());
            auto isRef = node->IsIdentifier() && node->AsIdentifier()->Name() == tokenName && nodeType == tokenType;
            if(isRef) {
                res.push_back(node->Clone(pctx->allocator, nullptr));
            }
            return false;
        };

        ast->FindChild(cb);

        return res;
    }

    vector<vector<AstNode*>> findFunctionReferences(const vector<SourceFile> &srcFiles, const SourceFile &srcFile, size_t position) {
        (void)srcFiles;
        (void)srcFile;
        (void)position;
        vector<vector<AstNode*>> result;

        Initializer &initializer = Initializer::GetInstance();
        auto fp = std::string {srcFile.filePath};
        auto context = initializer.CreateContext(fp.c_str(), ES2PANDA_STATE_CHECKED);
        auto contextPublic = reinterpret_cast<Context*> (context);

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
        auto tokenName = std::string{token->AsIdentifier()->Name()};
        auto tokenType = token->Check(contextPublic->checker->AsETSChecker());
        auto cln = token->Clone(initializer.Allocator(), nullptr);
        (void)tokenType;
        (void)cln;
        printf("Token Name: %s\n", tokenName.c_str());
        initializer.DestroyContext(context);


        // result.push_back(findFunctionReferencesFromNode(srcFiles.front(), cln));
        vector<vector<AstNode*>> refs;
        for(auto fl: srcFiles) {
            printf("File path in loop %s\n", std::string{fl.filePath}.c_str());

            vector<AstNode*> nodeList;
            Initializer &innerInitializer = Initializer::GetInstance();
            auto fpInner = std::string {fl.filePath};
            auto innerCtx = innerInitializer.CreateContext(fpInner.c_str(), ES2PANDA_STATE_CHECKED);
            auto innerCtxPublic = reinterpret_cast<Context*> (innerCtx);

            auto cb = [&tokenName, &tokenType, &nodeList, &innerCtxPublic](AstNode *node) {
                auto nodeName = node->IsIdentifier() ? std::string{node->AsIdentifier()->Name()} : "";
                if(nodeName.empty()) {
                    return false;
                }
                auto nodeType = node->Check(innerCtxPublic->checker->AsETSChecker());
                if(node->IsCallExpression() && nodeName == tokenName) {
                    auto callExpr = node->AsCallExpression();
                    auto callee = callExpr->Callee();
                    nodeType = callee->Check(innerCtxPublic->checker->AsETSChecker());
                    printf("Callee: %s\n", callee->DumpJSON().c_str());
                }
                // if(nodeName == tokenName) {
                //     printf("Node: %s\n", node->DumpJSON().c_str());
                // }
                auto isRef = node->IsIdentifier() && nodeName == tokenName && nodeType == tokenType;
                if(isRef) {
                    printf("Node: %s\n", node->DumpJSON().c_str());
                    nodeList.push_back(node->Clone(innerCtxPublic->allocator, nullptr));
                }
                return false;
            };
            (void)cb;
            auto ast = innerCtxPublic->parserProgram->Ast();
            ast->FindChild(cb);
            innerInitializer.DestroyContext(innerCtx);
        }

        // for(auto nodeList: refs) {
        //     for(auto node: nodeList) {
        //         printf("Node: %s\n", node->DumpJSON().c_str());
        //     }
        // }
        
        return result;
    }

}