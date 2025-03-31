#include "compiler/lowering/phase.h"

namespace ark::es2panda::compiler {

class FieldOveriding : public PhaseForBodies {
    bool PerformForModule(public_lib::Context *ctx, parser::Program *program) override;
};

}  // namespace ark::es2panda::compiler