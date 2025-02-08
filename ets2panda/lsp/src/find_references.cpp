#include "find_references.h"

#include <algorithm>
#include <cassert>
#include <map>
#include <utility>

namespace {
    using std::vector;
    using std::set;
    using std::map;
    using std::string;
    using ark::es2panda::parser::Program;
    using ark::es2panda::ir::AstNode;
    using ark::es2panda::SourceFile;
    using ark::es2panda::public_lib::Context;
    using ark::es2panda::lsp::CancellationToken;
    using ark::es2panda::ir::CallExpression;
    using ark::es2panda::lexer::SourcePosition;
    using std::pair;
    using ark::es2panda::lsp::Initializer;
    using ark::es2panda::checker::Signature;

    AstNode *getIdentifier(AstNode *node) {
        if(!node->IsIdentifier()) {
            return node->FindChild([](AstNode *node) {
                return node->IsIdentifier();
            });
        }
        return node;
    }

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

    string getIdentifierName(AstNode *node) {
        auto id = getIdentifier(node);
        if(id == nullptr) {
            return "";
        }
        return string{id->AsIdentifier()->Name()};
    }

    Signature *getSignature(AstNode *node) {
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
    AstNode *getOwner(Signature *signature) {
        if(!signature->OwnerVar()) {
            return nullptr;
        }
        if(!signature->OwnerVar()->Declaration()) {
            return nullptr;
        }
        return signature->OwnerVar()->Declaration()->Node();
    }

    // Used because '<' is defined automatically for pair {Index, Line}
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

    FileRefMap findFunctionReferences(const SourceFile &srcFile, OwnerId tokenId, const FileRefMap &refMap) {
        Initializer &initializer = Initializer::GetInstance();
        auto fp = string {srcFile.filePath};
        auto context = initializer.CreateContext(fp.c_str(), ES2PANDA_STATE_CHECKED);

        // Clear before searching each file
        PosList posList;
        auto cb = [&posList, &tokenId](AstNode* node) {
            auto id = getIdentifier(node);
            if(!id) {
                return false;
            }
            // NOTE(muhammet): A possible bug in the tree import statements, have to re adjust index
            auto pos = Pos{id->Start().index, id->Start().line};
            auto nodeId = getOwnerId(node);
            if(nodeId == tokenId) {
                posList.insert(pos);
            }
            return false;
        };

        // Search an ast
        auto search = [&posList, &cb](Program *program)-> PositionList {
            if(!program) {
                return {};
            }
            posList.clear();
            auto ast = program->Ast();
            ast->FindChild(cb);
            PositionList res;
            for(auto pos: posList) {
                res.push_back(toSourcePos(pos));
            }
            return res;
        };

        // Search the file
        FileRefMap res;
        auto pctx = reinterpret_cast<Context*> (context);
        auto pprogram = pctx->parserProgram;
        {
            auto list = search(pprogram);
            res[string{pprogram->SourceFile().GetPath()}] = list;
        }

        // Search it's direct imports, to prevent unnecessary context creations
        // NOTE(muhammet): The extra block is a workaround to the double free bug in ArenaUnordered map, might be unnecessary in recent versions
        {
            auto externalSources = pprogram->DirectExternalSources();
            for(auto entry: externalSources) {
                for(auto pp: entry.second) {
                    auto externalFilePath = string{pp->SourceFile().GetPath()};
                    // Dont search the same file twice
                    if(refMap.find(externalFilePath) != refMap.end()) {
                        continue;
                    }
                    auto list = search(pp);
                    res[externalFilePath] = list;
                }
            }
        }
        initializer.DestroyContext(context);
        return res;
    }
}

namespace ark::es2panda::lsp {
    FileRefMap findFunctionReferences(const vector<SourceFile> &srcFiles, const SourceFile &srcFile, size_t position) {
        Initializer &initializer = Initializer::GetInstance();
        auto filePath = string{srcFile.filePath};
        auto context = initializer.CreateContext(filePath.c_str(), ES2PANDA_STATE_CHECKED);
        auto touchingToken = GetTouchingToken(context, position, true);
        auto tokenName = getIdentifierName(touchingToken);
        if(tokenName.empty()) {
            return {};
        }
        OwnerId tokenId = getOwnerId(touchingToken);
        initializer.DestroyContext(context);

        int callCount = 0;
        map<string, PositionList> res;
        // NOTE(muhammet): Have to filter out files imported by another file in the same list
        for(auto fl: srcFiles) {
            printf("Call count %d\n", ++callCount);
            auto posMap = ::findFunctionReferences(fl, tokenId, res);
            for(auto entry: posMap) {
                res.insert(entry);
            }
        }

        return res;
    }
}
