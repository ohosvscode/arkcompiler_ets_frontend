/**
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

#include <gtest/gtest.h>
#include "ast_verifier_test.h"
#include "ir/astNode.h"
#include "checker/ETSchecker.h"

using ark::es2panda::checker::ETSChecker;
using ark::es2panda::compiler::ast_verifier::OnlyHaveGettersAndSetters;
using ark::es2panda::ir::AstNode;
using ark::es2panda::ir::ETSParameterExpression;
using ark::es2panda::ir::Expression;
using ark::es2panda::ir::ModifierFlags;
using ark::es2panda::ir::Identifier;
using ark::es2panda::util::DiagnosticEngine;

namespace {

// TEST_F(ASTVerifierTest, InterfaceHaveGetterAndsetter)
// {
//     char const *text = R"(
//         interface User {
//             getName(): string;
//             setName(name: string): void;
//         }
//     )";
//     CONTEXT(ES2PANDA_STATE_BOUND, text)
//     {
//         EXPECT_TRUE(Verify<OnlyHaveGettersAndSetters>());
//     }
// }

// TEST_F(ASTVerifierTest, InterfaceHavePropertie)
// {
//     char const *text = R"(
//         interface User {
//             name: string;
//             getName(): string;
//             setName(name: string): void;
//         }
//     )";
//     CONTEXT(ES2PANDA_STATE_BOUND, text)
//     {
//         EXPECT_TRUE(Verify<OnlyHaveGettersAndSetters>());
//     }
// }

// TEST_F(ASTVerifierTest, InterfaceAddPropertie)
// {
//     DiagnosticEngine de {};
//     ETSChecker checker {de};
//     char const *text = R"(
//         interface User {
//             getName(): string;
//             setName(name: string): void;
//         }
//     )";
//     auto ident = checker.AllocNode<Identifier>("name: string;", Allocator());
//     auto cb = ([ident](ark::es2panda::ir::AstNode *child) {
//         std::cout<< "interfaceBody.size()start"<<std::endl;
//         if (child->IsTSInterfaceBody()) {
//             auto interfaceBody = child->AsTSInterfaceBody()->Body();
//             std::cout<< interfaceBody.size()<<std::endl;
//             Expression* expression = ident;
//             ark::es2panda::ir::AstNode * astNode = expression;
//             //astNode->AddModifier(ModifierFlags::EXPORT);
//             interfaceBody.push_back(astNode);
//             //interfaceBody.at(2)->SetOverride();
//             std::cout<< "interfaceBody.size()endl"<<interfaceBody.size()<<std::endl;
//         }
//     });
//     CONTEXT(ES2PANDA_STATE_BOUND, text)
//     {
//         GetAst()->IterateRecursively(cb);
//         EXPECT_TRUE(Verify<OnlyHaveGettersAndSetters>(ExpectVerifierMessage {"Have Interfaces With Properties."}));
//     }
// }

}  // namespace