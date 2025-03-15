#!/bin/bash
# Copyright (c) 2024-2025 Huawei Device Co., Ltd.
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

# Install typescript from third_party/typescript
# Must run this script in arkguard root directory.

set -ex

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

ARGS=()
while [[ $# -gt 0 ]]; do
    case "$1" in
        --aot)
            BUILD_AOT=ON
            shift
            ;;
        *)
            ARGS+=("$1")
            shift
            ;;
    esac
done
set -- "${ARGS[@]}" # restore arguments

source "${SCRIPT_DIR}"/arkui-setup.sh

(
    export NINJA_OPTIONS="${NINJA_OPTIONS}"
    cd arkoala-arkts
    if [[ "${BUILD_AOT}" ]]; then
        npm run shopping:all:node:aot
    else
        npm run shopping:all:node | tee out.txt
        if grep "Error:" out.txt ; then
            exit 1
        fi
    fi
)

exit 0
