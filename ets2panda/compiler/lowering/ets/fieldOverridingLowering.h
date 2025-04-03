#include "compiler/lowering/phase.h"

namespace ark::es2panda::compiler {

class FieldOveriding : public PhaseForBodies {
public:
    bool PerformForModule(public_lib::Context *ctx, parser::Program *program) override;
};

}  // namespace ark::es2panda::compiler