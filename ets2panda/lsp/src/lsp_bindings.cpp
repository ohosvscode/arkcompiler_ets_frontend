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

#include "api.h"
#include "napi.h"

Napi::Object DefinitionInfoToNapiObject(const DefinitionInfo &info, Napi::Env env)
{
    Napi::Object obj = Napi::Object::New(env);
    obj.Set("fileName", info.fileName);
    obj.Set("start", static_cast<double>(info.start));
    obj.Set("length", static_cast<double>(info.length));
    return obj;
}

Napi::Value GetDefinitionAtPositionWrapper(const Napi::CallbackInfo &info)
{
    Napi::Env env = info.Env();
    if (info.Length() < 2) {
        Napi::TypeError::New(env, "Expected two arguments").ThrowAsJavaScriptException();
        return env.Null();
    }

    std::string fileName = info[0].As<Napi::String>();
    size_t position = info[1].As<Napi::Number>().Uint32Value();

    const LSPAPI *lsp = GetImpl();
    if (!lsp) {
        Napi::Error::New(env, "Failed to get LSP implementation").ThrowAsJavaScriptException();
        return env.Null();
    }

    DefinitionInfo result = lsp->getDefinitionAtPosition(fileName.c_str(), position);
    return DefinitionInfoToNapiObject(result, env);
}

Napi::Object Init(Napi::Env env, Napi::Object exports)
{
    exports.Set("getDefinitionAtPosition", Napi::Function::New(env, GetDefinitionAtPositionWrapper));
    return exports;
}

NODE_API_MODULE(addon, Init);