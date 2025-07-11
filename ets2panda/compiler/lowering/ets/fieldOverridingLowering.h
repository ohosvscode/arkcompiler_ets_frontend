/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#ifndef ES2PANDA_COMPILER_LOWERING_FIELD_OVERRIDING_H
#define ES2PANDA_COMPILER_LOWERING_FIELD_OVERRIDING_H

#include "compiler/lowering/phase.h"

namespace ark::es2panda::compiler {

class FieldOverriding : public PhaseForBodies {
public:
    struct OverriddenFieldInfo {
        ir::ClassDefinition *derivedClassDef;
        ir::AstNode *derivedField;
        ir::ClassDefinition *baseClassDef;
        ir::AstNode *baseField;
    };

    std::string_view Name() const override
    {
        return "FieldOverriding";
    }
    bool PerformForModule(public_lib::Context *ctx, parser::Program *program) override;
    ir::AstNode *OverrideFields(public_lib::Context *ctx, ir::ClassDefinition *derivedClassDef,
                                std::map<ir::AstNode *, ir::AstNode *> fields, bool isBase = false);

    ir::AstNode *HandleDerivedField(public_lib::Context *ctx, OverriddenFieldInfo ovField);
    ir::AstNode *HandleBaseField(public_lib::Context *ctx, OverriddenFieldInfo ovField);

private:
    void RebindIdentifiers(public_lib::Context *ctx, parser::Program *program);
    std::set<OverriddenFieldInfo> fieldsList_;
    std::vector<ir::AstNode *> initStatements_;
};

}  // namespace ark::es2panda::compiler

#endif  // ES2PANDA_COMPILER_LOWERING_FIELD_OVERRIDING_H