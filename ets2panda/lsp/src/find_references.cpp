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
    using ark::es2panda::lsp::Initializer;
    using ark::es2panda::checker::Signature;
    using std::pair;

    AstNode *getIdentifier(AstNode *node) {
        if(!node->IsIdentifier()) {
            return node->FindChild([](AstNode *node) {
                return node->IsIdentifier();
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

    // NOTE(muhammet): Have to check owner, only a matter of time before it segfaults
    AstNode *getOwner(AstNode *node) {
        auto id = getIdentifier(node);
        if(!id) {
            return nullptr;
        }
        auto var = id->AsIdentifier()->Variable();
        if(!var) {
            return nullptr;
        }
        return id->AsIdentifier()->Variable()->Declaration()->Node();
    }

    // NOTE(muhammet): This may be wrong/inconsistent (slow for sure) for comparison, have to investigate
    // The Type of the Node and identifier name are not enough they don't account for edge cases like
    // functions with the same name and signature in different namespaces
    typedef string OwnerId;
    OwnerId getOwnerId(AstNode *node) {
        auto owner = getOwner(node);
        if(!owner) {
            return "";
        }
        return owner->DumpJSON();
    }

    // Used because '<' is defined automatically for pair {Index, Line}
    typedef pair<size_t, size_t> Pos;
    typedef set<Pos> PosList;
    SourcePosition toSourcePos(Pos pos) {
        return SourcePosition{pos.first, pos.second};
    }

    FileRefMap findReferences(const SourceFile &srcFile, OwnerId tokenId, string tokenName) {
        Initializer &initializer = Initializer::GetInstance();
        auto fp = string {srcFile.filePath};
        auto context = initializer.CreateContext(fp.c_str(), ES2PANDA_STATE_CHECKED);

        // Clear before searching each file
        PosList posList;
        auto cb = [&posList, &tokenId, &tokenName](AstNode* node) {
            auto nodeId = getIdentifier(node);
            if(!nodeId) {
                return false;
            }
            auto nodeName = getIdentifierName(nodeId);
            if(nodeName != tokenName) {
                return false;
            }
            auto ownerId = getOwnerId(node);
            if(ownerId == tokenId) {
                posList.insert({nodeId->Start().index, nodeId->Start().line});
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

        initializer.DestroyContext(context);
        return res;
    }
}

namespace ark::es2panda::lsp {
    FileRefMap findReferences(CancellationToken *tkn, const vector<SourceFile> &srcFiles, const SourceFile &srcFile, size_t position) {
        // Part 1: Determine the type of token function/variable
        Initializer &initializer = Initializer::GetInstance();
        auto filePath = string{srcFile.filePath};
        auto context = initializer.CreateContext(filePath.c_str(), ES2PANDA_STATE_CHECKED);

        auto touchingToken = GetTouchingToken(context, position, false);
        auto tokenName = getIdentifierName(touchingToken);
        OwnerId tokenId = getOwnerId(touchingToken);
        initializer.DestroyContext(context);

        if(tokenId.empty()) {
            return {};
        }

        map<string, PositionList> res;
        // NOTE(muhammet): The process is very wasteful, it creates a new context for each file even if they're dependent on one another
        for(auto fl: srcFiles) {
            // NOTE(muhammet): Need for more fine grained cancellation check but for now doing it before context creations
            // should be good enough, thats where it's slowest
            if(tkn->IsCancellationRequested()) {
                return res;
            }
            auto posMap = ::findReferences(fl, tokenId, tokenName);
            for(auto entry: posMap) {
                res.insert(entry);
            }
        }

        return res;
    }
}
