#include "fieldOverridingLowering.h"
#include "ir/expressions/memberExpression.h"

namespace ark::es2panda::compiler {

bool FieldOveriding::PerformForModule(public_lib::Context *ctx, parser::Program *program)
{
    // 1 - Search all properties for all classes
    // 2 - Provide getters / setters for them if they don't have one (no setter if read-only)
    // 3 - Search all member-expressions replace them with their getters / setters
    checker::ETSChecker *const checker = ctx->checker->AsETSChecker();
    program->Ast()->IterateRecursively([&](ir::AstNode *node) {});
    return true;
}

}  // namespace ark::es2panda::compiler