#include "find_references.h"
#include "public/es2panda_lib.h"

#include <algorithm>
#include <cassert>
#include <map>
#include <utility>

namespace ark::es2panda::lsp {

    using ark::es2panda::lexer::SourcePosition;
    using std::pair;

    namespace {
        // AstNode *getIdentifier(AstNode *node) {
        //     if(!node->IsIdentifier()) {
        //         return node->FindChild([](AstNode *node) {
        //             return node->IsIdentifier();
        //         });
        //     }
        //     return node;
        // }

        AstNode *getCallExpression(AstNode *node) {
            if(!node->IsCallExpression()) {
                return node->FindChild([](AstNode *node) {
                    return node->IsCallExpression();
                });
            }
            return node;
        }

        AstNode *getMethodDefinition(AstNode *node) {
            if(!node->IsMethodDefinition()) {
                return node->FindChild([](AstNode *node) {
                    return node->IsMethodDefinition();
                });
            }
            return node;
        }

        AstNode *getFunctionDeclaration(AstNode *node) {
            if(!node->IsFunctionDeclaration()) {
                return node->FindChild([](AstNode *node) {
                    return node->IsFunctionDeclaration();
                });
            }
            return node;
        }

        // string getIdentifierName(AstNode *node) {
        //     auto id = getIdentifier(node);
        //     if(id == nullptr) {
        //         return "";
        //     }
        //     return string{id->AsIdentifier()->Name()};
        // }

        checker::Signature *getSignature(AstNode *node) {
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
        AstNode *getOwner(checker::Signature *signature) {
            if(!signature->OwnerVar()) {
                return nullptr;
            }
            if(!signature->OwnerVar()->Declaration()) {
                return nullptr;
            }
            return signature->OwnerVar()->Declaration()->Node();
        }

        // Used because '<' is defined automatically {Index, Line}
        typedef pair<size_t, size_t> Pos;
        typedef set<Pos> PosList;
        SourcePosition toSourcePos(Pos pos) {
            return SourcePosition{pos.first, pos.second};
        }

        // NOTE(muhammet): This may be wrong for comparison, have to investigate
        typedef string OwnerId;
        OwnerId getOwnerId(AstNode *node) {
            auto signature = getSignature(node);
            if(!signature) {
                return "";
            }
            auto owner = getOwner(signature);
            if(!owner) {
                return "";
            }
            return owner->DumpJSON();
        }

        PositionList findFunctionReferences(const SourceFile &srcFile, OwnerId tokenId) {
            Initializer &initializer = Initializer::GetInstance();
            auto fp = string {srcFile.filePath};
            auto context = initializer.CreateContext(fp.c_str(), ES2PANDA_STATE_CHECKED);
            PosList posList;
            auto cb = [&posList, tokenId](AstNode* node) {
                auto nodeId = getOwnerId(node);
                if(nodeId == tokenId) {
                    posList.insert({node->Start().index, node->Start().line});
                    // printf("Found ref at index %ld, line %ld\n%s\n", node->Start().index, node->Start().line, node->DumpJSON().c_str());
                }
                return false;
            };
            auto pctx = reinterpret_cast<Context*> (context);
            auto ast = pctx->parserProgram->Ast();
            ast->FindChild(cb);
            initializer.DestroyContext(context);

            PositionList res;
            for(auto pos: posList) {
                res.push_back(toSourcePos(pos));
            }
            return res;
        }
    }

    map<string, PositionList> findFunctionReferences(const vector<SourceFile> &srcFiles, const SourceFile &srcFile, size_t position) {
        Initializer &initializer = Initializer::GetInstance();
        auto fp = string {srcFile.filePath};
        auto context = initializer.CreateContext(fp.c_str(), ES2PANDA_STATE_CHECKED);
        auto touchingToken = GetTouchingToken(context, position, true);
        auto tokenId = getOwnerId(touchingToken);
        initializer.DestroyContext(context);

        map<string, PositionList> res;
        for(auto fl: srcFiles) {
            auto positionList = findFunctionReferences(fl, tokenId);
            res[string{fl.filePath}] = positionList;
        }
        return res;
    }
    
    // map<string, PositionList> findFunctionReferences(const vector<SourceFile> &srcFiles, const SourceFile &srcFile, size_t position) {
    //     Initializer &initializer = Initializer::GetInstance();
    //     auto fp = string {srcFile.filePath};
    //     auto context = initializer.CreateContext(fp.c_str(), ES2PANDA_STATE_CHECKED);
    //     auto contextPublic = reinterpret_cast<Context*> (context);

    //     auto touchingToken = GetTouchingToken(context, position, true);
    //     if(touchingToken == nullptr) {
    //         printf("Token not found\n");
    //         return {};
    //     }

    //     // Get the identifier name
    //     string tokenName = getIdentifierName(touchingToken);
    //     if(tokenName.empty()) {
    //         printf("Token name is empty\n");
    //         return {};
    //     }

    //     // Figure out the type of the token is it a CallExpression a MethodDefinition or a FunctionDeclaration
    //     // then get the signature
    //     checker::Signature *tokenSignature = getSignature(touchingToken);

    //     // Debug scoping
    //     {
    //         auto callExpr = getCallExpression(touchingToken);
    //         assert(callExpr != nullptr);
    //     }

    //     // Get the owner of the token to compare with the references
    //     auto tokenOwner = getOwner(tokenSignature);

    //     // Callback for valid references, will traverse sources collecting references using this
    //     PosList posList;
    //     auto referenceCallback = [&] (AstNode *referenceNode) {
    //         auto refSignature = getSignature(referenceNode);

    //         // Skip if the reference is not a function call/def/decl
    //         if(refSignature == nullptr) {
    //             return false;
    //         }

    //         // Skip if the name is different
    //         if(tokenName != getIdentifierName(referenceNode)) {
    //             return false;
    //         }

    //         // Debug
    //         if(true)
    //         {
    //             printf("Ref Signature: %s\n", refSignature->ToString().c_str());
    //             auto name = getIdentifierName(referenceNode);
    //             printf("%s %s at line: %ld, pos: %ld\n", name.c_str(), refSignature->ToString().c_str(), referenceNode->Start().line, referenceNode->Start().index);
    //         }

    //         // Re-adjust the pos to the start of the identifier
    //         auto spos = referenceNode->Start();
    //         {
    //             auto id = getIdentifier(referenceNode);
    //             if(id != nullptr) {
    //                 spos = id->Start();
    //             }
    //         }

    //         // NOTE(muhammet): This check might be very unreliable or just wrong for some cases, needs investigation
    //         auto refOwn = getOwner(refSignature);
    //         auto isValidReference = refOwn == tokenOwner && getIdentifierName(referenceNode) == tokenName;
    //         if(isValidReference) {
    //             printf("Reference found at line %ld, pos %ld\n", spos.line, spos.index);
    //             posList.insert(spos);
    //         }
    //         return false;
    //     };

    //     // Helper to search each program
    //     map<string, PosList> refMap;
    //     auto searchProgram = [&](Program *program) {
    //         // Skip files that arent within the sources list
    //         auto filePath = program->SourceFile().GetPath();
    //         auto it = std::find_if(srcFiles.begin(), srcFiles.end(), [filePath](const SourceFile &srcFile) {
    //             return filePath == srcFile.filePath;
    //         });
    //         if(it == srcFiles.end() && filePath != srcFile.filePath) {
    //             printf("File %s not in list\n", string{program->SourceFile().GetFileName()}.c_str());
    //             return;
    //         }
    //         posList.clear(); // Have to clear before every search
    //         program->Ast()->FindChild(referenceCallback);
    //         refMap[string{filePath}] = posList;
    //     };

    //     // Iterate over the sources and find the references
    //     {
    //         auto directSources = contextPublic->parserProgram->DirectExternalSources();
    //         if(directSources.empty()) {
    //             // NOTE(muhammet): Remove debug lines
    //             printf("No direct sources\n");
    //             return {};
    //         }
    //         // Search direct sources
    //         for(auto entry: directSources) {
    //             printf("Searching program %s\n", string{entry.first}.c_str());
    //             auto programList = entry.second;
    //             for(auto program: programList) {
    //                 searchProgram(program);
    //             }
    //         }
    //     }

    //     initializer.DestroyContext(context);
    //     return result;
    // }
}
