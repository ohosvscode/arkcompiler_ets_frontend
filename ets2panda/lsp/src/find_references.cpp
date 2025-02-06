#include "find_references.h"
#include "public/es2panda_lib.h"

#include <algorithm>
#include <cassert>

namespace ark::es2panda::lsp {

    using std::string;
    using ark::es2panda::lexer::SourcePosition;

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

    // NOTE(muhammet): Have to check owner, only a matter of time before it segfaults
    static AstNode *getOwner(checker::Signature *signature) {
        return signature->OwnerVar()->Declaration()->Node();
    }

    vector<vector<SourcePosition>> findFunctionReferences(const vector<SourceFile> &srcFiles, const SourceFile &srcFile, size_t position) {
        Initializer &initializer = Initializer::GetInstance();
        auto fp = string {srcFile.filePath};
        auto context = initializer.CreateContext(fp.c_str(), ES2PANDA_STATE_LOWERED);
        // auto context = initializer.CreateContext(fp.c_str(), ES2PANDA_STATE_CHECKED);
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

        // Debug scoping
        {
            auto callExpr = getCallExpression(touchingToken);
            assert(callExpr != nullptr);
        }


        // Get the owner of the token to compare with the references
        auto tokenOwner = getOwner(tokenSignature);
        vector<vector<SourcePosition>> result;

        // NOTE(muhammet): Need a better way to prevent duplicates, this is very sketchy
        auto duplicatePos = [&](SourcePosition pos) {
            if(result.empty()) {
                return false;
            }
            if(result.back().empty()) {
                return false;
            }
            return result.back().back().index == pos.index && result.back().back().line == pos.line;
        };

        // Callback for valid references, will traverse sources collecting references using this
        auto referenceCallback = [&] (AstNode *referenceNode) {
            auto refSignature = getSignature(referenceNode);

            // Skip if the reference is not a function call/def/decl
            if(refSignature == nullptr) {
                return false;
            }

            // Skip if the name is different
            if(tokenName != getIdentifierName(referenceNode)) {
                return false;
            }

            // Debug
            if(false)
            {
                printf("Ref Signature: %s\n", refSignature->ToString().c_str());
                auto name = getIdentifierName(referenceNode);
                printf("Not a valid reference: %s %s at line: %ld, pos: %ld\n", name.c_str(), refSignature->ToString().c_str(), referenceNode->Start().line, referenceNode->Start().index);
            }

            // Re-adjust the pos to the start of the identifier
            auto spos = referenceNode->Start();
            {
                auto id = getIdentifier(referenceNode);
                if(id != nullptr) {
                    spos = id->Start();
                }
            }

            // NOTE(muhammet): This check might be very unreliable or just wrong for some cases, needs investigation
            auto refOwn = getOwner(refSignature);
            auto isValidReference = refOwn == tokenOwner && getIdentifierName(referenceNode) == tokenName && !duplicatePos(referenceNode->Start());
            if(isValidReference) {
                printf("Reference found at line %ld, pos %ld\n", spos.line, spos.index);
                result.back().push_back(spos);
            }
            return false;
        };

        auto searchProgram = [&](Program *program) {
            printf("Searching program %s\n", string{program->SourceFile().GetPath()}.c_str());
            // Skip files that arent within the sources list
            auto filePath = program->SourceFile().GetPath();
            auto it = std::find_if(srcFiles.begin(), srcFiles.end(), [filePath](const SourceFile &srcFile) {
                return filePath == srcFile.filePath;
            });
            if(it == srcFiles.end() && filePath != srcFile.filePath) {
                return;
            }
            program->Ast()->FindChild(referenceCallback);
        };

        // Iterate over the sources and find the references
        {
            auto directSources = contextPublic->parserProgram->DirectExternalSources();
            if(directSources.empty()) {
                // NOTE(muhammet): Remove debug lines
                printf("No direct sources\n");
                return {};
            }
            // Search direct sources
            for(auto entry: directSources) {
                auto programList = entry.second;
                result.push_back({});
                for(auto program: programList) {
                    searchProgram(program);
                }
            }
            // Search the same file as well
            result.push_back({});
            searchProgram(contextPublic->parserProgram);
        }

        initializer.DestroyContext(context);
        return result;
    }
}
