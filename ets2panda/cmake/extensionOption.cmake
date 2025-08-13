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

option(ENABLE_ES2PANDA_OTHER_EXTENSION "Enable TS/AS/JS extension for es2panda" false)

if(ENABLE_ES2PANDA_OTHER_EXTENSION)
    add_definitions(-DES2PANDA_WITH_OTHER_EXTENSION=1)
    message(STATUS "TS/AS/JS extension for es2panda is enabled")
endif(ENABLE_ES2PANDA_OTHER_EXTENSION)
