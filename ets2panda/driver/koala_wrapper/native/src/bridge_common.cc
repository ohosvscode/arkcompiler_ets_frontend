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

#include <iostream>
#include <string>
#include <stdexcept>

#include "common-interop.h"
#include "dynamic-loader.h"
#include "es2panda_lib.h"

#include "bridge_common.h"

#ifdef KOALA_WINDOWS
    #include <windows.h>
    #define PLUGIN_DIR "windows_host_tools"
    #define LIB_NAME "es2panda-public"
    #define LIB_PREFIX "lib"
    #define LIB_SUFFIX ".dll"
#endif

#ifdef KOALA_LINUX
    #include <dlfcn.h>

    #ifdef __x86_64__
        #define PLUGIN_DIR "linux_host_tools"
    #else
        #define PLUGIN_DIR "linux_arm64_host_tools"
    #endif
    #define LIB_NAME "es2panda_public"
    #define LIB_PREFIX "lib"
    #define LIB_SUFFIX ".so"
#endif

#ifdef KOALA_INTEROP_MODULE
#undef KOALA_INTEROP_MODULE
#endif

#define KOALA_INTEROP_MODULE BridgeHelper

namespace Es2panda::Bridge {

static std::string g_pandaSdkPath;
// static const char* g_libraryPath = PLUGIN_DIR "/lib/" LIB_PREFIX "es2panda-public" LIB_SUFFIX;
static const char* g_libraryPath = LIB_PREFIX LIB_NAME LIB_SUFFIX;
// 只用library name
es2panda_Impl *GetImpl()
{
    static es2panda_Impl *impl = nullptr;

    if (impl) {
        std::cout << "Kee GetImpl:" << impl << std::endl;
        return impl;
    }

    std::string libraryPath = g_pandaSdkPath;
    // if (!libraryPath.empty() && libraryPath.back() != '/') {
    //     libraryPath += '/';
    // }
    libraryPath += g_libraryPath;
    std::cout << "Kee es2panda library path: " << libraryPath << std::endl;

    auto library = loadLibrary(g_libraryPath);
    std::cout << "Kee libraryPath.c_str() = " << libraryPath.c_str() << std::endl;
    if (!library) {
        // const char* error = dlerror();
        std::cout << "No library (bridge_common.cc)" << std::endl;
    }
    auto symbol = findSymbol(library, "es2panda_GetImpl");
    if (!symbol) {
        std::cout <<"No entry point\n";
    }
    impl = reinterpret_cast<es2panda_Impl* (*)(int)>(symbol)(ES2PANDA_LIB_VERSION);
    std::cout << "Kee es2panda_Impl:" << impl << std::endl;
    return impl;
}

static void impl_SetPandaSdkPath(KString& pandaSdkPath)
{
    auto&& _pandaSdkPath_ = MakeStringObject(pandaSdkPath);
    g_pandaSdkPath.assign(_pandaSdkPath_.c_str());
}
KOALA_INTEROP_V1(SetPandaSdkPath, KString);

static void impl_FinalizeNativeObjectArray(KNativePointer array)
{
    auto ptr = reinterpret_cast<std::vector<void*>*>(array);
    delete ptr;
}
KOALA_INTEROP_V1(FinalizeNativeObjectArray, KNativePointer);

}
