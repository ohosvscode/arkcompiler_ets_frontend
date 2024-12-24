# Copyright (c) 2021-2024 Huawei Device Co., Ltd.
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
# http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

set(ES2PANDA_LSP_SRC
  ./src/api.cpp
)

panda_add_library(es2panda-lsp SHARED ${ES2PANDA_LSP_SRC})
add_dependencies(es2panda-lsp es2panda-lib)

panda_target_include_directories(es2panda-lsp
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE ${ES2PANDA_ROOT}
    PRIVATE ${OUTPUT_DIR}
)

panda_target_compile_options(es2panda-lsp
  PRIVATE -fexceptions -Werror=shadow
)

panda_target_link_libraries(es2panda-lsp
  PUBLIC arkbase es2panda-lib
  PRIVATE arkbytecodeopt
)

panda_add_sanitizers(TARGET es2panda-lsp SANITIZERS
  ${PANDA_SANITIZERS_LIST})
