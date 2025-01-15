//
// Created by y00841964 on 12/30/2024.
//

#ifndef UTILITIES_H
#define UTILITIES_H

#include "../../include/compiler/scanner.h"
#include "../../include/compiler/nodeTests.h"
#include "../global_enums.h"

namespace utilities {
    enum LanguageVariant getLanguageVariant(enum ScriptKind scriptKind);

    bool isInfinityOrNaNString(string name);

    bool isInJSFile(const ir::AstNode& node);

    bool IsVarConst(ir::AstNode* node);

    static ir::AstNode* getRootDeclaration(ir::AstNode* node);

    bool isParameterDeclaration(ir::AstNode* node);

    std::string usingSingleLineStringWriter(const std::function<void(GlobalEnums::EmitTextWriter)>& action);

}

#endif //UTILITIES_H
