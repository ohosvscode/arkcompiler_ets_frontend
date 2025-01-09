#include "imple.h"

namespace ark::es2panda::demo{
    void findNode([[maybe_unused]] size_t& offset, [[maybe_unused]] parser::Program *program){
        auto t = AST(program);
        auto token = t.Tokens();
        int idx = t.getCurTokenByPos(offset);
        auto curToken = tokens[idx];
        auto ast = pragram->Ast();
        size_t pos = curToken.Loc().start.index;
        size_t end = curToken.Loc().end.index;
        std::string_view tokenName = curToken.Ident().Utf8();
        auto node = ast->FindChild([&pos, &end, &tokenName](ir::AstNode *node){
            return node->IsIdentifier() && node->AsIdentifier()->start().index == pos &&
                node->AsIdentifier()->End().index == end && node->AsIdentifier()->Name() == tokenName;
        });
    }

    void collectionAllNodes(std::deque<ir::AstNode *>& queue, std::vector<string>& visited,
        std::vector<string>& Base, std::vector<ir::AstNode *>& result){
            ir::AstNode *current = queue.front();
            queue.pop_front();
            while(current !== nullptr){
                current->FindChild(adjust);
                visited.push_back(curreny->AsIdentifier()->Name());
                // interface extends是否为空
                if(!current.extends.empty()){
                    for(auto item: current.empty()){
                        string inherit = current.extends.expression.part.name.name;
                        if(Base.find(inherit) != Base.end()){
                            Base.push_back(current->AsIdentifier()->Name());
                            result.push_back(current);
                            break;
                        }
                    }
                }
                if(Base.find(current->AsIdentifier()->Name()) == Base.end() && !current.superClass.empty()){
                    string inherit = current.definition.superClass;
                    if(Base.find(inherit) != Base.end()){
                        Base.push_back(current->AsIdentifier()->Name());
                        result.push_back(current);
                    }
                }
                queue.push_back(current);
            }
        }

    void getImplementationAtPosition([[maybe_unused]] std::string& fileName,
        [[maybe_unused]] size_t& offset, [[maybe_unused]] parser::Program *program)
    {
        auto node = findNode(offset, program);

        ir::AstNode *current = nullptr;
        std::deque<ir::AstNode *> queue;
        std::vector<string> visited;
        std::vector<string> Base;
        std::vector<ir::AstNode *> rsult;

        auto adjust = [&cd, &visited](AstNode *node){
            return cb(node) && visited.find(node->AsIdentifier()->Name()) == visited.end();
        }
        queue.push_back(node);
        while(!queue.empty()){
            collectionAllNodes(queue, visited, Base, result);
            
        }
    }
}