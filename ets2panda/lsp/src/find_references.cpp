#include "find_references.h"
#include "public/es2panda_lib.h"

namespace ark::es2panda::lsp {

    vector<SourceLocation> findFunctionReferencesFromNode(const SourceFile &srcFile, AstNode *token) {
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

        return {};
    }

    static AstNode *getIdentifier(AstNode *node) {
        if(!node->IsIdentifier()) {
            node = node->FindChild([](AstNode *node) {
                return node->IsIdentifier();
            });
        }
        return node;
    }

    static AstNode *getCallExpression(AstNode *node) {
        if(!node->IsCallExpression()) {
            node = node->FindChild([](AstNode *node) {
                return node->IsCallExpression();
            });
        }
        return node;
    }

    static AstNode *getMethodDefinition(AstNode *node) {
        if(!node->IsMethodDefinition()) {
            node = node->FindChild([](AstNode *node) {
                return node->IsMethodDefinition();
            });
        }
        return node;
    }

    static AstNode *getFunctionDeclaration(AstNode *node) {
        if(!node->IsFunctionDeclaration()) {
            node = node->FindChild([](AstNode *node) {
                return node->IsFunctionDeclaration();
            });
        }
        return node;
    }

    vector<vector<SourceLocation>> findFunctionReferences(const vector<SourceFile> &srcFiles, const SourceFile &srcFile, size_t position) {
        (void)srcFiles;
        (void)srcFile;
        (void)position;

        Initializer &initializer = Initializer::GetInstance();
        auto fp = std::string {srcFile.filePath};
        auto context = initializer.CreateContext(fp.c_str(), ES2PANDA_STATE_CHECKED);
        auto contextPublic = reinterpret_cast<Context*> (context);

        auto token = GetTouchingToken(context, position, false);
        if(token == nullptr) {
            printf("Token not found\n");
            return {};
        }

        // Get the identifier name
        auto id = getIdentifier(token);
        if(id == nullptr) {
            printf("Identifier not found\n");
            return {};
        }
        auto tokenName = std::string{id->AsIdentifier()->Name()};

        // Figure out the type of the token is it a CallExpression a MethodDefinition or a FunctionDeclaration
        checker::Signature *signature = nullptr;
        if(getCallExpression(token)) {
            token = getCallExpression(token);
            signature = token->AsCallExpression()->Signature();
        } else if(getMethodDefinition(token)) {
            token = getMethodDefinition(token);
            signature = token->AsMethodDefinition()->Function()->Signature();
        } else if(getFunctionDeclaration(token)) {
            token = getFunctionDeclaration(token);
            signature = token->AsFunctionDeclaration()->Function()->Signature();
        }
        auto signatureToHash = [](checker::Signature *signature) {
            auto params = signature->GetSignatureInfo()->params;
            for(auto param: params) {
                printf("Param Name: %s, Type id: %ld\n", std::string{param->Name()}.c_str(), param->TsType()->Id());
            }
        };
        signatureToHash(signature);
        auto tokenType = token->Check(contextPublic->checker->AsETSChecker());
        printf("Token Name: %s\n", tokenName.c_str());
        initializer.DestroyContext(context);

        vector<vector<AstNode*>> result;
        for(auto fl: srcFiles) {
            printf("File path in loop %s\n", std::string{fl.filePath}.c_str());

            vector<AstNode*> nodeList;
            Initializer &innerInitializer = Initializer::GetInstance();
            auto fpInner = std::string {fl.filePath};
            auto innerCtx = innerInitializer.CreateContext(fpInner.c_str(), ES2PANDA_STATE_CHECKED);
            auto innerCtxPublic = reinterpret_cast<Context*> (innerCtx);

            auto cb = [&tokenName, &tokenType, &nodeList, &innerCtxPublic](AstNode *node) {
                // printf("Node Position Info Index: %2ld Line %2ld\n%s\n", node->Start().index, node->Start().line, node->DumpJSON().c_str());
                // Has to be a CallExpression
                if(!node->IsCallExpression()) {
                    node = node->FindChild([](AstNode *node) {
                        return node->IsCallExpression();
                    });
                    if(!node) {
                        return false;
                    }
                }
                auto callee = node->AsCallExpression()->Callee();
                // Has to have the same name
                auto nodeName = callee->IsIdentifier() ? std::string{callee->AsIdentifier()->Name()} : "";
                // auto nodeName = node->IsIdentifier() ? std::string{node->AsIdentifier()->Name()} : "";
                if(nodeName.empty()) {
                    return false;
                }
                // printf("Call Expression Node:\n%s\n", node->DumpJSON().c_str());
                // Check callee type
                auto nodeType = callee->Check(innerCtxPublic->checker->AsETSChecker());
                auto isRef = nodeName == tokenName && nodeType == tokenType;
                if(isRef) {
                    // printf("Node: %s\n", node->DumpJSON().c_str());
                    nodeList.push_back(node->Clone(innerCtxPublic->allocator, nullptr));
                }
                return false;
            };
            result.push_back(nodeList);
            (void)cb;
            auto ast = innerCtxPublic->parserProgram->Ast();
            ast->FindChild(cb);
            innerInitializer.DestroyContext(innerCtx);
        }

        return {};
    }

}