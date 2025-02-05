#include "find_references.h"
#include "public/es2panda_lib.h"

#include <algorithm>
#include <cassert>

namespace ark::es2panda::lsp {

    using std::string;

    static AstNode *getIdentifier(AstNode *node) {
        if(!node->IsIdentifier()) {
            return node->FindChild([](AstNode *node) {
                return node->IsIdentifier();
            });
        }
        return node;
    }

    static AstNode *getCallExpression(AstNode *node) {
        if(!node->IsCallExpression()) {
            return node->FindChild([](AstNode *node) {
                return node->IsCallExpression();
            });
        }
        return node;
    }

    static AstNode *getMethodDefinition(AstNode *node) {
        if(!node->IsMethodDefinition()) {
            return node->FindChild([](AstNode *node) {
                return node->IsMethodDefinition();
            });
        }
        return node;
    }

    static AstNode *getFunctionDeclaration(AstNode *node) {
        if(!node->IsFunctionDeclaration()) {
            return node->FindChild([](AstNode *node) {
                return node->IsFunctionDeclaration();
            });
        }
        return node;
    }

    static string getIdentifierName(AstNode *node) {
        auto id = getIdentifier(node);
        if(id == nullptr) {
            return "";
        }
        return string{id->AsIdentifier()->Name()};
    }

    static checker::Signature *getSignature(AstNode *node) {
        if(getCallExpression(node)) {
            return getCallExpression(node)->AsCallExpression()->Signature();
        } else if(getMethodDefinition(node)) {
            return getMethodDefinition(node)->AsMethodDefinition()->Function()->Signature();
        } else if(getFunctionDeclaration(node)) {
            return getFunctionDeclaration(node)->AsFunctionDeclaration()->Function()->Signature();
        }
        return nullptr;
    }

    vector<vector<SourceLocation>> findFunctionReferences(const vector<SourceFile> &srcFiles, const SourceFile &srcFile, size_t position) {
        Initializer &initializer = Initializer::GetInstance();
        auto fp = string {srcFile.filePath};
        auto context = initializer.CreateContext(fp.c_str(), ES2PANDA_STATE_CHECKED);
        auto contextPublic = reinterpret_cast<Context*> (context);

        auto touchingToken = GetTouchingToken(context, position, true);
        if(touchingToken == nullptr) {
            printf("Token not found\n");
            return {};
        }

        // Get the identifier name
        string tokenName = getIdentifierName(touchingToken);
        if(tokenName.empty()) {
            printf("Token name is empty\n");
            return {};
        }

        // Figure out the type of the token is it a CallExpression a MethodDefinition or a FunctionDeclaration
        // then get the signature
        checker::Signature *tokenSignature = getSignature(touchingToken);

        printf("Touching token:\n%s\n", touchingToken->AsCallExpression()->Scope()->Node()->ToString().c_str());

        // Callback for valid references, will traverse sources looking for references using this
        using ark::es2panda::checker::TypeRelation;
        auto cb = [tokenSignature, contextPublic, tokenName](AstNode *referenceNode) {
            auto nodeName = getIdentifierName(referenceNode);
            auto sameName = nodeName == tokenName;
            checker::Signature *nodeSignature = getSignature(referenceNode);
            auto sameSignature = nodeSignature != nullptr && tokenSignature != nullptr && contextPublic->checker->Relation()->IsCompatibleTo(tokenSignature, nodeSignature);
            auto isValidReference = sameSignature && sameName;
            if(isValidReference) {
                printf("Reference Node: %s %20s, Touching Node: %s %20s\n",
                    nodeName.c_str(),
                    nodeSignature == nullptr ? "null" : nodeSignature->ToString().c_str(),
                    tokenName.c_str(),
                    tokenSignature == nullptr ? "null" : tokenSignature->ToString().c_str()
                );
            }
            return isValidReference;
        };

        // Spike scope
        // contextPublic->checker->VarBinder()->GetScope()->""

        // Iterate over the sources and find the references
        vector<vector<SourceLocation>> result;
        {
            auto directSources = contextPublic->parserProgram->DirectExternalSources();
            if(directSources.empty()) {
                printf("No direct sources\n");
                return {};
            }
            for(auto entry: directSources) {
                auto programList = entry.second;
                for(auto program: programList) {
                    // Skip files that arent within the sources list
                    {
                        auto filePath = program->SourceFile().GetPath();
                        auto it = std::find_if(srcFiles.begin(), srcFiles.end(), [filePath](const SourceFile &srcFile) {
                            return filePath == srcFile.filePath;
                        });
                        if(it == srcFiles.end()) {
                            continue;
                        }
                    }
                    program->Ast()->FindChild(cb);
                }
            }
        }

        initializer.DestroyContext(context);
        return {};
    }

}