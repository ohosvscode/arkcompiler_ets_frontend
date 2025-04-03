#include "fieldOverridingLowering.h"
#include "ir/expressions/memberExpression.h"

/*
BEFORE LOWERING:
class Base {
    field: number = 1;
}

AFTER LOWERING:
class Base {
    field: number;
    constructor() {
        this.field = 1;
    }
}

BEFORE LOWERING:
class Derived extends Base {
    field: number = 2;
}

AFTER LOWERING:
class Derived extends Base {
    // field: number = 2; // Field removed from derived class
    constructor() {
        super();
        this.field = 2;
    }
}
*/

namespace ark::es2panda::compiler {

bool FieldOveriding::PerformForModule(public_lib::Context *ctx, parser::Program *program)
{
    checker::ETSChecker *const checker = ctx->checker->AsETSChecker();
    program->Ast()->IterateRecursively([&](ir::AstNode *node) {});
    return true;
}

}  // namespace ark::es2panda::compiler