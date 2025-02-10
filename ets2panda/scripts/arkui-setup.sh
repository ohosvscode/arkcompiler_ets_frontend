#!/usr/bin/env bash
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

set -ex

function about() {
    cat <<-ENDHELP
    Script to dowload and prepare the ArkUI environment
    where
        --help            Show this help and exit
        --nexus-repo      Nexus repo, like nexus.example.com:1234
        --openlab-token   Token to access to openlab
        (you can ask this information from Titova Tatiana)
    Please use this file to set up your .npmrc
        https://gitee.com/openharmony-sig/arkcompiler_ets_frontend/wikis/npmrc
    Use these instructions to manually prepare ArkUI Hello app
        https://gitee.com/openharmony-sig/arkcompiler_ets_frontend/wikis/How%20to%20Build%20the%20Shopping%20Application%20(for%20host)
        https://gitee.com/openharmony-sig/arkcompiler_ets_frontend/wikis/How%20to%20Build%20the%20Shopping%20Application%20(for%20Board%20and%20Mobile%20Devices)
    Use these instructions to install custom compiler
        https://gitee.com/openharmony-sig/arkcompiler_ets_frontend/wikis/Setup%20custom%20SDK%20to%20run%20apps
        https://gitee.com/openharmony-sig/arkcompiler_ets_frontend/wikis/How%20to%20build%20es2panda
ENDHELP
}

while [ -n "$1" ]; do
    case "$1" in
        -h | --help)
            about
            exit 0
            ;;
        --nexus-repo)
            NEXUS_REPO="${2}"
            shift 2
            ;;
        --openlab-token)
            KOALA_TOKEN="${2}"
            shift 2
            ;;
        *)
            echo "Unknown option" "${1}"
            exit 1
            ;;
    esac
done

if [ -z "${NEXUS_REPO}" ]; then
    echo "Please set NEXUS_REPO"
    echo "export NEXUS_REPO=nexus.example.com:1234"
    exit 1
fi

if [ -z "${NPROC_PER_JOB}" ]; then
    NPROC_PER_JOB=16
fi

HUAWEI_MIRROR="${HUAWEI_MIRROR:-https://repo.huaweicloud.com/repository/npm/}"
KOALA_REGISTRY="${KOALA_REGISTRY:-https://${NEXUS_REPO}/repository/koala-npm/}"
PANDA_REGISTRY="${PANDA_REGISTRY:-https://${NEXUS_REPO}/repository/koala-npm/}"
NINJA_OPTIONS="-j ${NPROC_PER_JOB}"

PANDA_BUILD_DIR="${PANDA_BUILD_DIR}"
PANDA_FE_REV="${PANDA_FE_REV:-OpenHarmony_feature_20241108}"
PANDA_RT_REV="${PANDA_RT_REV:-OpenHarmony_feature_20241108}"
PANDA_BUILD_TYPE="${PANDA_BUILD_TYPE:-Release}"


function npm() {
    command npm -d "$@"
}


retry() {
  local -r -i max_attempts="$1"; shift
  local -r cmd="$@"
  local -i attempt_num=1
  local -i delay=5

  until $cmd
    do
      if (( attempt_num == max_attempts ))
      then
        echo "Attempt $attempt_num failed and there are no more attempts left!"
         return 1
      else
        echo "Attempt $((attempt_num++)) failed! Trying again in $((delay *= attempt_num)) seconds..."
        sleep ${delay}
      fi
    done
}

function do_checkout() {
    local repo="$1"
    local rev="$2"
    local dest="$3"
    local patch="$4"
    [ -n "${repo}" ] || false
    [ -n "${rev}" ] || false
    [ -n "${dest}" ] || false
    mkdir -p "${dest}"
    CMD_TIMEOUT=10m
    (
        cd "${dest}"
        [ ! -d ".git" ]                     && git init
        [ ! -d ".git/refs/remotes/origin" ] && git remote add origin "${repo}"
        retry 5 timeout ${CMD_TIMEOUT} git fetch -v --depth 1 origin "${rev}" || {
            echo "(Some error occurred while fetching rev: ${rev}"
            return 1
        } && {
            git checkout FETCH_HEAD
            if [ -n "${patch}" ]; then
                git apply "${patch}"
            fi
        }
    )
}

GIT_URL=https://gitee.com/rri_opensource/koala_projects.git
DEST="${DEST:-koala-sig}"

do_checkout "${GIT_URL}" panda_rev_6-aot "${DEST}"

cd "${DEST}"

npm config set package-lock false
npm config set strict-ssl false
npm config set registry "${HUAWEI_MIRROR}"
npm config set @koalaui:registry "${KOALA_REGISTRY}"
npm config set @panda:registry "${PANDA_REGISTRY}"
npm config set @ohos:registry "https://repo.harmonyos.com/npm/"
if [ -z "${KOALA_REPO}" ] ; then
    npm config set "//${NEXUS_REPO}/repository/koala-npm/:_auth=${KOALA_TOKEN}"
fi

npm install -d

(
    cd incremental/tools/panda
    if [ -z "${PANDA_SDK_TARBALL}" ] ; then
        if [ "${PANDA_BUILD_DIR}" ]; then
            node ./build_panda_sdk.mjs \
                --panda-sdk-dir=./node_modules/@panda/sdk/ \
                --arkcompiler-build-dir="${PANDA_BUILD_DIR}" \
                --build-type="${PANDA_BUILD_TYPE}" \
                --runtime-git-rev="${PANDA_RT_REV}" \
                --frontend-git-rev="${PANDA_FE_REV}"    
        else
            npm run panda:sdk:install
        fi
    else
        npm install "${PANDA_SDK_TARBALL}"
    fi
)

( cd arkoala-arkts && npm install )
