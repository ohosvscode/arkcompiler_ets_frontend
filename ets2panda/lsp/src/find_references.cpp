#include "find_references.h"
#include "public/es2panda_lib.h"

#include <algorithm>
#include <cassert>

namespace ark::es2panda::lsp {

    using std::string;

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

    static string getIdentifierName(AstNode *node) {
        auto id = getIdentifier(node);
        if(id == nullptr) {
            return "";
        }
        return string{id->AsIdentifier()->Name()};
    }

    static bool areNamesEqual(AstNode *node1, AstNode *node2) {
        auto name1 = getIdentifierName(node1);
        auto name2 = getIdentifierName(node2);
        return name1 == name2;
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
        (void)srcFiles;
        (void)srcFile;
        (void)position;

        Initializer &initializer = Initializer::GetInstance();
        auto fp = string {srcFile.filePath};
        auto context = initializer.CreateContext(fp.c_str(), ES2PANDA_STATE_CHECKED);
        auto contextPublic = reinterpret_cast<Context*> (context);

        auto touchingToken = GetTouchingToken(context, position, true);
        if(touchingToken == nullptr) {
            printf("Token not found\n");
            return {};
        }
        printf("Touching token is\n%s\n", touchingToken->DumpJSON().c_str());

        // Get the identifier name
        string tokenName;
        {
            auto id = getIdentifier(touchingToken);
            if(id) {
                tokenName = string{id->AsIdentifier()->Name()};
            }
            if(tokenName.empty()) {
                printf("Token name is empty\n");
                return {};
            }
        }

        // Figure out the type of the token is it a CallExpression a MethodDefinition or a FunctionDeclaration
        // then get the signature
        checker::Signature *signature = getSignature(touchingToken);
        if(signature)
            printf("Signature: %s\n", signature->ToString().c_str());
        printf("Token Name: %s\n", tokenName.c_str());

        // Callback for valid references, will traverse sources looking for references using this
        using ark::es2panda::checker::TypeRelation;
        auto cb = [signature, touchingToken, contextPublic](AstNode *node) {
            auto sameName = areNamesEqual(touchingToken, node);
            checker::Signature *nodeSignature = getSignature(node);
            auto nodeName = getIdentifierName(node);
            if(nodeSignature)
                printf("Found function %s for node %s\n", nodeSignature->ToString().c_str(), nodeName.c_str());
            if(nodeSignature == nullptr || signature == nullptr) {
                // printf("%s is null\n", nodeSignature == nullptr ? "Node Signature" : "Signature");
                return false;
            }
            assert(nodeSignature != nullptr);
            assert(signature != nullptr);
            auto sameSignature = contextPublic->checker->Relation()->IsCompatibleTo(signature, nodeSignature);
            auto isValidReference = sameSignature && sameName;
            if(sameName && !sameSignature) {
                printf("Found reference with same name but different signature: %s\n", node->DumpJSON().c_str());
            }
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
                            printf("Skipping file: %s because it's not %s\n", string{filePath}.c_str(), string{srcFile.filePath}.c_str());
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