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

    AstNode *getImportSpecifier(AstNode *node) {
        auto nodeName = getIdentifierName(node);
        if(!node->IsImportSpecifier()) {
            return node->FindChild([&nodeName](AstNode *node) {
                return node->IsImportSpecifier() && getIdentifierName(node) == nodeName;
            });
        }
        return node;
    }

    Signature *getSignature(AstNode *node) {
        if(getCallExpression(node) != nullptr) {
            return getCallExpression(node)->AsCallExpression()->Signature();
        } else if(getMethodDefinition(node) != nullptr) {
            return getMethodDefinition(node)->AsMethodDefinition()->Function()->Signature();
        } else if(getFunctionDeclaration(node) != nullptr) {
            return getFunctionDeclaration(node)->AsFunctionDeclaration()->Function()->Signature();
        }
        return nullptr;
    }

    // NOTE(muhammet): Have to check owner, only a matter of time before it segfaults
    AstNode *getCallOwner(AstNode *node) {
        auto signature = getSignature(node);
        if(!signature) {
            return nullptr;
        }
        if(!signature->OwnerVar()) {
            return nullptr;
        }
        if(!signature->OwnerVar()->Declaration()) {
            return nullptr;
        }
        return signature->OwnerVar()->Declaration()->Node();
    }

    AstNode *getImportedOwner(AstNode *node) {
        node = getImportSpecifier(node);
        if(!node) {
            return nullptr;
        }
        auto imported = node->AsImportSpecifier()->Imported();
        if(!imported) {
            return nullptr;
        }
        return imported->Variable()->Declaration()->Node();
    }

    // NOTE(muhammet): This may be wrong/inconsistent (slow for sure) for comparison, have to investigate
    // The Type of the Node and identifier name are not enough they don't account for edge cases like
    // functions with the same name and signature in different namespaces
    typedef string OwnerId;
    OwnerId getOwnerId(AstNode *node) {
        AstNode *owner = nullptr;
        if(getCallOwner(node)) {
            owner = getCallOwner(node);
        } else if(getImportedOwner(node)) {
            owner = getImportedOwner(node);
        }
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

    FileRefMap findFunctionReferences(const SourceFile &srcFile, OwnerId tokenId, string tokenName) {
        Initializer &initializer = Initializer::GetInstance();
        auto fp = string {srcFile.filePath};
        auto context = initializer.CreateContext(fp.c_str(), ES2PANDA_STATE_CHECKED);

        // Clear before searching each file
        PosList posList;
        auto cb = [&posList, &tokenId, &tokenName](AstNode* node) {
            auto id = getIdentifier(node);
            auto nodeName = getIdentifierName(node);
            if(!id) {
                return false;
            }
            // NOTE(muhammet): Take the identifier position so it's exactly where the token is
            // NOTE(muhammet): Returns the wrong index for import statements
            auto pos = Pos{id->Start().index, id->Start().line};
            auto nodeOwnerId = getOwnerId(node);
            if(nodeOwnerId == tokenId && tokenName == nodeName) {
                if(pos.first == 0) {
                    (void)node;
                }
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

        initializer.DestroyContext(context);
        return res;
    }
}

namespace ark::es2panda::lsp {
    FileRefMap findReferences(const vector<SourceFile> &srcFiles, const SourceFile &srcFile, size_t position) {
        // Part 1: Determine the type of token function/variable
        Initializer &initializer = Initializer::GetInstance();
        auto filePath = string{srcFile.filePath};
        auto context = initializer.CreateContext(filePath.c_str(), ES2PANDA_STATE_CHECKED);

        auto touchingToken = GetTouchingToken(context, position, true);
        // NOTE(muhammet): If it's an import specifier it will return the parent import declaration that is at the wrong position
        // This is a work around for that
        if(touchingToken->IsETSImportDeclaration() || touchingToken->IsImportDeclaration()) {
            auto id = touchingToken->FindChild([&position](AstNode *node)-> bool{
                return node->IsIdentifier() && node->Start().index <= position && position < node->End().index;
            });
            touchingToken = touchingToken->FindChild([&id](AstNode *node){
                return node->Start().index == id->Start().index;
            });
        }
        if(!touchingToken) {
            return {};
        }
        auto tokenName = getIdentifierName(touchingToken);
        // Don't search for tokens without identifiers
        if(tokenName.empty()) {
            return {};
        }
        OwnerId tokenId = getOwnerId(touchingToken);
        initializer.DestroyContext(context);

        if(tokenId.empty()) {
            return {};
        }

        map<string, PositionList> res;
        // NOTE(muhammet): The process is very wasteful, it creates a new context for each file even if they're dependent on one another
        for(auto fl: srcFiles) {
            auto posMap = ::findFunctionReferences(fl, tokenId, tokenName);
            for(auto entry: posMap) {
                res.insert(entry);
            }
        }

        return res;
    }
}
