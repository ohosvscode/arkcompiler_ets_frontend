#include "find_references.h"
#include "public/es2panda_lib.h"

#include <algorithm>

namespace ark::es2panda::lsp {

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
        if(id1 == nullptr || id2 == nullptr) {
            return false;
        }
        auto name1 = id1->AsIdentifier()->Name();
        auto name2 = id2->AsIdentifier()->Name();
        return name1 == name2;
    }

    // static vector<SourceLocation> getReferencesWithinFile(const SourceFile &srcFile, AstNode *node) {
    //     return {};
    // }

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
            auto sameSignature = contextPublic->checker->Relation()->IsCompatibleTo(signature, nodeSignature);
            // auto relation = new TypeRelation(contextPublic->checker);
            // signature->Compatible(relation, nodeSignature);
            auto isValidReference = sameSignature && nameEqual && isFunction;
            if(isValidReference) {
                printf("Found reference: %s\n", node->DumpJSON().c_str());
            }
            return isValidReference;
        };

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
                            printf("Skipping file: %s because it's not %s\n", std::string{filePath}.c_str(), std::string{srcFile.filePath}.c_str());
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