#include "fieldOverridingLowering.h"
#include "ir/expressions/memberExpression.h"

namespace ark::es2panda::compiler {

static bool isFieldOverrriden(ir::AstNode *node)
{
    return false;
}

static replacePropertyAccessWithSetter(ir::MemberExpression *node) {}

bool FieldOveriding::PerformForModule(public_lib::Context *ctx, parser::Program *program)
{
    // 1 - Find overriden fields
    // 2 - Provide getters/setters for them if they don't have one
    // 3 - 
    checker::ETSChecker *const checker = ctx->checker->AsETSChecker();
    program->Ast()->IterateRecursively([&](ir::AstNode *node) {});
    return true;
}

}  // namespace ark::es2panda::compiler