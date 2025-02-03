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

    static bool areNamesEqual(AstNode *node1, AstNode *node2) {
        auto id1 = getIdentifier(node1);
        auto id2 = getIdentifier(node2);
        if(!id1 || !id2) {
            return false;
        }
        auto name1 = node1->AsIdentifier()->Name();
        auto name2 = node2->AsIdentifier()->Name();
        return name1 == name2;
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
        std::string tokenName;
        {
            auto id = getIdentifier(token);
            if(id) {
                tokenName = std::string{id->AsIdentifier()->Name()};
            }
            if(tokenName.empty()) {
                printf("Token name is empty\n");
                return {};
            }
        }

        // Figure out the type of the token is it a CallExpression a MethodDefinition or a FunctionDeclaration
        // then get the signature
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
        auto tokenType = token->Check(contextPublic->checker->AsETSChecker());
        printf("Token Name: %s\n", tokenName.c_str());

        // Callback for valid references, will traverse sources looking for references using this
        using ark::es2panda::checker::TypeRelation;
        auto cb = [signature, token, contextPublic](AstNode *node) {
            auto nameEqual = areNamesEqual(token, node);
            auto isFunction = node->IsFunctionDeclaration() || node->IsMethodDefinition() || node->IsCallExpression();
            checker::Signature *nodeSignature = nullptr;
            if(node->IsCallExpression()) {
                nodeSignature = node->AsCallExpression()->Signature();
            } else if(node->IsMethodDefinition()) {
                nodeSignature = node->AsMethodDefinition()->Function()->Signature();
            } else if(node->IsFunctionDeclaration()) {
                nodeSignature = node->AsFunctionDeclaration()->Function()->Signature();
            }
            TypeRelation typeRelation(contextPublic->checker);
            signature->Compatible(&typeRelation, nodeSignature);
            auto sameSignature = typeRelation.Result();
            return false;
        };

        vector<vector<AstNode*>> result;
        for(auto fl: srcFiles) {
            printf("File path in loop %s\n", std::string{fl.filePath}.c_str());

            vector<AstNode*> nodeList;
            Initializer &innerInitializer = Initializer::GetInstance();
            auto fpInner = std::string {fl.filePath};
            auto innerCtx = innerInitializer.CreateContext(fpInner.c_str(), ES2PANDA_STATE_CHECKED);
            auto innerCtxPublic = reinterpret_cast<Context*> (innerCtx);

            result.push_back(nodeList);
            auto ast = innerCtxPublic->parserProgram->Ast();
            ast->FindChild(cb);
            innerInitializer.DestroyContext(innerCtx);
        }

        initializer.DestroyContext(context);
        return {};
    }

}