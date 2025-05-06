/*
 * Copyright (c) 2025 Huawei Device Co., Ltd. All rights reserved.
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

#ifndef ES2PANDA_IR_INCLUDE_DECLDUMP_H
#define ES2PANDA_IR_INCLUDE_DECLDUMP_H

#include <ir/astNode.h>
#include <ir/srcDump.h>
#include <parser/program/program.h>

namespace ark::es2panda::ir {
class DeclDump {
public:
    DeclDump(ir::SrcDumper *dumper, const ir::AstNode *node)
        : dumper_(dumper), node_(node), startOffset_(dumper->Tell())
    {
    }

    ~DeclDump()
    {
        if (!hasStore_) {
            StoreDeclInExportTable();
        }
    }

    void StoreDeclInExportTable()
    {
        const auto &full = dumper_->Str();
        auto off = static_cast<size_t>(startOffset_);
        if (off > full.size()) {
            return;
        }
        auto declStr = full.substr(off);
        dumper_->SetDeclExportNode(declStr, const_cast<ir::AstNode *>(node_));
        hasStore_ = true;
    }

private:
    ir::SrcDumper *dumper_;
    const ir::AstNode *node_;
    std::streampos startOffset_;
    bool hasStore_ = false;
};

}  // namespace ark::es2panda::ir
#endif  // ES2PANDA_IR_INCLUDE_DECLDUMP_H