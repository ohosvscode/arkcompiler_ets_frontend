# Copyright (c) 2025 Huawei Device Co., Ltd.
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

set(TARGET_NAME "es2panda-tsconfig-compilation-multiple-files")
set(VENV_PYTHON "$ENV{HOME}/.venv-panda/bin/python3")

if(NOT DEFINED FILES_COUNT)
        set(FILES_COUNT 5)
endif()

if(PANDA_QEMU_BUILD)
        return()
endif()

add_custom_target(${TARGET_NAME}
        COMMENT "Testing arktsconfig for: ${TARGET_NAME}"
        DEPENDS es2panda
        WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}
        COMMAND ${VENV_PYTHON} main.py
                --files-number ${FILES_COUNT}
                --stdlib-path ${PANDA_ROOT}/plugins/ets/stdlib
                --build-dir-path ${PANDA_BINARY_ROOT}
)

add_dependencies(es2panda_tests ${TARGET_NAME})
