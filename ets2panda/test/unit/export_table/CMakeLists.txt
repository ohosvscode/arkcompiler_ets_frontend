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

if (PANDA_ENABLE_ADDRESS_SANITIZER OR PANDA_ENABLE_THREAD_SANITIZER)
    return()
endif()

set(COMMON_SOURCE_FILES
    "util.cpp"
)

set(EXPORT_TABLE_TESTS
    "use_plugin_to_test_export_table cpp compile.ets"
    "test_export_const cpp compile.ets"
)

foreach(TEST_DATA IN ITEMS ${EXPORT_TABLE_TESTS})
    string(REPLACE " " ";" TEST_DATA_ELEM "${TEST_DATA}")
    list(GET TEST_DATA_ELEM 0 TEST_NAME)
    list(GET TEST_DATA_ELEM 1 EXTENSION)

    panda_add_executable(${TEST_NAME} ${TEST_NAME}.${EXTENSION} ${COMMON_SOURCE_FILES} OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})
    panda_add_sanitizers(TARGET ${TEST_NAME} SANITIZERS ${PANDA_SANITIZERS_LIST})

    panda_target_include_directories(${TEST_NAME}
        PRIVATE ${ES2PANDA_PATH}
        PRIVATE ${PANDA_ROOT}/libpandafile
        PRIVATE ${PANDA_ROOT}/assembler
        PRIVATE ${OUTPUT_DIR}
        PUBLIC ${CMAKE_CURRENT_BINARY_DIR}
        PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
        PUBLIC ${CMAKE_SOURCE_DIR}/libpandabase
        PUBLIC ${CMAKE_SOURCE_DIR}/runtime
        PUBLIC ${CMAKE_BINARY_DIR}/libpandabase
        PUBLIC ${CMAKE_BINARY_DIR}/libpandafile/include
        PUBLIC ${CMAKE_BINARY_DIR}/abc2program
        ${CMAKE_BINARY_DIR}
    )
    panda_target_link_libraries(${TEST_NAME} es2panda-public arkassembler arkbase arkfile abc2program)
endforeach()

add_custom_target(es2panda-export-table-test)

foreach(TEST_DATA IN ITEMS ${EXPORT_TABLE_TESTS})
    string(REPLACE " " ";" TEST_DATA_ELEM "${TEST_DATA}")
    list(GET TEST_DATA_ELEM 0 TEST_NAME)
    list(GET TEST_DATA_ELEM 1 EXTENSION)
    list(GET TEST_DATA_ELEM 2 TEST_ETS_FILE)
    add_custom_target(es2panda-export-table-test-compile-${TEST_NAME}
        COMMAND ${CMAKE_COMMAND} -E env
            LD_LIBRARY_PATH=${CMAKE_LIBRARY_OUTPUT_DIRECTORY} ${PANDA_RUN_PREFIX}
            ${CMAKE_CURRENT_BINARY_DIR}/${TEST_NAME} $<TARGET_FILE:es2panda>
            --extension=ets --ets-unnamed --output="${CMAKE_CURRENT_BINARY_DIR}/${TEST_NAME}.abc"
            "${CMAKE_CURRENT_SOURCE_DIR}/${TEST_ETS_FILE}" > "${CMAKE_CURRENT_BINARY_DIR}/${TEST_NAME}.out" 2>&1
    )
    message(STATUS "${CMAKE_CURRENT_BINARY_DIR}/${TEST_NAME}.abc")
    add_dependencies(es2panda-export-table-test-compile-${TEST_NAME} es2panda ${TEST_NAME} es2panda-lib)
    add_dependencies(es2panda-export-table-test es2panda-export-table-test-compile-${TEST_NAME})
endforeach()

add_dependencies(es2panda_tests es2panda-export-table-test)
