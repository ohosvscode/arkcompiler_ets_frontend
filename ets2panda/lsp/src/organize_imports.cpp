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

#include <map>
#include <set>
#include <algorithm>
#include <sstream>

#include "public/public.h"
#include "lsp/include/api.h"
#include "lsp/include/organize_imports.h"

namespace ark::es2panda::lsp {

bool IsImportUsed(es2panda_Context *ctx, const ImportSpecifier &spec)
{
    auto *context = reinterpret_cast<public_lib::Context*>(ctx);
    auto *ast = context->parserProgram->Ast();
    bool found = false;

    ast->FindChild([&](ir::AstNode *node) {
        if (node->IsETSImportDeclaration() || node->IsImportSpecifier()) {
            return false;
        }

        if (spec.type == ImportType::Namespace) {
            if (node->IsMemberExpression()) {
                auto *member = node->AsMemberExpression();
                found = member->Object()->IsIdentifier() &&
                        (std::string(member->Object()->AsIdentifier()->Name()) == spec.localName);
                return found;
            }
            return false;
        }

        if (!node->IsIdentifier() || std::string(node->AsIdentifier()->Name()) != spec.localName) {
            return false;
        }

        auto *parent = node->Parent();
        bool isProperty = parent && parent->IsMemberExpression() &&
            (parent->AsMemberExpression()->Property() == node);
        bool isImportSpecifier = parent && parent->IsImportSpecifier();
        if (!isProperty && !isImportSpecifier) {
            found = true;
            return true;
        }
        return false;
    });

    return found;
}

void ProcessImportSpecifier(ir::AstNode *spec, bool isTypeOnly, ImportInfo &info)
{
    if (spec->IsImportSpecifier()) {
        auto *import_spec = spec->AsImportSpecifier();
        auto *local = import_spec->Local();
        auto *imported = import_spec->Imported();
        if (!local) {
            return;
        }

        ImportSpecifier spec_info{};
        spec_info.localName = std::string(local->Name());

        if (imported) {
            spec_info.importedName = std::string(imported->Name());
        } else {
            spec_info.importedName = spec_info.localName;
        }

        spec_info.type = isTypeOnly ? ImportType::TypeOnly : ImportType::Normal;
        spec_info.start = local->Start().index;
        spec_info.length = local->End().index - local->Start().index;
        info.namedImports.push_back(spec_info);
    } else if (spec->IsImportDefaultSpecifier()) {
        auto *default_spec = spec->AsImportDefaultSpecifier();
        auto *local = default_spec->Local();
        if (!local) {
            return;
        }

        ImportSpecifier spec_info{};
        spec_info.localName = std::string(local->Name());
        spec_info.importedName = spec_info.localName;
        spec_info.type = ImportType::Default;
        spec_info.start = local->Start().index;
        spec_info.length = local->End().index - local->Start().index;
        info.namedImports.push_back(spec_info);
    } else if (spec->IsImportNamespaceSpecifier()) {
        auto *ns_spec = spec->AsImportNamespaceSpecifier();
        auto *local = ns_spec->Local();
        if (!local) {
            return;
        }

        ImportSpecifier spec_info{};
        spec_info.localName = std::string(local->Name());
        spec_info.importedName = spec_info.localName;
        spec_info.type = ImportType::Namespace;
        spec_info.start = local->Start().index;
        spec_info.length = local->End().index - local->Start().index;
        info.namedImports.push_back(spec_info);
    }
}

void CollectImports(es2panda_Context *context, std::vector<ImportInfo> &imports)
{
    auto *ctx = reinterpret_cast<public_lib::Context*>(context);
    if (!ctx || !ctx->parserProgram || !ctx->parserProgram->Ast()) {
        return;
    }

    std::vector<ir::AstNode*> imports_node;
    ctx->parserProgram->Ast()->Iterate([&imports_node](ir::AstNode *node) {
        if (node->IsETSImportDeclaration()) {
            imports_node.push_back(node);
        }
    });

    std::sort(imports_node.begin(), imports_node.end(), [](ir::AstNode *a, ir::AstNode *b) {
        return a->Start().index < b->Start().index;
    });

    for (auto *import_node : imports_node) {
        auto *import_decl = import_node->AsETSImportDeclaration();
        if (!import_decl || !import_decl->Source()) {
            continue;
        }

        auto *decl_info = static_cast<ir::ImportDeclaration *>(import_node);
        if (!decl_info) {
            continue;
        }

        ImportInfo info{};
        info.moduleName = std::string(import_decl->Source()->Str());

        bool isTypeOnly = decl_info->IsTypeKind();
        auto &specifiers = import_decl->Specifiers();

        for (auto *spec : specifiers) {
            ProcessImportSpecifier(spec, isTypeOnly, info);
        }

        info.startIndex = import_decl->Start().index;
        info.endIndex = import_decl->End().index;
        imports.push_back(std::move(info));
    }
}

void RemoveUnusedImports(std::vector<ImportInfo> &imports, es2panda_Context *ctx)
{
    for (size_t i = 0; i < imports.size(); ++i) {
        std::vector<ImportSpecifier> used;
                  
        for (size_t j = 0; j < imports[i].namedImports.size(); ++j) {
            if (IsImportUsed(ctx, imports[i].namedImports[j])) {
                used.push_back(imports[i].namedImports[j]);
            }
        }

        imports[i].namedImports = used;
    }
}

std::vector<TextChange> GenerateTextChanges(const std::vector<ImportInfo>& imports)
{
    if (imports.empty()) return {};

    size_t start = imports.front().startIndex;
    size_t end = imports.back().endIndex;
    std::ostringstream oss;

    auto generateImportBlock = [](const ImportInfo& imp, std::ostringstream& oss, const std::string& prefix) {
        oss << prefix;
        for (size_t i = 0; i < imp.namedImports.size(); ++i) {
            const auto& spec = imp.namedImports[i];
            if (spec.importedName != spec.localName) {
                oss << spec.importedName << " as " << spec.localName;
            } else {
                oss << spec.localName;
            }
            if (i + 1 < imp.namedImports.size()) oss << ", ";
        }
        oss << " } from \"" << imp.moduleName << "\";\n";
    };

    for (const auto& imp : imports) {
        if (imp.namedImports.empty()) continue;

        switch (imp.namedImports[0].type) {
            case ImportType::Normal:
                generateImportBlock(imp, oss, "import { ");
                break;
            case ImportType::Default:
                oss << "import " << imp.namedImports[0].localName << " from \"" << imp.moduleName << "\";\n";
                break;
            case ImportType::Namespace:
                oss << "import * as " << imp.namedImports[0].localName << " from \"" << imp.moduleName << "\";\n";
                break;
            case ImportType::TypeOnly:
                generateImportBlock(imp, oss, "import type { ");
                break;
        }
    }

    return { TextChange(TextSpan(start, end - start), oss.str()) };
}

std::vector<FileTextChanges> OrganizeImports::Organize(
    es2panda_Context *context,
    const std::string &fileName)
{
    std::vector<ImportInfo> imports;

    CollectImports(context, imports);
    RemoveUnusedImports(imports, context);

    return {FileTextChanges(fileName, GenerateTextChanges(imports))};
}
}